# [Alien pure view (python) | 37 fns, 0 structs | 0 effectful]
from __future__ import annotations
from typing import Annotated
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Instantiate checked `bytes-*-at` string-load routines from `((name width body) ...)`.
# local
def xa_air_rt_w1d_bytes_at_rows(rows):
    return xa_air_rt_sub_rows(
        [
            sym("routine"),
            sym("__nm__"),
            [[sym("s"), sym("val")], [sym("off"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("off")]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                [sym("if"), [sym("!="), [sym("and"), sym("wo"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                [
                    sym("let"),
                    [
                        [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("o"), 0], [sym(">"), sym("o"), [sym("-"), sym("slen"), sym("__sz__")]]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    sym("__body__")
                ]
            ]
        ],
        [sym("__nm__"), sym("__sz__"), sym("__body__")],
        rows,
        None
    )

# Expand shared bytes/strbuf boilerplate shorthands across the Group E routine bundle.
# local
def xa_air_rt_w1d_bytes_expand(forms):
    cpy_cnt = [
        sym("if"),
        [sym(">="), sym("count"), 16],
        [
            sym("progn"),
            [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16],
                sym("dst"),
                0,
                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), 0]
            ],
            [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16],
                sym("dst"),
                [sym("-"), sym("count"), 16],
                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), [sym("-"), sym("count"), 16]]
            ]
        ],
        [
            sym("if"),
            [sym(">="), sym("count"), 8],
            [
                sym("progn"),
                [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("src"), 0]],
                [
                    sym("store"),
                    sym("i64"),
                    sym("dst"),
                    [sym("-"), sym("count"), 8],
                    [sym("load"), sym("i64"), sym("src"), [sym("-"), sym("count"), 8]]
                ]
            ],
            [
                sym("if"),
                [sym(">="), sym("count"), 4],
                [
                    sym("progn"),
                    [sym("store"), sym("i32"), sym("dst"), 0, [sym("load"), sym("i32"), sym("src"), 0]],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("dst"),
                        [sym("-"), sym("count"), 4],
                        [sym("load"), sym("i32"), sym("src"), [sym("-"), sym("count"), 4]]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("count"), 2],
                    [
                        sym("progn"),
                        [sym("store"), sym("i16"), sym("dst"), 0, [sym("load"), sym("i16"), sym("src"), 0]],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("dst"),
                            [sym("-"), sym("count"), 1],
                            [sym("load"), sym("i8"), sym("src"), [sym("-"), sym("count"), 1]]
                        ]
                    ],
                    [sym("store"), sym("i8"), sym("dst"), 0, [sym("load"), sym("i8"), sym("src"), 0]]
                ]
            ]
        ]
    ]
    fbip0 = xa_air_rt_pal_ffi_sub(
        [
            sym("let"),
            [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("wb")]]],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                [sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), 0, sym("count"), 1]
            ],
            [sym("if"), [sym("=="), sym("count"), 0], [sym("ret"), sym("sb")]],
            [
                sym("let"),
                [
                    [sym("obj"), sym("i64"), [sym("-"), sym("wb"), 5]],
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u<"), sym("obj"), [sym("tc-load"), sym("arena-base")]],
                        [
                            sym("u>="),
                            [sym("-"), sym("obj"), sym("ns")],
                            [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("not"),
                            [
                                sym("and"),
                                [sym("=="), [sym("tc-load"), sym("arena-base")], 0],
                                [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                [
                                    sym("or"),
                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 0],
                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 3]
                                ],
                                [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-start")]],
                                [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-bump")]]
                            ]
                        ],
                        [sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), 0, sym("count"), 1]
                    ]
                ]
            ],
            [
                sym("let"),
                [
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3]],
                    [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 11]]
                ],
                [
                    sym("if"),
                    [sym("u>"), [sym("+"), sym("n"), sym("count")], sym("cap")],
                    [sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), 0, sym("count"), 1]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("count"), 32],
                    [
                        sym("tailcall"),
                        "rt_w1d_strbuf_copy_long",
                        sym("sb"),
                        [sym("+"), sym("ws"), 14],
                        [sym("+"), sym("wb"), [sym("+"), sym("n"), 19]],
                        sym("count"),
                        [sym("+"), sym("n"), sym("count")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("src"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14]]],
                        [sym("dst"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), sym("n"), 19]]]
                    ],
                    sym("__cpy16_cnt__"),
                    [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("count")]],
                    [sym("ret"), sym("sb")]
                ]
            ]
        ],
        [cons(sym("__cpy16_cnt__"), cpy_cnt)]
    )
    return xa_air_rt_pal_ffi_sub(
        forms,
        cons(
            cons(sym("__fbip_body0__"), fbip0),
            cons(
                cons(sym("__cpy16_cnt__"), cpy_cnt),
                [
                    [
                        sym("__cpy16_n__"),
                        sym("if"),
                        [sym(">="), sym("n"), 16],
                        [
                            sym("progn"),
                            [
                                sym("vstore"),
                                [sym("vec"), sym("i8"), 16],
                                sym("dst"),
                                0,
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), 0]
                            ],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("i8"), 16],
                                sym("dst"),
                                [sym("-"), sym("n"), 16],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), [sym("-"), sym("n"), 16]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("n"), 8],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("src"), 0]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("dst"),
                                    [sym("-"), sym("n"), 8],
                                    [sym("load"), sym("i64"), sym("src"), [sym("-"), sym("n"), 8]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("n"), 4],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i32"), sym("dst"), 0, [sym("load"), sym("i32"), sym("src"), 0]],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        sym("dst"),
                                        [sym("-"), sym("n"), 4],
                                        [sym("load"), sym("i32"), sym("src"), [sym("-"), sym("n"), 4]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("n"), 2],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i16"), sym("dst"), 0, [sym("load"), sym("i16"), sym("src"), 0]],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            sym("dst"),
                                            [sym("-"), sym("n"), 1],
                                            [sym("load"), sym("i8"), sym("src"), [sym("-"), sym("n"), 1]]
                                        ]
                                    ],
                                    [sym("store"), sym("i8"), sym("dst"), 0, [sym("load"), sym("i8"), sym("src"), 0]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("__lut4_eq__"),
                        sym("while"),
                        [sym("<"), sym("pos"), sym("lim4")],
                        [
                            sym("let"),
                            [[sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c0")]], 0],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("c1"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), [sym("+"), sym("pos"), 1]]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c1")]], 0],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), 1], 3]]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("c2"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), [sym("+"), sym("pos"), 2]]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c2")]], 0],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), 2], 3]]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("c3"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), [sym("+"), sym("pos"), 3]]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c3")]], 0],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), 3], 3]]]
                            ]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 4]]
                    ],
                    [
                        sym("__swar_fb__"),
                        sym("let*"),
                        [
                            [sym("pos"), sym("i64"), sym("start")],
                            [sym("lim"), sym("i64"), [sym("-"), sym("slen"), 8]],
                            [sym("ones"), sym("i64"), 72340172838076673],
                            [sym("highs"), sym("i64"), -9187201950435737472],
                            [sym("pat"), sym("i64"), [sym("*"), sym("target"), sym("ones")]]
                        ],
                        [
                            sym("while"),
                            [sym("<="), sym("pos"), sym("lim")],
                            [
                                sym("let*"),
                                [
                                    [sym("x"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("sp"), sym("pos")], sym("pat")]],
                                    [
                                        sym("hz"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [sym("and"), [sym("-"), sym("x"), sym("ones")], [sym("xor"), sym("x"), -1]],
                                            sym("highs")
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("hz"), 0],
                                    [
                                        sym("ret"),
                                        [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("shr"), [sym("ctz"), sym("hz")], 3]], 3]]
                                    ]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 8]]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                    sym("target")
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                        ],
                        [sym("ret"), [sym("i64->val"), -8]]
                    ]
                ]
            )
        )
    )

# Part 1 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_w1d_bytes_byte_slow` .. `rt_b_bytes_i64_at` (11 routines), verbatim in template order.
# local
def xa_air_rt_w1d_bytes_part_01():
    return xa_air_rt_w1d_concat(
        [
            [
                [
                    sym("routine"),
                    "rt_w1d_bytes_byte_slow",
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let*"),
                        [
                            [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                            [
                                sym("n"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("w"), 7], 0],
                                    [sym("sar"), sym("w"), 3],
                                    [sym("call"), "rt_w1d_val_to_low_u64", sym("x")]
                                ]
                            ],
                            [sym("b"), sym("i64"), [sym("and"), sym("n"), 255]],
                            [sym("tbl"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]]]
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 24]], 2]]]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_bytes_byte",
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("w"), 7], 0],
                            [sym("tailcall"), "rt_w1d_bytes_byte_slow", sym("x")]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("b"), sym("i64"), [sym("and"), [sym("sar"), sym("w"), 3], 255]],
                                [sym("tbl"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]]]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 24]], 2]]]
                        ]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_w1d_bytes_u32_slow",
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("let*"),
                        [
                            [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                            [
                                sym("v"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("w"), 7], 0],
                                    [sym("sar"), sym("w"), 3],
                                    [sym("call"), "rt_w1d_val_to_low_u64", sym("x")]
                                ]
                            ],
                            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 24]],
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                        ],
                        [sym("store"), sym("i64"), sym("pp"), 0, 6160],
                        [sym("store"), sym("i64"), sym("pp"), 8, 4],
                        [sym("store"), sym("i64"), sym("pp"), 16, [sym("and"), sym("v"), 4294967295]],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 2]]]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_bytes_u32",
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("w"), 7], 0],
                            [sym("tailcall"), "rt_w1d_bytes_u32_slow", sym("x")]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("cur"), sym("i64"), [sym("hp-get")]],
                                [sym("lim"), sym("i64"), [sym("hl-get")]],
                                [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 24]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), sym("lim")]],
                                [sym("tailcall"), "rt_w1d_bytes_u32_slow", sym("x")]
                            ],
                            [sym("hp-set"), sym("nxt")],
                            [
                                sym("let"),
                                [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                                [sym("store"), sym("i64"), sym("pp"), 0, 6160],
                                [sym("store"), sym("i64"), sym("pp"), 8, 4],
                                [sym("store"), sym("i64"), sym("pp"), 16, [sym("and"), [sym("sar"), sym("w"), 3], 4294967295]],
                                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_w1d_bytes_u64_slow",
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("let*"),
                        [
                            [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                            [
                                sym("v"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("w"), 7], 0],
                                    [sym("sar"), sym("w"), 3],
                                    [sym("call"), "rt_w1d_val_to_low_u64", sym("x")]
                                ]
                            ],
                            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 32]],
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                        ],
                        [sym("store"), sym("i64"), sym("pp"), 0, 8208],
                        [sym("store"), sym("i64"), sym("pp"), 8, 8],
                        [sym("store"), sym("i64"), sym("pp"), 16, sym("v")],
                        [sym("store"), sym("i64"), sym("pp"), 24, 0],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 2]]]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_bytes_u64",
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("w"), 7], 0],
                            [sym("tailcall"), "rt_w1d_bytes_u64_slow", sym("x")]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("cur"), sym("i64"), [sym("hp-get")]],
                                [sym("lim"), sym("i64"), [sym("hl-get")]],
                                [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 32]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), sym("lim")]],
                                [sym("tailcall"), "rt_w1d_bytes_u64_slow", sym("x")]
                            ],
                            [sym("hp-set"), sym("nxt")],
                            [
                                sym("let"),
                                [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                                [sym("store"), sym("i64"), sym("pp"), 0, 8208],
                                [sym("store"), sym("i64"), sym("pp"), 8, 8],
                                [sym("store"), sym("i64"), sym("pp"), 16, [sym("sar"), sym("w"), 3]],
                                [sym("store"), sym("i64"), sym("pp"), 24, 0],
                                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_bytes_concat",
                    [[sym("lst"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("tailcall"), "rt_w1d_string_join_sb", sym("lst"), [sym("data"), "rt_d_empty"]]
                    ],
                    [sym("tailcall"), "rt_w1d_join_nosep", sym("lst")]
                ],
                [
                    sym("routine"),
                    "rt_b_bytes_find_non_ascii",
                    [[sym("s"), sym("val")], [sym("start"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let"),
                        [
                            [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                            [sym("wi"), sym("i64"), [sym("val->i64"), sym("start")]]
                        ],
                        [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                        [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                        [
                            sym("let*"),
                            [
                                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                                [sym("pos"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                                [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                                [sym("mask"), sym("i64"), -9187201950435737472]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("pos"), 0], [sym(">"), sym("pos"), sym("n")]],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("pos"), sym("n")],
                                [
                                    sym("let"),
                                    [[sym("end"), sym("i64"), sym("n")]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sb"), 2],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_w1d_sb_charge", 1],
                                            [
                                                sym("if"),
                                                [sym("u>"), [sym("-"), sym("n"), sym("pos")], 64],
                                                [sym("set!"), sym("end"), [sym("+"), sym("pos"), 64]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 14]]]],
                                        [
                                            sym("while"),
                                            [sym("u>="), [sym("-"), sym("end"), sym("pos")], 32],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("q"), sym("ptr"), [sym("ptr+"), sym("p"), sym("pos")]],
                                                    [
                                                        sym("a"),
                                                        sym("i64"),
                                                        [sym("or"), [sym("load"), sym("i64"), sym("q"), 0], [sym("load"), sym("i64"), sym("q"), 8]]
                                                    ],
                                                    [
                                                        sym("b"),
                                                        sym("i64"),
                                                        [sym("or"), [sym("load"), sym("i64"), sym("q"), 16], [sym("load"), sym("i64"), sym("q"), 24]]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("and"), [sym("or"), sym("a"), sym("b")], sym("mask")], 0],
                                                    [sym("break")]
                                                ]
                                            ],
                                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 32]]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("u>="), [sym("-"), sym("end"), sym("pos")], 8],
                                            [
                                                sym("if"),
                                                [
                                                    sym("!="),
                                                    [sym("and"), [sym("load"), sym("i64"), [sym("ptr+"), sym("p"), sym("pos")], 0], sym("mask")],
                                                    0
                                                ],
                                                [sym("break")]
                                            ],
                                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 8]]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("pos"), sym("end")],
                                            [
                                                sym("if"),
                                                [sym("u>="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("pos")]], 128],
                                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                            ],
                                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                        ]
                    ]
                ]
            ],
            xa_air_rt_w1d_bytes_at_rows([
                [
                    sym("routine"),
                    "rt_b_bytes_u32_at",
                    4,
                    [
                        sym("ret"),
                        [
                            sym("fix-word"),
                            [
                                sym("shl"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("o")]], 14]
                                ],
                                3
                            ]
                        ]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_bytes_u64_at",
                    8,
                    [
                        sym("let"),
                        [
                            [
                                sym("u"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("o")]], 14]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("shr"), sym("u"), 60], 0],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("u"), 3]]]
                        ],
                        [sym("tailcall"), "rt_w1d_alloc_big2", 1, sym("u")]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_bytes_i64_at",
                    8,
                    [
                        sym("let*"),
                        [
                            [
                                sym("v"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("o")]], 14]
                            ],
                            [sym("sv"), sym("i64"), [sym("shl"), sym("v"), 3]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("sar"), sym("sv"), 3], sym("v")],
                            [sym("ret"), [sym("fix-word"), sym("sv")]]
                        ],
                        [sym("tailcall"), "rt_w1d_i64_to_val", sym("v")]
                    ]
                ]
            ])
        ]
    )

# Part 2 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_w1d_bytes_patch_u32_slow` .. `rt_b_bytes_patch_u32` (4 routines), verbatim in template order.
# local
def xa_air_rt_w1d_bytes_part_02():
    return [
        [
            sym("routine"),
            "rt_w1d_bytes_patch_u32_slow",
            [[sym("s"), sym("val")], [sym("o"), sym("i64")], [sym("val_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("slen"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 6]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("slen"), 6]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]],
                        [
                            sym("uv"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("wv"), 7], 0],
                                [sym("sar"), sym("wv"), 3],
                                [sym("call"), "rt_w1d_val_to_low_u64", sym("val_v")]
                            ]
                        ],
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("slen")]],
                        [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]],
                        [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                        [sym("i64->ptr"), [sym("+"), sym("os"), 16]],
                        sym("slen")
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16], sym("o")]],
                        0,
                        [sym("trunc"), sym("i32"), sym("uv")]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_bytes_patch_copy_long",
            [
                [sym("cur"), sym("i64")],
                [sym("ws"), sym("i64")],
                [sym("slen"), sym("i64")],
                [sym("o"), sym("i64")],
                [sym("uv"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("cur"), 16]],
                [sym("i64->ptr"), [sym("+"), sym("ws"), 14]],
                sym("slen")
            ],
            [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("cur"), 16], sym("o")]],
                0,
                [sym("trunc"), sym("i32"), sym("uv")]
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
        ],
        [
            sym("routine"),
            "rt_w1d_bytes_patch_fill",
            [
                [sym("cur"), sym("i64")],
                [sym("ws"), sym("i64")],
                [sym("slen"), sym("i64")],
                [sym("o"), sym("i64")],
                [sym("uv"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16]]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14]]],
                    [sym("rem"), sym("i64"), sym("slen")]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("rem"), 8],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i64"),
                            sym("dp"),
                            [sym("-"), sym("rem"), 8],
                            [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("rem"), 8]]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("rem"), 8],
                            [sym("store"), sym("i64"), sym("dp"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                            [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8]],
                            [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 8]],
                            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 8]]
                        ]
                    ],
                    [
                        sym("progn"),
                        [sym("store"), sym("i32"), sym("dp"), 0, [sym("load"), sym("i32"), sym("sp"), 0]],
                        [
                            sym("store"),
                            sym("i32"),
                            sym("dp"),
                            [sym("-"), sym("rem"), 4],
                            [sym("load"), sym("i32"), sym("sp"), [sym("-"), sym("rem"), 4]]
                        ]
                    ]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("cur"), 16], sym("o")]],
                    0,
                    [sym("trunc"), sym("i32"), sym("uv")]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_patch_u32",
            [[sym("s"), sym("val")], [sym("off"), sym("val")], [sym("val_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("off")]],
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                [sym("if"), [sym("!="), [sym("and"), sym("wo"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                [
                    sym("let"),
                    [
                        [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("o"), 0], [sym(">"), sym("o"), [sym("-"), sym("slen"), 4]]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wv"), 7], 0],
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                        ],
                        [
                            sym("tailcall"),
                            "rt_w1d_bytes_patch_u32_slow",
                            [sym("i64->val"), sym("ws")],
                            sym("o"),
                            [sym("i64->val"), sym("wv")]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("slen"), 24], -8]],
                            [sym("cur"), sym("i64"), [sym("hp-get")]],
                            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
                            [
                                sym("tailcall"),
                                "rt_w1d_bytes_patch_u32_slow",
                                [sym("i64->val"), sym("ws")],
                                sym("o"),
                                [sym("i64->val"), sym("wv")]
                            ]
                        ],
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                            [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 16]],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("slen")],
                            [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16, sym("slen")], [sym("trunc"), sym("i8"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("u>"), sym("slen"), 64],
                            [
                                sym("tailcall"),
                                "rt_w1d_bytes_patch_copy_long",
                                sym("cur"),
                                sym("ws"),
                                sym("slen"),
                                sym("o"),
                                [sym("sar"), sym("wv"), 3]
                            ]
                        ],
                        [
                            sym("tailcall"),
                            "rt_w1d_bytes_patch_fill",
                            sym("cur"),
                            sym("ws"),
                            sym("slen"),
                            sym("o"),
                            [sym("sar"), sym("wv"), 3]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Fixnum word loads and integer appends: little-endian u16/u56 and big-endian u16/u32 string loads, and the
# low 2, 4, 7 or 8 bytes of an exact integer appended to a strbuf with strbuf-push-byte! ownership semantics.
# local
def xa_air_rt_w1d_bytes_word():
    return xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_bytes_at_rows([
                [
                    sym("routine"),
                    "rt_b_bytes_u16_at",
                    2,
                    [
                        sym("ret"),
                        [
                            sym("fix-word"),
                            [
                                sym("shl"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("o")]], 14]
                                ],
                                3
                            ]
                        ]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_bytes_u56_at",
                    7,
                    [
                        sym("ret"),
                        [
                            sym("fix-word"),
                            [
                                sym("shl"),
                                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("o")]], 13], 8],
                                3
                            ]
                        ]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_bytes_u16be_at",
                    2,
                    [
                        sym("ret"),
                        [
                            sym("fix-word"),
                            [
                                sym("shl"),
                                [
                                    sym("and"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("bswap32"), [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("o")]], 12]]
                                    ],
                                    65535
                                ],
                                3
                            ]
                        ]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_bytes_u32be_at",
                    4,
                    [
                        sym("ret"),
                        [
                            sym("fix-word"),
                            [
                                sym("shl"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("bswap32"), [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("o")]], 14]]
                                ],
                                3
                            ]
                        ]
                    ]
                ]
            ]),
            [
                [
                    sym("routine"),
                    "rt_w1d_strbuf_word_commit",
                    [[sym("out"), sym("val")], [sym("v"), sym("i64")], [sym("k"), sym("i64")], [sym("n"), sym("i64")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let"),
                        [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), sym("out")]]]],
                        [
                            sym("if"),
                            [sym("=="), sym("k"), 8],
                            [sym("store"), sym("i64"), sym("p"), [sym("+"), sym("n"), 19], sym("v")],
                            [
                                sym("if"),
                                [sym("=="), sym("k"), 7],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i32"), sym("p"), [sym("+"), sym("n"), 19], [sym("trunc"), sym("i32"), sym("v")]],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        sym("p"),
                                        [sym("+"), sym("n"), 22],
                                        [sym("trunc"), sym("i32"), [sym("shr"), sym("v"), 24]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("k"), 4],
                                    [sym("store"), sym("i32"), sym("p"), [sym("+"), sym("n"), 19], [sym("trunc"), sym("i32"), sym("v")]],
                                    [sym("store"), sym("i16"), sym("p"), [sym("+"), sym("n"), 19], [sym("trunc"), sym("i16"), sym("v")]]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("k")]],
                        [sym("ret"), sym("out")]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_w1d_strbuf_push_word",
                    [
                        [sym("sb"), sym("val")],
                        [sym("x"), sym("val")],
                        [sym("k"), sym("i64")],
                        [sym("unique"), sym("i64")]
                    ],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let"),
                        [[sym("v"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("x")]]],
                        [
                            sym("let-mv"),
                            [[sym("out"), sym("val")], [sym("n"), sym("i64")]],
                            [sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("k"), sym("unique")],
                            [sym("tailcall"), "rt_w1d_strbuf_word_commit", sym("out"), sym("v"), sym("k"), sym("n")]
                        ]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_w1d_strbuf_push_word_fbip",
                    [[sym("sb"), sym("val")], [sym("x"), sym("val")], [sym("k"), sym("i64")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let"),
                        [
                            [sym("wx"), sym("i64"), [sym("val->i64"), sym("x")]],
                            [sym("ws"), sym("i64"), [sym("val->i64"), sym("sb")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("and"), sym("wx"), 7], 0],
                                [sym("!="), [sym("and"), sym("ws"), 7], 5],
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                            ],
                            [sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), sym("k"), 1]
                        ],
                        [
                            sym("let"),
                            [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("ws")]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                                [sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), sym("k"), 1]
                            ],
                            [
                                sym("let"),
                                [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3]]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u>"), [sym("+"), sym("n"), sym("k")], [sym("load"), sym("i64"), sym("p"), 11]],
                                        [sym("=="), [sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0]
                                    ],
                                    [sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), sym("k"), 1]
                                ],
                                [
                                    sym("tailcall"),
                                    "rt_w1d_strbuf_word_commit",
                                    sym("sb"),
                                    [sym("sar"), sym("wx"), 3],
                                    sym("k"),
                                    sym("n")
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                [
                    sym("routine"),
                    sym("__nm__"),
                    [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    sym("__body__")
                ],
                [sym("__nm__"), sym("__body__")],
                [
                    ["rt_b_strbuf_push_u16", [sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), 2, 0]],
                    [
                        "rt_fbip_strbuf_push_u16",
                        [sym("tailcall"), "rt_w1d_strbuf_push_word_fbip", sym("sb"), sym("x"), 2]
                    ],
                    ["rt_b_strbuf_push_u32", [sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), 4, 0]],
                    [
                        "rt_fbip_strbuf_push_u32",
                        [sym("tailcall"), "rt_w1d_strbuf_push_word_fbip", sym("sb"), sym("x"), 4]
                    ],
                    ["rt_b_strbuf_push_u56", [sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), 7, 0]],
                    [
                        "rt_fbip_strbuf_push_u56",
                        [sym("tailcall"), "rt_w1d_strbuf_push_word_fbip", sym("sb"), sym("x"), 7]
                    ],
                    ["rt_b_strbuf_push_u64", [sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), 8, 0]],
                    [
                        "rt_fbip_strbuf_push_u64",
                        [sym("tailcall"), "rt_w1d_strbuf_push_word_fbip", sym("sb"), sym("x"), 8]
                    ]
                ],
                None
            )
        ]
    )

# Part 3 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_w1d_find_byte_words` .. `rt_w1d_find_byte_short` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_bytes_part_03():
    return [
        [
            sym("routine"),
            "rt_w1d_find_byte_words",
            [
                [sym("sp"), sym("ptr")],
                [sym("start"), sym("i64")],
                [sym("slen"), sym("i64")],
                [sym("target"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym(">="), [sym("-"), sym("slen"), sym("start")], 64],
                            [
                                sym("!="),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                0
                            ]
                        ],
                        [sym("tailcall"), "rt_w1x_find_byte_avx", sym("sp"), sym("start"), sym("slen"), sym("target")]
                    ],
                    [sym("tailcall"), "rt_w1x_find_byte_sse", sym("sp"), sym("start"), sym("slen"), sym("target")]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("if"),
                        [sym(">="), [sym("-"), sym("slen"), sym("start")], 16],
                        [sym("tailcall"), "rt_w1x_find_byte_sse", sym("sp"), sym("start"), sym("slen"), sym("target")]
                    ],
                    sym("__swar_fb__")
                ],
                [sym("portable"), sym("__swar_fb__")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_find_byte_short",
            [
                [sym("sp"), sym("ptr")],
                [sym("p1"), sym("i64")],
                [sym("slen"), sym("i64")],
                [sym("target"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("p1"), 16], sym("slen")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("vt"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("vbcast"), [sym("vec"), sym("i8"), 16], sym("target")]
                                ],
                                [
                                    sym("m0"),
                                    sym("i64"),
                                    [
                                        sym("vmask"),
                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("p1")], sym("vt")]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("m0"), 0],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("p1"), [sym("ctz"), sym("m0")]], 3]]]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("pos"), sym("i64"), [sym("+"), sym("p1"), 16]],
                                    [sym("cap"), sym("i64"), [sym("+"), sym("p1"), 144]]
                                ],
                                [sym("if"), [sym(">"), sym("cap"), sym("slen")], [sym("set!"), sym("cap"), sym("slen")]],
                                [
                                    sym("while"),
                                    [sym("<="), [sym("+"), sym("pos"), 32], sym("cap")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("v0"),
                                                [sym("vec"), sym("i8"), 16],
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")], sym("vt")]
                                            ],
                                            [
                                                sym("v1"),
                                                [sym("vec"), sym("i8"), 16],
                                                [
                                                    sym("veq"),
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("+"), sym("pos"), 16]],
                                                    sym("vt")
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("vmask"), [sym("vor"), sym("v0"), sym("v1")]], 0],
                                            [
                                                sym("let"),
                                                [[sym("ma"), sym("i64"), [sym("vmask"), sym("v0")]]],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("ma"), 0],
                                                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("ma")]], 3]]],
                                                    [
                                                        sym("ret"),
                                                        [
                                                            sym("fix-word"),
                                                            [sym("shl"), [sym("+"), [sym("+"), sym("pos"), 16], [sym("ctz"), [sym("vmask"), sym("v1")]]], 3]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 32]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("pos"), 16], sym("cap")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("m1"),
                                                sym("i64"),
                                                [
                                                    sym("vmask"),
                                                    [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")], sym("vt")]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("m1"), 0],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m1")]], 3]]]
                                        ],
                                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                    ]
                                ],
                                [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("pos"), sym("slen"), sym("target")]
                            ]
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p1"), sym("slen"), sym("target")]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("p1"), 16], sym("slen")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("vt"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("vbcast"), [sym("vec"), sym("i8"), 16], sym("target")]
                                ],
                                [
                                    sym("e0"),
                                    [sym("vec"), sym("i8"), 16],
                                    [
                                        sym("veq"),
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], [sym("ptr+"), sym("sp"), sym("p1")], 0],
                                        sym("vt")
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("vred"), sym("min"), sym("e0")], 0],
                                [
                                    sym("ret"),
                                    [sym("fix-word"), [sym("shl"), [sym("+"), sym("p1"), [sym("ctz"), [sym("vmask"), sym("e0")]]], 3]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("p2"), sym("i64"), [sym("+"), sym("p1"), 16]]],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("p2"), 16], sym("slen")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("e1"),
                                                [sym("vec"), sym("i8"), 16],
                                                [
                                                    sym("veq"),
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], [sym("ptr+"), sym("sp"), sym("p2")], 0],
                                                    sym("vt")
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("vred"), sym("min"), sym("e1")], 0],
                                            [
                                                sym("ret"),
                                                [sym("fix-word"), [sym("shl"), [sym("+"), sym("p2"), [sym("ctz"), [sym("vmask"), sym("e1")]]], 3]]
                                            ]
                                        ],
                                        [
                                            sym("tailcall"),
                                            "rt_w1d_find_byte_words",
                                            sym("sp"),
                                            [sym("+"), sym("p2"), 16],
                                            sym("slen"),
                                            sym("target")
                                        ]
                                    ]
                                ],
                                [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p2"), sym("slen"), sym("target")]
                            ]
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p1"), sym("slen"), sym("target")]
                ],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [sym(">"), [sym("+"), sym("p1"), 8], sym("slen")],
                        [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p1"), sym("slen"), sym("target")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ones"), sym("i64"), 72340172838076673],
                            [sym("pat"), sym("i64"), [sym("*"), sym("target"), sym("ones")]],
                            [sym("x0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("sp"), sym("p1")], sym("pat")]],
                            [
                                sym("hz0"),
                                sym("i64"),
                                [
                                    sym("and"),
                                    [sym("and"), [sym("-"), sym("x0"), sym("ones")], [sym("xor"), sym("x0"), -1]],
                                    -9187201950435737472
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("hz0"), 0],
                            [
                                sym("ret"),
                                [sym("fix-word"), [sym("shl"), [sym("+"), sym("p1"), [sym("shr"), [sym("ctz"), sym("hz0")], 3]], 3]]
                            ]
                        ],
                        [
                            sym("tailcall"),
                            "rt_w1d_find_byte_words",
                            sym("sp"),
                            [sym("+"), sym("p1"), 8],
                            sym("slen"),
                            sym("target")
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 4 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_b_bytes_find_byte` .. `rt_b_bytes_skip_ws` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_bytes_part_04():
    return [
        [
            sym("routine"),
            "rt_b_bytes_find_byte",
            [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("byte_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("byte_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [sym("and"), [sym("or"), [sym("+"), sym("ws"), 6], [sym("or"), sym("wstart"), sym("wb")]], 7],
                            0
                        ],
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1d_bytes_find_byte_full",
                        [sym("i64->val"), sym("ws")],
                        [sym("i64->val"), sym("wstart")],
                        [sym("i64->val"), sym("wb")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    [
                        sym("if"),
                        [sym("u>="), sym("pos"), sym("slen")],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), 0],
                            [
                                sym("tailcall"),
                                "rt_w1d_bytes_find_byte_full",
                                [sym("i64->val"), sym("ws")],
                                [sym("i64->val"), sym("wstart")],
                                [sym("i64->val"), sym("wb")]
                            ],
                            [sym("ret"), [sym("i64->val"), -8]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14]]],
                            [sym("target"), sym("i64"), [sym("and"), [sym("sar"), sym("wb"), 3], 255]]
                        ],
                        [
                            sym("impl"),
                            [
                                sym("x86-64"),
                                [
                                    sym("if"),
                                    [sym(">="), sym("slen"), 16],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("vt"),
                                                [sym("vec"), sym("i8"), 16],
                                                [sym("vbcast"), [sym("vec"), sym("i8"), 16], sym("target")]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("m0"),
                                                        sym("i64"),
                                                        [
                                                            sym("vmask"),
                                                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")], sym("vt")]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("m0"), 0],
                                                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m0")]], 3]]]
                                                ],
                                                [
                                                    sym("let"),
                                                    [
                                                        [sym("p"), sym("i64"), [sym("+"), sym("pos"), 16]],
                                                        [sym("cap"), sym("i64"), [sym("+"), sym("pos"), 144]]
                                                    ],
                                                    [sym("if"), [sym(">"), sym("cap"), sym("slen")], [sym("set!"), sym("cap"), sym("slen")]],
                                                    [
                                                        sym("while"),
                                                        [sym("<="), [sym("+"), sym("p"), 32], sym("cap")],
                                                        [
                                                            sym("let"),
                                                            [
                                                                [
                                                                    sym("v0"),
                                                                    [sym("vec"), sym("i8"), 16],
                                                                    [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("p")], sym("vt")]
                                                                ],
                                                                [
                                                                    sym("v1"),
                                                                    [sym("vec"), sym("i8"), 16],
                                                                    [
                                                                        sym("veq"),
                                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("+"), sym("p"), 16]],
                                                                        sym("vt")
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("!="), [sym("vmask"), [sym("vor"), sym("v0"), sym("v1")]], 0],
                                                                [
                                                                    sym("let"),
                                                                    [[sym("ma"), sym("i64"), [sym("vmask"), sym("v0")]]],
                                                                    [
                                                                        sym("if"),
                                                                        [sym("!="), sym("ma"), 0],
                                                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("p"), [sym("ctz"), sym("ma")]], 3]]],
                                                                        [
                                                                            sym("ret"),
                                                                            [
                                                                                sym("fix-word"),
                                                                                [sym("shl"), [sym("+"), [sym("+"), sym("p"), 16], [sym("ctz"), [sym("vmask"), sym("v1")]]], 3]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 32]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("<="), [sym("+"), sym("p"), 16], sym("cap")],
                                                        [
                                                            sym("let"),
                                                            [
                                                                [
                                                                    sym("m1"),
                                                                    sym("i64"),
                                                                    [
                                                                        sym("vmask"),
                                                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("p")], sym("vt")]
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("!="), sym("m1"), 0],
                                                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("p"), [sym("ctz"), sym("m1")]], 3]]]
                                                            ],
                                                            [sym("set!"), sym("p"), [sym("+"), sym("p"), 16]]
                                                        ]
                                                    ],
                                                    [sym("if"), [sym("=="), sym("p"), sym("slen")], [sym("ret"), [sym("i64->val"), -8]]],
                                                    [
                                                        sym("if"),
                                                        [sym("<"), [sym("-"), sym("slen"), sym("p")], 16],
                                                        [
                                                            sym("let*"),
                                                            [
                                                                [sym("last"), sym("i64"), [sym("-"), sym("slen"), 16]],
                                                                [
                                                                    sym("mt"),
                                                                    sym("i64"),
                                                                    [
                                                                        sym("shr"),
                                                                        [
                                                                            sym("vmask"),
                                                                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("last")], sym("vt")]
                                                                        ],
                                                                        [sym("-"), sym("p"), sym("last")]
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                sym("ret"),
                                                                [
                                                                    sym("if"),
                                                                    [sym("!="), sym("mt"), 0],
                                                                    [sym("fix-word"), [sym("shl"), [sym("+"), sym("p"), [sym("ctz"), sym("mt")]], 3]],
                                                                    [sym("i64->val"), -8]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p"), sym("slen"), sym("target")]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("last"), sym("i64"), [sym("-"), sym("slen"), 16]],
                                                [
                                                    sym("mt"),
                                                    sym("i64"),
                                                    [
                                                        sym("shr"),
                                                        [
                                                            sym("vmask"),
                                                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("last")], sym("vt")]
                                                        ],
                                                        [sym("-"), sym("pos"), sym("last")]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("ret"),
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("mt"), 0],
                                                    [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("mt")]], 3]],
                                                    [sym("i64->val"), -8]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), [sym("-"), sym("slen"), sym("pos")], 8],
                                    [sym("tailcall"), "rt_w1x_find_byte_sse", sym("sp"), sym("pos"), sym("slen"), sym("target")]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("pos"), sym("slen")],
                                    [
                                        sym("if"),
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                            sym("target")
                                        ],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                ],
                                [sym("ret"), [sym("i64->val"), -8]]
                            ],
                            [
                                sym("portable"),
                                [sym("tailcall"), "rt_w1d_find_byte_short", sym("sp"), sym("pos"), sym("slen"), sym("target")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_skip_ws",
            [[sym("s"), sym("val")], [sym("start"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), [sym("or"), [sym("+"), sym("ws"), 6], sym("wstart")], 7], 0],
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1d_bytes_skip_ws_full",
                        [sym("i64->val"), sym("ws")],
                        [sym("i64->val"), sym("wstart")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    [
                        sym("if"),
                        [sym("u>="), sym("pos"), sym("slen")],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), 0],
                            [
                                sym("tailcall"),
                                "rt_w1d_bytes_skip_ws_full",
                                [sym("i64->val"), sym("ws")],
                                [sym("i64->val"), sym("wstart")]
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("b0"),
                                sym("i64"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ws")], [sym("+"), sym("pos"), 14]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("u>"), sym("b0"), 32], [sym("ret"), [sym("i64->val"), sym("wstart")]]],
                        [
                            sym("if"),
                            [sym("!="), sym("b0"), 32],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("b0"), 10],
                                    [sym("and"), [sym("!="), sym("b0"), 9], [sym("!="), sym("b0"), 13]]
                                ],
                                [sym("ret"), [sym("i64->val"), sym("wstart")]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("pos1"), sym("i64"), [sym("+"), sym("pos"), 1]]],
                        [
                            sym("if"),
                            [sym(">="), sym("pos1"), sym("slen")],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("b1"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ws")], [sym("+"), sym("pos"), 15]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("u>"), sym("b1"), 32],
                                [sym("ret"), [sym("i64->val"), [sym("+"), sym("wstart"), 8]]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("b1"), 32],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("b1"), 10],
                                        [sym("and"), [sym("!="), sym("b1"), 9], [sym("!="), sym("b1"), 13]]
                                    ],
                                    [sym("ret"), [sym("i64->val"), [sym("+"), sym("wstart"), 8]]]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("pos2"), sym("i64"), [sym("+"), sym("pos"), 2]]],
                            [
                                sym("if"),
                                [sym(">="), sym("pos2"), sym("slen")],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                            ],
                            [
                                sym("impl"),
                                [
                                    sym("x86-64"),
                                    [
                                        sym("let"),
                                        [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14]]]],
                                        [
                                            sym("if"),
                                            [sym("<="), [sym("+"), sym("pos2"), 16], sym("slen")],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("vsp"),
                                                        [sym("vec"), sym("i8"), 16],
                                                        [
                                                            sym("vload"),
                                                            [sym("vec"), sym("i8"), 16],
                                                            [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_ws"]]],
                                                            96
                                                        ]
                                                    ],
                                                    [
                                                        sym("m"),
                                                        sym("i64"),
                                                        [
                                                            sym("xor"),
                                                            [
                                                                sym("vmask"),
                                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos2")], sym("vsp")]
                                                            ],
                                                            65535
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("m"), 0],
                                                    [
                                                        sym("let*"),
                                                        [
                                                            [sym("p0"), sym("i64"), [sym("+"), sym("pos2"), [sym("ctz"), sym("m")]]],
                                                            [sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("p0")]]]
                                                        ],
                                                        [sym("if"), [sym("u>"), sym("b"), 32], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("p0"), 3]]]],
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("and"),
                                                                [sym("!="), sym("b"), 10],
                                                                [sym("and"), [sym("!="), sym("b"), 9], [sym("!="), sym("b"), 13]]
                                                            ],
                                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("p0"), 3]]]
                                                        ],
                                                        [
                                                            sym("tailcall"),
                                                            "rt_w1d_skip_ws_rest",
                                                            [sym("+"), sym("ws"), 14],
                                                            [sym("+"), sym("p0"), 1],
                                                            sym("slen")
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("tailcall"),
                                                    "rt_w1d_skip_ws_rest",
                                                    [sym("+"), sym("ws"), 14],
                                                    [sym("+"), sym("pos2"), 16],
                                                    sym("slen")
                                                ]
                                            ]
                                        ],
                                        [sym("tailcall"), "rt_w1d_skip_ws_rest", [sym("+"), sym("ws"), 14], sym("pos2"), sym("slen")]
                                    ]
                                ],
                                [
                                    sym("portable"),
                                    [sym("tailcall"), "rt_w1d_skip_ws_rest", [sym("+"), sym("ws"), 14], sym("pos2"), sym("slen")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 5 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_w1d_skip_ws_rest` .. `rt_b_bytes_scan_atom` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_bytes_part_05():
    return [
        [
            sym("routine"),
            "rt_w1d_skip_ws_rest",
            [[sym("sp_i"), sym("i64")], [sym("pos"), sym("i64")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("sp_i")]]],
                [
                    sym("impl"),
                    [
                        sym("x86-64"),
                        [
                            sym("if"),
                            [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("vsp"),
                                        [sym("vec"), sym("i8"), 16],
                                        [
                                            sym("vload"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_ws"]]],
                                            96
                                        ]
                                    ],
                                    [
                                        sym("m0"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("vmask"),
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")], sym("vsp")]
                                            ],
                                            65535
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("m0"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("p0"), sym("i64"), [sym("+"), sym("pos"), [sym("ctz"), sym("m0")]]],
                                            [sym("b0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("p0")]]]
                                        ],
                                        [sym("if"), [sym("u>"), sym("b0"), 32], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("p0"), 3]]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("b0"), 10],
                                                [sym("and"), [sym("!="), sym("b0"), 9], [sym("!="), sym("b0"), 13]]
                                            ],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("p0"), 3]]]
                                        ],
                                        [sym("set!"), sym("pos"), [sym("+"), sym("p0"), 1]]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                                    [
                                        sym("let"),
                                        [[sym("nonsp"), sym("i64"), 0]],
                                        [
                                            sym("while"),
                                            [sym("=="), 1, 1],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("m"),
                                                        sym("i64"),
                                                        [
                                                            sym("xor"),
                                                            [
                                                                sym("vmask"),
                                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")], sym("vsp")]
                                                            ],
                                                            65535
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("m"), 0],
                                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]],
                                                    [
                                                        sym("progn"),
                                                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]]],
                                                        [
                                                            sym("let"),
                                                            [[sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                                                            [sym("if"), [sym("u>"), sym("b"), 32], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]],
                                                            [
                                                                sym("if"),
                                                                [
                                                                    sym("and"),
                                                                    [sym("!="), sym("b"), 10],
                                                                    [sym("and"), [sym("!="), sym("b"), 9], [sym("!="), sym("b"), 13]]
                                                                ],
                                                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                                            ],
                                                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                                                            [sym("set!"), sym("nonsp"), [sym("+"), sym("nonsp"), 1]],
                                                            [
                                                                sym("if"),
                                                                [
                                                                    sym("and"),
                                                                    [sym(">="), sym("nonsp"), 2],
                                                                    [sym(">="), [sym("-"), sym("slen"), sym("pos")], 32],
                                                                    [
                                                                        sym("!="),
                                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                                                        0
                                                                    ]
                                                                ],
                                                                [sym("tailcall"), "rt_w1x_skip_ws_avx", sym("sp"), sym("pos"), sym("slen")]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("if"), [sym(">"), [sym("+"), sym("pos"), 16], sym("slen")], [sym("break")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("let"),
                                [[sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                                [sym("if"), [sym("u>"), sym("b"), 32], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("b"), 32],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("b"), 10],
                                            [sym("and"), [sym("!="), sym("b"), 9], [sym("!="), sym("b"), 13]]
                                        ],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                    ],
                    [
                        sym("aarch64"),
                        [
                            sym("if"),
                            [sym(">="), [sym("-"), sym("slen"), sym("pos")], 16],
                            [sym("tailcall"), "rt_w1x_skip_ws_avx", sym("sp"), sym("pos"), sym("slen")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_ws"]]]],
                        [sym("lim8"), sym("i64"), [sym("-"), sym("slen"), 7]],
                        [sym("lim4"), sym("i64"), [sym("-"), sym("slen"), 3]]
                    ],
                    [
                        sym("while"),
                        [
                            sym("and"),
                            [sym("<"), sym("pos"), sym("lim8")],
                            [sym("=="), [sym("load"), sym("i64"), sym("sp"), sym("pos")], 2314885530818453536]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 8]]
                    ],
                    sym("__lut4_eq__"),
                    [
                        sym("while"),
                        [sym("<"), sym("pos"), sym("slen")],
                        [
                            sym("let"),
                            [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c")]], 0],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                            ]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_scan_atom",
            [[sym("s"), sym("val")], [sym("start"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), [sym("or"), [sym("+"), sym("ws"), 6], sym("wstart")], 7], 0],
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1d_bytes_scan_atom_full",
                        [sym("i64->val"), sym("ws")],
                        [sym("i64->val"), sym("wstart")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14]]],
                        [sym("w"), sym("i64"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3]]],
                        [
                            sym("if"),
                            [sym("u>="), sym("pos"), sym("slen")],
                            [
                                sym("if"),
                                [sym("<"), sym("wstart"), 0],
                                [
                                    sym("tailcall"),
                                    "rt_w1d_bytes_scan_atom_full",
                                    [sym("i64->val"), sym("ws")],
                                    [sym("i64->val"), sym("wstart")]
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">"), [sym("+"), sym("pos"), 8], sym("slen")],
                            [
                                sym("let"),
                                [[sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]]]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("pos"), sym("slen")],
                                    [
                                        sym("if"),
                                        [
                                            sym("!="),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [
                                                    sym("load"),
                                                    sym("i8"),
                                                    sym("lut"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                                ]
                                            ],
                                            0
                                        ],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                            ]
                        ],
                        [sym("set!"), sym("w"), [sym("load"), sym("i64"), sym("sp"), sym("pos")]]
                    ],
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("or"), sym("w"), [sym("-"), sym("w"), 3255307777713450285]]]],
                        [
                            sym("let"),
                            [[sym("x1"), sym("i64"), [sym("xor"), sym("w"), 4268070197446523707]]],
                            [
                                sym("set!"),
                                sym("m"),
                                [
                                    sym("or"),
                                    sym("m"),
                                    [sym("and"), [sym("-"), sym("x1"), 72340172838076673], [sym("xor"), sym("x1"), -1]]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("x2"), sym("i64"), [sym("xor"), sym("w"), 6944656592455360608]]],
                            [
                                sym("set!"),
                                sym("m"),
                                [
                                    sym("and"),
                                    [
                                        sym("or"),
                                        sym("m"),
                                        [sym("and"), [sym("-"), sym("x2"), 72340172838076673], [sym("xor"), sym("x2"), -1]]
                                    ],
                                    -9187201950435737472
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("m"), 0],
                            [
                                sym("tailcall"),
                                "rt_w1d_scan_atom_rest",
                                sym("sp"),
                                [sym("+"), [sym("sar"), sym("wstart"), 3], 8],
                                sym("slen")
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("k8"), sym("i64"), [sym("and"), [sym("ctz"), sym("m")], 56]],
                                [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), sym("k8")], 255]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("u>="), sym("b"), 64],
                                    [sym("=="), [sym("and"), [sym("shr"), 576482214255011328, sym("b")], 1], 0]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("b"), 96],
                                        [sym("ret"), [sym("i64->val"), [sym("+"), sym("wstart"), sym("k8")]]]
                                    ],
                                    [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1]]],
                                    [
                                        sym("let"),
                                        [[sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]]]],
                                        [
                                            sym("while"),
                                            [sym("!="), sym("m"), 0],
                                            [
                                                sym("let"),
                                                [[sym("k2"), sym("i64"), [sym("and"), [sym("ctz"), sym("m")], 56]]],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("!="),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), sym("lut"), [sym("and"), [sym("shr"), sym("w"), sym("k2")], 255]]
                                                        ],
                                                        0
                                                    ],
                                                    [sym("ret"), [sym("i64->val"), [sym("+"), sym("wstart"), sym("k2")]]]
                                                ],
                                                [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1]]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("tailcall"),
                                        "rt_w1d_scan_atom_rest",
                                        sym("sp"),
                                        [sym("+"), [sym("sar"), sym("wstart"), 3], 8],
                                        sym("slen")
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("+"), sym("wstart"), sym("k8")]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 6 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_w1d_scan_atom_rest` .. `rt_w1d_json_special` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_bytes_part_06():
    return [
        [
            sym("routine"),
            "rt_w1d_scan_atom_rest",
            [[sym("sp"), sym("ptr")], [sym("pos"), sym("i64")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                        [
                            sym("let*"),
                            [
                                [sym("ak"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_atom_k"]]]],
                                [
                                    sym("k211"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("ak"), 0]
                                ],
                                [
                                    sym("k59"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("ak"), 32]
                                ],
                                [
                                    sym("k96"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("ak"), 64]
                                ],
                                [
                                    sym("v0"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                ],
                                [
                                    sym("m0"),
                                    sym("i64"),
                                    [
                                        sym("vmask"),
                                        [
                                            sym("vor"),
                                            [sym("vor"), [sym("vadd"), sym("v0"), sym("k211")], sym("v0")],
                                            [sym("vor"), [sym("veq"), sym("v0"), sym("k59")], [sym("veq"), sym("v0"), sym("k96")]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("m0"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]]],
                                        [sym("idx0"), sym("i64"), [sym("+"), sym("pos"), [sym("ctz"), sym("m0")]]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("!="),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [
                                                    sym("load"),
                                                    sym("i8"),
                                                    sym("lut"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx0")]]
                                                ]
                                            ],
                                            0
                                        ],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx0"), 3]]]
                                    ],
                                    [sym("set!"), sym("m0"), [sym("and"), sym("m0"), [sym("-"), sym("m0"), 1]]],
                                    [
                                        sym("while"),
                                        [sym("!="), sym("m0"), 0],
                                        [
                                            sym("let"),
                                            [[sym("idx"), sym("i64"), [sym("+"), sym("pos"), [sym("ctz"), sym("m0")]]]],
                                            [
                                                sym("if"),
                                                [
                                                    sym("!="),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [
                                                            sym("load"),
                                                            sym("i8"),
                                                            sym("lut"),
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                        ]
                                                    ],
                                                    0
                                                ],
                                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]
                                            ],
                                            [sym("set!"), sym("m0"), [sym("and"), sym("m0"), [sym("-"), sym("m0"), 1]]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]],
                            [
                                sym("if"),
                                [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("v1"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                        ],
                                        [
                                            sym("m1"),
                                            sym("i64"),
                                            [
                                                sym("vmask"),
                                                [
                                                    sym("vor"),
                                                    [sym("vor"), [sym("vadd"), sym("v1"), sym("k211")], sym("v1")],
                                                    [sym("vor"), [sym("veq"), sym("v1"), sym("k59")], [sym("veq"), sym("v1"), sym("k96")]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("m1"), 0],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]]],
                                                [sym("idx1"), sym("i64"), [sym("+"), sym("pos"), [sym("ctz"), sym("m1")]]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("!="),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [
                                                            sym("load"),
                                                            sym("i8"),
                                                            sym("lut"),
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx1")]]
                                                        ]
                                                    ],
                                                    0
                                                ],
                                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx1"), 3]]]
                                            ],
                                            [sym("set!"), sym("m1"), [sym("and"), sym("m1"), [sym("-"), sym("m1"), 1]]],
                                            [
                                                sym("while"),
                                                [sym("!="), sym("m1"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("idx"), sym("i64"), [sym("+"), sym("pos"), [sym("ctz"), sym("m1")]]]],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("!="),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [
                                                                    sym("load"),
                                                                    sym("i8"),
                                                                    sym("lut"),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                                ]
                                                            ],
                                                            0
                                                        ],
                                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]
                                                    ],
                                                    [sym("set!"), sym("m1"), [sym("and"), sym("m1"), [sym("-"), sym("m1"), 1]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), [sym("-"), sym("slen"), sym("pos")], 32],
                                    [
                                        sym("!="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                        0
                                    ]
                                ],
                                [sym("tailcall"), "rt_w1x_scan_atom_avx", sym("sp"), sym("pos"), sym("slen")]
                            ],
                            [
                                sym("while"),
                                [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("v"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                        ],
                                        [
                                            sym("m"),
                                            sym("i64"),
                                            [
                                                sym("vmask"),
                                                [
                                                    sym("vor"),
                                                    [sym("vor"), [sym("vadd"), sym("v"), sym("k211")], sym("v")],
                                                    [sym("vor"), [sym("veq"), sym("v"), sym("k59")], [sym("veq"), sym("v"), sym("k96")]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("m"), 0],
                                        [
                                            sym("let"),
                                            [[sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]]]],
                                            [
                                                sym("while"),
                                                [sym("!="), sym("m"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("idx"), sym("i64"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]]]],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("!="),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [
                                                                    sym("load"),
                                                                    sym("i8"),
                                                                    sym("lut"),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                                ]
                                                            ],
                                                            0
                                                        ],
                                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]
                                                    ],
                                                    [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                        [sym("tailcall"), "rt_w1x_scan_atom_avx", sym("sp"), sym("pos"), sym("slen")]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("c01"), sym("i64"), 72340172838076673],
                            [sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]]]
                        ],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("pos"), 8], sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), sym("pos")]],
                                    [sym("m"), sym("i64"), [sym("or"), sym("w"), [sym("-"), sym("w"), 3255307777713450285]]],
                                    [sym("x"), sym("i64"), [sym("xor"), sym("w"), 4268070197446523707]]
                                ],
                                [
                                    sym("set!"),
                                    sym("m"),
                                    [sym("or"), sym("m"), [sym("and"), [sym("-"), sym("x"), sym("c01")], [sym("xor"), sym("x"), -1]]]
                                ],
                                [sym("set!"), sym("x"), [sym("xor"), sym("w"), 6944656592455360608]],
                                [
                                    sym("set!"),
                                    sym("m"),
                                    [
                                        sym("and"),
                                        [sym("or"), sym("m"), [sym("and"), [sym("-"), sym("x"), sym("c01")], [sym("xor"), sym("x"), -1]]],
                                        -9187201950435737472
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("m"), 0],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 8]],
                                    [
                                        sym("let"),
                                        [[sym("idx"), sym("i64"), [sym("+"), sym("pos"), [sym("shr"), [sym("ctz"), sym("m")], 3]]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [
                                                        sym("load"),
                                                        sym("i8"),
                                                        sym("lut"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]
                                        ],
                                        [sym("set!"), sym("pos"), [sym("+"), sym("idx"), 1]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let"),
                [[sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]]]],
                [
                    sym("while"),
                    [sym("<"), sym("pos"), sym("slen")],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("zext"),
                                sym("i64"),
                                [
                                    sym("load"),
                                    sym("i8"),
                                    sym("lut"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                ]
                            ],
                            0
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                    ],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                ],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_json_special",
            [[sym("sp_i"), sym("i64")], [sym("pos"), sym("i64")], [sym("lim"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("sp_i")]]],
                [
                    sym("impl"),
                    [
                        sym("x86-64"),
                        [
                            sym("if"),
                            [sym("<="), [sym("+"), sym("pos"), 16], sym("lim")],
                            [
                                sym("let"),
                                [
                                    [sym("v32"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 32]],
                                    [sym("quote_v"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 34]],
                                    [sym("slash_v"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 92]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<="), [sym("+"), sym("pos"), 16], sym("lim")],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("w"),
                                                [sym("vec"), sym("i8"), 16],
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                            ],
                                            [
                                                sym("hit"),
                                                sym("i64"),
                                                [
                                                    sym("vmask"),
                                                    [
                                                        sym("vor"),
                                                        [sym("vgt"), sym("v32"), sym("w")],
                                                        [sym("vor"), [sym("veq"), sym("w"), sym("quote_v")], [sym("veq"), sym("w"), sym("slash_v")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("hit"), 0],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("hit")]], 3]]]
                                        ]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("aarch64"),
                        [
                            sym("if"),
                            [sym("<="), [sym("+"), sym("pos"), 16], sym("lim")],
                            [
                                sym("let"),
                                [
                                    [sym("v32"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 32]],
                                    [sym("quote_v"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 34]],
                                    [sym("slash_v"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 92]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<="), [sym("+"), sym("pos"), 16], sym("lim")],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("w"),
                                                [sym("vec"), sym("i8"), 16],
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                            ],
                                            [
                                                sym("acc"),
                                                [sym("vec"), sym("i8"), 16],
                                                [
                                                    sym("vor"),
                                                    [sym("vgt"), sym("v32"), sym("w")],
                                                    [sym("vor"), [sym("veq"), sym("w"), sym("quote_v")], [sym("veq"), sym("w"), sym("slash_v")]]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("<"), [sym("vred"), sym("min"), sym("acc")], 0],
                                            [
                                                sym("ret"),
                                                [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), [sym("vmask"), sym("acc")]]], 3]]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("pos"), 8], sym("lim")],
                            [
                                sym("let*"),
                                [
                                    [sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), sym("pos")]],
                                    [sym("q"), sym("i64"), [sym("xor"), sym("w"), 2459565876494606882]],
                                    [sym("b"), sym("i64"), [sym("xor"), sym("w"), 6655295901103053916]],
                                    [sym("low"), sym("i64"), [sym("or"), sym("w"), [sym("-"), sym("w"), 2314885530818453536]]],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            sym("low"),
                                            [
                                                sym("or"),
                                                [sym("and"), [sym("-"), sym("q"), 72340172838076673], [sym("xor"), sym("q"), -1]],
                                                [sym("and"), [sym("-"), sym("b"), 72340172838076673], [sym("xor"), sym("b"), -1]]
                                            ]
                                        ]
                                    ],
                                    [sym("hit"), sym("i64"), [sym("and"), sym("m"), -9187201950435737472]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("hit"), 0],
                                    [
                                        sym("ret"),
                                        [
                                            sym("fix-word"),
                                            [sym("shl"), [sym("+"), sym("pos"), [sym("shr"), [sym("ctz"), sym("hit")], 3]], 3]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 8]]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("pos"), sym("lim")],
                    [
                        sym("let"),
                        [[sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("b"), 32],
                                [sym(">="), sym("b"), 128],
                                [sym("=="), sym("b"), 34],
                                [sym("=="), sym("b"), 92]
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                        ]
                    ],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                ],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("lim"), 3]]]
            ]
        ]
    ]

# Part 7b of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_b_bytes_find_json_special` .. `rt_b_strbufp` (4 routines).
# local
def xa_air_rt_w1d_bytes_part_07b():
    return [
        [
            sym("routine"),
            "rt_b_bytes_find_json_special",
            [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("end"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("a"), sym("i64"), [sym("val->i64"), sym("start")]],
                    [sym("b"), sym("i64"), [sym("val->i64"), sym("end")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [sym("and"), [sym("or"), [sym("xor"), sym("ws"), 2], [sym("or"), sym("a"), sym("b")]], 7],
                            0
                        ],
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                    ],
                    [sym("tailcall"), "rt_w1d_bounded_scan", sym("s"), sym("start"), sym("end"), 1, 0]
                ],
                [
                    sym("let*"),
                    [
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                        [sym("lo"), sym("i64"), [sym("sar"), sym("a"), 3]],
                        [sym("hi"), sym("i64"), [sym("sar"), sym("b"), 3]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("u>"), sym("hi"), sym("n")], [sym("u>"), sym("lo"), sym("hi")]],
                        [
                            sym("progn"),
                            [sym("if"), [sym("<"), sym("hi"), 0], [sym("set!"), sym("hi"), 0]],
                            [sym("if"), [sym(">"), sym("hi"), sym("n")], [sym("set!"), sym("hi"), sym("n")]],
                            [sym("if"), [sym("<"), sym("lo"), 0], [sym("set!"), sym("lo"), 0]],
                            [sym("if"), [sym(">"), sym("lo"), sym("hi")], [sym("set!"), sym("lo"), sym("hi")]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("lo"), sym("hi")],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("hi"), 3]]]
                    ],
                    [
                        sym("let"),
                        [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14]]]],
                        [
                            sym("impl"),
                            [
                                sym("x86-64"),
                                [
                                    sym("if"),
                                    [sym(">="), sym("n"), 16],
                                    [
                                        sym("let"),
                                        [
                                            [sym("v32"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 32]],
                                            [sym("qv"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 34]],
                                            [sym("sv"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 92]]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<="), [sym("+"), sym("lo"), 16], sym("hi")],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("w"),
                                                        [sym("vec"), sym("i8"), 16],
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("lo")]
                                                    ],
                                                    [
                                                        sym("hit"),
                                                        sym("i64"),
                                                        [
                                                            sym("vmask"),
                                                            [
                                                                sym("vor"),
                                                                [sym("vgt"), sym("v32"), sym("w")],
                                                                [sym("vor"), [sym("veq"), sym("w"), sym("qv")], [sym("veq"), sym("w"), sym("sv")]]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("hit"), 0],
                                                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("lo"), [sym("ctz"), sym("hit")]], 3]]]
                                                ]
                                            ],
                                            [sym("set!"), sym("lo"), [sym("+"), sym("lo"), 16]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("lo"), sym("hi")],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("hi"), 3]]]
                                        ],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("base"),
                                                    sym("i64"),
                                                    [
                                                        sym("select"),
                                                        [sym("<="), [sym("+"), sym("lo"), 16], sym("n")],
                                                        sym("lo"),
                                                        [sym("-"), sym("n"), 16]
                                                    ]
                                                ],
                                                [
                                                    sym("w"),
                                                    [sym("vec"), sym("i8"), 16],
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("base")]
                                                ],
                                                [
                                                    sym("hit"),
                                                    sym("i64"),
                                                    [
                                                        sym("shr"),
                                                        [
                                                            sym("vmask"),
                                                            [
                                                                sym("vor"),
                                                                [sym("vgt"), sym("v32"), sym("w")],
                                                                [sym("vor"), [sym("veq"), sym("w"), sym("qv")], [sym("veq"), sym("w"), sym("sv")]]
                                                            ]
                                                        ],
                                                        [sym("-"), sym("lo"), sym("base")]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("hit"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("idx"), sym("i64"), [sym("+"), sym("lo"), [sym("ctz"), sym("hit")]]]],
                                                    [
                                                        sym("ret"),
                                                        [
                                                            sym("fix-word"),
                                                            [sym("shl"), [sym("select"), [sym("<"), sym("idx"), sym("hi")], sym("idx"), sym("hi")], 3]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("hi"), 3]]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("aarch64"),
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("lo"), 16], sym("hi")],
                                    [
                                        sym("let"),
                                        [
                                            [sym("v32"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 32]],
                                            [sym("qv"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 34]],
                                            [sym("sv"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 92]]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<="), [sym("+"), sym("lo"), 16], sym("hi")],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("w"),
                                                        [sym("vec"), sym("i8"), 16],
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("lo")]
                                                    ],
                                                    [
                                                        sym("acc"),
                                                        [sym("vec"), sym("i8"), 16],
                                                        [
                                                            sym("vor"),
                                                            [sym("vgt"), sym("v32"), sym("w")],
                                                            [sym("vor"), [sym("veq"), sym("w"), sym("qv")], [sym("veq"), sym("w"), sym("sv")]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("<"), [sym("vred"), sym("min"), sym("acc")], 0],
                                                    [
                                                        sym("ret"),
                                                        [sym("fix-word"), [sym("shl"), [sym("+"), sym("lo"), [sym("ctz"), [sym("vmask"), sym("acc")]]], 3]]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("lo"), [sym("+"), sym("lo"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("if"),
                                    [sym(">="), [sym("-"), sym("hi"), sym("lo")], 16],
                                    [sym("tailcall"), "rt_w1d_json_special", [sym("+"), sym("ws"), 14], sym("lo"), sym("hi")]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("lo"), sym("hi")],
                            [
                                sym("let"),
                                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("lo")]]]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), sym("c"), 32],
                                        [sym(">="), sym("c"), 128],
                                        [sym("=="), sym("c"), 34],
                                        [sym("=="), sym("c"), 92]
                                    ],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("lo"), 3]]]
                                ]
                            ],
                            [sym("set!"), sym("lo"), [sym("+"), sym("lo"), 1]]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("hi"), 3]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_skip_json_ws",
            [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("end"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1d_bounded_scan", sym("s"), sym("start"), sym("end"), 2, 0]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_alloc",
            [[sym("cap"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("tc-load"), sym("arena-depth")], 0],
                [sym("tailcall"), "rt_w1d_strbuf_alloc_arena", sym("cap"), sym("n")]
            ],
            [
                sym("let*"),
                [
                    [sym("size"), sym("i64"), [sym("and"), [sym("+"), sym("cap"), 32], -8]],
                    [sym("cur"), sym("i64"), [sym("hp-get")]],
                    [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("size")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("u<"), sym("size"), 262144],
                        [sym("u>="), sym("nxt"), sym("cur")],
                        [sym("u<="), sym("nxt"), [sym("hl-get")]]
                    ],
                    [
                        sym("let"),
                        [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                        [sym("hp-set"), sym("nxt")],
                        [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("size"), 8], 208]],
                        [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                        [sym("store"), sym("i64"), sym("pp"), 16, sym("cap")],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5]]]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_strbuf_alloc_slow", sym("cap"), sym("n"), sym("size")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_strbufp",
            [[sym("sb"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 5], [sym("ret"), [None]]],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 248], 208],
                        [sym("true")],
                        [None]
                    ]
                ]
            ]
        ]
    ]

# Part 8a of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_w1d_strbuf_err` .. `rt_w1d_strbuf_reserve` (6 routines).
# local
def xa_air_rt_w1d_bytes_part_08a():
    return [
        [
            sym("routine"),
            "rt_w1d_strbuf_err",
            [[sym("sb"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("tailcall"),
                "rt_w1d_err_expects_val",
                [sym("data"), "rt_d_ef_strbuf"],
                [sym("val->i64"), sym("sb")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_strbuf_new",
            [[sym("cap"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("cap")]],
                    [sym("n"), sym("i64"), [sym("sar"), sym("w"), 3]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("w"), 7], 0], [sym("u>"), sym("n"), 268435456]],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let"),
                    [[sym("size"), sym("i64"), [sym("if"), [sym("<"), sym("n"), 32], 32, sym("n")]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("size"), 6]]]
                    ],
                    [sym("tailcall"), "rt_w1d_strbuf_alloc", sym("size"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_strbuf_len",
            [[sym("sb"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 5],
                    [sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 248], 208],
                    [sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                [
                    sym("ret"),
                    [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3], 3]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_writable",
            [[sym("sb"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("sb")], 5]],
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                    [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                    [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("u>="), sym("obj"), sym("ns")],
                        [sym("u>="), sym("obj"), sym("ab")],
                        [sym("u<"), sym("obj"), sym("ne")]
                    ],
                    [sym("ret"), 1]
                ],
                [
                    sym("let"),
                    [[sym("mode"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("and"), [sym("!="), sym("mode"), 0], [sym("!="), sym("mode"), 3]],
                            [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-start")]],
                            [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-bump")]]
                        ],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("ab"), 0], [sym("=="), [sym("tc-load"), sym("arena-depth")], 0]],
                        [sym("ret"), 1]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("obj")]],
                            [sym("totb"), sym("i64"), [sym("shr"), [sym("load"), sym("i64"), sym("p"), 0], 8]],
                            [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 16]],
                            [sym("ep"), sym("i64"), [sym("tc-load"), sym("arena-epoch")]]
                        ],
                        [
                            sym("ret"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("ep"), 0],
                                    [sym("u>="), sym("totb"), [sym("+"), sym("cap"), 33]],
                                    [
                                        sym("=="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("obj"), [sym("-"), sym("totb"), 8]]], 0],
                                        sym("ep")
                                    ]
                                ],
                                1,
                                0
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_room",
            [[sym("sb"), sym("val")], [sym("extra"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]],
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("w")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("w"), 7], 5],
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                    ],
                    [sym("ret"), -1]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                    [sym("ret"), -1]
                ],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), [sym("+"), sym("n"), sym("extra")], [sym("load"), sym("i64"), sym("p"), 11]],
                            [sym("=="), [sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0]
                        ],
                        [sym("ret"), -1]
                    ],
                    [sym("ret"), sym("n")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_reserve",
            [[sym("sb"), sym("val")], [sym("extra"), sym("i64")], [sym("unique"), sym("i64")]],
            sym("->"),
            [sym("val"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("w"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 248], 208]
                    ],
                    [sym("progn"), [sym("call"), "rt_w1d_strbuf_err", sym("sb")], [sym("ret"), [None], 0]]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), sym("sb")]]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3]],
                    [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 11]],
                    [sym("need"), sym("i64"), [sym("+"), sym("n"), sym("extra")]]
                ],
                [
                    sym("if"),
                    [sym("u>"), sym("need"), 268435456],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None], 0]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("extra"), 6]]]
                ],
                [sym("if"), [sym("=="), sym("extra"), 0], [sym("ret"), sym("sb"), sym("n")]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("unique"), 0],
                        [sym("<="), sym("need"), sym("cap")],
                        [sym("!="), [sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0]
                    ],
                    [sym("ret"), sym("sb"), sym("n")]
                ],
                [
                    sym("let"),
                    [[sym("next"), sym("i64"), sym("cap")]],
                    [
                        sym("while"),
                        [sym("<"), sym("next"), sym("need")],
                        [
                            sym("set!"),
                            sym("next"),
                            [sym("if"), [sym(">"), sym("next"), 134217728], 268435456, [sym("shl"), sym("next"), 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("+"), 1, [sym("shr"), [sym("+"), sym("next"), sym("n")], 6]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("out"), sym("val"), [sym("call"), "rt_w1d_strbuf_alloc", sym("next"), sym("n")]]],
                        [
                            sym("if"),
                            [sym(">"), sym("n"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("out")], 19]]],
                                    [sym("src"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sb")], 19]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("u>="), sym("n"), 2048],
                                    [sym("memcpy"), sym("dst"), sym("src"), sym("n")],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("n"), 32],
                                        [
                                            sym("let"),
                                            [[sym("off"), sym("i64"), 0], [sym("lim"), sym("i64"), [sym("-"), sym("n"), 32]]],
                                            [
                                                sym("while"),
                                                [sym("u<"), sym("off"), sym("lim")],
                                                [
                                                    sym("vstore"),
                                                    [sym("vec"), sym("i8"), 16],
                                                    sym("dst"),
                                                    sym("off"),
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), sym("off")]
                                                ],
                                                [
                                                    sym("vstore"),
                                                    [sym("vec"), sym("i8"), 16],
                                                    sym("dst"),
                                                    [sym("+"), sym("off"), 16],
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), [sym("+"), sym("off"), 16]]
                                                ],
                                                [sym("set!"), sym("off"), [sym("+"), sym("off"), 32]]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("dst"),
                                                sym("lim"),
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), sym("lim")]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("dst"),
                                                [sym("-"), sym("n"), 16],
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("src"), [sym("-"), sym("n"), 16]]
                                            ]
                                        ],
                                        sym("__cpy16_n__")
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("out"), sym("n")]
                    ]
                ]
            ]
        ]
    ]

# Part 8b of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_w1d_strbuf_push_byte` .. `rt_w1d_strbuf_copy_commit` (4 routines).
# local
def xa_air_rt_w1d_bytes_part_08b():
    return [
        [
            sym("routine"),
            "rt_w1d_strbuf_push_byte",
            [[sym("sb"), sym("val")], [sym("b"), sym("val")], [sym("unique"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("b")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 0], [sym("tailcall"), "rt_w1d_err_not_num_val"]],
                [
                    sym("let-mv"),
                    [[sym("out"), sym("val")], [sym("n"), sym("i64")]],
                    [sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), 1, sym("unique")],
                    [
                        sym("let"),
                        [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), sym("out")]]]],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("p"),
                            [sym("+"), sym("n"), 19],
                            [sym("trunc"), sym("i8"), [sym("sar"), sym("w"), 3]]
                        ],
                        [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), 1]],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_strbuf_push_byte",
            [[sym("sb"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1d_strbuf_push_byte", sym("sb"), sym("b"), 0]
        ],
        [
            sym("routine"),
            "rt_fbip_strbuf_push_byte",
            [[sym("sb"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("wb"), 7], 0], [sym("tailcall"), "rt_w1d_err_not_num_val"]],
                [
                    sym("let*"),
                    [
                        [sym("ws"), sym("i64"), [sym("val->i64"), sym("sb")]],
                        [sym("mode"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("!="), [sym("and"), sym("ws"), 7], 5], [sym("=="), sym("mode"), 2]],
                        [sym("tailcall"), "rt_w1d_strbuf_push_byte", sym("sb"), sym("b"), 1]
                    ],
                    [
                        sym("let"),
                        [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("ws")]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                            [sym("tailcall"), "rt_w1d_strbuf_push_byte", sym("sb"), sym("b"), 1]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3]],
                                [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 11]]
                            ],
                            [
                                sym("if"),
                                [sym("u>="), sym("n"), sym("cap")],
                                [sym("tailcall"), "rt_w1d_strbuf_push_byte", sym("sb"), sym("b"), 1]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("obj"), sym("i64"), [sym("-"), sym("ws"), 5]],
                                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                                    [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                                    [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [
                                            sym("and"),
                                            [sym("u>="), sym("obj"), sym("ns")],
                                            [sym("u>="), sym("obj"), sym("ab")],
                                            [sym("u<"), sym("obj"), sym("ne")]
                                        ],
                                        [
                                            sym("and"),
                                            [sym("=="), sym("ab"), 0],
                                            [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                            [sym("or"), [sym("=="), sym("mode"), 0], [sym("=="), sym("mode"), 3]],
                                            [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-start")]],
                                            [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-bump")]]
                                        ]
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            sym("p"),
                                            [sym("+"), sym("n"), 19],
                                            [sym("trunc"), sym("i8"), [sym("sar"), sym("wb"), 3]]
                                        ],
                                        [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), 1]],
                                        [sym("ret"), sym("sb")]
                                    ]
                                ]
                            ],
                            [sym("tailcall"), "rt_w1d_strbuf_push_byte", sym("sb"), sym("b"), 1]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_copy_commit",
            [
                [sym("out"), sym("val")],
                [sym("s"), sym("val")],
                [sym("lo"), sym("i64")],
                [sym("count"), sym("i64")],
                [sym("n"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("count"), 0], [sym("ret"), sym("out")]],
            [
                sym("if"),
                [sym(">"), sym("count"), 32],
                [
                    sym("tailcall"),
                    "rt_w1d_strbuf_copy_long",
                    sym("out"),
                    [sym("+"), [sym("+"), [sym("val->i64"), sym("s")], 14], sym("lo")],
                    [sym("+"), [sym("val->i64"), sym("out")], [sym("+"), sym("n"), 19]],
                    sym("count"),
                    [sym("+"), sym("n"), sym("count")]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), sym("out")]]],
                    [
                        sym("src"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), [sym("val->i64"), sym("s")], 14], sym("lo")]]
                    ],
                    [sym("dst"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), sym("n"), 19]]]
                ],
                sym("__cpy16_cnt__"),
                [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("count")]],
                [sym("ret"), sym("out")]
            ]
        ]
    ]

# Part 9 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_w1d_strbuf_copy_span` .. `rt_fbip_strbuf_push_slice` (7 routines), verbatim in template order.
# local
def xa_air_rt_w1d_bytes_part_09():
    return [
        [
            sym("routine"),
            "rt_w1d_strbuf_copy_span",
            [
                [sym("sb"), sym("val")],
                [sym("s"), sym("val")],
                [sym("lo"), sym("i64")],
                [sym("count"), sym("i64")],
                [sym("unique"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), sym("unique"), 0],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("call"), "rt_w1d_strbuf_room", sym("sb"), sym("count")]]],
                    [
                        sym("if"),
                        [sym(">="), sym("n"), 0],
                        [
                            sym("tailcall"),
                            "rt_w1d_strbuf_copy_commit",
                            sym("sb"),
                            sym("s"),
                            sym("lo"),
                            sym("count"),
                            sym("n")
                        ]
                    ]
                ]
            ],
            [
                sym("let-mv"),
                [[sym("out"), sym("val")], [sym("n"), sym("i64")]],
                [sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("count"), sym("unique")],
                [
                    sym("tailcall"),
                    "rt_w1d_strbuf_copy_commit",
                    sym("out"),
                    sym("s"),
                    sym("lo"),
                    sym("count"),
                    sym("n")
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_push_str",
            [[sym("sb"), sym("val")], [sym("s"), sym("val")], [sym("unique"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("s")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                [
                    sym("tailcall"),
                    "rt_w1d_strbuf_copy_span",
                    sym("sb"),
                    sym("s"),
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 6],
                    sym("unique")
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_strbuf_push_str",
            [[sym("sb"), sym("val")], [sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1d_strbuf_push_str", sym("sb"), sym("s"), 0]
        ],
        [
            sym("routine"),
            "rt_fbip_strbuf_push_str",
            [[sym("sb"), sym("val")], [sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                [
                    sym("let*"),
                    [
                        [sym("count"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                        [sym("wb"), sym("i64"), [sym("val->i64"), sym("sb")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wb"), 7], 5],
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                        ],
                        [sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), 0, sym("count"), 1]
                    ],
                    sym("__fbip_body0__")
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_push_slice",
            [
                [sym("sb"), sym("val")],
                [sym("s"), sym("val")],
                [sym("start"), sym("val")],
                [sym("end"), sym("val")],
                [sym("unique"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("a"), sym("i64"), [sym("val->i64"), sym("start")]],
                    [sym("b"), sym("i64"), [sym("val->i64"), sym("end")]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), sym("a"), sym("b")], 7], 0],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("lo"), sym("i64"), [sym("sar"), sym("a"), 3]],
                        [sym("hi"), sym("i64"), [sym("sar"), sym("b"), 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("lo"), sym("hi")],
                            [sym("u>"), sym("hi"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 6]]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1d_strbuf_copy_span",
                        sym("sb"),
                        sym("s"),
                        sym("lo"),
                        [sym("-"), sym("hi"), sym("lo")],
                        sym("unique")
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_strbuf_push_slice",
            [
                [sym("sb"), sym("val")],
                [sym("s"), sym("val")],
                [sym("start"), sym("val")],
                [sym("end"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1d_strbuf_push_slice", sym("sb"), sym("s"), sym("start"), sym("end"), 0]
        ],
        [
            sym("routine"),
            "rt_fbip_strbuf_push_slice",
            [
                [sym("sb"), sym("val")],
                [sym("s"), sym("val")],
                [sym("start"), sym("val")],
                [sym("end"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("a"), sym("i64"), [sym("val->i64"), sym("start")]],
                    [sym("b"), sym("i64"), [sym("val->i64"), sym("end")]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), sym("a"), sym("b")], 7], 0],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("lo"), sym("i64"), [sym("sar"), sym("a"), 3]],
                        [sym("hi"), sym("i64"), [sym("sar"), sym("b"), 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("lo"), sym("hi")],
                            [sym("u>"), sym("hi"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("count"), sym("i64"), [sym("-"), sym("hi"), sym("lo")]],
                            [sym("wb"), sym("i64"), [sym("val->i64"), sym("sb")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("and"), sym("wb"), 7], 5],
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                            ],
                            [sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), sym("lo"), sym("count"), 1]
                        ],
                        [
                            sym("let"),
                            [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("wb")]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                                [sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), sym("lo"), sym("count"), 1]
                            ],
                            [sym("if"), [sym("=="), sym("count"), 0], [sym("ret"), sym("sb")]],
                            [
                                sym("let"),
                                [
                                    [sym("obj"), sym("i64"), [sym("-"), sym("wb"), 5]],
                                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u<"), sym("obj"), [sym("tc-load"), sym("arena-base")]],
                                        [
                                            sym("u>="),
                                            [sym("-"), sym("obj"), sym("ns")],
                                            [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("not"),
                                            [
                                                sym("and"),
                                                [sym("=="), [sym("tc-load"), sym("arena-base")], 0],
                                                [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                                [
                                                    sym("or"),
                                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 0],
                                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 3]
                                                ],
                                                [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-start")]],
                                                [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-bump")]]
                                            ]
                                        ],
                                        [sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), sym("lo"), sym("count"), 1]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3]],
                                    [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 11]]
                                ],
                                [
                                    sym("if"),
                                    [sym("u>"), [sym("+"), sym("n"), sym("count")], sym("cap")],
                                    [sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), sym("lo"), sym("count"), 1]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("count"), 32],
                                    [
                                        sym("tailcall"),
                                        "rt_w1d_strbuf_copy_long",
                                        sym("sb"),
                                        [sym("+"), [sym("+"), sym("ws"), 14], sym("lo")],
                                        [sym("+"), sym("wb"), [sym("+"), sym("n"), 19]],
                                        sym("count"),
                                        [sym("+"), sym("n"), sym("count")]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("src"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("ws"), 14], sym("lo")]]],
                                        [sym("dst"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), sym("n"), 19]]]
                                    ],
                                    sym("__cpy16_cnt__"),
                                    [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("count")]],
                                    [sym("ret"), sym("sb")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 10 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_w1d_strbuf_push_i64` .. `rt_b_strbuf_to_str` (4 routines), verbatim in template order.
# local
def xa_air_rt_w1d_bytes_part_10():
    return [
        [
            sym("routine"),
            "rt_w1d_strbuf_push_i64",
            [[sym("sb"), sym("val")], [sym("value"), sym("val")], [sym("unique"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("x"), sym("i64"), [sym("call"), "rt_w1d_val_to_i64", sym("value")]],
                    [sym("neg"), sym("i64"), [sym("if"), [sym("<"), sym("x"), 0], 1, 0]],
                    [sym("m"), sym("i64"), [sym("if"), [sym("<"), sym("x"), 0], [sym("-"), 0, sym("x")], sym("x")]]
                ],
                [
                    sym("if"),
                    [sym("u<"), sym("m"), 100000000],
                    [
                        sym("let*"),
                        [
                            [sym("d"), sym("i64"), xa_air_rt_w1n_dlen8(sym("m"))],
                            [sym("count"), sym("i64"), [sym("+"), sym("d"), sym("neg")]]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("out"), sym("val")], [sym("n"), sym("i64")]],
                            [sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("count"), sym("unique")],
                            [
                                sym("let"),
                                [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), sym("out")]]]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("neg"), 0],
                                    [sym("store"), sym("i8"), sym("p"), [sym("+"), sym("n"), 19], [sym("trunc"), sym("i8"), 45]]
                                ],
                                xa_air_rt_w1n_put_d8(
                                    [sym("ptr+"), sym("p"), [sym("+"), [sym("+"), sym("n"), 19], sym("neg")]],
                                    sym("m"),
                                    sym("d")
                                ),
                                [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("count")]],
                                [sym("ret"), sym("out")]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u<"), sym("m"), 10000000000000000],
                        [
                            sym("let*"),
                            [
                                [sym("hi"), sym("i64"), [sym("shr"), [sym("umulh"), sym("m"), -6067343680855748867], 26]],
                                [sym("lo"), sym("i64"), [sym("-"), sym("m"), [sym("*"), sym("hi"), 100000000]]],
                                [sym("hd"), sym("i64"), xa_air_rt_w1n_dlen8(sym("hi"))],
                                [sym("count"), sym("i64"), [sym("+"), [sym("+"), sym("hd"), 8], sym("neg")]]
                            ],
                            [
                                sym("let-mv"),
                                [[sym("out"), sym("val")], [sym("n"), sym("i64")]],
                                [sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("count"), sym("unique")],
                                [
                                    sym("let"),
                                    [
                                        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), sym("out")]]],
                                        [
                                            sym("dp"),
                                            sym("ptr"),
                                            [
                                                sym("ptr+"),
                                                [sym("i64->ptr"), [sym("val->i64"), sym("out")]],
                                                [sym("+"), [sym("+"), sym("n"), 19], sym("neg")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("neg"), 0],
                                        [sym("store"), sym("i8"), sym("p"), [sym("+"), sym("n"), 19], [sym("trunc"), sym("i8"), 45]]
                                    ],
                                    xa_air_rt_w1n_put_d8(sym("dp"), sym("hi"), sym("hd")),
                                    [
                                        sym("let*"),
                                        xa_air_rt_w1n_swar8_binds(sym("lo"), sym("dw_lo")),
                                        [sym("store"), sym("i64"), sym("dp"), sym("hd"), sym("dw_lo")]
                                    ],
                                    [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("count")]],
                                    [sym("ret"), sym("out")]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("q1"), sym("i64"), [sym("shr"), [sym("umulh"), sym("m"), -6067343680855748867], 26]],
                                [sym("lo"), sym("i64"), [sym("-"), sym("m"), [sym("*"), sym("q1"), 100000000]]],
                                [sym("top"), sym("i64"), [sym("shr"), [sym("umulh"), sym("q1"), -6067343680855748867], 26]],
                                [sym("mid"), sym("i64"), [sym("-"), sym("q1"), [sym("*"), sym("top"), 100000000]]],
                                [
                                    sym("td"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("u<"), sym("top"), 100],
                                        [sym("if"), [sym("u<"), sym("top"), 10], 1, 2],
                                        [sym("if"), [sym("u<"), sym("top"), 1000], 3, 4]
                                    ]
                                ],
                                [sym("count"), sym("i64"), [sym("+"), [sym("+"), sym("td"), 16], sym("neg")]]
                            ],
                            [
                                sym("let-mv"),
                                [[sym("out"), sym("val")], [sym("n"), sym("i64")]],
                                [sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("count"), sym("unique")],
                                [
                                    sym("let"),
                                    [
                                        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), sym("out")]]],
                                        [
                                            sym("dp"),
                                            sym("ptr"),
                                            [
                                                sym("ptr+"),
                                                [sym("i64->ptr"), [sym("val->i64"), sym("out")]],
                                                [sym("+"), [sym("+"), sym("n"), 19], sym("neg")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("neg"), 0],
                                        [sym("store"), sym("i8"), sym("p"), [sym("+"), sym("n"), 19], [sym("trunc"), sym("i8"), 45]]
                                    ],
                                    xa_air_rt_w1n_put_d8(sym("dp"), sym("top"), sym("td")),
                                    [
                                        sym("let*"),
                                        xa_air_rt_w1n_swar8_binds(sym("mid"), sym("dw_mid")),
                                        [sym("store"), sym("i64"), sym("dp"), sym("td"), sym("dw_mid")]
                                    ],
                                    [
                                        sym("let*"),
                                        xa_air_rt_w1n_swar8_binds(sym("lo"), sym("dw_lo")),
                                        [sym("store"), sym("i64"), sym("dp"), [sym("+"), sym("td"), 8], sym("dw_lo")]
                                    ],
                                    [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("count")]],
                                    [sym("ret"), sym("out")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_strbuf_push_i64",
            [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 0]
        ],
        [
            sym("routine"),
            "rt_fbip_strbuf_push_i64",
            [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("wx"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("sb")]],
                    [sym("mode"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wx"), 7], 0],
                        [sym("!="), [sym("and"), sym("wb"), 7], 5],
                        [sym("=="), sym("mode"), 2]
                    ],
                    [sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
                ],
                [
                    sym("let"),
                    [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("wb")]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                        [sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("obj"), sym("i64"), [sym("-"), sym("wb"), 5]],
                            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                            [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("not"),
                                [
                                    sym("or"),
                                    [
                                        sym("and"),
                                        [sym("u>="), sym("obj"), sym("ns")],
                                        [sym("u>="), sym("obj"), sym("ab")],
                                        [sym("u<"), sym("obj"), sym("ne")]
                                    ],
                                    [
                                        sym("and"),
                                        [sym("=="), sym("ab"), 0],
                                        [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                        [sym("or"), [sym("=="), sym("mode"), 0], [sym("=="), sym("mode"), 3]],
                                        [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-start")]],
                                        [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-bump")]]
                                    ]
                                ]
                            ],
                            [sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("v"), sym("i64"), [sym("sar"), sym("wx"), 3]],
                            [sym("neg"), sym("i64"), [sym("if"), [sym("<"), sym("v"), 0], 1, 0]],
                            [sym("m"), sym("i64"), [sym("if"), [sym("<"), sym("v"), 0], [sym("-"), 0, sym("v")], sym("v")]],
                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3]],
                            [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 11]]
                        ],
                        [
                            sym("if"),
                            [sym("u<"), sym("m"), 100000000],
                            [
                                sym("let*"),
                                [
                                    [sym("d"), sym("i64"), xa_air_rt_w1n_dlen8(sym("m"))],
                                    [sym("count"), sym("i64"), [sym("+"), sym("d"), sym("neg")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("u>"), [sym("+"), sym("n"), sym("count")], sym("cap")],
                                    [sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("neg"), 0],
                                    [sym("store"), sym("i8"), sym("p"), [sym("+"), sym("n"), 19], [sym("trunc"), sym("i8"), 45]]
                                ],
                                xa_air_rt_w1n_put_d8(
                                    [sym("ptr+"), sym("p"), [sym("+"), [sym("+"), sym("n"), 19], sym("neg")]],
                                    sym("m"),
                                    sym("d")
                                ),
                                [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("count")]],
                                [sym("ret"), sym("sb")]
                            ],
                            [
                                sym("if"),
                                [sym("u<"), sym("m"), 10000000000000000],
                                [
                                    sym("let*"),
                                    [
                                        [sym("hi"), sym("i64"), [sym("shr"), [sym("umulh"), sym("m"), -6067343680855748867], 26]],
                                        [sym("lo"), sym("i64"), [sym("-"), sym("m"), [sym("*"), sym("hi"), 100000000]]],
                                        [sym("hd"), sym("i64"), xa_air_rt_w1n_dlen8(sym("hi"))],
                                        [sym("count"), sym("i64"), [sym("+"), [sym("+"), sym("hd"), 8], sym("neg")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u>"), [sym("+"), sym("n"), sym("count")], sym("cap")],
                                        [sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("dp"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), [sym("+"), sym("n"), 19], sym("neg")]]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("neg"), 0],
                                            [sym("store"), sym("i8"), sym("p"), [sym("+"), sym("n"), 19], [sym("trunc"), sym("i8"), 45]]
                                        ],
                                        xa_air_rt_w1n_put_d8(sym("dp"), sym("hi"), sym("hd")),
                                        [
                                            sym("let*"),
                                            xa_air_rt_w1n_swar8_binds(sym("lo"), sym("dw_lo")),
                                            [sym("store"), sym("i64"), sym("dp"), sym("hd"), sym("dw_lo")]
                                        ],
                                        [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("count")]],
                                        [sym("ret"), sym("sb")]
                                    ]
                                ],
                                [sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_strbuf_to_str",
            [[sym("sb"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 5],
                    [sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 248], 208],
                    [sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("tailcall"), "rt_w1d_strbuf_to_str_slow", sym("sb"), sym("n")]
                    ],
                    [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                    [
                        sym("let*"),
                        [
                            [sym("cur"), sym("i64"), [sym("hp-get")]],
                            [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("n"), 24], -8]],
                            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("u>"), sym("n"), 65536], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
                            [sym("tailcall"), "rt_w1d_strbuf_to_str_slow", sym("sb"), sym("n")]
                        ],
                        [sym("hp-set"), sym("nxt")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], -8, 0],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("cur")],
                            0,
                            [sym("or"), [sym("shl"), sym("totb"), 8], 16]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8, sym("n")],
                        [
                            sym("if"),
                            [sym("u>"), sym("n"), 32],
                            [sym("tailcall"), "rt_w1d_str_fill_long", sym("cur"), [sym("+"), sym("w"), 19], sym("n")]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16]]],
                                [sym("src"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("w"), 19]]]
                            ],
                            sym("__cpy16_n__")
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
                    ]
                ]
            ]
        ]
    ]

# Part 11 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_b_strbuf_clear` .. `rt_w1d_bytes_find_byte_full` (3 routines), verbatim in template order.
# local
def xa_air_rt_w1d_bytes_part_11():
    return [
        [
            sym("routine"),
            "rt_b_strbuf_clear",
            [[sym("sb"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 5],
                    [sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 248], 208],
                    [sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                [
                    sym("let"),
                    [[sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 11]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("cap"), 6]]]
                    ],
                    [sym("tailcall"), "rt_w1d_strbuf_alloc", sym("cap"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_strbuf_clear",
            [[sym("sb"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 5],
                    [sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                [
                    sym("let"),
                    [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("w")]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                        [sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("obj"), sym("i64"), [sym("-"), sym("w"), 5]],
                            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                            [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                            [sym("mode"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [
                                    sym("and"),
                                    [sym("u>="), sym("obj"), sym("ab")],
                                    [sym("u<"), [sym("-"), sym("obj"), sym("ns")], [sym("-"), sym("ne"), sym("ns")]]
                                ],
                                [
                                    sym("and"),
                                    [sym("=="), sym("ab"), 0],
                                    [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                    [sym("or"), [sym("=="), sym("mode"), 0], [sym("=="), sym("mode"), 3]],
                                    [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-start")]],
                                    [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-bump")]]
                                ]
                            ],
                            [sym("progn"), [sym("store"), sym("i64"), sym("p"), 3, 0], [sym("ret"), sym("sb")]]
                        ],
                        [sym("tailcall"), "rt_w1d_strbuf_clear_slow", sym("sb")]
                    ]
                ]
            ]
        ]
    ]

# Part 12 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_w1d_bytes_find_byte_full`, `rt_w1d_bytes_skip_ws_full`, `rt_w1d_bytes_scan_atom_full` (3 routines).
# local
def xa_air_rt_w1d_bytes_part_12():
    return [
        [
            sym("routine"),
            "rt_w1d_bytes_find_byte_full",
            [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("byte_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("byte_v")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wstart"), 7], 0],
                        [sym("!="), [sym("and"), sym("wb"), 7], 0]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]],
                        [sym("target"), sym("i64"), [sym("and"), [sym("sar"), sym("wb"), 3], 255]]
                    ],
                    [sym("if"), [sym("<"), sym("pos"), 0], [sym("set!"), sym("pos"), 0]],
                    [
                        sym("if"),
                        [sym(">="), sym("pos"), sym("slen")],
                        [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1], [sym("ret"), [sym("i64->val"), -8]]]
                    ],
                    [
                        sym("let"),
                        [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("-"), sym("ws"), 2], 16]]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("let*"),
                                [
                                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                    [sym("f"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328]], 0]],
                                    [sym("start_pos"), sym("i64"), sym("pos")],
                                    [sym("lim"), sym("i64"), sym("slen")]
                                ],
                                [
                                    sym("if"),
                                    [sym("<="), sym("f"), 0],
                                    [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1], [sym("ret"), [sym("i64->val"), -8]]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("<="), sym("f"), 1048576],
                                        [sym("<"), [sym("+"), sym("start_pos"), [sym("shl"), sym("f"), 6]], sym("slen")]
                                    ],
                                    [sym("set!"), sym("lim"), [sym("+"), sym("start_pos"), [sym("shl"), sym("f"), 6]]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("pos"), sym("lim")],
                                    [
                                        sym("if"),
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                            sym("target")
                                        ],
                                        [
                                            sym("progn"),
                                            [
                                                sym("call-void"),
                                                "rt_w1d_sb_charge",
                                                [sym("+"), 1, [sym("shr"), [sym("-"), sym("pos"), sym("start_pos")], 6]]
                                            ],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                        ]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("lim"), sym("slen")],
                                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("f"), 1]],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_sb_charge",
                                        [sym("+"), 1, [sym("shr"), [sym("-"), sym("slen"), sym("start_pos")], 6]]
                                    ]
                                ],
                                [sym("ret"), [sym("i64->val"), -8]]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                sym("target")
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                        [sym("if"), [sym("=="), sym("pos"), sym("slen")], [sym("ret"), [sym("i64->val"), -8]]],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                sym("target")
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                        [
                            sym("if"),
                            [sym("<="), sym("pos"), [sym("-"), sym("slen"), 16]],
                            [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("pos"), sym("slen"), sym("target")]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                    sym("target")
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                        ],
                        [sym("ret"), [sym("i64->val"), -8]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_bytes_skip_ws_full",
            [[sym("s"), sym("val")], [sym("start"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wstart"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]]
                    ],
                    [sym("if"), [sym("<"), sym("pos"), 0], [sym("set!"), sym("pos"), 0]],
                    [
                        sym("if"),
                        [sym(">="), sym("pos"), sym("slen")],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("call-void"), "rt_w1d_sb_charge", 1]
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("-"), sym("ws"), 2], 16]]],
                            [sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_ws"]]]],
                            [sym("lim8"), sym("i64"), [sym("-"), sym("slen"), 7]],
                            [sym("lim4"), sym("i64"), [sym("-"), sym("slen"), 3]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("let*"),
                                [
                                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                    [sym("f"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328]], 0]],
                                    [sym("start_pos"), sym("i64"), sym("pos")],
                                    [sym("lim"), sym("i64"), sym("slen")]
                                ],
                                [
                                    sym("if"),
                                    [sym("<="), sym("f"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_w1d_sb_charge", 1],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("<="), sym("f"), 1048576],
                                        [sym("<"), [sym("+"), sym("start_pos"), [sym("shl"), sym("f"), 6]], sym("slen")]
                                    ],
                                    [sym("set!"), sym("lim"), [sym("+"), sym("start_pos"), [sym("shl"), sym("f"), 6]]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("pos"), sym("lim")],
                                    [
                                        sym("let"),
                                        [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c")]], 0],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("call-void"),
                                                    "rt_w1d_sb_charge",
                                                    [sym("+"), 1, [sym("shr"), [sym("-"), sym("pos"), sym("start_pos")], 6]]
                                                ],
                                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("lim"), sym("slen")],
                                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("f"), 1]],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_sb_charge",
                                        [sym("+"), 1, [sym("shr"), [sym("-"), sym("slen"), sym("start_pos")], 6]]
                                    ]
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i8"),
                                        sym("lut"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                    ]
                                ],
                                0
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                        [
                            sym("while"),
                            [
                                sym("and"),
                                [sym("<"), sym("pos"), sym("lim8")],
                                [
                                    sym("=="),
                                    [
                                        sym("load"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), [sym("-"), sym("ws"), 2], [sym("+"), 16, sym("pos")]]],
                                        0
                                    ],
                                    2314885530818453536
                                ]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 8]]
                        ],
                        sym("__lut4_eq__"),
                        [
                            sym("while"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("let"),
                                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c")]], 0],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                ]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_bytes_scan_atom_full",
            [[sym("s"), sym("val")], [sym("start"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wstart"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]]
                    ],
                    [sym("if"), [sym("<"), sym("pos"), 0], [sym("set!"), sym("pos"), 0]],
                    [
                        sym("if"),
                        [sym(">="), sym("pos"), sym("slen")],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_sb_charge", 1],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("-"), sym("ws"), 2], 16]]],
                            [sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("let*"),
                                [
                                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                    [sym("f"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328]], 0]],
                                    [sym("start_pos"), sym("i64"), sym("pos")],
                                    [sym("lim"), sym("i64"), sym("slen")]
                                ],
                                [
                                    sym("if"),
                                    [sym("<="), sym("f"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_w1d_sb_charge", 1],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("<="), sym("f"), 1048576],
                                        [sym("<"), [sym("+"), sym("start_pos"), [sym("shl"), sym("f"), 6]], sym("slen")]
                                    ],
                                    [sym("set!"), sym("lim"), [sym("+"), sym("start_pos"), [sym("shl"), sym("f"), 6]]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("pos"), sym("lim")],
                                    [
                                        sym("let"),
                                        [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c")]], 0],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("call-void"),
                                                    "rt_w1d_sb_charge",
                                                    [sym("+"), 1, [sym("shr"), [sym("-"), sym("pos"), sym("start_pos")], 6]]
                                                ],
                                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("lim"), sym("slen")],
                                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("f"), 1]],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_sb_charge",
                                        [sym("+"), 1, [sym("shr"), [sym("-"), sym("slen"), sym("start_pos")], 6]]
                                    ]
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("lim4"), sym("i64"), [sym("-"), sym("slen"), 3]]],
                            [
                                sym("while"),
                                [sym("<"), sym("pos"), sym("lim4")],
                                [
                                    sym("let"),
                                    [[sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c0")]], 0],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("c1"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), [sym("+"), sym("pos"), 1]]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c1")]], 0],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), 1], 3]]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("c2"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), [sym("+"), sym("pos"), 2]]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c2")]], 0],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), 2], 3]]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("c3"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), [sym("+"), sym("pos"), 3]]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c3")]], 0],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), 3], 3]]]
                                    ]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 4]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("pos"), sym("slen")],
                                [
                                    sym("let"),
                                    [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("lut"), sym("c")]], 0],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                    ]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 13 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
# `rt_b_bytes_write_file`, verbatim in template order.
# local
def xa_air_rt_w1d_bytes_part_13():
    return [
        [
            sym("routine"),
            "rt_b_bytes_write_file",
            [[sym("data_v"), sym("val")], [sym("path"), sym("val")], [sym("mode"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_sb_chk_cap", 4],
            [
                sym("let"),
                [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
                [
                    sym("let"),
                    [
                        [sym("wp"), sym("i64"), [sym("val->i64"), sym("path")]],
                        [sym("wd"), sym("i64"), [sym("val->i64"), sym("data_v")]],
                        [sym("wm"), sym("i64"), [sym("val->i64"), sym("mode")]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("!="), [sym("and"), sym("wp"), 7], 2], [sym("!="), [sym("and"), sym("wd"), 7], 2]],
                        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("wm"), 7], 0],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 2]], 8]],
                            [sym("pbuf"), sym("i64"), [sym("+"), [sym("-"), sym("wp"), 2], 16]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("plen")],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pbuf")], sym("i")]],
                                    0
                                ],
                                [sym("progn"), [sym("call-void"), "rt_err_nul"], [sym("ret"), [None]]]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("m"), sym("i64"), [sym("and"), [sym("sar"), sym("wm"), 3], 4095]],
                                [sym("oflags"), sym("i64"), [sym("if"), [sym("=="), sym("sb"), 2], 526913, 524865]],
                                [sym("fd"), sym("i64"), [sym("sys"), sym("openat"), -100, sym("pbuf"), sym("oflags"), sym("m")]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("fd"), 0],
                                [sym("progn"), [sym("call-void"), "rt_err_io"], [sym("ret"), [None]]]
                            ],
                            [
                                sym("let"),
                                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]],
                                    0,
                                    [sym("+"), sym("fd"), 1]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("sb"), 2],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                                            [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                                            [
                                                sym("st_mode"),
                                                sym("i64"),
                                                [sym("if"), [sym("<"), sym("src"), 0], 0, [sym("load"), sym("i64"), sym("st"), 0]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("<"), sym("src"), 0], [sym("!="), [sym("and"), sym("st_mode"), 61440], 32768]],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                                [sym("sys-void"), sym("close"), sym("fd")],
                                                [sym("call-void"), "rt_err_io"],
                                                [sym("ret"), [None]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wd"), 2]], 8]],
                                        [sym("dbuf"), sym("i64"), [sym("+"), [sym("-"), sym("wd"), 2], 16]],
                                        [sym("off"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("off"), sym("dlen")],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("rc"),
                                                    sym("i64"),
                                                    [
                                                        sym("sys"),
                                                        sym("write"),
                                                        sym("fd"),
                                                        [sym("+"), sym("dbuf"), sym("off")],
                                                        [sym("-"), sym("dlen"), sym("off")]
                                                    ]
                                                ]
                                            ],
                                            [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                            [
                                                sym("if"),
                                                [sym("<="), sym("rc"), 0],
                                                [
                                                    sym("progn"),
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                                    [sym("sys-void"), sym("close"), sym("fd")],
                                                    [sym("call-void"), "rt_err_io"],
                                                    [sym("ret"), [None]]
                                                ]
                                            ],
                                            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                                        ]
                                    ],
                                    [sym("sys-void"), sym("fchmod"), sym("fd"), sym("m")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                    [sym("sys-void"), sym("close"), sym("fd")],
                                    [sym("ret"), [sym("true")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Checked overlapping byte-buffer append. Geometric copies always use disjoint initialized ranges.
# local
def xa_air_rt_w1d_bytes_backref():
    return [
        [
            sym("routine"),
            "rt_w1d_strbuf_backref_commit",
            [
                [sym("out"), sym("val")],
                [sym("dist"), sym("i64")],
                [sym("count"), sym("i64")],
                [sym("n"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), sym("out")]]],
                    [sym("dst"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), sym("n"), 19]]],
                    [sym("src"), sym("ptr"), [sym("ptr+"), sym("dst"), [sym("-"), 0, sym("dist")]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("dist"), 1],
                    [sym("memset"), sym("dst"), [sym("load"), sym("i8"), sym("src"), 0], sym("count")],
                    [
                        sym("let"),
                        [
                            [
                                sym("made"),
                                sym("i64"),
                                [sym("if"), [sym("<"), sym("count"), sym("dist")], sym("count"), sym("dist")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("made"), 16],
                            [sym("memcpy"), sym("dst"), sym("src"), sym("made")],
                            [
                                sym("if"),
                                [sym(">="), sym("made"), 8],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("src"), 0]],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("dst"),
                                        [sym("-"), sym("made"), 8],
                                        [sym("load"), sym("i64"), sym("src"), [sym("-"), sym("made"), 8]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("made"), 4],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i32"), sym("dst"), 0, [sym("load"), sym("i32"), sym("src"), 0]],
                                        [
                                            sym("store"),
                                            sym("i32"),
                                            sym("dst"),
                                            [sym("-"), sym("made"), 4],
                                            [sym("load"), sym("i32"), sym("src"), [sym("-"), sym("made"), 4]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("made"), 2],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i16"), sym("dst"), 0, [sym("load"), sym("i16"), sym("src"), 0]],
                                            [
                                                sym("store"),
                                                sym("i8"),
                                                sym("dst"),
                                                [sym("-"), sym("made"), 1],
                                                [sym("load"), sym("i8"), sym("src"), [sym("-"), sym("made"), 1]]
                                            ]
                                        ],
                                        [sym("store"), sym("i8"), sym("dst"), 0, [sym("load"), sym("i8"), sym("src"), 0]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("made"), sym("count")],
                            [
                                sym("let*"),
                                [
                                    [sym("left"), sym("i64"), [sym("-"), sym("count"), sym("made")]],
                                    [
                                        sym("take"),
                                        sym("i64"),
                                        [sym("if"), [sym("<"), sym("left"), sym("made")], sym("left"), sym("made")]
                                    ]
                                ],
                                [sym("memcpy"), [sym("ptr+"), sym("dst"), sym("made")], sym("dst"), sym("take")],
                                [sym("set!"), sym("made"), [sym("+"), sym("made"), sym("take")]]
                            ]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("count")]],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_push_backref",
            [
                [sym("sb"), sym("val")],
                [sym("distance"), sym("val")],
                [sym("length"), sym("val")],
                [sym("unique"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]],
                    [sym("d"), sym("i64"), [sym("val->i64"), sym("distance")]],
                    [sym("k"), sym("i64"), [sym("val->i64"), sym("length")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 5],
                    [sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                [
                    sym("let"),
                    [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("w")]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                        [sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("dist"), sym("i64"), [sym("sar"), sym("d"), 3]],
                            [sym("count"), sym("i64"), [sym("sar"), sym("k"), 3]],
                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("and"), [sym("or"), sym("d"), sym("k")], 7], 0],
                                [sym("<="), sym("dist"), 0],
                                [sym("u>"), sym("dist"), sym("n")],
                                [sym("<"), sym("count"), 0]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [sym("if"), [sym("=="), sym("count"), 0], [sym("ret"), sym("sb")]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("unique"), 0],
                                [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("u<="), [sym("+"), sym("n"), sym("count")], [sym("load"), sym("i64"), sym("p"), 11]],
                                [sym("!="), [sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0]
                            ],
                            [sym("tailcall"), "rt_w1d_strbuf_backref_commit", sym("sb"), sym("dist"), sym("count"), sym("n")]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("out"), sym("val")], [sym("used"), sym("i64")]],
                            [sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("count"), sym("unique")],
                            [
                                sym("tailcall"),
                                "rt_w1d_strbuf_backref_commit",
                                sym("out"),
                                sym("dist"),
                                sym("count"),
                                sym("used")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_strbuf_push_backref",
            [[sym("sb"), sym("val")], [sym("distance"), sym("val")], [sym("length"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1d_strbuf_push_backref", sym("sb"), sym("distance"), sym("length"), 0]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_backref_short",
            [
                [sym("p"), sym("ptr")],
                [sym("dist"), sym("i64")],
                [sym("count"), sym("i64")],
                [sym("n"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("dst"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), sym("n"), 19]]],
                    [sym("src"), sym("ptr"), [sym("ptr+"), sym("dst"), [sym("-"), 0, sym("dist")]]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("dist"), 8], [sym(">="), sym("count"), 8]],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("src"), 0]],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("dst"),
                            [sym("-"), sym("count"), 8],
                            [sym("load"), sym("i64"), sym("src"), [sym("-"), sym("count"), 8]]
                        ]
                    ],
                    [
                        sym("progn"),
                        [sym("store"), sym("i32"), sym("dst"), 0, [sym("load"), sym("i32"), sym("src"), 0]],
                        [
                            sym("store"),
                            sym("i32"),
                            sym("dst"),
                            [sym("-"), sym("count"), 4],
                            [sym("load"), sym("i32"), sym("src"), [sym("-"), sym("count"), 4]]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("count")]],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_backref_wide",
            [
                [sym("p"), sym("ptr")],
                [sym("dist"), sym("i64")],
                [sym("count"), sym("i64")],
                [sym("n"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("dst"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), sym("n"), 19]]],
                    [sym("src"), sym("ptr"), [sym("ptr+"), sym("dst"), [sym("-"), 0, sym("dist")]]]
                ],
                [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("src"), 0]],
                [sym("store"), sym("i64"), sym("dst"), 8, [sym("load"), sym("i64"), sym("src"), 8]],
                [
                    sym("if"),
                    [sym(">"), sym("count"), 16],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("dst"), 16, [sym("load"), sym("i64"), sym("src"), 16]],
                        [sym("store"), sym("i64"), sym("dst"), 24, [sym("load"), sym("i64"), sym("src"), 24]]
                    ]
                ],
                [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("count")]],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_strbuf_push_backref",
            [[sym("sb"), sym("val")], [sym("distance"), sym("val")], [sym("length"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]],
                    [sym("d"), sym("i64"), [sym("val->i64"), sym("distance")]],
                    [sym("k"), sym("i64"), [sym("val->i64"), sym("length")]],
                    [sym("dist"), sym("i64"), [sym("sar"), sym("d"), 3]],
                    [sym("count"), sym("i64"), [sym("sar"), sym("k"), 3]],
                    [sym("obj"), sym("i64"), [sym("-"), sym("w"), 5]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("u<="), [sym("-"), sym("count"), 4], 28],
                        [sym(">="), sym("dist"), 4],
                        [sym("=="), [sym("and"), sym("w"), 7], 5],
                        [sym("=="), [sym("and"), [sym("or"), sym("d"), sym("k")], 7], 0],
                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("or"),
                            [
                                sym("and"),
                                [sym("u>="), sym("obj"), [sym("tc-load"), sym("nursery-start")]],
                                [sym("u>="), sym("obj"), [sym("tc-load"), sym("arena-base")]],
                                [sym("u<"), sym("obj"), [sym("tc-load"), sym("nursery-end")]]
                            ],
                            [
                                sym("and"),
                                [sym("=="), [sym("tc-load"), sym("arena-base")], 0],
                                [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                [
                                    sym("or"),
                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 0],
                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 3]
                                ],
                                [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-start")]],
                                [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-bump")]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("w")]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), [sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                            [
                                sym("let*"),
                                [
                                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3]],
                                    [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 11]],
                                    [sym("wide"), sym("i64"), [sym("if"), [sym("<="), sym("count"), 16], 16, 32]]
                                ],
                                [
                                    sym("if"),
                                    [sym("u<="), sym("dist"), sym("n")],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym(">="), sym("dist"), 16],
                                                [sym("u<="), [sym("+"), sym("n"), sym("wide")], sym("cap")]
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_w1d_strbuf_backref_wide", sym("p"), sym("dist"), sym("count"), sym("n")],
                                                [sym("ret"), sym("sb")]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("<="), sym("count"), 16],
                                                [sym("or"), [sym(">="), sym("dist"), 8], [sym("<="), sym("count"), 8]],
                                                [sym("u<="), [sym("+"), sym("n"), sym("count")], sym("cap")]
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_w1d_strbuf_backref_short", sym("p"), sym("dist"), sym("count"), sym("n")],
                                                [sym("ret"), sym("sb")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_strbuf_push_backref", sym("sb"), sym("distance"), sym("length"), 1]
            ]
        ]
    ]

# Slicing-by-8 Castagnoli CRC32C and bulk bytes <-> packed typed-vector routines.
# local
def xa_air_rt_w1d_bytes_crc_pvec():
    return xa_air_rt_w1d_concat(
        [
            [
                [
                    sym("routine"),
                    "rt_b_bytes_crc32c",
                    [[sym("src"), sym("val")], [sym("start_v"), sym("val")], [sym("len_v"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let*"),
                        [
                            [sym("ws"), sym("i64"), [sym("val->i64"), sym("src")]],
                            [sym("w0"), sym("i64"), [sym("val->i64"), sym("start_v")]],
                            [sym("w1"), sym("i64"), [sym("val->i64"), sym("len_v")]],
                            [sym("tg"), sym("i64"), [sym("and"), sym("ws"), 7]],
                            [sym("slen"), sym("i64"), 0],
                            [sym("base"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("tg"), 2],
                            [
                                sym("progn"),
                                [sym("set!"), sym("slen"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                                [sym("set!"), sym("base"), [sym("+"), sym("ws"), 14]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("tg"), 5],
                                    [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5], 248], 248]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("slen"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 3]],
                                    [sym("set!"), sym("base"), [sym("+"), sym("ws"), 11]]
                                ],
                                [sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("!="), [sym("and"), sym("w0"), 7], 0], [sym("!="), [sym("and"), sym("w1"), 7], 0]],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("st"), sym("i64"), [sym("sar"), sym("w0"), 3]],
                                [sym("n"), sym("i64"), [sym("sar"), sym("w1"), 3]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("st"), 0],
                                    [sym("<"), sym("n"), 0],
                                    [sym(">"), sym("st"), sym("slen")],
                                    [sym(">"), sym("n"), [sym("-"), sym("slen"), sym("st")]]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("n"), 6]]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("c"),
                                        sym("i64"),
                                        [sym("call"), "rt_crc32c_raw", 0, [sym("+"), sym("base"), sym("st")], sym("n")]
                                    ]
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("and"), sym("c"), 4294967295], 3]]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_w1d_bytes_to_pvec",
                    [
                        [sym("src"), sym("val")],
                        [sym("boff_v"), sym("val")],
                        [sym("cnt_v"), sym("val")],
                        [sym("subtag"), sym("i64")],
                        [sym("shift"), sym("i64")],
                        [sym("maxc"), sym("i64")]
                    ],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("let*"),
                        [
                            [sym("ws0"), sym("i64"), [sym("val->i64"), sym("src")]],
                            [sym("w0"), sym("i64"), [sym("val->i64"), sym("boff_v")]],
                            [sym("w1"), sym("i64"), [sym("val->i64"), sym("cnt_v")]],
                            [sym("tg"), sym("i64"), [sym("and"), sym("ws0"), 7]],
                            [sym("slen"), sym("i64"), 0],
                            [sym("poff"), sym("i64"), 14]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("tg"), 2],
                            [sym("set!"), sym("slen"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws0")], 6]],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("tg"), 5],
                                    [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws0")], -5], 248], 248]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("slen"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws0")], 3]],
                                    [sym("set!"), sym("poff"), 11]
                                ],
                                [sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("!="), [sym("and"), sym("w0"), 7], 0], [sym("!="), [sym("and"), sym("w1"), 7], 0]],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("boff"), sym("i64"), [sym("sar"), sym("w0"), 3]],
                                [sym("cnt"), sym("i64"), [sym("sar"), sym("w1"), 3]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("boff"), 0],
                                    [sym("<"), sym("cnt"), 0],
                                    [sym("u>"), sym("cnt"), sym("maxc")]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [
                                sym("let"),
                                [[sym("nbytes"), sym("i64"), [sym("shl"), sym("cnt"), sym("shift")]]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym(">"), sym("boff"), sym("slen")],
                                        [sym(">"), sym("nbytes"), [sym("-"), sym("slen"), sym("boff")]]
                                    ],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("nbytes"), 6]]]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16, sym("nbytes")], 7], -8]],
                                        [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                                    ],
                                    [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], sym("subtag")]],
                                    [sym("store"), sym("i64"), sym("pp"), 8, sym("cnt")],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("nbytes"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("p"), [sym("-"), sym("totb"), 8]]],
                                                0,
                                                0
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("ws1"), sym("i64"), [sym("val->i64"), sym("src")]]],
                                                [
                                                    sym("memcpy"),
                                                    [sym("i64->ptr"), [sym("+"), sym("p"), 16]],
                                                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("ws1"), sym("poff")], sym("boff")]],
                                                    sym("nbytes")
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                [
                    sym("routine"),
                    sym("__nm__"),
                    [[sym("src"), sym("val")], [sym("boff_v"), sym("val")], [sym("cnt_v"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("tailcall"),
                        "rt_w1d_bytes_to_pvec",
                        sym("src"),
                        sym("boff_v"),
                        sym("cnt_v"),
                        sym("__sub__"),
                        sym("__sh__"),
                        sym("__max__")
                    ]
                ],
                [sym("__nm__"), sym("__sub__"), sym("__sh__"), sym("__max__")],
                [
                    ["rt_b_bytes_to_i64_vec", 136, 3, 8388608],
                    ["rt_b_bytes_to_f64_vec", 56, 3, 8388608],
                    ["rt_b_bytes_to_i32_vec", 184, 2, 16777216],
                    ["rt_b_bytes_to_f32_vec", 88, 2, 16777216]
                ],
                None
            ),
            [
                [
                    sym("routine"),
                    "rt_b_bytes_from_tvec",
                    [[sym("v"), sym("val")], [sym("start_v"), sym("val")], [sym("cnt_v"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("let*"),
                        [
                            [sym("wv0"), sym("i64"), [sym("val->i64"), sym("v")]],
                            [sym("w0"), sym("i64"), [sym("val->i64"), sym("start_v")]],
                            [sym("w1"), sym("i64"), [sym("val->i64"), sym("cnt_v")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("wv0"), 7], 5],
                            [sym("tailcall"), "rt_w1d_err_len_type_val", sym("v")]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("sub"),
                                    sym("i64"),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv0")], -5], 248]
                                ],
                                [sym("sh"), sym("i64"), -1]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("sub"), 56], [sym("=="), sym("sub"), 136]],
                                [sym("set!"), sym("sh"), 3]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("sub"), 88], [sym("=="), sym("sub"), 184]],
                                [sym("set!"), sym("sh"), 2]
                            ],
                            [sym("if"), [sym("=="), sym("sub"), 248], [sym("set!"), sym("sh"), 0]],
                            [sym("if"), [sym("<"), sym("sh"), 0], [sym("tailcall"), "rt_w1d_err_len_type_val", sym("v")]],
                            [
                                sym("if"),
                                [sym("or"), [sym("!="), [sym("and"), sym("w0"), 7], 0], [sym("!="), [sym("and"), sym("w1"), 7], 0]],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("st"), sym("i64"), [sym("sar"), sym("w0"), 3]],
                                    [sym("cnt"), sym("i64"), [sym("sar"), sym("w1"), 3]],
                                    [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv0")], 3]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), sym("st"), 0],
                                        [sym("<"), sym("cnt"), 0],
                                        [sym(">"), sym("st"), sym("vlen")],
                                        [sym(">"), sym("cnt"), [sym("-"), sym("vlen"), sym("st")]]
                                    ],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                [
                                    sym("let"),
                                    [[sym("nbytes"), sym("i64"), [sym("shl"), sym("cnt"), sym("sh")]]],
                                    [sym("if"), [sym("u>"), sym("nbytes"), 67108864], [sym("tailcall"), "rt_prim_oob_val"]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("nbytes"), 6]]]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("nbytes")]]],
                                        [
                                            sym("if"),
                                            [sym(">"), sym("nbytes"), 0],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("wv1"), sym("i64"), [sym("val->i64"), sym("v")]],
                                                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("out")]]
                                                ],
                                                [
                                                    sym("memcpy"),
                                                    [sym("i64->ptr"), [sym("+"), sym("wo"), 14]],
                                                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("wv1"), 11], [sym("shl"), sym("st"), sym("sh")]]],
                                                    sym("nbytes")
                                                ]
                                            ]
                                        ],
                                        [sym("ret"), sym("out")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    )

# Fused AVX2 affine-scaled multiplication `a * (1 + alpha * b)`.
# local
def xa_air_rt_w1d_pvec_fma():
    return [
        [
            sym("routine"),
            "rt_b_f64_vec_mul_add1",
            [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("alpha_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wa"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5], 248], 56]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wa")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wb"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5], 248], 56]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wb")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("alpha"), sym("f64"), [sym("call"), "rt_w1d_val_to_f64", sym("alpha_v")]],
                        [
                            sym("na"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("a")]], 3]
                        ],
                        [
                            sym("nb"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 3]
                        ]
                    ],
                    [sym("if"), [sym("!="), sym("na"), sym("nb")], [sym("tailcall"), "rt_prim_oob_val"]],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("na"), 5]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("na"), 3]]],
                            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                            [sym("pa"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("a")], 11]]],
                            [sym("pb"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("b")], 11]]],
                            [sym("pd"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16]]]
                        ],
                        [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 56]],
                        [sym("store"), sym("i64"), sym("pp"), 8, sym("na")],
                        [
                            sym("impl"),
                            [
                                sym("x86-64"),
                                [
                                    sym("if"),
                                    [
                                        sym("!="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                        0
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("call-void"),
                                            "rt_w1x_f64_mul_add1_avx",
                                            sym("pa"),
                                            sym("pb"),
                                            sym("pd"),
                                            sym("na"),
                                            sym("alpha"),
                                            1.0
                                        ],
                                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("i"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("na")],
                                [
                                    sym("storex"),
                                    sym("f64"),
                                    sym("pd"),
                                    sym("i"),
                                    8,
                                    0,
                                    [
                                        sym("fmul"),
                                        [sym("loadx"), sym("f64"), sym("pa"), sym("i"), 8, 0],
                                        [
                                            sym("fadd"),
                                            1.0,
                                            [sym("fmul"), sym("alpha"), [sym("loadx"), sym("f64"), sym("pb"), sym("i"), 8, 0]]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f64_vec_scatter_add2",
            [
                [sym("idx"), sym("val")],
                [sym("va"), sym("val")],
                [sym("vb"), sym("val")],
                [sym("lo_v"), sym("val")],
                [sym("hi_v"), sym("val")],
                [sym("nb_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]],
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("va")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("vb")]],
                    [sym("wlo"), sym("i64"), [sym("val->i64"), sym("lo_v")]],
                    [sym("whi"), sym("i64"), [sym("val->i64"), sym("hi_v")]],
                    [sym("wnb"), sym("i64"), [sym("val->i64"), sym("nb_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wi"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], -5], 248], 184]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wi")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wa"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5], 248], 56]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wa")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wb"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5], 248], 56]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wb")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wlo"), 7], 0],
                        [sym("!="), [sym("and"), sym("whi"), 7], 0],
                        [sym("!="), [sym("and"), sym("wnb"), 7], 0]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("ni"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], 3]],
                        [sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3]],
                        [sym("nbv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3]],
                        [sym("lo"), sym("i64"), [sym("sar"), sym("wlo"), 3]],
                        [sym("hi"), sym("i64"), [sym("sar"), sym("whi"), 3]],
                        [sym("nb"), sym("i64"), [sym("sar"), sym("wnb"), 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("lo"), 0],
                            [sym("<"), sym("hi"), sym("lo")],
                            [sym(">"), sym("hi"), sym("ni")],
                            [sym(">"), sym("hi"), sym("na")],
                            [sym(">"), sym("hi"), sym("nbv")],
                            [sym("<"), sym("nb"), 0],
                            [sym(">"), sym("nb"), 1048576]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [
                                sym("+"),
                                [sym("+"), 1, [sym("shr"), [sym("-"), sym("hi"), sym("lo")], 5]],
                                [sym("shr"), sym("nb"), 2]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("nb"), 3]]],
                            [sym("pa"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("pa")],
                            0,
                            [sym("or"), [sym("shl"), sym("totb"), 8], 56]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 8, sym("nb")],
                        [
                            sym("if"),
                            [sym(">"), sym("nb"), 0],
                            [
                                sym("memset"),
                                [sym("i64->ptr"), [sym("+"), sym("pa"), 16]],
                                [sym("trunc"), sym("i8"), 0],
                                [sym("shl"), sym("nb"), 3]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("da_v"), sym("val"), [sym("i64->val"), [sym("or"), sym("pa"), 5]]],
                                [sym("pb"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("pb")],
                                0,
                                [sym("or"), [sym("shl"), sym("totb"), 8], 56]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pb")], 8, sym("nb")],
                            [
                                sym("if"),
                                [sym(">"), sym("nb"), 0],
                                [
                                    sym("memset"),
                                    [sym("i64->ptr"), [sym("+"), sym("pb"), 16]],
                                    [sym("trunc"), sym("i8"), 0],
                                    [sym("shl"), sym("nb"), 3]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("db_v"), sym("val"), [sym("i64->val"), [sym("or"), sym("pb"), 5]]],
                                    [sym("ip"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("idx")], 11]]],
                                    [sym("vap"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("va")], 11]]],
                                    [sym("vbp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("vb")], 11]]],
                                    [sym("dap"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("da_v")], 11]]],
                                    [sym("dbp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("db_v")], 11]]],
                                    [sym("i"), sym("i64"), sym("lo")]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("hi")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("g"),
                                                sym("i64"),
                                                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ip"), sym("i"), 4, 0]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("u<"), sym("g"), sym("nb")],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("storex"),
                                                    sym("f64"),
                                                    sym("dap"),
                                                    sym("g"),
                                                    8,
                                                    0,
                                                    [
                                                        sym("fadd"),
                                                        [sym("loadx"), sym("f64"), sym("dap"), sym("g"), 8, 0],
                                                        [sym("loadx"), sym("f64"), sym("vap"), sym("i"), 8, 0]
                                                    ]
                                                ],
                                                [
                                                    sym("storex"),
                                                    sym("f64"),
                                                    sym("dbp"),
                                                    sym("g"),
                                                    8,
                                                    0,
                                                    [
                                                        sym("fadd"),
                                                        [sym("loadx"), sym("f64"), sym("dbp"), sym("g"), 8, 0],
                                                        [sym("loadx"), sym("f64"), sym("vbp"), sym("i"), 8, 0]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                    ]
                                ],
                                [sym("ret"), [sym("call"), "rt_b_cons", sym("da_v"), sym("db_v")]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Branchless SelectionVector i32 range filter & indexed f64 dot product (pure, portable).
# local
def xa_air_rt_w1d_pvec_sel2():
    return [
        [
            sym("routine"),
            "rt_b_i32_vec_filter_sel",
            [
                [sym("v"), sym("val")],
                [sym("sel"), sym("val")],
                [sym("mn_v"), sym("val")],
                [sym("mx_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("sel")]],
                    [sym("wmn"), sym("i64"), [sym("val->i64"), sym("mn_v")]],
                    [sym("wmx"), sym("i64"), [sym("val->i64"), sym("mx_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wv"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5], 248], 184]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wv")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("ws"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5], 248], 184]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("ws")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wmn"), 7], 0],
                        [sym("!="), [sym("and"), sym("wmx"), 7], 0]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("vn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3]],
                        [sym("sn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 3]],
                        [sym("mn"), sym("i64"), [sym("sar"), sym("wmn"), 3]],
                        [sym("mx"), sym("i64"), [sym("sar"), sym("wmx"), 3]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("sn"), 5]]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("sn"), 0], [sym(">"), sym("mn"), sym("mx")]],
                        [
                            sym("let*"),
                            [
                                [sym("p0"), sym("i64"), [sym("call"), "rt_alloc", 16]],
                                [sym("pp0"), sym("ptr"), [sym("i64->ptr"), sym("p0")]]
                            ],
                            [sym("store"), sym("i64"), sym("pp0"), 0, [sym("or"), [sym("shl"), 16, 8], 184]],
                            [sym("store"), sym("i64"), sym("pp0"), 8, 0],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p0"), 5]]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("span"), sym("i64"), [sym("-"), sym("mx"), sym("mn")]]],
                        [
                            sym("if"),
                            [sym("<="), sym("sn"), 4096],
                            [
                                sym("let*"),
                                [
                                    [sym("sbuf"), sym("ptr"), [sym("alloca"), 16388]],
                                    [sym("sbuf_i"), sym("i64"), [sym("ptr->i64"), sym("sbuf")]],
                                    [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11]]],
                                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sel")], 11]]],
                                    [sym("j"), sym("i64"), 0],
                                    [sym("k"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), sym("sn")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("r"),
                                                sym("i64"),
                                                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4, 0]]
                                            ]
                                        ],
                                        [sym("if"), [sym("u>="), sym("r"), sym("vn")], [sym("tailcall"), "rt_prim_oob_val"]],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("x"),
                                                    sym("i64"),
                                                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("r"), 4, 0]]
                                                ]
                                            ],
                                            [sym("storex"), sym("i32"), sym("sbuf"), sym("k"), 4, 0, [sym("trunc"), sym("i32"), sym("r")]],
                                            [
                                                sym("set!"),
                                                sym("k"),
                                                [
                                                    sym("+"),
                                                    sym("k"),
                                                    [sym("select"), [sym("u<="), [sym("-"), sym("x"), sym("mn")], sym("span")], 1, 0]
                                                ]
                                            ],
                                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("nb"), sym("i64"), [sym("shl"), sym("k"), 2]],
                                        [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16, sym("nb")], 7], -8]],
                                        [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                                    ],
                                    [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 184]],
                                    [sym("store"), sym("i64"), sym("pp"), 8, sym("k")],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("nb"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("p"), [sym("-"), sym("totb"), 8]]],
                                                0,
                                                0
                                            ],
                                            [
                                                sym("memcpy"),
                                                [sym("i64->ptr"), [sym("+"), sym("p"), 16]],
                                                [sym("i64->ptr"), sym("sbuf_i")],
                                                sym("nb")
                                            ]
                                        ]
                                    ],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("vp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11]]],
                                    [sym("sp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sel")], 11]]],
                                    [sym("j"), sym("i64"), 0],
                                    [sym("k_tot"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), sym("sn")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("r"),
                                                sym("i64"),
                                                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp0"), sym("j"), 4, 0]]
                                            ]
                                        ],
                                        [sym("if"), [sym("u>="), sym("r"), sym("vn")], [sym("tailcall"), "rt_prim_oob_val"]],
                                        [
                                            sym("set!"),
                                            sym("k_tot"),
                                            [
                                                sym("+"),
                                                sym("k_tot"),
                                                [
                                                    sym("select"),
                                                    [
                                                        sym("u<="),
                                                        [
                                                            sym("-"),
                                                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp0"), sym("r"), 4, 0]],
                                                            sym("mn")
                                                        ],
                                                        sym("span")
                                                    ],
                                                    1,
                                                    0
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("k_tot"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("p0"), sym("i64"), [sym("call"), "rt_alloc", 16]],
                                            [sym("pp0"), sym("ptr"), [sym("i64->ptr"), sym("p0")]]
                                        ],
                                        [sym("store"), sym("i64"), sym("pp0"), 0, [sym("or"), [sym("shl"), 16, 8], 184]],
                                        [sym("store"), sym("i64"), sym("pp0"), 8, 0],
                                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p0"), 5]]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("totb"),
                                            sym("i64"),
                                            [sym("and"), [sym("+"), [sym("+"), 16, [sym("shl"), sym("k_tot"), 2]], 7], -8]
                                        ],
                                        [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                                        [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11]]],
                                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sel")], 11]]],
                                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16]]],
                                        [sym("k"), sym("i64"), 0]
                                    ],
                                    [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 184]],
                                    [sym("store"), sym("i64"), sym("pp"), 8, sym("k_tot")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("p"), [sym("-"), sym("totb"), 8]]],
                                        0,
                                        0
                                    ],
                                    [sym("set!"), sym("j"), 0],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("j"), sym("sn")],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("r"),
                                                    sym("i64"),
                                                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4, 0]]
                                                ],
                                                [
                                                    sym("x"),
                                                    sym("i64"),
                                                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("r"), 4, 0]]
                                                ]
                                            ],
                                            [sym("storex"), sym("i32"), sym("dp"), sym("k"), 4, 0, [sym("trunc"), sym("i32"), sym("r")]],
                                            [
                                                sym("set!"),
                                                sym("k"),
                                                [
                                                    sym("+"),
                                                    sym("k"),
                                                    [sym("select"), [sym("u<="), [sym("-"), sym("x"), sym("mn")], sym("span")], 1, 0]
                                                ]
                                            ],
                                            [sym("if"), [sym("=="), sym("k"), sym("k_tot")], [sym("break")]]
                                        ],
                                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                    ],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f64_vec_dot_sel",
            [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("sel"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("sel")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wa"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5], 248], 56]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wa")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wb"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5], 248], 56]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wb")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("ws"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5], 248], 184]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("ws")]
                ],
                [
                    sym("let"),
                    [
                        [sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3]],
                        [sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3]],
                        [sym("sn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 3]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("sn"), 5]]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("ap"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wa"), 11]]],
                            [sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wb"), 11]]],
                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11]]],
                            [sym("lim"), sym("i64"), [sym("select"), [sym("<"), sym("na"), sym("nb")], sym("na"), sym("nb")]],
                            [sym("j"), sym("i64"), 0],
                            [sym("acc"), sym("f64"), 0.0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), sym("sn")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("r"),
                                        sym("i64"),
                                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4, 0]]
                                    ]
                                ],
                                [sym("if"), [sym("u>="), sym("r"), sym("lim")], [sym("tailcall"), "rt_prim_oob_val"]],
                                [
                                    sym("set!"),
                                    sym("acc"),
                                    [
                                        sym("fadd"),
                                        sym("acc"),
                                        [
                                            sym("fmul"),
                                            [sym("loadx"), sym("f64"), sym("ap"), sym("r"), 8, 0],
                                            [sym("loadx"), sym("f64"), sym("bp"), sym("r"), 8, 0]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                            ]
                        ],
                        [sym("ret"), [sym("call"), "rt_f64_box", sym("acc")]]
                    ]
                ]
            ]
        ]
    ]

# Composable packed-bitmask filter & masked dot-product kernels (1 bit/row, AVX2-accelerated, pure, portable).
# local
def xa_air_rt_w1d_pvec_mask():
    return [
        [
            sym("routine"),
            "rt_b_i32_vec_mask_range",
            [
                [sym("v"), sym("val")],
                [sym("lo_v"), sym("val")],
                [sym("hi_v"), sym("val")],
                [sym("mn_v"), sym("val")],
                [sym("mx_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("wlo"), sym("i64"), [sym("val->i64"), sym("lo_v")]],
                    [sym("whi"), sym("i64"), [sym("val->i64"), sym("hi_v")]],
                    [sym("wmn"), sym("i64"), [sym("val->i64"), sym("mn_v")]],
                    [sym("wmx"), sym("i64"), [sym("val->i64"), sym("mx_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wv"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5], 248], 184]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wv")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wlo"), 7], 0],
                        [sym("!="), [sym("and"), sym("whi"), 7], 0],
                        [sym("!="), [sym("and"), sym("wmn"), 7], 0],
                        [sym("!="), [sym("and"), sym("wmx"), 7], 0]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3]],
                        [sym("lo"), sym("i64"), [sym("sar"), sym("wlo"), 3]],
                        [sym("hi"), sym("i64"), [sym("sar"), sym("whi"), 3]],
                        [sym("mn"), sym("i64"), [sym("sar"), sym("wmn"), 3]],
                        [sym("mx"), sym("i64"), [sym("sar"), sym("wmx"), 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("lo"), 0],
                            [sym("<"), sym("hi"), sym("lo")],
                            [sym(">"), sym("hi"), sym("n")]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("mn"), -2147483648],
                            [sym(">"), sym("mn"), 2147483647],
                            [sym("<"), sym("mx"), -2147483648],
                            [sym(">"), sym("mx"), 2147483647]
                        ],
                        [sym("tailcall"), "rt_w1d_err_i32_rng_val"]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("cnt"), sym("i64"), [sym("-"), sym("hi"), sym("lo")]],
                            [sym("nb"), sym("i64"), [sym("shr"), [sym("+"), sym("cnt"), 7], 3]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("cnt"), 5]]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16, sym("nb")], 7], -8]],
                                [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                            ],
                            [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 248]],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("nb")],
                            [
                                sym("if"),
                                [sym(">"), sym("nb"), 0],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("p"), [sym("-"), sym("totb"), 8]]],
                                    0,
                                    0
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("cnt"), 0], [sym(">"), sym("mn"), sym("mx")]],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym(">"), sym("nb"), 0],
                                        [
                                            sym("memset"),
                                            [sym("i64->ptr"), [sym("+"), sym("p"), 16]],
                                            [sym("trunc"), sym("i8"), 0],
                                            sym("nb")
                                        ]
                                    ],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11]]],
                                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16]]]
                                ],
                                [
                                    sym("impl"),
                                    [
                                        sym("x86-64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                                0
                                            ],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("call-void"),
                                                    "rt_w1x_i32_mask_range_avx",
                                                    sym("vp"),
                                                    sym("dp"),
                                                    sym("lo"),
                                                    sym("hi"),
                                                    sym("mn"),
                                                    sym("mx")
                                                ],
                                                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("span"), sym("i64"), [sym("-"), sym("mx"), sym("mn")]],
                                        [sym("bi"), sym("i64"), 0],
                                        [sym("off"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("off"), sym("cnt")],
                                        [
                                            sym("let"),
                                            [
                                                [sym("b"), sym("i64"), 0],
                                                [sym("bit"), sym("i64"), 0],
                                                [
                                                    sym("lim"),
                                                    sym("i64"),
                                                    [
                                                        sym("select"),
                                                        [sym("<"), [sym("+"), sym("off"), 8], sym("cnt")],
                                                        [sym("+"), sym("off"), 8],
                                                        sym("cnt")
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("<"), [sym("+"), sym("off"), sym("bit")], sym("lim")],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("u<="),
                                                        [
                                                            sym("-"),
                                                            [
                                                                sym("sext"),
                                                                sym("i64"),
                                                                [
                                                                    sym("loadx"),
                                                                    sym("i32"),
                                                                    sym("vp"),
                                                                    [sym("+"), sym("lo"), [sym("+"), sym("off"), sym("bit")]],
                                                                    4,
                                                                    0
                                                                ]
                                                            ],
                                                            sym("mn")
                                                        ],
                                                        sym("span")
                                                    ],
                                                    [sym("set!"), sym("b"), [sym("or"), sym("b"), [sym("shl"), 1, sym("bit")]]]
                                                ],
                                                [sym("set!"), sym("bit"), [sym("+"), sym("bit"), 1]]
                                            ],
                                            [sym("storex"), sym("i8"), sym("dp"), sym("bi"), 1, 0, [sym("trunc"), sym("i8"), sym("b")]],
                                            [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1]],
                                            [sym("set!"), sym("off"), [sym("+"), sym("off"), 8]]
                                        ]
                                    ]
                                ],
                                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# 64-bit word ctz f64 mask helpers (range & lt) and public f64-vec-mask-filter dispatcher.
# local
def xa_air_rt_w1d_pvec_mask_f64():
    return append(
        xa_air_rt_sub_rows(
            [
                sym("routine"),
                sym("__nm__"),
                sym("__params__"),
                sym("->"),
                None,
                [sym("attrs"), sym("noguard")],
                [
                    sym("impl"),
                    [
                        sym("x86-64"),
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                0
                            ],
                            sym("__avx__")
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("bi"), sym("i64"), 0], [sym("nb8"), sym("i64"), [sym("and"), sym("nb"), -8]]],
                    [
                        sym("while"),
                        [sym("<"), sym("bi"), sym("nb8")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("mw"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("mp")], sym("bi")]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("mw"), 0],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("dp")], sym("bi")]],
                                    0,
                                    0
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("base"), sym("i64"), [sym("+"), sym("lo"), [sym("shl"), sym("bi"), 3]]],
                                        [sym("ow"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("!="), sym("mw"), 0],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("tz"), sym("i64"), [sym("ctz"), sym("mw")]],
                                                [sym("idx"), sym("i64"), [sym("+"), sym("base"), sym("tz")]]
                                            ],
                                            [sym("if"), [sym("u>="), sym("idx"), sym("vn")], [sym("tailcall"), "rt_prim_oob"]],
                                            sym("__w_step__"),
                                            [sym("set!"), sym("mw"), [sym("and"), sym("mw"), [sym("-"), sym("mw"), 1]]]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("dp")], sym("bi")]],
                                        0,
                                        sym("ow")
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 8]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("bi"), sym("nb")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("mb"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("mp"), sym("bi"), 1, 0]]
                                ],
                                [sym("base"), sym("i64"), [sym("+"), sym("lo"), [sym("shl"), sym("bi"), 3]]],
                                [sym("ob"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("!="), sym("mb"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [sym("tz"), sym("i64"), [sym("ctz"), sym("mb")]],
                                        [sym("idx"), sym("i64"), [sym("+"), sym("base"), sym("tz")]]
                                    ],
                                    [sym("if"), [sym("u>="), sym("idx"), sym("vn")], [sym("tailcall"), "rt_prim_oob"]],
                                    sym("__b_step__"),
                                    [sym("set!"), sym("mb"), [sym("and"), sym("mb"), [sym("-"), sym("mb"), 1]]]
                                ]
                            ],
                            [sym("storex"), sym("i8"), sym("dp"), sym("bi"), 1, 0, [sym("trunc"), sym("i8"), sym("ob")]]
                        ],
                        [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1]]
                    ]
                ]
            ],
            [sym("__nm__"), sym("__params__"), sym("__avx__"), sym("__w_step__"), sym("__b_step__")],
            [
                [
                    "rt_w1d_f64_mask_range",
                    [
                        [sym("vp"), sym("ptr")],
                        [sym("mp"), sym("ptr")],
                        [sym("dp"), sym("ptr")],
                        [sym("lo"), sym("i64")],
                        [sym("vn"), sym("i64")],
                        [sym("nb"), sym("i64")],
                        [sym("mn"), sym("f64")],
                        [sym("mx"), sym("f64")]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1x_f64_mask_range_avx",
                        sym("vp"),
                        sym("mp"),
                        sym("dp"),
                        sym("lo"),
                        sym("vn"),
                        sym("nb"),
                        sym("mn"),
                        sym("mx")
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("x"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0]],
                            [
                                sym("ok"),
                                sym("i64"),
                                [
                                    sym("and"),
                                    [sym("select"), [sym("f>="), sym("x"), sym("mn")], 1, 0],
                                    [sym("select"), [sym("f<="), sym("x"), sym("mx")], 1, 0]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("ow"), [sym("or"), sym("ow"), [sym("shl"), sym("ok"), sym("tz")]]]
                    ],
                    [
                        sym("let"),
                        [[sym("x"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0]]],
                        [
                            sym("set!"),
                            sym("ob"),
                            [
                                sym("or"),
                                sym("ob"),
                                [
                                    sym("shl"),
                                    [
                                        sym("and"),
                                        [sym("select"), [sym("f>="), sym("x"), sym("mn")], 1, 0],
                                        [sym("select"), [sym("f<="), sym("x"), sym("mx")], 1, 0]
                                    ],
                                    sym("tz")
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    "rt_w1d_f64_mask_lt",
                    [
                        [sym("vp"), sym("ptr")],
                        [sym("mp"), sym("ptr")],
                        [sym("dp"), sym("ptr")],
                        [sym("lo"), sym("i64")],
                        [sym("vn"), sym("i64")],
                        [sym("nb"), sym("i64")],
                        [sym("mx"), sym("f64")]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1x_f64_mask_lt_avx",
                        sym("vp"),
                        sym("mp"),
                        sym("dp"),
                        sym("lo"),
                        sym("vn"),
                        sym("nb"),
                        sym("mx")
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("ok"),
                                sym("i64"),
                                [
                                    sym("select"),
                                    [sym("f<"), [sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0], sym("mx")],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [sym("set!"), sym("ow"), [sym("or"), sym("ow"), [sym("shl"), sym("ok"), sym("tz")]]]
                    ],
                    [
                        sym("set!"),
                        sym("ob"),
                        [
                            sym("or"),
                            sym("ob"),
                            [
                                sym("shl"),
                                [
                                    sym("select"),
                                    [sym("f<"), [sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0], sym("mx")],
                                    1,
                                    0
                                ],
                                sym("tz")
                            ]
                        ]
                    ]
                ]
            ],
            None
        ),
        [
            [
                sym("routine"),
                "rt_b_f64_vec_mask_filter",
                [
                    [sym("v"), sym("val")],
                    [sym("mask"), sym("val")],
                    [sym("lo_v"), sym("val")],
                    [sym("op_v"), sym("val")],
                    [sym("mn_v"), sym("val")],
                    [sym("mx_v"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [
                    sym("let"),
                    [
                        [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
                        [sym("wm"), sym("i64"), [sym("val->i64"), sym("mask")]],
                        [sym("wlo"), sym("i64"), [sym("val->i64"), sym("lo_v")]],
                        [sym("wop"), sym("i64"), [sym("val->i64"), sym("op_v")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wv"), 7], 5],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5], 248], 56]
                        ],
                        [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wv")]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wm"), 7], 5],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wm")], -5], 248], 248]
                        ],
                        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("wm")]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wlo"), 7], 0],
                            [sym("!="), [sym("and"), sym("wop"), 7], 0]
                        ],
                        [sym("tailcall"), "rt_w1d_err_not_num_val"]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("mn"), sym("f64"), [sym("call"), "rt_w1d_val_to_f64", sym("mn_v")]],
                            [sym("mx"), sym("f64"), [sym("call"), "rt_w1d_val_to_f64", sym("mx_v")]],
                            [
                                sym("vn"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], 3]
                            ],
                            [
                                sym("nb"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("mask")]], 3]
                            ],
                            [sym("lo"), sym("i64"), [sym("sar"), sym("wlo"), 3]],
                            [sym("op"), sym("i64"), [sym("sar"), sym("wop"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("lo"), 0],
                                [sym(">"), sym("lo"), sym("vn")],
                                [sym("<"), sym("op"), 0],
                                [sym(">"), sym("op"), 2]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, sym("nb")]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16, sym("nb")], 7], -8]],
                                [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                                [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11]]],
                                [sym("mp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("mask")], 11]]],
                                [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16]]]
                            ],
                            [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 248]],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("nb")],
                            [
                                sym("if"),
                                [sym(">"), sym("nb"), 0],
                                [sym("memset"), sym("dp"), [sym("trunc"), sym("i8"), 0], [sym("-"), sym("totb"), 16]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("op"), 0],
                                [
                                    sym("call-void"),
                                    "rt_w1d_f64_mask_range",
                                    sym("vp"),
                                    sym("mp"),
                                    sym("dp"),
                                    sym("lo"),
                                    sym("vn"),
                                    sym("nb"),
                                    sym("mn"),
                                    sym("mx")
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("op"), 1],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_f64_mask_lt",
                                        sym("vp"),
                                        sym("mp"),
                                        sym("dp"),
                                        sym("lo"),
                                        sym("vn"),
                                        sym("nb"),
                                        sym("mx")
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("bi"), sym("i64"), 0]],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("bi"), sym("nb")],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("mb"),
                                                        sym("i64"),
                                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("mp"), sym("bi"), 1, 0]]
                                                    ],
                                                    [sym("base"), sym("i64"), [sym("+"), sym("lo"), [sym("shl"), sym("bi"), 3]]],
                                                    [sym("ob"), sym("i64"), 0]
                                                ],
                                                [
                                                    sym("while"),
                                                    [sym("!="), sym("mb"), 0],
                                                    [
                                                        sym("let*"),
                                                        [
                                                            [sym("tz"), sym("i64"), [sym("ctz"), sym("mb")]],
                                                            [sym("idx"), sym("i64"), [sym("+"), sym("base"), sym("tz")]]
                                                        ],
                                                        [sym("if"), [sym("u>="), sym("idx"), sym("vn")], [sym("tailcall"), "rt_prim_oob_val"]],
                                                        [
                                                            sym("set!"),
                                                            sym("ob"),
                                                            [
                                                                sym("or"),
                                                                sym("ob"),
                                                                [
                                                                    sym("shl"),
                                                                    [
                                                                        sym("select"),
                                                                        [sym("f>"), [sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0], sym("mn")],
                                                                        1,
                                                                        0
                                                                    ],
                                                                    sym("tz")
                                                                ]
                                                            ]
                                                        ],
                                                        [sym("set!"), sym("mb"), [sym("and"), sym("mb"), [sym("-"), sym("mb"), 1]]]
                                                    ]
                                                ],
                                                [sym("storex"), sym("i8"), sym("dp"), sym("bi"), 1, 0, [sym("trunc"), sym("i8"), sym("ob")]]
                                            ],
                                            [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                        ]
                    ]
                ]
            ]
        ]
    )

# Packed-bitmask masked dot product skipping 64-row zero qwords in O(1) (pure, portable).
# local
def xa_air_rt_w1d_pvec_mask_dot():
    return [
        [
            sym("routine"),
            "rt_b_f64_vec_mask_dot",
            [
                [sym("a"), sym("val")],
                [sym("b"), sym("val")],
                [sym("mask"), sym("val")],
                [sym("lo_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("mask")]],
                    [sym("wlo"), sym("i64"), [sym("val->i64"), sym("lo_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wa"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5], 248], 56],
                        [sym("!="), [sym("and"), sym("wb"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5], 248], 56]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wa")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wm"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wm")], -5], 248], 248]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("wm")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wlo"), 7], 0],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3]],
                        [sym("nb_v"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3]],
                        [sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wm")], 3]],
                        [sym("lo"), sym("i64"), [sym("sar"), sym("wlo"), 3]]
                    ],
                    [sym("if"), [sym("<"), sym("lo"), 0], [sym("tailcall"), "rt_prim_oob_val"]],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, sym("nb")]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("ap"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wa"), 11]]],
                            [sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wb"), 11]]],
                            [sym("mp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wm"), 11]]],
                            [
                                sym("lim"),
                                sym("i64"),
                                [sym("select"), [sym("<"), sym("na"), sym("nb_v")], sym("na"), sym("nb_v")]
                            ],
                            [sym("nb8"), sym("i64"), [sym("and"), sym("nb"), -8]],
                            [sym("bi"), sym("i64"), 0],
                            [sym("acc"), sym("f64"), 0.0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("bi"), sym("nb8")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("mw"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("mp")], sym("bi")]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("mw"), 0],
                                    [
                                        sym("let"),
                                        [[sym("base"), sym("i64"), [sym("+"), sym("lo"), [sym("shl"), sym("bi"), 3]]]],
                                        [
                                            sym("while"),
                                            [sym("!="), sym("mw"), 0],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("tz"), sym("i64"), [sym("ctz"), sym("mw")]],
                                                    [sym("idx"), sym("i64"), [sym("+"), sym("base"), sym("tz")]]
                                                ],
                                                [sym("if"), [sym("u>="), sym("idx"), sym("lim")], [sym("tailcall"), "rt_prim_oob_val"]],
                                                [
                                                    sym("set!"),
                                                    sym("acc"),
                                                    [
                                                        sym("fadd"),
                                                        sym("acc"),
                                                        [
                                                            sym("fmul"),
                                                            [sym("loadx"), sym("f64"), sym("ap"), sym("idx"), 8, 0],
                                                            [sym("loadx"), sym("f64"), sym("bp"), sym("idx"), 8, 0]
                                                        ]
                                                    ]
                                                ],
                                                [sym("set!"), sym("mw"), [sym("and"), sym("mw"), [sym("-"), sym("mw"), 1]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 8]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("bi"), sym("nb")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("mb"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("mp"), sym("bi"), 1, 0]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("mb"), 0],
                                    [
                                        sym("let"),
                                        [[sym("base"), sym("i64"), [sym("+"), sym("lo"), [sym("shl"), sym("bi"), 3]]]],
                                        [
                                            sym("while"),
                                            [sym("!="), sym("mb"), 0],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("tz"), sym("i64"), [sym("ctz"), sym("mb")]],
                                                    [sym("idx"), sym("i64"), [sym("+"), sym("base"), sym("tz")]]
                                                ],
                                                [sym("if"), [sym("u>="), sym("idx"), sym("lim")], [sym("tailcall"), "rt_prim_oob_val"]],
                                                [
                                                    sym("set!"),
                                                    sym("acc"),
                                                    [
                                                        sym("fadd"),
                                                        sym("acc"),
                                                        [
                                                            sym("fmul"),
                                                            [sym("loadx"), sym("f64"), sym("ap"), sym("idx"), 8, 0],
                                                            [sym("loadx"), sym("f64"), sym("bp"), sym("idx"), 8, 0]
                                                        ]
                                                    ]
                                                ],
                                                [sym("set!"), sym("mb"), [sym("and"), sym("mb"), [sym("-"), sym("mb"), 1]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1]]
                        ],
                        [sym("ret"), [sym("call"), "rt_f64_box", sym("acc")]]
                    ]
                ]
            ]
        ]
    ]

# Float loads and ASCII case mapping: little-endian f64 and f32 (widened) and big-endian f64 string loads boxed
# by the runtime, and SWAR ASCII upper/lower casing that returns the input itself when no byte changes.
# local
def xa_air_rt_w1d_bytes_word2():
    return xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_bytes_at_rows([
                [
                    sym("routine"),
                    "rt_b_bytes_f64_at",
                    8,
                    [
                        sym("tailcall"),
                        "rt_f64_box",
                        [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("o")]], 14]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_bytes_f32_at",
                    4,
                    [
                        sym("tailcall"),
                        "rt_f64_box",
                        [sym("f32->f64"), [sym("load"), sym("f32"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("o")]], 14]]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_bytes_f64be_at",
                    8,
                    [
                        sym("tailcall"),
                        "rt_f64_box",
                        [
                            sym("bits->f64"),
                            [sym("bswap64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("o")]], 14]]
                        ]
                    ]
                ]
            ]),
            [
                [
                    sym("routine"),
                    "rt_w1d_ascii_case",
                    [
                        [sym("s"), sym("val")],
                        [sym("first"), sym("i64")],
                        [sym("ca"), sym("i64")],
                        [sym("cz"), sym("i64")]
                    ],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("let"),
                        [
                            [
                                sym("slen"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 6]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("call-void"), "rt_sb_charge", [sym("+"), 1, [sym("shr"), sym("slen"), 6]]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 14]]],
                                [sym("m7"), sym("i64"), 9187201950435737471],
                                [sym("m80"), sym("i64"), -9187201950435737472],
                                [sym("i"), sym("i64"), 0],
                                [sym("hit"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<="), [sym("+"), sym("i"), 8], sym("slen")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), sym("i")]],
                                        [sym("lo"), sym("i64"), [sym("and"), sym("w"), sym("m7")]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("!="),
                                            [
                                                sym("and"),
                                                [
                                                    sym("and"),
                                                    [sym("xor"), [sym("+"), sym("lo"), sym("ca")], [sym("+"), sym("lo"), sym("cz")]],
                                                    [sym("xor"), sym("w"), -1]
                                                ],
                                                sym("m80")
                                            ],
                                            0
                                        ],
                                        [sym("progn"), [sym("set!"), sym("hit"), 1], [sym("break")]]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("hit"), 0],
                                [
                                    sym("let"),
                                    [[sym("j"), sym("i64"), sym("i")]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("j"), sym("slen")],
                                        [
                                            sym("if"),
                                            [
                                                sym("u<"),
                                                [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("j")]], sym("first")],
                                                26
                                            ],
                                            [sym("progn"), [sym("set!"), sym("hit"), 1], [sym("break")]]
                                        ],
                                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("hit"), 0], [sym("ret"), sym("s")]],
                            [
                                sym("let"),
                                [[sym("out"), sym("val"), [None]]],
                                [
                                    sym("if"),
                                    [sym("u>="), sym("slen"), 262144],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("tb"), sym("i64"), [sym("and"), [sym("+"), sym("slen"), 24], -8]],
                                            [sym("p"), sym("i64"), [sym("call"), "rt_w1s_pfree_large_alloc", sym("tb")]],
                                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                                        ],
                                        [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("tb"), 8], 16]],
                                        [sym("store"), sym("i64"), sym("pp"), 8, sym("slen")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("tb")]], -8, 0],
                                        [sym("set!"), sym("out"), [sym("i64->val"), [sym("or"), sym("p"), 2]]]
                                    ],
                                    [sym("set!"), sym("out"), [sym("call"), "rt_str_alloc_any", sym("slen")]]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("out")], 14]]],
                                        [sym("sp2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 14]]],
                                        [sym("j"), sym("i64"), sym("i")]
                                    ],
                                    [sym("if"), [sym(">"), sym("i"), 0], [sym("memcpy"), sym("op"), sym("sp2"), sym("i")]],
                                    [
                                        sym("while"),
                                        [sym("<="), [sym("+"), sym("j"), 8], sym("slen")],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("sp2"), sym("j")]],
                                                [sym("lo"), sym("i64"), [sym("and"), sym("w"), sym("m7")]]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                sym("op"),
                                                sym("j"),
                                                [
                                                    sym("xor"),
                                                    sym("w"),
                                                    [
                                                        sym("shr"),
                                                        [
                                                            sym("and"),
                                                            [
                                                                sym("and"),
                                                                [sym("xor"), [sym("+"), sym("lo"), sym("ca")], [sym("+"), sym("lo"), sym("cz")]],
                                                                [sym("xor"), sym("w"), -1]
                                                            ],
                                                            sym("m80")
                                                        ],
                                                        2
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("j"), sym("slen")],
                                        [
                                            sym("if"),
                                            [sym(">="), sym("slen"), 8],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("k"), sym("i64"), [sym("-"), sym("slen"), 8]],
                                                    [sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("sp2"), sym("k")]],
                                                    [sym("lo"), sym("i64"), [sym("and"), sym("w"), sym("m7")]]
                                                ],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    sym("op"),
                                                    sym("k"),
                                                    [
                                                        sym("xor"),
                                                        sym("w"),
                                                        [
                                                            sym("shr"),
                                                            [
                                                                sym("and"),
                                                                [
                                                                    sym("and"),
                                                                    [sym("xor"), [sym("+"), sym("lo"), sym("ca")], [sym("+"), sym("lo"), sym("cz")]],
                                                                    [sym("xor"), sym("w"), -1]
                                                                ],
                                                                sym("m80")
                                                            ],
                                                            2
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("j"), sym("slen")],
                                                [
                                                    sym("let"),
                                                    [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp2"), sym("j")]]]],
                                                    [
                                                        sym("store"),
                                                        sym("i8"),
                                                        sym("op"),
                                                        sym("j"),
                                                        [
                                                            sym("trunc"),
                                                            sym("i8"),
                                                            [
                                                                sym("if"),
                                                                [sym("u<"), [sym("-"), sym("c"), sym("first")], 26],
                                                                [sym("xor"), sym("c"), 32],
                                                                sym("c")
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                            ]
                                        ]
                                    ],
                                    [sym("ret"), sym("out")]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                [
                    sym("routine"),
                    sym("__nm__"),
                    [[sym("s"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("val->i64"), sym("s")], 7], 2],
                        [sym("tailcall"), "rt_w1d_err_not_str_val"]
                    ],
                    [sym("tailcall"), "rt_w1d_ascii_case", sym("s"), sym("__f__"), sym("__ca__"), sym("__cz__")]
                ],
                [sym("__nm__"), sym("__f__"), sym("__ca__"), sym("__cz__")],
                [
                    [sym("routine"), "rt_b_bytes_ascii_upcase", 97, 2242545357980376863, 361700864190383365],
                    [sym("routine"), "rt_b_bytes_ascii_downcase", 65, 4557430888798830399, 2676586395008836901]
                ],
                None
            )
        ]
    )

# Canonical scalar gather-dot of dim f32 lanes at qp and rp (hosts without AVX2+FMA, portable targets).
# local
def xa_air_rt_w1d_f32_dot_scalar():
    return [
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
                                        sym("fma"),
                                        [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pq"), sym("j"), 4, 0]],
                                        [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pr"), sym("j"), 4, 0]],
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
                                            sym("fma"),
                                            [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pq"), sym("j"), 4, 0]],
                                            [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pr"), sym("j"), 4, 0]],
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

# Statement setting dst to the f64 total of one row's two 8-lane f32 accumulators (lanes 0..7 and 8..15) in the
# canonical order (x86-64 form), emitting `vzeroupper` before 128-bit SSE `vadd`/`fadd` to avoid AVX-SSE stalls.
def xa_air_rt_w1d_f32_red_x64(lo, hi, dst):
    return [
        sym("let*"),
        [
            [sym("sv"), [sym("vec"), sym("f32"), 8], [sym("vadd"), lo, hi]],
            [
                sym("wv"),
                [sym("vec"), sym("f64"), 4],
                [
                    sym("vadd"),
                    [
                        sym("vwiden"),
                        [sym("vec"), sym("f64"), 4],
                        [sym("vget"), [sym("vec"), sym("f32"), 4], sym("sv"), 0]
                    ],
                    [
                        sym("vwiden"),
                        [sym("vec"), sym("f64"), 4],
                        [sym("vget"), [sym("vec"), sym("f32"), 4], sym("sv"), 1]
                    ]
                ]
            ],
            [sym("lo2"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 0]],
            [sym("hi2"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 1]]
        ],
        [sym("vzeroupper")],
        [
            sym("let"),
            [[sym("hv"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("lo2"), sym("hi2")]]],
            [
                sym("set!"),
                dst,
                [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0], [sym("vget"), sym("f64"), sym("hv"), 1]]
            ]
        ]
    ]

# x86-64 AVX2+FMA gather-dot driver: contiguous scans (`idp == 0`) dispatch to 1-row sequential `rt_w1d_f32_dots_seq_x64`
# to saturate L3/DRAM hardware stream prefetchers; random gathers (`idp != 0`) run 4 rows simultaneously with one
# hoisted `vzeroupper` before all four 128-bit reductions (zero AVX-SSE transitions).
# local
def xa_air_rt_w1d_f32_dots_x64():
    return [
        sym("x86-64"),
        [
            sym("let"),
            [
                [
                    sym("has"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                ],
                [sym("rb4"), sym("i64"), [sym("shl"), sym("rs"), 2]],
                [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16]],
                [sym("i"), sym("i64"), 0]
            ],
            [
                sym("if"),
                [sym("=="), sym("has"), 0],
                [
                    sym("progn"),
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("cnt")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("r"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("idp"), 0],
                                        [sym("+"), sym("start"), sym("i")],
                                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]]
                                    ]
                                ]
                            ],
                            [
                                sym("storex"),
                                sym("f64"),
                                [sym("i64->ptr"), sym("op")],
                                sym("i"),
                                8,
                                0,
                                [
                                    sym("call"),
                                    "rt_w1d_f32_dot32_sc",
                                    sym("qp"),
                                    [sym("+"), sym("fp"), [sym("*"), sym("r"), sym("rb4")]],
                                    sym("dim")
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("ret")]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("idp"), 0],
                [
                    sym("tailcall"),
                    "rt_w1d_f32_dots_seq_x64",
                    sym("qp"),
                    [sym("+"), sym("fp"), [sym("*"), sym("start"), sym("rb4")]],
                    sym("dim"),
                    sym("rb4"),
                    sym("cnt"),
                    sym("op")
                ]
            ],
            [
                sym("while"),
                [sym("<"), sym("i"), sym("cnt")],
                [
                    sym("let*"),
                    [
                        [
                            sym("i1"),
                            sym("i64"),
                            [sym("select"), [sym("<"), [sym("+"), sym("i"), 1], sym("cnt")], [sym("+"), sym("i"), 1], sym("i")]
                        ],
                        [
                            sym("i2"),
                            sym("i64"),
                            [sym("select"), [sym("<"), [sym("+"), sym("i"), 2], sym("cnt")], [sym("+"), sym("i"), 2], sym("i1")]
                        ],
                        [
                            sym("i3"),
                            sym("i64"),
                            [sym("select"), [sym("<"), [sym("+"), sym("i"), 3], sym("cnt")], [sym("+"), sym("i"), 3], sym("i2")]
                        ],
                        [
                            sym("r0"),
                            sym("i64"),
                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]]
                        ],
                        [
                            sym("r1"),
                            sym("i64"),
                            [
                                sym("sext"),
                                sym("i64"),
                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i1"), 4, 0]
                            ]
                        ],
                        [
                            sym("r2"),
                            sym("i64"),
                            [
                                sym("sext"),
                                sym("i64"),
                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i2"), 4, 0]
                            ]
                        ],
                        [
                            sym("r3"),
                            sym("i64"),
                            [
                                sym("sext"),
                                sym("i64"),
                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i3"), 4, 0]
                            ]
                        ],
                        [sym("pa"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("r0"), sym("rb4")]]]],
                        [sym("pb"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("r1"), sym("rb4")]]]],
                        [sym("pc"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("r2"), sym("rb4")]]]],
                        [sym("pd"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("r3"), sym("rb4")]]]],
                        [sym("pq"), sym("ptr"), [sym("i64->ptr"), sym("qp")]],
                        [sym("a0"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("a1"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("b0"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("b1"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("c0"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("c1"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("d0"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("d1"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("k"), sym("i64"), 0],
                        [sym("da"), sym("f64"), [sym("f"), 0.0]],
                        [sym("db"), sym("f64"), [sym("f"), 0.0]],
                        [sym("dc"), sym("f64"), [sym("f"), 0.0]],
                        [sym("dd"), sym("f64"), [sym("f"), 0.0]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("lim16")],
                        [
                            sym("let"),
                            [
                                [sym("q0"), [sym("vec"), sym("f32"), 8], [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pq"), 0]],
                                [sym("q1"), [sym("vec"), sym("f32"), 8], [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pq"), 32]]
                            ],
                            [
                                sym("set!"),
                                sym("a0"),
                                [sym("vfma"), [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0], sym("q0"), sym("a0")]
                            ],
                            [
                                sym("set!"),
                                sym("a1"),
                                [sym("vfma"), [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 32], sym("q1"), sym("a1")]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [sym("vfma"), [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0], sym("q0"), sym("b0")]
                            ],
                            [
                                sym("set!"),
                                sym("b1"),
                                [sym("vfma"), [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 32], sym("q1"), sym("b1")]
                            ],
                            [
                                sym("set!"),
                                sym("c0"),
                                [sym("vfma"), [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pc"), 0], sym("q0"), sym("c0")]
                            ],
                            [
                                sym("set!"),
                                sym("c1"),
                                [sym("vfma"), [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pc"), 32], sym("q1"), sym("c1")]
                            ],
                            [
                                sym("set!"),
                                sym("d0"),
                                [sym("vfma"), [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pd"), 0], sym("q0"), sym("d0")]
                            ],
                            [
                                sym("set!"),
                                sym("d1"),
                                [sym("vfma"), [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pd"), 32], sym("q1"), sym("d1")]
                            ]
                        ],
                        [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 64]],
                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64]],
                        [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64]],
                        [sym("set!"), sym("pc"), [sym("ptr+"), sym("pc"), 64]],
                        [sym("set!"), sym("pd"), [sym("ptr+"), sym("pd"), 64]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                    ],
                    [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("k"), 8], sym("dim")],
                        [
                            sym("let"),
                            [[sym("q0"), [sym("vec"), sym("f32"), 8], [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pq"), 0]]],
                            [
                                sym("set!"),
                                sym("a0"),
                                [sym("vfma"), [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0], sym("q0"), sym("a0")]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [sym("vfma"), [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0], sym("q0"), sym("b0")]
                            ],
                            [
                                sym("set!"),
                                sym("c0"),
                                [sym("vfma"), [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pc"), 0], sym("q0"), sym("c0")]
                            ],
                            [
                                sym("set!"),
                                sym("d0"),
                                [sym("vfma"), [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pd"), 0], sym("q0"), sym("d0")]
                            ],
                            [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 32]],
                            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32]],
                            [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32]],
                            [sym("set!"), sym("pc"), [sym("ptr+"), sym("pc"), 32]],
                            [sym("set!"), sym("pd"), [sym("ptr+"), sym("pd"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("sa"), [sym("vec"), sym("f32"), 8], [sym("vadd"), sym("a0"), sym("a1")]],
                            [
                                sym("wa"),
                                [sym("vec"), sym("f64"), 4],
                                [
                                    sym("vadd"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vget"), [sym("vec"), sym("f32"), 4], sym("sa"), 0]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vget"), [sym("vec"), sym("f32"), 4], sym("sa"), 1]
                                    ]
                                ]
                            ],
                            [sym("la"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wa"), 0]],
                            [sym("ha"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wa"), 1]],
                            [sym("sb"), [sym("vec"), sym("f32"), 8], [sym("vadd"), sym("b0"), sym("b1")]],
                            [
                                sym("wb"),
                                [sym("vec"), sym("f64"), 4],
                                [
                                    sym("vadd"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vget"), [sym("vec"), sym("f32"), 4], sym("sb"), 0]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vget"), [sym("vec"), sym("f32"), 4], sym("sb"), 1]
                                    ]
                                ]
                            ],
                            [sym("lb"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wb"), 0]],
                            [sym("hb"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wb"), 1]],
                            [sym("sc"), [sym("vec"), sym("f32"), 8], [sym("vadd"), sym("c0"), sym("c1")]],
                            [
                                sym("wc"),
                                [sym("vec"), sym("f64"), 4],
                                [
                                    sym("vadd"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vget"), [sym("vec"), sym("f32"), 4], sym("sc"), 0]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vget"), [sym("vec"), sym("f32"), 4], sym("sc"), 1]
                                    ]
                                ]
                            ],
                            [sym("lc"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wc"), 0]],
                            [sym("hc"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wc"), 1]],
                            [sym("sd"), [sym("vec"), sym("f32"), 8], [sym("vadd"), sym("d0"), sym("d1")]],
                            [
                                sym("wd"),
                                [sym("vec"), sym("f64"), 4],
                                [
                                    sym("vadd"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vget"), [sym("vec"), sym("f32"), 4], sym("sd"), 0]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vget"), [sym("vec"), sym("f32"), 4], sym("sd"), 1]
                                    ]
                                ]
                            ],
                            [sym("ld"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wd"), 0]],
                            [sym("hd"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wd"), 1]]
                        ],
                        [sym("vzeroupper")],
                        [
                            sym("let"),
                            [
                                [sym("hva"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("la"), sym("ha")]],
                                [sym("hvb"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("lb"), sym("hb")]],
                                [sym("hvc"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("lc"), sym("hc")]],
                                [sym("hvd"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("ld"), sym("hd")]]
                            ],
                            [
                                sym("set!"),
                                sym("da"),
                                [sym("fadd"), [sym("vget"), sym("f64"), sym("hva"), 0], [sym("vget"), sym("f64"), sym("hva"), 1]]
                            ],
                            [
                                sym("set!"),
                                sym("db"),
                                [sym("fadd"), [sym("vget"), sym("f64"), sym("hvb"), 0], [sym("vget"), sym("f64"), sym("hvb"), 1]]
                            ],
                            [
                                sym("set!"),
                                sym("dc"),
                                [sym("fadd"), [sym("vget"), sym("f64"), sym("hvc"), 0], [sym("vget"), sym("f64"), sym("hvc"), 1]]
                            ],
                            [
                                sym("set!"),
                                sym("dd"),
                                [sym("fadd"), [sym("vget"), sym("f64"), sym("hvd"), 0], [sym("vget"), sym("f64"), sym("hvd"), 1]]
                            ]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("dim")],
                        [
                            sym("let"),
                            [[sym("qv"), sym("f64"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pq"), 0]]]],
                            [
                                sym("set!"),
                                sym("da"),
                                [
                                    sym("fadd"),
                                    sym("da"),
                                    [sym("fmul"), sym("qv"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0]]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("db"),
                                [
                                    sym("fadd"),
                                    sym("db"),
                                    [sym("fmul"), sym("qv"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0]]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("dc"),
                                [
                                    sym("fadd"),
                                    sym("dc"),
                                    [sym("fmul"), sym("qv"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pc"), 0]]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("dd"),
                                [
                                    sym("fadd"),
                                    sym("dd"),
                                    [sym("fmul"), sym("qv"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pd"), 0]]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 4]],
                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4]],
                        [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4]],
                        [sym("set!"), sym("pc"), [sym("ptr+"), sym("pc"), 4]],
                        [sym("set!"), sym("pd"), [sym("ptr+"), sym("pd"), 4]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], sym("i3"), 8, 0, sym("dd")],
                    [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], sym("i2"), 8, 0, sym("dc")],
                    [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], sym("i1"), 8, 0, sym("db")],
                    [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], sym("i"), 8, 0, sym("da")],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 4]]
                ]
            ],
            [sym("ret")]
        ]
    ]

# AArch64 NEON one-row gather-dot loop of rt_w1d_f32_dots (4 q accumulators = the 16 canonical lanes).
# local
def xa_air_rt_w1d_f32_dots_a64():
    return [
        sym("aarch64"),
        [
            sym("let"),
            [
                [sym("rb4"), sym("i64"), [sym("shl"), sym("rs"), 2]],
                [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16]],
                [sym("i"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("<"), sym("i"), sym("cnt")],
                [
                    sym("let*"),
                    [
                        [
                            sym("r"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("idp"), 0],
                                [sym("+"), sym("start"), sym("i")],
                                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]]
                            ]
                        ],
                        [sym("pa"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("r"), sym("rb4")]]]],
                        [sym("pq"), sym("ptr"), [sym("i64->ptr"), sym("qp")]],
                        [sym("n0"), [sym("vec"), sym("f32"), 4], [sym("vzero"), [sym("vec"), sym("f32"), 4]]],
                        [sym("n1"), [sym("vec"), sym("f32"), 4], [sym("vzero"), [sym("vec"), sym("f32"), 4]]],
                        [sym("n2"), [sym("vec"), sym("f32"), 4], [sym("vzero"), [sym("vec"), sym("f32"), 4]]],
                        [sym("n3"), [sym("vec"), sym("f32"), 4], [sym("vzero"), [sym("vec"), sym("f32"), 4]]],
                        [sym("k"), sym("i64"), 0],
                        [sym("d"), sym("f64"), [sym("f"), 0.0]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("lim16")],
                        [
                            sym("set!"),
                            sym("n0"),
                            [
                                sym("vfma"),
                                [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 0],
                                [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pq"), 0],
                                sym("n0")
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("n1"),
                            [
                                sym("vfma"),
                                [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 16],
                                [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pq"), 16],
                                sym("n1")
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("n2"),
                            [
                                sym("vfma"),
                                [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 32],
                                [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pq"), 32],
                                sym("n2")
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("n3"),
                            [
                                sym("vfma"),
                                [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 48],
                                [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pq"), 48],
                                sym("n3")
                            ]
                        ],
                        [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 64]],
                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                    ],
                    [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("k"), 8], sym("dim")],
                        [
                            sym("progn"),
                            [
                                sym("set!"),
                                sym("n0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 0],
                                    [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pq"), 0],
                                    sym("n0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("n1"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 16],
                                    [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pq"), 16],
                                    sym("n1")
                                ]
                            ],
                            [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 32]],
                            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("lo"), [sym("vec"), sym("f32"), 4], [sym("vadd"), sym("n0"), sym("n2")]],
                            [sym("hi"), [sym("vec"), sym("f32"), 4], [sym("vadd"), sym("n1"), sym("n3")]],
                            [
                                sym("w01"),
                                [sym("vec"), sym("f64"), 2],
                                [
                                    sym("vadd"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vget"), [sym("vec"), sym("f32"), 2], sym("lo"), 0]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vget"), [sym("vec"), sym("f32"), 2], sym("hi"), 0]
                                    ]
                                ]
                            ],
                            [
                                sym("w23"),
                                [sym("vec"), sym("f64"), 2],
                                [
                                    sym("vadd"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vget"), [sym("vec"), sym("f32"), 2], sym("lo"), 1]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vget"), [sym("vec"), sym("f32"), 2], sym("hi"), 1]
                                    ]
                                ]
                            ],
                            [sym("h"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("w01"), sym("w23")]]
                        ],
                        [
                            sym("set!"),
                            sym("d"),
                            [sym("fadd"), [sym("vget"), sym("f64"), sym("h"), 0], [sym("vget"), sym("f64"), sym("h"), 1]]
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
                                    [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 4]],
                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], sym("i"), 8, 0, sym("d")],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ],
            [sym("ret")]
        ]
    ]

# Raw gather-dot driver: out[i] (f64 at op) = dot(q, row_i) over dim lanes for i < cnt, where row_i starts at
# fp + 4*rs*r with r = start + i (idp = 0) or the i32 lane idp[i]. Callers validate every row; it never allocates.
# local
def xa_air_rt_w1d_f32_dots():
    return [
        [
            sym("routine"),
            "rt_w1d_f32_dots",
            [
                [sym("qp"), sym("i64")],
                [sym("fp"), sym("i64")],
                [sym("dim"), sym("i64")],
                [sym("rs"), sym("i64")],
                [sym("idp"), sym("i64")],
                [sym("start"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("op"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                xa_air_rt_w1d_f32_dots_x64(),
                xa_air_rt_w1d_f32_dots_win(),
                xa_air_rt_w1d_f32_dots_a64(),
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("rb4"), sym("i64"), [sym("shl"), sym("rs"), 2]], [sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("cnt")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("r"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("idp"), 0],
                                            [sym("+"), sym("start"), sym("i")],
                                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("storex"),
                                    sym("f64"),
                                    [sym("i64->ptr"), sym("op")],
                                    sym("i"),
                                    8,
                                    0,
                                    [
                                        sym("call"),
                                        "rt_w1d_f32_dot32_sc",
                                        sym("qp"),
                                        [sym("+"), sym("fp"), [sym("*"), sym("r"), sym("rb4")]],
                                        sym("dim")
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("ret")]
                    ]
                ]
            ]
        ]
    ]

# Argument checks shared by the f32 gather-dot builtins (1 = valid; otherwise the type or bounds error is raised).
# local
def xa_air_rt_w1d_f32_dots_chk():
    return [
        [
            sym("routine"),
            "rt_w1d_f32_dots_chk",
            [
                [sym("q"), sym("val")],
                [sym("fl"), sym("val")],
                [sym("dim_v"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("out"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [
                    [sym("wq"), sym("i64"), [sym("val->i64"), sym("q")]],
                    [sym("wf"), sym("i64"), [sym("val->i64"), sym("fl")]],
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("dim_v")]],
                    [sym("wr"), sym("i64"), [sym("val->i64"), sym("rs_v")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("cnt_v")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("out")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wq"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], -5], 248], 88]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wq")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wf"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], -5], 248], 88]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wf")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wo"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wo")], -5], 248], 56]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f64v", sym("wo")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), sym("wd"), [sym("or"), sym("wr"), sym("wc")]], 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [
                        [sym("dim"), sym("i64"), [sym("sar"), sym("wd"), 3]],
                        [sym("rs"), sym("i64"), [sym("sar"), sym("wr"), 3]],
                        [sym("cnt"), sym("i64"), [sym("sar"), sym("wc"), 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("dim"), 0],
                            [sym(">"), sym("dim"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], 3]],
                            [sym("<"), sym("rs"), 0],
                            [sym(">"), sym("rs"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], 3]],
                            [sym("<"), sym("cnt"), 0],
                            [sym(">"), sym("cnt"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wo")], 3]]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("+"), 1, [sym("*"), sym("cnt"), [sym("+"), sym("dim"), 1]]]
                        ]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_f32_dot_ids_chk",
            [
                [sym("fl"), sym("val")],
                [sym("dim_v"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("ids"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("cnt_v"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("ids")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("off_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wi"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], -5], 248], 184]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("wi")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wo"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("dim"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("dim_v")], 3]],
                        [sym("rs"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rs_v")], 3]],
                        [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                        [sym("off"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [
                            sym("flen"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("fl")]], 3]
                        ],
                        [sym("ip"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wi"), 11]]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("off"), 0],
                            [sym(">"), sym("off"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], 3]],
                            [
                                sym(">"),
                                [sym("+"), sym("off"), sym("cnt")],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], 3]
                            ]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("cnt")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("id"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("loadx"), sym("i32"), sym("ip"), [sym("+"), sym("off"), sym("i")], 4, 0]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("id"), 0],
                                    [sym(">"), [sym("+"), [sym("*"), sym("id"), sym("rs")], sym("dim")], sym("flen")]
                                ],
                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_f32_dot_rows_chk",
            [
                [sym("fl"), sym("val")],
                [sym("dim_v"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("start_v"), sym("val")],
                [sym("cnt_v"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [[sym("ws"), sym("i64"), [sym("val->i64"), sym("start_v")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [
                        [sym("dim"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("dim_v")], 3]],
                        [sym("rs"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rs_v")], 3]],
                        [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                        [sym("start"), sym("i64"), [sym("sar"), sym("ws"), 3]],
                        [
                            sym("flen"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("fl")]], 3]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("start"), 0],
                            [sym(">"), sym("start"), sym("flen")],
                            [
                                sym("and"),
                                [sym(">"), sym("cnt"), 0],
                                [
                                    sym(">"),
                                    [sym("+"), [sym("*"), [sym("-"), [sym("+"), sym("start"), sym("cnt")], 1], sym("rs")], sym("dim")],
                                    sym("flen")
                                ]
                            ]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ]
    ]

# Public f32 gather-dot builtins: copying (rt_b_*) and in-place FBIP (rt_fbip_*, unique out) forms.
# local
def xa_air_rt_w1d_f32_dots_pub():
    return append(
        xa_air_rt_w1d_concat(
            xa_air_rt_sub_rows(
                [
                    [
                        sym("routine"),
                        sym("__bnm__"),
                        sym("__params__"),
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
                        [sym("if"), [sym("=="), sym("__chk2__"), 0], [sym("ret"), [None]]],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("n"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("out")]], 3]
                                ],
                                [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("n"), 3]]],
                                [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
                            ],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), sym("p")],
                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("out")], 5]],
                                sym("totb")
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("p")],
                                0,
                                [sym("or"), [sym("shl"), sym("totb"), 8], 56]
                            ],
                            [
                                sym("call-void"),
                                "rt_w1d_f32_dots",
                                [sym("+"), [sym("val->i64"), sym("q")], 11],
                                [sym("+"), [sym("val->i64"), sym("fl")], 11],
                                [sym("sar"), [sym("val->i64"), sym("dim_v")], 3],
                                [sym("sar"), [sym("val->i64"), sym("rs_v")], 3],
                                sym("__idp__"),
                                sym("__st__"),
                                [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3],
                                [sym("+"), sym("p"), 16]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                        ]
                    ],
                    [
                        sym("routine"),
                        sym("__fnm__"),
                        sym("__params__"),
                        sym("->"),
                        [sym("val")],
                        [
                            sym("let"),
                            [[sym("wo"), sym("i64"), [sym("val->i64"), sym("out")]]],
                            [sym("if"), [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0], sym("__fcall__")],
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
                            [sym("if"), [sym("=="), sym("__chk2__"), 0], [sym("ret"), [None]]],
                            [
                                sym("call-void"),
                                "rt_w1d_f32_dots",
                                [sym("+"), [sym("val->i64"), sym("q")], 11],
                                [sym("+"), [sym("val->i64"), sym("fl")], 11],
                                [sym("sar"), [sym("val->i64"), sym("dim_v")], 3],
                                [sym("sar"), [sym("val->i64"), sym("rs_v")], 3],
                                sym("__idp__"),
                                sym("__st__"),
                                [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3],
                                [sym("+"), sym("wo"), 11]
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ],
                [
                    sym("__bnm__"),
                    sym("__fnm__"),
                    sym("__params__"),
                    sym("__chk2__"),
                    sym("__idp__"),
                    sym("__st__"),
                    sym("__fcall__")
                ],
                [
                    [
                        sym("routine"),
                        "rt_b_f32_vec_dot_batch",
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
                        [
                            sym("+"),
                            [sym("+"), [sym("val->i64"), sym("ids")], 11],
                            [sym("shl"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3], 2]
                        ],
                        0,
                        [
                            sym("tailcall"),
                            "rt_b_f32_vec_dot_batch",
                            sym("q"),
                            sym("fl"),
                            sym("dim_v"),
                            sym("rs_v"),
                            sym("ids"),
                            sym("off_v"),
                            sym("cnt_v"),
                            sym("out")
                        ]
                    ],
                    [
                        sym("routine"),
                        "rt_b_f32_vec_dot_rows",
                        "rt_fbip_f32_vec_dot_rows",
                        [
                            [sym("q"), sym("val")],
                            [sym("fl"), sym("val")],
                            [sym("dim_v"), sym("val")],
                            [sym("rs_v"), sym("val")],
                            [sym("start_v"), sym("val")],
                            [sym("cnt_v"), sym("val")],
                            [sym("out"), sym("val")]
                        ],
                        [
                            sym("call"),
                            "rt_w1d_f32_dot_rows_chk",
                            sym("fl"),
                            sym("dim_v"),
                            sym("rs_v"),
                            sym("start_v"),
                            sym("cnt_v")
                        ],
                        0,
                        [sym("sar"), [sym("val->i64"), sym("start_v")], 3],
                        [
                            sym("tailcall"),
                            "rt_b_f32_vec_dot_rows",
                            sym("q"),
                            sym("fl"),
                            sym("dim_v"),
                            sym("rs_v"),
                            sym("start_v"),
                            sym("cnt_v"),
                            sym("out")
                        ]
                    ]
                ],
                None
            )
        ),
        [
            [
                sym("routine"),
                "rt_b_f32_vec_dot_at",
                [
                    [sym("a"), sym("val")],
                    [sym("ao_v"), sym("val")],
                    [sym("b"), sym("val")],
                    [sym("bo_v"), sym("val")],
                    [sym("dim_v"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [
                    sym("let"),
                    [
                        [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                        [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
                        [sym("wao"), sym("i64"), [sym("val->i64"), sym("ao_v")]],
                        [sym("wbo"), sym("i64"), [sym("val->i64"), sym("bo_v")]],
                        [sym("wd"), sym("i64"), [sym("val->i64"), sym("dim_v")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wa"), 7], 5],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5], 248], 88]
                        ],
                        [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("wa")]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wb"), 7], 5],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5], 248], 88]
                        ],
                        [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("wb")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("or"), sym("wao"), [sym("or"), sym("wbo"), sym("wd")]], 7], 0],
                        [sym("tailcall"), "rt_w1d_err_not_num_val"]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("ao"), sym("i64"), [sym("sar"), sym("wao"), 3]],
                            [sym("bo"), sym("i64"), [sym("sar"), sym("wbo"), 3]],
                            [sym("dim"), sym("i64"), [sym("sar"), sym("wd"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("ao"), 0],
                                [sym("<"), sym("bo"), 0],
                                [sym("<"), sym("dim"), 0],
                                [sym(">"), sym("ao"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3]],
                                [sym(">"), sym("bo"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3]],
                                [
                                    sym(">"),
                                    [sym("+"), sym("ao"), sym("dim")],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3]
                                ],
                                [
                                    sym(">"),
                                    [sym("+"), sym("bo"), sym("dim")],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3]
                                ]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("dim"), 1]]
                        ],
                        [
                            sym("let"),
                            [[sym("ys"), sym("ptr"), [sym("alloca"), 8]]],
                            [
                                sym("call-void"),
                                "rt_w1d_f32_dots",
                                [sym("+"), [sym("+"), sym("wa"), 11], [sym("shl"), sym("ao"), 2]],
                                [sym("+"), [sym("+"), sym("wb"), 11], [sym("shl"), sym("bo"), 2]],
                                sym("dim"),
                                sym("dim"),
                                0,
                                0,
                                1,
                                [sym("ptr->i64"), sym("ys")]
                            ],
                            [sym("tailcall"), "rt_f64_box", [sym("load"), sym("f64"), sym("ys"), 0]]
                        ]
                    ]
                ]
            ]
        ]
    )

# The f32 gather-dot routine bundle (kernels, checks and public builtins).
# local
def xa_air_rt_w1d_f32_gather():
    return xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_f32_dot_scalar(),
            xa_air_rt_w1d_f32_dots(),
            xa_air_rt_w1d_f32_dots_chk(),
            xa_air_rt_w1d_f32_dots_pub()
        ]
    )

# Float appends: the 8 little-endian IEEE-754 bytes of a number as f64, or the 4 of its single rounding, appended
# with strbuf-push-byte! ownership semantics (the shared form copies the builder, the rt_fbip_ form extends a
# writable unique builder in place).
# local
def xa_air_rt_w1d_bytes_pushf():
    return xa_air_rt_w1d_concat(
        [
            [
                [
                    sym("routine"),
                    "rt_w1d_strbuf_push_raw",
                    [
                        [sym("sb"), sym("val")],
                        [sym("v"), sym("i64")],
                        [sym("k"), sym("i64")],
                        [sym("unique"), sym("i64")]
                    ],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let-mv"),
                        [[sym("out"), sym("val")], [sym("n"), sym("i64")]],
                        [sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("k"), sym("unique")],
                        [sym("tailcall"), "rt_w1d_strbuf_word_commit", sym("out"), sym("v"), sym("k"), sym("n")]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_w1d_strbuf_push_raw_fbip",
                    [[sym("sb"), sym("val")], [sym("v"), sym("i64")], [sym("k"), sym("i64")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let"),
                        [[sym("ws"), sym("i64"), [sym("val->i64"), sym("sb")]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("and"), sym("ws"), 7], 5],
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                            ],
                            [sym("tailcall"), "rt_w1d_strbuf_push_raw", sym("sb"), sym("v"), sym("k"), 1]
                        ],
                        [
                            sym("let"),
                            [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("ws")]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                                [sym("tailcall"), "rt_w1d_strbuf_push_raw", sym("sb"), sym("v"), sym("k"), 1]
                            ],
                            [
                                sym("let"),
                                [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3]]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u>"), [sym("+"), sym("n"), sym("k")], [sym("load"), sym("i64"), sym("p"), 11]],
                                        [sym("=="), [sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0]
                                    ],
                                    [sym("tailcall"), "rt_w1d_strbuf_push_raw", sym("sb"), sym("v"), sym("k"), 1]
                                ],
                                [sym("tailcall"), "rt_w1d_strbuf_word_commit", sym("sb"), sym("v"), sym("k"), sym("n")]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                [
                    sym("routine"),
                    sym("__nm__"),
                    [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    sym("__body__")
                ],
                [sym("__nm__"), sym("__body__")],
                [
                    [
                        "rt_b_strbuf_push_f64",
                        [
                            sym("tailcall"),
                            "rt_w1d_strbuf_push_raw",
                            sym("sb"),
                            [sym("f64->bits"), [sym("call"), "rt_w1d_val_to_f64", sym("x")]],
                            8,
                            0
                        ]
                    ],
                    [
                        "rt_fbip_strbuf_push_f64",
                        [
                            sym("tailcall"),
                            "rt_w1d_strbuf_push_raw_fbip",
                            sym("sb"),
                            [sym("f64->bits"), [sym("call"), "rt_w1d_val_to_f64", sym("x")]],
                            8
                        ]
                    ]
                ],
                None
            ),
            [
                [
                    sym("routine"),
                    "rt_w1d_f32_push_bits",
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("i64")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let"),
                        [[sym("tg"), sym("i64"), [sym("and"), [sym("val->i64"), sym("x")], 7]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("tg"), 0], [sym("=="), sym("tg"), 6]],
                            [sym("ret"), [sym("zext"), sym("i64"), [sym("call"), "rt_w1d_val_to_f32_bits", sym("x")]]]
                        ],
                        [
                            sym("ret"),
                            [
                                sym("zext"),
                                sym("i64"),
                                [sym("f32->bits"), [sym("f64->f32"), [sym("call"), "rt_w1d_val_to_f64", sym("x")]]]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                [
                    sym("routine"),
                    sym("__nm__"),
                    [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    sym("__body__")
                ],
                [sym("__nm__"), sym("__body__")],
                [
                    [
                        "rt_b_strbuf_push_f32",
                        [
                            sym("tailcall"),
                            "rt_w1d_strbuf_push_raw",
                            sym("sb"),
                            [sym("call"), "rt_w1d_f32_push_bits", sym("x")],
                            4,
                            0
                        ]
                    ],
                    [
                        "rt_fbip_strbuf_push_f32",
                        [
                            sym("tailcall"),
                            "rt_w1d_strbuf_push_raw_fbip",
                            sym("sb"),
                            [sym("call"), "rt_w1d_f32_push_bits", sym("x")],
                            4
                        ]
                    ]
                ],
                None
            )
        ]
    )

# XXH32 and XXH64 of a checked string range: the shared entry checks and the XXH32 stripe loop over untagged
# 32-bit words (no tagging or allocation inside the loop, the same code on every target).
# local
def xa_air_rt_w1d_bytes_xxh32():
    return xa_air_rt_w1d_concat(
        [
            [
                [
                    sym("routine"),
                    "rt_w1d_xxh_entry",
                    [
                        [sym("s"), sym("val")],
                        [sym("start"), sym("val")],
                        [sym("end"), sym("val")],
                        [sym("seed"), sym("val")],
                        [sym("mode"), sym("i64")]
                    ],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let"),
                        [
                            [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                            [sym("ta"), sym("i64"), [sym("and"), [sym("val->i64"), sym("start")], 7]],
                            [sym("tb"), sym("i64"), [sym("and"), [sym("val->i64"), sym("end")], 7]],
                            [sym("tk"), sym("i64"), [sym("and"), [sym("val->i64"), sym("seed")], 7]]
                        ],
                        [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [
                                    sym("or"),
                                    [sym("and"), [sym("!="), sym("ta"), 0], [sym("!="), sym("ta"), 6]],
                                    [sym("and"), [sym("!="), sym("tb"), 0], [sym("!="), sym("tb"), 6]]
                                ],
                                [sym("and"), [sym("!="), sym("tk"), 0], [sym("!="), sym("tk"), 6]]
                            ],
                            [sym("tailcall"), "rt_w1d_err_not_num_val"]
                        ],
                        [sym("if"), [sym("!="), [sym("or"), sym("ta"), sym("tb")], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                        [
                            sym("let"),
                            [
                                [sym("lo"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("start")], 3]],
                                [sym("hi"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("end")], 3]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("or"), [sym("<"), sym("lo"), 0], [sym("<"), sym("hi"), sym("lo")]],
                                    [sym(">"), sym("hi"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("k"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("tk"), 0],
                                            [sym("sar"), [sym("val->i64"), sym("seed")], 3],
                                            [sym("call"), "rt_w1d_val_to_low_u64", sym("seed")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_sb_charge",
                                        [sym("+"), 1, [sym("shr"), [sym("-"), sym("hi"), sym("lo")], 6]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("p"),
                                            sym("ptr"),
                                            [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], [sym("+"), sym("lo"), 14]]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("mode"), 0],
                                        [
                                            sym("ret"),
                                            [
                                                sym("fix-word"),
                                                [
                                                    sym("shl"),
                                                    [
                                                        sym("call"),
                                                        "rt_w1d_xxh32_core",
                                                        sym("p"),
                                                        [sym("-"), sym("hi"), sym("lo")],
                                                        [sym("and"), sym("k"), 4294967295]
                                                    ],
                                                    3
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("h"),
                                                sym("i64"),
                                                [
                                                    sym("call"),
                                                    "rt_w1d_xxh64_core",
                                                    sym("p"),
                                                    [sym("-"), sym("hi"), sym("lo")],
                                                    sym("k"),
                                                    -7046029288634856825,
                                                    -4417276706812531889
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("mode"), 2],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("and"), sym("h"), 4294967295], 3]]]
                                        ],
                                        [sym("tailcall"), "rt_w1d_u64_to_val", sym("h")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                [
                    sym("routine"),
                    sym("__nm__"),
                    [
                        [sym("s"), sym("val")],
                        [sym("start"), sym("val")],
                        [sym("end"), sym("val")],
                        [sym("seed"), sym("val")]
                    ],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("tailcall"),
                        "rt_w1d_xxh_entry",
                        sym("s"),
                        sym("start"),
                        sym("end"),
                        sym("seed"),
                        sym("__mode__")
                    ]
                ],
                [sym("__nm__"), sym("__mode__")],
                [
                    [sym("routine"), "rt_b_bytes_xxh32", 0],
                    [sym("routine"), "rt_b_bytes_xxh64", 1],
                    [sym("routine"), "rt_b_bytes_xxh64_low", 2]
                ],
                None
            ),
            [
                [
                    sym("routine"),
                    "rt_w1d_xxh32_core",
                    [[sym("p"), sym("ptr")], [sym("n"), sym("i64")], [sym("k"), sym("i64")]],
                    sym("->"),
                    [sym("i64")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let"),
                        [
                            [sym("h"), sym("i64"), [sym("+"), sym("k"), 374761393]],
                            [sym("q"), sym("ptr"), sym("p")],
                            [sym("m"), sym("i64"), sym("n")]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("n"), 16],
                            [
                                sym("let"),
                                [
                                    [sym("v1"), sym("i64"), [sym("+"), sym("k"), 606290984]],
                                    [sym("v2"), sym("i64"), [sym("+"), sym("k"), 2246822519]],
                                    [sym("v3"), sym("i64"), sym("k")],
                                    [sym("v4"), sym("i64"), [sym("+"), sym("k"), 1640531535]],
                                    [sym("c"), sym("i64"), [sym("shr"), sym("n"), 4]]
                                ],
                                [
                                    sym("while"),
                                    [sym(">"), sym("c"), 0],
                                    [
                                        sym("set!"),
                                        sym("v1"),
                                        [
                                            sym("*"),
                                            [
                                                sym("rotr32"),
                                                [
                                                    sym("+"),
                                                    sym("v1"),
                                                    [sym("*"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("q"), 0]], -2048144777]
                                                ],
                                                19
                                            ],
                                            -1640531535
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("v2"),
                                        [
                                            sym("*"),
                                            [
                                                sym("rotr32"),
                                                [
                                                    sym("+"),
                                                    sym("v2"),
                                                    [sym("*"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("q"), 4]], -2048144777]
                                                ],
                                                19
                                            ],
                                            -1640531535
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("v3"),
                                        [
                                            sym("*"),
                                            [
                                                sym("rotr32"),
                                                [
                                                    sym("+"),
                                                    sym("v3"),
                                                    [sym("*"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("q"), 8]], -2048144777]
                                                ],
                                                19
                                            ],
                                            -1640531535
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("v4"),
                                        [
                                            sym("*"),
                                            [
                                                sym("rotr32"),
                                                [
                                                    sym("+"),
                                                    sym("v4"),
                                                    [sym("*"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("q"), 12]], -2048144777]
                                                ],
                                                19
                                            ],
                                            -1640531535
                                        ]
                                    ],
                                    [sym("set!"), sym("q"), [sym("ptr+"), sym("q"), 16]],
                                    [sym("set!"), sym("c"), [sym("-"), sym("c"), 1]]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [
                                        sym("+"),
                                        [sym("+"), [sym("rotr32"), sym("v1"), 31], [sym("rotr32"), sym("v2"), 25]],
                                        [sym("+"), [sym("rotr32"), sym("v3"), 20], [sym("rotr32"), sym("v4"), 14]]
                                    ]
                                ],
                                [sym("set!"), sym("m"), [sym("and"), sym("n"), 15]]
                            ]
                        ],
                        [sym("set!"), sym("h"), [sym("+"), sym("h"), sym("n")]],
                        [
                            sym("while"),
                            [sym(">="), sym("m"), 4],
                            [
                                sym("set!"),
                                sym("h"),
                                [
                                    sym("*"),
                                    [
                                        sym("rotr32"),
                                        [
                                            sym("+"),
                                            sym("h"),
                                            [sym("*"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("q"), 0]], -1028477379]
                                        ],
                                        15
                                    ],
                                    668265263
                                ]
                            ],
                            [sym("set!"), sym("q"), [sym("ptr+"), sym("q"), 4]],
                            [sym("set!"), sym("m"), [sym("-"), sym("m"), 4]]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("m"), 0],
                            [
                                sym("set!"),
                                sym("h"),
                                [
                                    sym("*"),
                                    [
                                        sym("rotr32"),
                                        [
                                            sym("+"),
                                            sym("h"),
                                            [sym("*"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 0]], 374761393]
                                        ],
                                        21
                                    ],
                                    -1640531535
                                ]
                            ],
                            [sym("set!"), sym("q"), [sym("ptr+"), sym("q"), 1]],
                            [sym("set!"), sym("m"), [sym("-"), sym("m"), 1]]
                        ],
                        [sym("set!"), sym("h"), [sym("and"), sym("h"), 4294967295]],
                        [
                            sym("set!"),
                            sym("h"),
                            [
                                sym("and"),
                                [sym("*"), [sym("xor"), sym("h"), [sym("shr"), sym("h"), 15]], -2048144777],
                                4294967295
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("h"),
                            [
                                sym("and"),
                                [sym("*"), [sym("xor"), sym("h"), [sym("shr"), sym("h"), 13]], -1028477379],
                                4294967295
                            ]
                        ],
                        [sym("ret"), [sym("xor"), sym("h"), [sym("shr"), sym("h"), 16]]]
                    ]
                ]
            ]
        ]
    )

# XXH64 stripe loop over untagged 64-bit words (wrapping multiplies and rotates, no allocation or call).
# local
def xa_air_rt_w1d_bytes_xxh64():
    return [
        [
            sym("routine"),
            "rt_w1d_xxh64_core",
            [
                [sym("p"), sym("ptr")],
                [sym("n"), sym("i64")],
                [sym("k"), sym("i64")],
                [sym("p1"), sym("i64")],
                [sym("p2"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("h"), sym("i64"), [sym("+"), sym("k"), 2870177450012600261]],
                    [sym("q"), sym("ptr"), sym("p")],
                    [sym("m"), sym("i64"), sym("n")]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("n"), 32],
                    [
                        sym("let"),
                        [
                            [sym("v1"), sym("i64"), [sym("+"), [sym("+"), sym("k"), sym("p1")], sym("p2")]],
                            [sym("v2"), sym("i64"), [sym("+"), sym("k"), sym("p2")]],
                            [sym("v3"), sym("i64"), sym("k")],
                            [sym("v4"), sym("i64"), [sym("-"), sym("k"), sym("p1")]],
                            [sym("c"), sym("i64"), [sym("shr"), sym("n"), 6]]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("c"), 0],
                            [
                                sym("set!"),
                                sym("v1"),
                                [sym("+"), sym("v1"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 0], sym("p2")]]
                            ],
                            [
                                sym("let"),
                                [[True, sym("i64"), [sym("shr"), sym("v1"), 33]]],
                                [sym("set!"), sym("v1"), [sym("*"), [sym("or"), [sym("shl"), sym("v1"), 31], True], sym("p1")]]
                            ],
                            [
                                sym("set!"),
                                sym("v2"),
                                [sym("+"), sym("v2"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 8], sym("p2")]]
                            ],
                            [
                                sym("let"),
                                [[True, sym("i64"), [sym("shr"), sym("v2"), 33]]],
                                [sym("set!"), sym("v2"), [sym("*"), [sym("or"), [sym("shl"), sym("v2"), 31], True], sym("p1")]]
                            ],
                            [
                                sym("set!"),
                                sym("v3"),
                                [sym("+"), sym("v3"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 16], sym("p2")]]
                            ],
                            [
                                sym("let"),
                                [[True, sym("i64"), [sym("shr"), sym("v3"), 33]]],
                                [sym("set!"), sym("v3"), [sym("*"), [sym("or"), [sym("shl"), sym("v3"), 31], True], sym("p1")]]
                            ],
                            [
                                sym("set!"),
                                sym("v4"),
                                [sym("+"), sym("v4"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 24], sym("p2")]]
                            ],
                            [
                                sym("let"),
                                [[True, sym("i64"), [sym("shr"), sym("v4"), 33]]],
                                [sym("set!"), sym("v4"), [sym("*"), [sym("or"), [sym("shl"), sym("v4"), 31], True], sym("p1")]]
                            ],
                            [
                                sym("set!"),
                                sym("v1"),
                                [sym("+"), sym("v1"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 32], sym("p2")]]
                            ],
                            [
                                sym("let"),
                                [[True, sym("i64"), [sym("shr"), sym("v1"), 33]]],
                                [sym("set!"), sym("v1"), [sym("*"), [sym("or"), [sym("shl"), sym("v1"), 31], True], sym("p1")]]
                            ],
                            [
                                sym("set!"),
                                sym("v2"),
                                [sym("+"), sym("v2"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 40], sym("p2")]]
                            ],
                            [
                                sym("let"),
                                [[True, sym("i64"), [sym("shr"), sym("v2"), 33]]],
                                [sym("set!"), sym("v2"), [sym("*"), [sym("or"), [sym("shl"), sym("v2"), 31], True], sym("p1")]]
                            ],
                            [
                                sym("set!"),
                                sym("v3"),
                                [sym("+"), sym("v3"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 48], sym("p2")]]
                            ],
                            [
                                sym("let"),
                                [[True, sym("i64"), [sym("shr"), sym("v3"), 33]]],
                                [sym("set!"), sym("v3"), [sym("*"), [sym("or"), [sym("shl"), sym("v3"), 31], True], sym("p1")]]
                            ],
                            [
                                sym("set!"),
                                sym("v4"),
                                [sym("+"), sym("v4"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 56], sym("p2")]]
                            ],
                            [
                                sym("let"),
                                [[True, sym("i64"), [sym("shr"), sym("v4"), 33]]],
                                [sym("set!"), sym("v4"), [sym("*"), [sym("or"), [sym("shl"), sym("v4"), 31], True], sym("p1")]]
                            ],
                            [sym("set!"), sym("q"), [sym("ptr+"), sym("q"), 64]],
                            [sym("set!"), sym("c"), [sym("-"), sym("c"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("n"), 32], 0],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("v1"),
                                    [sym("+"), sym("v1"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 0], sym("p2")]]
                                ],
                                [
                                    sym("let"),
                                    [[True, sym("i64"), [sym("shr"), sym("v1"), 33]]],
                                    [sym("set!"), sym("v1"), [sym("*"), [sym("or"), [sym("shl"), sym("v1"), 31], True], sym("p1")]]
                                ],
                                [
                                    sym("set!"),
                                    sym("v2"),
                                    [sym("+"), sym("v2"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 8], sym("p2")]]
                                ],
                                [
                                    sym("let"),
                                    [[True, sym("i64"), [sym("shr"), sym("v2"), 33]]],
                                    [sym("set!"), sym("v2"), [sym("*"), [sym("or"), [sym("shl"), sym("v2"), 31], True], sym("p1")]]
                                ],
                                [
                                    sym("set!"),
                                    sym("v3"),
                                    [sym("+"), sym("v3"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 16], sym("p2")]]
                                ],
                                [
                                    sym("let"),
                                    [[True, sym("i64"), [sym("shr"), sym("v3"), 33]]],
                                    [sym("set!"), sym("v3"), [sym("*"), [sym("or"), [sym("shl"), sym("v3"), 31], True], sym("p1")]]
                                ],
                                [
                                    sym("set!"),
                                    sym("v4"),
                                    [sym("+"), sym("v4"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 24], sym("p2")]]
                                ],
                                [
                                    sym("let"),
                                    [[True, sym("i64"), [sym("shr"), sym("v4"), 33]]],
                                    [sym("set!"), sym("v4"), [sym("*"), [sym("or"), [sym("shl"), sym("v4"), 31], True], sym("p1")]]
                                ],
                                [sym("set!"), sym("q"), [sym("ptr+"), sym("q"), 32]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("h"),
                            [
                                sym("+"),
                                [
                                    sym("+"),
                                    [sym("or"), [sym("shl"), sym("v1"), 1], [sym("shr"), sym("v1"), 63]],
                                    [sym("or"), [sym("shl"), sym("v2"), 7], [sym("shr"), sym("v2"), 57]]
                                ],
                                [
                                    sym("+"),
                                    [sym("or"), [sym("shl"), sym("v3"), 12], [sym("shr"), sym("v3"), 52]],
                                    [sym("or"), [sym("shl"), sym("v4"), 18], [sym("shr"), sym("v4"), 46]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("v1"), [sym("*"), sym("v1"), sym("p2")]],
                        [
                            sym("set!"),
                            sym("h"),
                            [
                                sym("+"),
                                [
                                    sym("*"),
                                    [
                                        sym("xor"),
                                        sym("h"),
                                        [sym("*"), [sym("or"), [sym("shl"), sym("v1"), 31], [sym("shr"), sym("v1"), 33]], sym("p1")]
                                    ],
                                    sym("p1")
                                ],
                                -8796714831421723037
                            ]
                        ],
                        [sym("set!"), sym("v2"), [sym("*"), sym("v2"), sym("p2")]],
                        [
                            sym("set!"),
                            sym("h"),
                            [
                                sym("+"),
                                [
                                    sym("*"),
                                    [
                                        sym("xor"),
                                        sym("h"),
                                        [sym("*"), [sym("or"), [sym("shl"), sym("v2"), 31], [sym("shr"), sym("v2"), 33]], sym("p1")]
                                    ],
                                    sym("p1")
                                ],
                                -8796714831421723037
                            ]
                        ],
                        [sym("set!"), sym("v3"), [sym("*"), sym("v3"), sym("p2")]],
                        [
                            sym("set!"),
                            sym("h"),
                            [
                                sym("+"),
                                [
                                    sym("*"),
                                    [
                                        sym("xor"),
                                        sym("h"),
                                        [sym("*"), [sym("or"), [sym("shl"), sym("v3"), 31], [sym("shr"), sym("v3"), 33]], sym("p1")]
                                    ],
                                    sym("p1")
                                ],
                                -8796714831421723037
                            ]
                        ],
                        [sym("set!"), sym("v4"), [sym("*"), sym("v4"), sym("p2")]],
                        [
                            sym("set!"),
                            sym("h"),
                            [
                                sym("+"),
                                [
                                    sym("*"),
                                    [
                                        sym("xor"),
                                        sym("h"),
                                        [sym("*"), [sym("or"), [sym("shl"), sym("v4"), 31], [sym("shr"), sym("v4"), 33]], sym("p1")]
                                    ],
                                    sym("p1")
                                ],
                                -8796714831421723037
                            ]
                        ],
                        [sym("set!"), sym("m"), [sym("and"), sym("n"), 31]]
                    ]
                ],
                [sym("set!"), sym("h"), [sym("+"), sym("h"), sym("n")]],
                [
                    sym("while"),
                    [sym(">="), sym("m"), 8],
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), [sym("*"), [sym("load"), sym("i64"), sym("q"), 0], sym("p2")]]],
                        [
                            sym("set!"),
                            sym("h"),
                            [
                                sym("xor"),
                                sym("h"),
                                [sym("*"), [sym("or"), [sym("shl"), sym("w"), 31], [sym("shr"), sym("w"), 33]], sym("p1")]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("h"),
                            [
                                sym("+"),
                                [sym("*"), [sym("or"), [sym("shl"), sym("h"), 27], [sym("shr"), sym("h"), 37]], sym("p1")],
                                -8796714831421723037
                            ]
                        ]
                    ],
                    [sym("set!"), sym("q"), [sym("ptr+"), sym("q"), 8]],
                    [sym("set!"), sym("m"), [sym("-"), sym("m"), 8]]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("m"), 4],
                    [
                        sym("progn"),
                        [
                            sym("set!"),
                            sym("h"),
                            [
                                sym("xor"),
                                sym("h"),
                                [sym("*"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("q"), 0]], sym("p1")]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("h"),
                            [
                                sym("+"),
                                [sym("*"), [sym("or"), [sym("shl"), sym("h"), 23], [sym("shr"), sym("h"), 41]], sym("p2")],
                                1609587929392839161
                            ]
                        ],
                        [sym("set!"), sym("q"), [sym("ptr+"), sym("q"), 4]],
                        [sym("set!"), sym("m"), [sym("-"), sym("m"), 4]]
                    ]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("m"), 0],
                    [
                        sym("set!"),
                        sym("h"),
                        [
                            sym("xor"),
                            sym("h"),
                            [sym("*"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 0]], 2870177450012600261]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("h"),
                        [sym("*"), [sym("or"), [sym("shl"), sym("h"), 11], [sym("shr"), sym("h"), 53]], sym("p1")]
                    ],
                    [sym("set!"), sym("q"), [sym("ptr+"), sym("q"), 1]],
                    [sym("set!"), sym("m"), [sym("-"), sym("m"), 1]]
                ],
                [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), [sym("shr"), sym("h"), 33]], sym("p2")]],
                [
                    sym("set!"),
                    sym("h"),
                    [sym("*"), [sym("xor"), sym("h"), [sym("shr"), sym("h"), 29]], 1609587929392839161]
                ],
                [sym("ret"), [sym("xor"), sym("h"), [sym("shr"), sym("h"), 32]]]
            ]
        ]
    ]

# Returns Wave 1 Data raw byte-buffer routines for little-endian integer packing/patching,
# word-at-a-time byte scanning, whitespace/atom skipping, and binary file output.
def xa_air_rt_w1d_bytes_routines():
    return xa_air_rt_w1d_bytes_expand(xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_bytes_part_01(),
            xa_air_rt_w1d_bytes_part_02(),
            xa_air_rt_w1d_bytes_word(),
            xa_air_rt_w1d_bytes_word2(),
            xa_air_rt_w1d_bytes_xxh32(),
            xa_air_rt_w1d_bytes_xxh64(),
            xa_air_rt_w1d_bytes_pushf(),
            xa_air_rt_w1d_bytes_part_03(),
            xa_air_rt_w1d_bytes_part_04(),
            xa_air_rt_w1d_bytes_part_05(),
            xa_air_rt_w1d_bytes_part_06(),
            xa_air_rt_w1d_bytes_part_07b(),
            xa_air_rt_w1d_bytes_part_08a(),
            xa_air_rt_w1d_bytes_part_08b(),
            xa_air_rt_w1d_bytes_part_09(),
            xa_air_rt_w1d_bytes_part_10(),
            xa_air_rt_w1d_bytes_part_11(),
            xa_air_rt_w1d_bytes_part_12(),
            xa_air_rt_w1d_bytes_part_13(),
            xa_air_rt_w1d_bytes_backref(),
            xa_air_rt_w1d_bytes_crc_pvec(),
            xa_air_rt_w1d_pvec_fma(),
            xa_air_rt_w1d_pvec_sel2(),
            xa_air_rt_w1d_pvec_mask(),
            xa_air_rt_w1d_pvec_mask_f64(),
            xa_air_rt_w1d_pvec_mask_dot(),
            xa_air_rt_w1d_f32_gather()
        ]
    ))

