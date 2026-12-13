# [Alien pure view (python) | 28 fns, 0 structs | 0 effectful]
from __future__ import annotations
from typing import Annotated
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Part 1 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_zero_qwords .. rt_w2p_xf_blk_release (5 routines).
# local
def xa_air_rt_w2p_xfer_part_01():
    return [
        [
            sym("routine"),
            "rt_w2p_zero_qwords",
            [[sym("base"), sym("i64")], [sym("nbytes"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("p"), sym("i64"), sym("base")],
                    [sym("e"), sym("i64"), [sym("+"), sym("base"), sym("nbytes")]]
                ],
                [
                    sym("impl"),
                    [
                        sym("x86-64"),
                        [
                            sym("let"),
                            [[sym("z"), [sym("vec"), sym("i64"), 2], [sym("vzero"), [sym("vec"), sym("i64"), 2]]]],
                            [
                                sym("while"),
                                [sym("u<"), sym("p"), sym("e")],
                                [
                                    sym("let"),
                                    [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]],
                                    [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("pp"), 0, sym("z")],
                                    [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("pp"), 16, sym("z")],
                                    [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("pp"), 32, sym("z")],
                                    [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("pp"), 48, sym("z")]
                                ],
                                [sym("set!"), sym("p"), [sym("+"), sym("p"), 64]]
                            ]
                        ]
                    ],
                    [
                        sym("aarch64"),
                        [
                            sym("let"),
                            [[sym("z"), [sym("vec"), sym("i64"), 2], [sym("vzero"), [sym("vec"), sym("i64"), 2]]]],
                            [
                                sym("while"),
                                [sym("u<"), sym("p"), sym("e")],
                                [
                                    sym("let"),
                                    [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]],
                                    [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("pp"), 0, sym("z")],
                                    [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("pp"), 16, sym("z")],
                                    [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("pp"), 32, sym("z")],
                                    [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("pp"), 48, sym("z")]
                                ],
                                [sym("set!"), sym("p"), [sym("+"), sym("p"), 64]]
                            ]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("while"),
                            [sym("u<"), sym("p"), sym("e")],
                            [
                                sym("let"),
                                [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]],
                                [sym("store"), sym("i64"), sym("pp"), 0, 0],
                                [sym("store"), sym("i64"), sym("pp"), 8, 0],
                                [sym("store"), sym("i64"), sym("pp"), 16, 0],
                                [sym("store"), sym("i64"), sym("pp"), 24, 0],
                                [sym("store"), sym("i64"), sym("pp"), 32, 0],
                                [sym("store"), sym("i64"), sym("pp"), 40, 0],
                                [sym("store"), sym("i64"), sym("pp"), 48, 0],
                                [sym("store"), sym("i64"), sym("pp"), 56, 0]
                            ],
                            [sym("set!"), sym("p"), [sym("+"), sym("p"), 64]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_fields",
            [[sym("obj"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]],
                    [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]],
                    [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]],
                    [sym("fs"), sym("i64"), 0],
                    [sym("fe"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sub"), 8],
                    [sym("progn"), [sym("set!"), sym("fs"), 8], [sym("set!"), sym("fe"), 24]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("sub"), 24],
                            [sym("=="), sym("sub"), 40],
                            [sym("=="), sym("sub"), 64],
                            [sym("=="), sym("sub"), 120],
                            [sym("=="), sym("sub"), 152],
                            [sym("=="), sym("sub"), 176],
                            [sym("=="), sym("sub"), 200]
                        ],
                        [sym("progn"), [sym("set!"), sym("fs"), 8], [sym("set!"), sym("fe"), 16]],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 32],
                            [sym("progn"), [sym("set!"), sym("fs"), 32], [sym("set!"), sym("fe"), sym("totb")]],
                            [
                                sym("if"),
                                [sym("=="), sym("sub"), 104],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("fs"), 16],
                                    [
                                        sym("set!"),
                                        sym("fe"),
                                        [sym("+"), 16, [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8], 3]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("sub"), 168],
                                    [sym("progn"), [sym("set!"), sym("fs"), 16], [sym("set!"), sym("fe"), 24]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sub"), 232],
                                        [sym("progn"), [sym("set!"), sym("fs"), 16], [sym("set!"), sym("fe"), sym("totb")]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("if"), [sym("u>"), sym("fe"), sym("totb")], [sym("set!"), sym("fe"), sym("totb")]],
                [sym("ret"), sym("fs"), sym("fe")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_blk_cls",
            [[sym("bytes"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("=="), sym("bytes"), 65536], [sym("ret"), 0]],
            [sym("if"), [sym("=="), sym("bytes"), 262144], [sym("ret"), 1]],
            [sym("if"), [sym("=="), sym("bytes"), 1048576], [sym("ret"), 2]],
            [sym("if"), [sym("=="), sym("bytes"), 4194304], [sym("ret"), 3]],
            [sym("if"), [sym("=="), sym("bytes"), 16777216], [sym("ret"), 4]],
            [sym("ret"), -1]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_blk_get",
            [[sym("bytes"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("cls"), sym("i64"), [sym("call"), "rt_w2p_xf_blk_cls", sym("bytes")]]],
                [sym("if"), [sym("<"), sym("cls"), 0], [sym("ret"), 0]],
                [
                    sym("let*"),
                    [
                        [sym("lk"), sym("i64"), [sym("sym-addr"), "rt_xf_blk_lock"]],
                        [sym("lkp"), sym("ptr"), [sym("i64->ptr"), sym("lk")]],
                        [sym("off"), sym("i64"), [sym("shl"), sym("cls"), 3]],
                        [
                            sym("hd_a"),
                            sym("ptr"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_xf_blk_head"], sym("off")]]
                        ],
                        [
                            sym("cnt_a"),
                            sym("ptr"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_xf_blk_cnt"], sym("off")]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("xchg"), sym("i64"), sym("lkp"), 0, 1], 0],
                        [sym("call-void"), "rt_spin_lock", sym("lk")]
                    ],
                    [
                        sym("let"),
                        [[sym("b"), sym("i64"), [sym("load"), sym("i64"), sym("hd_a"), 0]]],
                        [
                            sym("if"),
                            [sym("!="), sym("b"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("hd_a"),
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 0]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("cnt_a"),
                                    0,
                                    [sym("-"), [sym("load"), sym("i64"), sym("cnt_a"), 0], 1]
                                ]
                            ]
                        ],
                        [sym("store-rel"), sym("i64"), sym("lkp"), 0, 0],
                        [sym("ret"), sym("b")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_blk_cap4m",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("impl"), [sym("static"), [sym("ret"), 24]], [sym("portable"), [sym("ret"), 8]]]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_blk_release",
            [[sym("m"), sym("i64")], [sym("bytes"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("cls"), sym("i64"), [sym("call"), "rt_w2p_xf_blk_cls", sym("bytes")]]],
                [
                    sym("if"),
                    [sym(">="), sym("cls"), 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("cap"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("cls"), 0],
                                    32,
                                    [
                                        sym("if"),
                                        [sym("=="), sym("cls"), 3],
                                        [sym("call"), "rt_w2p_xf_blk_cap4m"],
                                        [sym("if"), [sym("=="), sym("cls"), 4], 4, 16]
                                    ]
                                ]
                            ],
                            [sym("lk"), sym("i64"), [sym("sym-addr"), "rt_xf_blk_lock"]],
                            [sym("lkp"), sym("ptr"), [sym("i64->ptr"), sym("lk")]],
                            [sym("off"), sym("i64"), [sym("shl"), sym("cls"), 3]],
                            [
                                sym("hd_a"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_xf_blk_head"], sym("off")]]
                            ],
                            [
                                sym("cnt_a"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_xf_blk_cnt"], sym("off")]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("xchg"), sym("i64"), sym("lkp"), 0, 1], 0],
                            [sym("call-void"), "rt_spin_lock", sym("lk")]
                        ],
                        [
                            sym("let"),
                            [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("cnt_a"), 0]]],
                            [
                                sym("if"),
                                [sym("<"), sym("cnt"), sym("cap")],
                                [
                                    sym("progn"),
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("m")],
                                        0,
                                        [sym("load"), sym("i64"), sym("hd_a"), 0]
                                    ],
                                    [sym("store"), sym("i64"), sym("hd_a"), 0, sym("m")],
                                    [sym("store"), sym("i64"), sym("cnt_a"), 0, [sym("+"), sym("cnt"), 1]],
                                    [sym("store-rel"), sym("i64"), sym("lkp"), 0, 0],
                                    [sym("ret")]
                                ]
                            ]
                        ],
                        [sym("store-rel"), sym("i64"), sym("lkp"), 0, 0]
                    ]
                ]
            ],
            [
                sym("impl"),
                [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("m"), sym("bytes")]],
                [sym("portable"), [sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]]
            ]
        ]
    ]

# Part 2 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_xf_reserve .. rt_w2p_xf_addref (3 routines).
# local
def xa_air_rt_w2p_xfer_part_02():
    return [
        [
            sym("routine"),
            "rt_w2p_xf_reserve",
            [[sym("st"), sym("i64")], [sym("need"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("used"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 16]],
                    [sym("total"), sym("i64"), [sym("+"), sym("used"), sym("need")]],
                    [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 8]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u<"), sym("total"), sym("used")],
                        [
                            sym("u>"),
                            [sym("+"), sym("total"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 112]],
                            536870912
                        ]
                    ],
                    [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48, 3], [sym("ret"), 0]]
                ],
                [sym("if"), [sym("u<="), [sym("+"), sym("total"), 48], sym("cap")], [sym("ret"), 1]],
                [
                    sym("let*"),
                    [
                        [sym("ncap0"), sym("i64"), [sym("and"), [sym("+"), sym("total"), 4143], -4096]],
                        [
                            sym("grown"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("u<"), sym("cap"), 16777216],
                                [sym("shl"), sym("cap"), 2],
                                [sym("shl"), sym("cap"), 1]
                            ]
                        ],
                        [sym("ncap1"), sym("i64"), [sym("if"), [sym("u>"), sym("grown"), 65536], sym("grown"), 65536]],
                        [
                            sym("ncap2"),
                            sym("i64"),
                            [sym("if"), [sym("u>"), sym("ncap1"), 536875008], 536875008, sym("ncap1")]
                        ],
                        [
                            sym("ncap"),
                            sym("i64"),
                            [sym("if"), [sym("u>"), sym("ncap2"), sym("ncap0")], sym("ncap2"), sym("ncap0")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u<="), sym("ncap"), 16777216],
                        [
                            sym("if"),
                            [sym("u<="), sym("ncap"), 65536],
                            [sym("set!"), sym("ncap"), 65536],
                            [
                                sym("if"),
                                [sym("u<="), sym("ncap"), 262144],
                                [sym("set!"), sym("ncap"), 262144],
                                [
                                    sym("if"),
                                    [sym("u<="), sym("ncap"), 1048576],
                                    [sym("set!"), sym("ncap"), 1048576],
                                    [
                                        sym("if"),
                                        [sym("u<="), sym("ncap"), 4194304],
                                        [sym("set!"), sym("ncap"), 4194304],
                                        [sym("set!"), sym("ncap"), 16777216]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("nb0"), sym("i64"), [sym("call"), "rt_w2p_xf_blk_get", sym("ncap")]],
                            [
                                sym("nb"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("nb0"), 0],
                                    sym("nb0"),
                                    [sym("sys"), sym("mmap"), 0, sym("ncap"), 3, 34, -1, 0]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("nb"), 0], [sym("u>"), sym("nb"), -4096]],
                            [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48, 2], [sym("ret"), 0]]
                        ],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), sym("nb")],
                            [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0]],
                            [sym("+"), sym("used"), 48]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 56], 0],
                            [
                                sym("call-void"),
                                "rt_w2p_xf_blk_release",
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0],
                                sym("cap")
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 0, sym("nb")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 8, sym("ncap")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 56, 1],
                        [sym("ret"), 1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_htgrow",
            [[sym("st"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("stp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
                    [sym("ht"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 24]],
                    [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 32]],
                    [sym("old_vals"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ht"), [sym("shl"), sym("cap"), 3]]]],
                    [sym("old_keys"), sym("ptr"), [sym("i64->ptr"), sym("ht")]],
                    [sym("ncap"), sym("i64"), 0],
                    [sym("nt"), sym("i64"), 0],
                    [sym("nt_mmap"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("cap"), 32],
                    [
                        sym("progn"),
                        [sym("set!"), sym("ncap"), 512],
                        [sym("set!"), sym("nt"), [sym("load"), sym("i64"), sym("stp"), 104]],
                        [sym("call-void"), "rt_w2p_zero_qwords", sym("nt"), 4096]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("ncap0"),
                                sym("i64"),
                                [sym("if"), [sym("u>"), [sym("shl"), sym("cap"), 2], 4096], [sym("shl"), sym("cap"), 2], 4096]
                            ],
                            [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap0"), 4]],
                            [sym("kbytes"), sym("i64"), [sym("shl"), sym("ncap0"), 3]],
                            [sym("nt0"), sym("i64"), [sym("call"), "rt_w2p_xf_blk_get", sym("nbytes")]],
                            [
                                sym("nt1"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("nt0"), 0],
                                    sym("nt0"),
                                    [sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, 34, -1, 0]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("nt1"), 0], [sym("u>"), sym("nt1"), -4096]],
                            [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48, 2], [sym("ret"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("nt0"), 0],
                            [sym("call-void"), "rt_w2p_zero_qwords", sym("nt1"), sym("kbytes")],
                            [
                                sym("let"),
                                [[sym("poff"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("u<"), sym("poff"), sym("kbytes")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("nt1"), sym("poff")]], 0, 0],
                                    [sym("set!"), sym("poff"), [sym("+"), sym("poff"), 4096]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("ncap"), sym("ncap0")],
                        [sym("set!"), sym("nt"), sym("nt1")],
                        [sym("set!"), sym("nt_mmap"), 1]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("mask"), sym("i64"), [sym("-"), sym("ncap"), 1]],
                        [sym("new_keys"), sym("ptr"), [sym("i64->ptr"), sym("nt")]],
                        [
                            sym("new_vals"),
                            sym("ptr"),
                            [sym("i64->ptr"), [sym("+"), sym("nt"), [sym("shl"), sym("ncap"), 3]]]
                        ],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("cap")],
                        [
                            sym("let"),
                            [[sym("k"), sym("i64"), [sym("loadx"), sym("i64"), sym("old_keys"), sym("i"), 8, 0]]],
                            [
                                sym("if"),
                                [sym("!="), sym("k"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("j"),
                                            sym("i64"),
                                            [
                                                sym("and"),
                                                [sym("shr"), [sym("*"), [sym("shr"), sym("k"), 3], -7046029254386353131], 32],
                                                sym("mask")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("!="), [sym("loadx"), sym("i64"), sym("new_keys"), sym("j"), 8, 0], 0],
                                        [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1], sym("mask")]]
                                    ],
                                    [sym("storex"), sym("i64"), sym("new_keys"), sym("j"), 8, 0, sym("k")],
                                    [
                                        sym("storex"),
                                        sym("i64"),
                                        sym("new_vals"),
                                        sym("j"),
                                        8,
                                        0,
                                        [sym("loadx"), sym("i64"), sym("old_vals"), sym("i"), 8, 0]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 64], 0],
                    [sym("call-void"), "rt_w2p_xf_blk_release", sym("ht"), [sym("shl"), sym("cap"), 4]]
                ],
                [
                    sym("let"),
                    [[sym("stp2"), sym("ptr"), [sym("i64->ptr"), sym("st")]]],
                    [sym("store"), sym("i64"), sym("stp2"), 24, sym("nt")],
                    [sym("store"), sym("i64"), sym("stp2"), 32, sym("ncap")],
                    [sym("store"), sym("i64"), sym("stp2"), 64, sym("nt_mmap")],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_addref",
            [[sym("st"), sym("i64")], [sym("r"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 88]],
                    [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 80]]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("n"), sym("cap")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("ncap"),
                                sym("i64"),
                                [sym("if"), [sym("u>"), [sym("shl"), sym("cap"), 1], 512], [sym("shl"), sym("cap"), 1], 512]
                            ],
                            [sym("nr"), sym("i64"), [sym("sys"), sym("mmap"), 0, [sym("shl"), sym("ncap"), 3], 3, 34, -1, 0]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("nr"), 0], [sym("u>"), sym("nr"), -4096]],
                            [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48, 2], [sym("ret"), 0]]
                        ],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), sym("nr")],
                            [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 72]],
                            [sym("shl"), sym("n"), 3]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 96], 0],
                            [
                                sym("sys-void"),
                                sym("munmap"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 72],
                                [sym("shl"), sym("cap"), 3]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 72, sym("nr")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 80, sym("ncap")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 96, 1]
                    ]
                ],
                [
                    sym("storex"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 72]],
                    sym("n"),
                    8,
                    0,
                    sym("r")
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 88, [sym("+"), sym("n"), 1]],
                [sym("ret"), 1]
            ]
        ]
    ]

# Shared references, leaf snapshots and the packing slow path.
# local
def xa_air_rt_w2p_xfer_part_03():
    return [
        [
            sym("routine"),
            "rt_w2p_xf_release_refs",
            [[sym("refs"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let*"),
                        [
                            [sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("refs")], sym("i"), 8, 0]],
                            [sym("k"), sym("i64"), [sym("and"), sym("e"), 7]],
                            [sym("p"), sym("i64"), [sym("-"), sym("e"), sym("k")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("k"), 1], [sym("=="), sym("k"), 3]],
                            [sym("call-void"), "rt_w2p_sbin_drop", sym("p")],
                            [sym("if"), [sym("=="), sym("k"), 2], [sym("call-void"), "rt_w2p_fut_release_blk", sym("p")]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_map_bytes",
            [[sym("need"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("bytes"), sym("i64"), 65536]],
                [
                    sym("while"),
                    [sym("and"), [sym("u<"), sym("bytes"), sym("need")], [sym("u<"), sym("bytes"), 16777216]],
                    [sym("set!"), sym("bytes"), [sym("shl"), sym("bytes"), 2]]
                ],
                [sym("if"), [sym("u>="), sym("bytes"), sym("need")], [sym("ret"), sym("bytes")]],
                [
                    sym("let"),
                    [[sym("mask"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16383, 4095]]],
                    [sym("ret"), [sym("and"), [sym("+"), sym("need"), sym("mask")], [sym("xor"), sym("mask"), -1]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_leaf_snapshot",
            [[sym("st"), sym("i64")], [sym("obj"), sym("i64")], [sym("hdr"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]],
                    [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u<"), sym("totb"), 1048576],
                        [sym("u>"), sym("totb"), 536870912],
                        [sym("=="), sym("sb"), 1],
                        [sym("=="), sym("sb"), 2],
                        [
                            sym("not"),
                            [
                                sym("or"),
                                [sym("=="), sym("sub"), 16],
                                [sym("=="), sym("sub"), 56],
                                [sym("=="), sym("sub"), 88],
                                [sym("=="), sym("sub"), 136],
                                [sym("=="), sym("sub"), 184],
                                [sym("=="), sym("sub"), 248]
                            ]
                        ]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let*"),
                    [
                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
                        [sym("total"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), sym("sp"), 112], sym("totb")]]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), [sym("+"), sym("total"), [sym("load"), sym("i64"), sym("sp"), 16]], 536870912],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("bytes"), sym("i64"), [sym("call"), "rt_w1s_slab_leaf_bytes", [sym("+"), sym("totb"), 24]]],
                            [sym("cached"), sym("i64"), [sym("call"), "rt_w1s_slab_pool_get", sym("bytes")]],
                            [
                                sym("m"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("cached"), 0],
                                    sym("cached"),
                                    [sym("sys"), sym("mmap"), 0, sym("bytes"), 3, 34, -1, 0]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1s_slab_pool_drain"],
                                [sym("set!"), sym("m"), [sym("sys"), sym("mmap"), 0, sym("bytes"), 3, 34, -1, 0]]
                            ]
                        ],
                        [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), 0]],
                        [
                            sym("let"),
                            [[sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("m")]]],
                            [sym("store"), sym("i64"), sym("mp"), 0, sym("bytes")],
                            [sym("store"), sym("i64"), sym("mp"), 8, 1],
                            [sym("store"), sym("i64"), sym("mp"), 16, [sym("or"), sym("hdr"), 4]],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), sym("m"), 24]],
                                [sym("i64->ptr"), [sym("+"), sym("obj"), 8]],
                                [sym("-"), sym("totb"), 8]
                            ],
                            [sym("store"), sym("i64"), sym("mp"), [sym("+"), sym("totb"), 16], 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 112, sym("total")],
                            [sym("ret"), sym("m")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_leaf_valid",
            [[sym("obj"), sym("i64")], [sym("hdr"), sym("i64")]],
            sym("->"),
            [sym("b1")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("obj"), 4095], 16],
                    [
                        sym("u<"),
                        [sym("-"), sym("obj"), [sym("tc-load"), sym("nursery-start")]],
                        [sym("-"), [sym("hp-get")], [sym("tc-load"), sym("nursery-start")]]
                    ],
                    [
                        sym("u<"),
                        [sym("-"), sym("obj"), [sym("tc-load"), sym("old-start")]],
                        [sym("-"), [sym("tc-load"), sym("old-bump")], [sym("tc-load"), sym("old-start")]]
                    ]
                ],
                [sym("ret"), [sym("=="), 0, 1]]
            ],
            [
                sym("let*"),
                [
                    [sym("got"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], -16]],
                    [sym("need"), sym("i64"), [sym("+"), [sym("shr"), sym("hdr"), 8], 24]],
                    [sym("mask"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16383, 4095]],
                    [
                        sym("pg_bytes"),
                        sym("i64"),
                        [sym("and"), [sym("+"), sym("need"), sym("mask")], [sym("xor"), sym("mask"), -1]]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("or"),
                        [sym("=="), sym("got"), sym("pg_bytes")],
                        [sym("=="), sym("got"), [sym("call"), "rt_w1s_slab_leaf_bytes", sym("need")]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_val_slow",
            [[sym("st"), sym("i64")], [sym("w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("tg"), 0], [sym("=="), sym("tg"), 7], [sym("=="), sym("tg"), 3]],
                    [sym("ret"), sym("w")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("obj"), sym("i64"), [sym("-"), sym("w"), sym("tg")]],
                        [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]],
                        [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]],
                        [sym("is_leaf"), sym("b1"), [sym("!="), [sym("and"), sym("hdr"), 4], 0]],
                        [
                            sym("is_sbin"),
                            sym("b1"),
                            [sym("or"), sym("is_leaf"), [sym("and"), [sym("=="), sym("tg"), 2], [sym("=="), sym("sub"), 144]]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            sym("is_leaf"),
                            [sym("not"), [sym("call"), "rt_w2p_xf_leaf_valid", sym("obj"), sym("hdr")]]
                        ],
                        [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48, 4], [sym("ret"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sub"), 40],
                        [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48, 1], [sym("ret"), 0]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("sub"), 64],
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8], 7]
                        ],
                        [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48, 1], [sym("ret"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("not"), sym("is_sbin")], [sym("!="), [sym("and"), sym("hdr"), 1799], 0]],
                        [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48, 4], [sym("ret"), 0]]
                    ],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let*"),
                            [
                                [sym("stp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
                                [sym("ht"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 24]],
                                [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 32]],
                                [sym("keys"), sym("ptr"), [sym("i64->ptr"), sym("ht")]],
                                [sym("vals"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ht"), [sym("shl"), sym("cap"), 3]]]],
                                [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1]],
                                [
                                    sym("j"),
                                    sym("i64"),
                                    [
                                        sym("and"),
                                        [sym("shr"), [sym("*"), [sym("shr"), sym("obj"), 3], -7046029254386353131], 32],
                                        sym("mask")
                                    ]
                                ],
                                [sym("k"), sym("i64"), [sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8, 0]]
                            ],
                            [
                                sym("while"),
                                [sym("and"), [sym("!="), sym("k"), 0], [sym("!="), sym("k"), sym("obj")]],
                                [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1], sym("mask")]],
                                [sym("set!"), sym("k"), [sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8, 0]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("k"), sym("obj")],
                                [sym("ret"), [sym("loadx"), sym("i64"), sym("vals"), sym("j"), 8, 0]]
                            ],
                            [
                                sym("if"),
                                [sym("u<="), [sym("shl"), [sym("+"), [sym("load"), sym("i64"), sym("stp"), 40], 1], 1], sym("cap")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]],
                                        [
                                            sym("snap"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("not"), sym("is_sbin")], [sym("u>="), sym("totb"), 1048576]],
                                                [sym("call"), "rt_w2p_xf_leaf_snapshot", sym("st"), sym("obj"), sym("hdr")],
                                                0
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("or"), sym("is_sbin"), [sym("!="), sym("snap"), 0]],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("m"), sym("i64"), [sym("if"), sym("is_sbin"), [sym("-"), sym("obj"), 16], sym("snap")]],
                                                [sym("xw"), sym("i64"), [sym("or"), [sym("+"), sym("m"), 16], sym("tg")]],
                                                [
                                                    sym("rk"),
                                                    sym("i64"),
                                                    [sym("if"), [sym("and"), sym("is_sbin"), [sym("not"), sym("is_leaf")]], 1, 3]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                sym("is_leaf"),
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("st")],
                                                    112,
                                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 112], sym("totb")]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("call"), "rt_w2p_xf_addref", sym("st"), [sym("or"), sym("m"), sym("rk")]], 0],
                                                [
                                                    sym("progn"),
                                                    [sym("if"), [sym("!="), sym("snap"), 0], [sym("call-void"), "rt_w2p_sbin_drop", sym("snap")]],
                                                    [sym("ret"), 0]
                                                ]
                                            ],
                                            [sym("if"), sym("is_sbin"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("m")], 8, 1]],
                                            [sym("storex"), sym("i64"), sym("keys"), sym("j"), 8, 0, sym("obj")],
                                            [sym("storex"), sym("i64"), sym("vals"), sym("j"), 8, 0, sym("xw")],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("st")],
                                                40,
                                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 40], 1]
                                            ],
                                            [sym("ret"), sym("xw")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u<"), sym("totb"), 16],
                                        [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48, 4], [sym("ret"), 0]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("call"), "rt_w2p_xf_reserve", sym("st"), sym("totb")], 0],
                                        [sym("ret"), 0]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("stp2"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
                                            [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("stp2"), 16]],
                                            [sym("ref"), sym("i64"), [sym("or"), [sym("or"), sym("off"), sym("tg")], -9223372036854775808]]
                                        ],
                                        [
                                            sym("memcpy"),
                                            [sym("i64->ptr"), [sym("+"), [sym("+"), [sym("load"), sym("i64"), sym("stp2"), 0], 48], sym("off")]],
                                            [sym("i64->ptr"), sym("obj")],
                                            sym("totb")
                                        ],
                                        [sym("store"), sym("i64"), sym("stp2"), 16, [sym("+"), sym("off"), sym("totb")]],
                                        [sym("storex"), sym("i64"), sym("keys"), sym("j"), 8, 0, sym("obj")],
                                        [sym("storex"), sym("i64"), sym("vals"), sym("j"), 8, 0, sym("ref")],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("stp2"),
                                            40,
                                            [sym("+"), [sym("load"), sym("i64"), sym("stp2"), 40], 1]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("sub"), 176],
                                            [
                                                sym("let"),
                                                [[sym("pend"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16]]],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym("!="), sym("pend"), 0], [sym("!="), sym("pend"), 1], [sym("!="), sym("pend"), 2]],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("if"),
                                                            [sym("=="), [sym("call"), "rt_w2p_xf_addref", sym("st"), [sym("or"), sym("pend"), 2]], 0],
                                                            [sym("ret"), 0]
                                                        ],
                                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 64]], 0, 1],
                                                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 56]], 0, 1]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("ret"), sym("ref")]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), [sym("call"), "rt_w2p_xf_htgrow", sym("st")], 0], [sym("ret"), 0]]
                        ]
                    ],
                    [sym("ret"), 0]
                ]
            ]
        ]
    ]

# Return the small-object packing fast path separately to keep the routine bundles bounded.
# local
def xa_air_rt_w2p_xfer_fast_value():
    return [
        [
            sym("routine"),
            "rt_w2p_xf_val",
            [[sym("st"), sym("i64")], [sym("w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("or"), [sym("=="), [sym("and"), sym("w"), 7], 0], [sym("=="), [sym("and"), sym("w"), 3], 3]],
                [sym("ret"), sym("w")]
            ],
            [
                sym("let*"),
                [
                    [sym("obj"), sym("i64"), [sym("and"), sym("w"), -8]],
                    [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]],
                    [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("sub"), 40],
                        [sym("=="), sym("sub"), 64],
                        [sym("=="), sym("sub"), 144],
                        [sym("=="), sym("sub"), 176],
                        [sym("!="), [sym("and"), sym("hdr"), 1799], 0]
                    ],
                    [sym("tailcall"), "rt_w2p_xf_val_slow", sym("st"), sym("w")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("stp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
                        [sym("keys"), sym("ptr"), [sym("i64->ptr"), [sym("load"), sym("i64"), sym("stp"), 24]]],
                        [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 32]],
                        [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1]],
                        [
                            sym("j"),
                            sym("i64"),
                            [
                                sym("and"),
                                [sym("shr"), [sym("*"), [sym("shr"), sym("obj"), 3], -7046029254386353131], 32],
                                sym("mask")
                            ]
                        ],
                        [sym("k"), sym("i64"), [sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8, 0]]
                    ],
                    [
                        sym("while"),
                        [sym("and"), [sym("!="), sym("k"), 0], [sym("!="), sym("k"), sym("obj")]],
                        [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1], sym("mask")]],
                        [sym("set!"), sym("k"), [sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8, 0]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("k"), sym("obj")],
                        [sym("ret"), [sym("loadx"), sym("i64"), sym("keys"), [sym("+"), sym("j"), sym("cap")], 8, 0]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 40]],
                            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]],
                            [sym("used"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 16]],
                            [sym("bcap"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 8]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("u>="), sym("cnt"), [sym("shr"), sym("cap"), 1]],
                                [sym("u<"), sym("totb"), 16],
                                [sym("u>"), sym("totb"), 64],
                                [sym("u>"), [sym("+"), [sym("+"), sym("used"), sym("totb")], 48], sym("bcap")]
                            ],
                            [sym("tailcall"), "rt_w2p_xf_val_slow", sym("st"), sym("w")]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("dst"),
                                    sym("ptr"),
                                    [sym("i64->ptr"), [sym("+"), [sym("+"), [sym("load"), sym("i64"), sym("stp"), 0], 48], sym("used")]]
                                ],
                                [sym("src"), sym("ptr"), [sym("i64->ptr"), sym("obj")]],
                                [
                                    sym("ref"),
                                    sym("i64"),
                                    [sym("or"), [sym("or"), sym("used"), [sym("and"), sym("w"), 7]], -9223372036854775808]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("totb"), 24],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("src"), 0]],
                                    [sym("store"), sym("i64"), sym("dst"), 8, [sym("load"), sym("i64"), sym("src"), 8]],
                                    [sym("store"), sym("i64"), sym("dst"), 16, [sym("load"), sym("i64"), sym("src"), 16]]
                                ],
                                [
                                    sym("let"),
                                    [[sym("off"), sym("i64"), 0]],
                                    [
                                        sym("while"),
                                        [sym("u<"), sym("off"), sym("totb")],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("dst"),
                                            sym("off"),
                                            [sym("load"), sym("i64"), sym("src"), sym("off")]
                                        ],
                                        [sym("set!"), sym("off"), [sym("+"), sym("off"), 8]]
                                    ]
                                ]
                            ],
                            [sym("store"), sym("i64"), sym("stp"), 16, [sym("+"), sym("used"), sym("totb")]],
                            [sym("storex"), sym("i64"), sym("keys"), sym("j"), 8, 0, sym("obj")],
                            [sym("storex"), sym("i64"), sym("keys"), [sym("+"), sym("j"), sym("cap")], 8, 0, sym("ref")],
                            [sym("store"), sym("i64"), sym("stp"), 40, [sym("+"), sym("cnt"), 1]],
                            [sym("ret"), sym("ref")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 4 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_xf_pack_loop (1 routine).
# local
def xa_air_rt_w2p_xfer_part_04():
    return [
        [
            sym("routine"),
            "rt_w2p_xf_pack_loop",
            [[sym("st"), sym("i64")], [sym("scan_in"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("stp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
                    [sym("buf_base"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), sym("stp"), 0], 48]],
                    [sym("used"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 16]],
                    [sym("keys"), sym("ptr"), [sym("i64->ptr"), [sym("load"), sym("i64"), sym("stp"), 24]]],
                    [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 32]],
                    [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 40]],
                    [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1]],
                    [sym("scan"), sym("i64"), sym("scan_in")]
                ],
                [
                    sym("while"),
                    [sym("u<"), sym("scan"), sym("used")],
                    [
                        sym("let*"),
                        [
                            [sym("obj_p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("buf_base"), sym("scan")]]],
                            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("obj_p"), 0]],
                            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]],
                            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]],
                            [sym("fs"), sym("i64"), 0],
                            [sym("fe"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 8],
                            [sym("progn"), [sym("set!"), sym("fs"), 8], [sym("set!"), sym("fe"), 24]],
                            [
                                sym("if"),
                                [sym("=="), sym("sub"), 16],
                                [sym("progn"), [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]], [sym("continue")]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("sub"), 104],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("fs"), 16],
                                        [
                                            sym("set!"),
                                            sym("fe"),
                                            [sym("+"), 16, [sym("shl"), [sym("load"), sym("i64"), sym("obj_p"), 8], 3]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sub"), 232],
                                        [sym("progn"), [sym("set!"), sym("fs"), 16], [sym("set!"), sym("fe"), sym("totb")]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("sub"), 168],
                                            [sym("progn"), [sym("set!"), sym("fs"), 16], [sym("set!"), sym("fe"), 24]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("sub"), 32],
                                                [sym("progn"), [sym("set!"), sym("fs"), 32], [sym("set!"), sym("fe"), sym("totb")]],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("=="), sym("sub"), 24],
                                                        [sym("=="), sym("sub"), 40],
                                                        [sym("=="), sym("sub"), 64],
                                                        [sym("=="), sym("sub"), 120],
                                                        [sym("=="), sym("sub"), 152],
                                                        [sym("=="), sym("sub"), 176],
                                                        [sym("=="), sym("sub"), 200]
                                                    ],
                                                    [sym("progn"), [sym("set!"), sym("fs"), 8], [sym("set!"), sym("fe"), 16]],
                                                    [sym("progn"), [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]], [sym("continue")]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("u>"), sym("fe"), sym("totb")], [sym("set!"), sym("fe"), sym("totb")]],
                        [
                            sym("let"),
                            [[sym("f"), sym("i64"), sym("fs")]],
                            [
                                sym("while"),
                                [sym("u<"), sym("f"), sym("fe")],
                                [
                                    sym("let"),
                                    [[sym("fw"), sym("i64"), [sym("load"), sym("i64"), sym("obj_p"), sym("f")]]],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym(">"), sym("fw"), 0],
                                            [sym("!="), [sym("and"), sym("fw"), 7], 0],
                                            [sym("!="), [sym("and"), sym("fw"), 3], 3]
                                        ],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("cobj"), sym("i64"), [sym("and"), sym("fw"), -8]],
                                                [sym("chdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cobj")], 0]],
                                                [sym("csub"), sym("i64"), [sym("and"), sym("chdr"), 248]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("=="), sym("csub"), 40],
                                                    [sym("=="), sym("csub"), 64],
                                                    [sym("=="), sym("csub"), 144],
                                                    [sym("=="), sym("csub"), 176],
                                                    [sym("!="), [sym("and"), sym("chdr"), 1799], 0]
                                                ],
                                                [
                                                    sym("progn"),
                                                    [sym("store"), sym("i64"), sym("stp"), 16, sym("used")],
                                                    [sym("store"), sym("i64"), sym("stp"), 40, sym("cnt")],
                                                    [sym("ret"), sym("scan"), sym("f")]
                                                ]
                                            ],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("j"),
                                                        sym("i64"),
                                                        [
                                                            sym("and"),
                                                            [sym("shr"), [sym("*"), [sym("shr"), sym("cobj"), 3], -7046029254386353131], 32],
                                                            sym("mask")
                                                        ]
                                                    ],
                                                    [sym("k"), sym("i64"), 0]
                                                ],
                                                [sym("set!"), sym("k"), [sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8, 0]],
                                                [
                                                    sym("while"),
                                                    [sym("and"), [sym("!="), sym("k"), 0], [sym("!="), sym("k"), sym("cobj")]],
                                                    [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1], sym("mask")]],
                                                    [sym("set!"), sym("k"), [sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8, 0]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("k"), sym("cobj")],
                                                    [
                                                        sym("store"),
                                                        sym("i64"),
                                                        sym("obj_p"),
                                                        sym("f"),
                                                        [sym("loadx"), sym("i64"), sym("keys"), [sym("+"), sym("j"), sym("cap")], 8, 0]
                                                    ],
                                                    [
                                                        sym("let"),
                                                        [[sym("ctotb"), sym("i64"), [sym("shr"), sym("chdr"), 8]]],
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("or"),
                                                                [sym("u>="), sym("cnt"), [sym("shr"), sym("cap"), 1]],
                                                                [sym("u<"), sym("ctotb"), 16],
                                                                [sym("u>"), sym("ctotb"), 64],
                                                                [
                                                                    sym("u>"),
                                                                    [sym("+"), [sym("+"), sym("used"), sym("ctotb")], 48],
                                                                    [sym("load"), sym("i64"), sym("stp"), 8]
                                                                ]
                                                            ],
                                                            [
                                                                sym("progn"),
                                                                [sym("store"), sym("i64"), sym("stp"), 16, sym("used")],
                                                                [sym("store"), sym("i64"), sym("stp"), 40, sym("cnt")],
                                                                [sym("ret"), sym("scan"), sym("f")]
                                                            ]
                                                        ],
                                                        [
                                                            sym("let*"),
                                                            [
                                                                [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("buf_base"), sym("used")]]],
                                                                [sym("src"), sym("ptr"), [sym("i64->ptr"), sym("cobj")]],
                                                                [
                                                                    sym("ref"),
                                                                    sym("i64"),
                                                                    [sym("or"), [sym("or"), sym("used"), [sym("and"), sym("fw"), 7]], -9223372036854775808]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("=="), sym("ctotb"), 24],
                                                                [
                                                                    sym("progn"),
                                                                    [sym("store"), sym("i64"), sym("dst"), 0, [sym("load"), sym("i64"), sym("src"), 0]],
                                                                    [sym("store"), sym("i64"), sym("dst"), 8, [sym("load"), sym("i64"), sym("src"), 8]],
                                                                    [sym("store"), sym("i64"), sym("dst"), 16, [sym("load"), sym("i64"), sym("src"), 16]]
                                                                ],
                                                                [
                                                                    sym("let"),
                                                                    [[sym("off"), sym("i64"), 0]],
                                                                    [
                                                                        sym("while"),
                                                                        [sym("u<"), sym("off"), sym("ctotb")],
                                                                        [
                                                                            sym("store"),
                                                                            sym("i64"),
                                                                            sym("dst"),
                                                                            sym("off"),
                                                                            [sym("load"), sym("i64"), sym("src"), sym("off")]
                                                                        ],
                                                                        [sym("set!"), sym("off"), [sym("+"), sym("off"), 8]]
                                                                    ]
                                                                ]
                                                            ],
                                                            [sym("storex"), sym("i64"), sym("keys"), sym("j"), 8, 0, sym("cobj")],
                                                            [sym("storex"), sym("i64"), sym("keys"), [sym("+"), sym("j"), sym("cap")], 8, 0, sym("ref")],
                                                            [sym("store"), sym("i64"), sym("obj_p"), sym("f"), sym("ref")],
                                                            [sym("set!"), sym("used"), [sym("+"), sym("used"), sym("ctotb")]],
                                                            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("f"), [sym("+"), sym("f"), 8]]
                            ]
                        ],
                        [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]]
                    ]
                ],
                [sym("store"), sym("i64"), sym("stp"), 16, sym("used")],
                [sym("store"), sym("i64"), sym("stp"), 40, sym("cnt")],
                [sym("ret"), sym("scan"), 0]
            ]
        ]
    ]

# Per-context pool output arenas: task result images bump-allocated from refcounted chunks of the block cache.
# local
def xa_air_rt_w2p_xfer_poa_routines():
    return [
        [
            sym("routine"),
            "rt_w2p_poa_state",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("!="), [sym("tc-load"), sym("non-main")], 2], [sym("ret"), 0]],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("sb"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("sb"), 0], [sym("ret"), [sym("+"), sym("tc"), 69952]]],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 2376], 0],
                    [sym("ret"), 0]
                ],
                [sym("ret"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 200], 2672]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_poa_unref",
            [[sym("ch"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("if"),
                [sym("=="), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("ch")], 0, -1], 1],
                [
                    sym("tailcall"),
                    "rt_w2p_xf_blk_release",
                    sym("ch"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ch")], 8]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_poa_drop",
            [[sym("st"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 8, 0],
                [sym("if"), [sym("!="), sym("ch"), 0], [sym("tailcall"), "rt_w2p_poa_unref", sym("ch")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_poa_alloc",
            [[sym("st"), sym("i64")], [sym("need"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("sz"), sym("i64"), [sym("and"), [sym("+"), sym("need"), 63], -64]]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("st"), 0], [sym("u>"), sym("sz"), 1398080]],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0]],
                        [sym("top"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("ch"), 0],
                            [
                                sym("u>"),
                                [sym("+"), sym("top"), sym("sz")],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ch")], 8]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("cb"), sym("i64"), [sym("if"), [sym("u<="), sym("sz"), 349504], 1048576, 4194304]],
                                [sym("c0"), sym("i64"), [sym("call"), "rt_w2p_xf_blk_get", sym("cb")]],
                                [
                                    sym("c"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("c0"), 0],
                                        sym("c0"),
                                        [sym("sys"), sym("mmap"), 0, sym("cb"), 3, 34, -1, 0]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("or"), [sym("<="), sym("c"), 0], [sym("u>"), sym("c"), -4096]], [sym("ret"), 0]],
                            [sym("call-void"), "rt_w2p_poa_drop", sym("st")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c")], 0, 1],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c")], 8, sym("cb")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 0, sym("c")],
                            [sym("set!"), sym("ch"), sym("c")],
                            [sym("set!"), sym("top"), 64]
                        ]
                    ],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("ch")], 0, 1],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 8, [sym("+"), sym("top"), sym("sz")]],
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("+"), sym("ch"), sym("top")]]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 0, sym("ch")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 8, 1],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 16, 0],
                        [sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_small_msg",
            [[sym("poa"), sym("i64")], [sym("allow_small"), sym("i64")], [sym("plen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("am"), sym("i64"), [sym("call"), "rt_w2p_poa_alloc", sym("poa"), [sym("+"), 24, sym("plen")]]]],
                [sym("if"), [sym("!="), sym("am"), 0], [sym("ret"), sym("am")]]
            ],
            [
                sym("if"),
                [sym("and"), [sym("!="), sym("allow_small"), 0], [sym("u<="), sym("plen"), 232]],
                [sym("tailcall"), "rt_w2p_smsg_alloc"]
            ],
            [sym("tailcall"), "rt_w2p_msg_alloc", sym("plen")]
        ]
    ]

# Part 5 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_smsg_alloc (1 routine).
# local
def xa_air_rt_w2p_xfer_part_05():
    return [
        [
            sym("routine"),
            "rt_w2p_smsg_alloc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("sc"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("sc"), 0], [sym("tailcall"), "rt_w2p_msg_alloc", 232]],
                [
                    sym("let*"),
                    [
                        [sym("slk"), sym("i64"), [sym("+"), sym("sc"), 2128]],
                        [sym("slkp"), sym("ptr"), [sym("i64->ptr"), sym("slk")]],
                        [sym("shd_a"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2136]]],
                        [sym("stot_a"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2144]]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("xchg"), sym("i64"), sym("slkp"), 0, 1], 0],
                        [sym("call-void"), "rt_spin_lock", sym("slk")]
                    ],
                    [
                        sym("let"),
                        [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("shd_a"), 0]]],
                        [
                            sym("if"),
                            [sym("!="), sym("n"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("shd_a"),
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("n")], 0]
                                ],
                                [sym("store-rel"), sym("i64"), sym("slkp"), 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 8, 256],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 16, 0],
                                [sym("ret"), sym("n")]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("tot"), sym("i64"), [sym("load"), sym("i64"), sym("stot_a"), 0]]],
                        [
                            sym("if"),
                            [sym(">="), sym("tot"), 4096],
                            [
                                sym("progn"),
                                [sym("store-rel"), sym("i64"), sym("slkp"), 0, 0],
                                [sym("tailcall"), "rt_w2p_msg_alloc", 232]
                            ]
                        ],
                        [sym("store"), sym("i64"), sym("stot_a"), 0, [sym("+"), sym("tot"), 64]],
                        [sym("store-rel"), sym("i64"), sym("slkp"), 0, 0]
                    ],
                    [
                        sym("let"),
                        [[sym("bm"), sym("i64"), [sym("sys"), sym("mmap"), 0, 16384, 3, 34, -1, 0]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("bm"), 0], [sym("u>"), sym("bm"), -4096]],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("xchg"), sym("i64"), sym("slkp"), 0, 1], 0],
                                    [sym("call-void"), "rt_spin_lock", sym("slk")]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("stot_a"),
                                    0,
                                    [sym("-"), [sym("load"), sym("i64"), sym("stot_a"), 0], 64]
                                ],
                                [sym("store-rel"), sym("i64"), sym("slkp"), 0, 0],
                                [sym("ret"), 0]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("k"), sym("i64"), 1]],
                            [
                                sym("while"),
                                [sym("<"), sym("k"), 63],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("bm"), [sym("shl"), sym("k"), 8]]],
                                    0,
                                    [sym("+"), sym("bm"), [sym("shl"), [sym("+"), sym("k"), 1], 8]]
                                ],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("xchg"), sym("i64"), sym("slkp"), 0, 1], 0],
                            [sym("call-void"), "rt_spin_lock", sym("slk")]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ci"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2152]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("ci"), 64],
                                [
                                    sym("progn"),
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("sc"), 2160], [sym("shl"), sym("ci"), 3]]],
                                        0,
                                        sym("bm")
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("sc"), 2152]],
                                        0,
                                        [sym("+"), sym("ci"), 1]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("bm"), 16128]],
                            0,
                            [sym("load"), sym("i64"), sym("shd_a"), 0]
                        ],
                        [sym("store"), sym("i64"), sym("shd_a"), 0, [sym("+"), sym("bm"), 256]],
                        [sym("store-rel"), sym("i64"), sym("slkp"), 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bm")], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bm")], 8, 256],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bm")], 16, 0],
                        [sym("ret"), sym("bm")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_pack_medium",
            [
                [sym("obj"), sym("i64")],
                [sym("tg"), sym("i64")],
                [sym("totb"), sym("i64")],
                [sym("poa"), sym("i64")]
            ],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("am"), sym("i64"), [sym("call"), "rt_w2p_poa_alloc", sym("poa"), [sym("+"), 48, sym("totb")]]]],
                [
                    sym("if"),
                    [sym("!="), sym("am"), 0],
                    [
                        sym("let"),
                        [[sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("am")]]],
                        [sym("store"), sym("i64"), sym("ap"), 16, [sym("+"), 24, sym("totb")]],
                        [sym("store"), sym("i64"), sym("ap"), 24, [sym("or"), sym("tg"), -9223372036854775808]],
                        [sym("store"), sym("i64"), sym("ap"), 32, sym("totb")],
                        [sym("store"), sym("i64"), sym("ap"), 40, 0],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("am"), 48]],
                            [sym("i64->ptr"), sym("obj")],
                            sym("totb")
                        ],
                        [sym("ret"), sym("am"), 0]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("bytes"), sym("i64"), [sym("call"), "rt_w2p_xf_map_bytes", [sym("+"), 48, sym("totb")]]],
                    [sym("cached"), sym("i64"), [sym("call"), "rt_w2p_xf_blk_get", sym("bytes")]],
                    [
                        sym("msg"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("cached"), 0],
                            sym("cached"),
                            [sym("sys"), sym("mmap"), 0, sym("bytes"), 3, 34, -1, 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("msg"), 0], [sym("u>"), sym("msg"), -4096]],
                    [sym("ret"), 0, 2]
                ],
                [
                    sym("let"),
                    [[sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg")]]],
                    [sym("store"), sym("i64"), sym("mp"), 0, 0],
                    [sym("store"), sym("i64"), sym("mp"), 8, sym("bytes")],
                    [sym("store"), sym("i64"), sym("mp"), 16, [sym("+"), 24, sym("totb")]],
                    [sym("store"), sym("i64"), sym("mp"), 24, [sym("or"), sym("tg"), -9223372036854775808]],
                    [sym("store"), sym("i64"), sym("mp"), 32, sym("totb")],
                    [sym("store"), sym("i64"), sym("mp"), 40, 0],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("msg"), 48]],
                        [sym("i64->ptr"), sym("obj")],
                        sym("totb")
                    ],
                    [sym("ret"), sym("msg"), 0]
                ]
            ]
        ]
    ]

# Piece 1 of rt_w2p_xfer_pack_opt: header, attrs, and fast-path transfer check.
# local
def xa_air_rt_w2p_xfer_pack_opt_piece_1():
    return [
        sym("routine"),
        "rt_w2p_xfer_pack_opt",
        [[sym("v"), sym("val")], [sym("allow_small"), sym("i64")]],
        sym("->"),
        [sym("i64"), sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("!="), [sym("call"), "rt_ext_bytes_prescan_no_host_chk", [sym("val->i64"), sym("v")]], 0],
            [sym("ret"), 0, 4]
        ],
        [
            sym("let*"),
            [
                [sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]],
                [sym("vtg"), sym("i64"), [sym("and"), sym("vw"), 7]],
                [
                    sym("poa"),
                    sym("i64"),
                    [sym("if"), [sym("!="), sym("allow_small"), 0], [sym("call"), "rt_w2p_poa_state"], 0]
                ]
            ],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("vtg"), 0], [sym("=="), [sym("and"), sym("vtg"), 3], 3]],
                [
                    sym("let"),
                    [[sym("msg0"), sym("i64"), [sym("call"), "rt_w2p_xf_small_msg", sym("poa"), sym("allow_small"), 24]]],
                    [sym("if"), [sym("=="), sym("msg0"), 0], [sym("ret"), 0, 2]],
                    [
                        sym("let"),
                        [[sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg0")]]],
                        [sym("store"), sym("i64"), sym("mp"), 16, 24],
                        [sym("store"), sym("i64"), sym("mp"), 24, sym("vw")],
                        [sym("store"), sym("i64"), sym("mp"), 32, 0],
                        [sym("store"), sym("i64"), sym("mp"), 40, 0],
                        [sym("ret"), sym("msg0"), 0]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("vobj"), sym("i64"), [sym("-"), sym("vw"), sym("vtg")]],
                    [sym("vhdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], 0]],
                    [sym("vsub"), sym("i64"), [sym("and"), sym("vhdr"), 248]],
                    [sym("vtotb"), sym("i64"), [sym("shr"), sym("vhdr"), 8]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), sym("vhdr"), 1799], 0],
                        [sym("u>="), sym("vtotb"), 16],
                        [sym("u<="), sym("vtotb"), 4048],
                        [
                            sym("or"),
                            [sym("=="), sym("vsub"), 16],
                            [sym("=="), sym("vsub"), 72],
                            [sym("=="), sym("vsub"), 216],
                            [sym("=="), sym("vsub"), 48],
                            [sym("=="), sym("vsub"), 56],
                            [sym("=="), sym("vsub"), 88],
                            [sym("=="), sym("vsub"), 136],
                            [sym("=="), sym("vsub"), 184],
                            [sym("=="), sym("vsub"), 248]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("msg1"),
                                sym("i64"),
                                [sym("call"), "rt_w2p_xf_small_msg", sym("poa"), sym("allow_small"), [sym("+"), 24, sym("vtotb")]]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("msg1"), 0], [sym("ret"), 0, 2]],
                        [
                            sym("let"),
                            [[sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg1")]]],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), sym("msg1"), 48]],
                                [sym("i64->ptr"), sym("vobj")],
                                sym("vtotb")
                            ],
                            [sym("store"), sym("i64"), sym("mp"), 16, [sym("+"), 24, sym("vtotb")]],
                            [sym("store"), sym("i64"), sym("mp"), 24, [sym("or"), sym("vtg"), -9223372036854775808]],
                            [sym("store"), sym("i64"), sym("mp"), 32, sym("vtotb")],
                            [sym("store"), sym("i64"), sym("mp"), 40, 0],
                            [sym("ret"), sym("msg1"), 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), sym("vhdr"), 1799], 0],
                        [sym("u>"), sym("vtotb"), 4048],
                        [sym("u<"), sym("vtotb"), 1048576],
                        [
                            sym("or"),
                            [sym("=="), sym("vsub"), 16],
                            [sym("=="), sym("vsub"), 56],
                            [sym("=="), sym("vsub"), 88],
                            [sym("=="), sym("vsub"), 136],
                            [sym("=="), sym("vsub"), 184],
                            [sym("=="), sym("vsub"), 248]
                        ]
                    ],
                    [sym("tailcall"), "rt_w2p_xf_pack_medium", sym("vobj"), sym("vtg"), sym("vtotb"), sym("poa")]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("vtg"), 5],
                        [sym("=="), sym("vsub"), 104],
                        [sym("=="), [sym("and"), sym("vhdr"), 1799], 0],
                        [sym("u>="), sym("vtotb"), 16],
                        [sym("u<="), sym("vtotb"), 4048]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], 8]],
                            [sym("fe"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("vlen"), 3]]]
                        ],
                        [
                            sym("if"),
                            [sym("u<="), sym("fe"), sym("vtotb")],
                            [
                                sym("let"),
                                [[sym("f"), sym("i64"), 16], [sym("all_imm"), sym("i64"), 1]],
                                [
                                    sym("while"),
                                    [sym("u<"), sym("f"), sym("fe")],
                                    [
                                        sym("let"),
                                        [[sym("el"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], sym("f")]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("not"),
                                                [
                                                    sym("or"),
                                                    [sym("=="), [sym("and"), sym("el"), 7], 0],
                                                    [sym("and"), [sym(">="), sym("el"), 0], [sym("=="), [sym("and"), sym("el"), 3], 3]]
                                                ]
                                            ],
                                            [sym("progn"), [sym("set!"), sym("all_imm"), 0], [sym("break")]]
                                        ]
                                    ],
                                    [sym("set!"), sym("f"), [sym("+"), sym("f"), 8]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("all_imm"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("msg2"),
                                                sym("i64"),
                                                [sym("call"), "rt_w2p_xf_small_msg", sym("poa"), sym("allow_small"), [sym("+"), 24, sym("vtotb")]]
                                            ]
                                        ],
                                        [sym("if"), [sym("=="), sym("msg2"), 0], [sym("ret"), 0, 2]],
                                        [
                                            sym("let"),
                                            [[sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg2")]]],
                                            [
                                                sym("memcpy"),
                                                [sym("i64->ptr"), [sym("+"), sym("msg2"), 48]],
                                                [sym("i64->ptr"), sym("vobj")],
                                                sym("vtotb")
                                            ],
                                            [sym("store"), sym("i64"), sym("mp"), 16, [sym("+"), 24, sym("vtotb")]],
                                            [sym("store"), sym("i64"), sym("mp"), 24, [sym("or"), sym("vtg"), -9223372036854775808]],
                                            [sym("store"), sym("i64"), sym("mp"), 32, sym("vtotb")],
                                            [sym("store"), sym("i64"), sym("mp"), 40, 0],
                                            [sym("ret"), sym("msg2"), 0]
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

# Piece 2 of rt_w2p_xfer_pack_opt: full deep-copy transfer buffer pack loop.
# local
def xa_air_rt_w2p_xfer_pack_opt_piece_2():
    return [
        [
            sym("let*"),
            [
                [sym("st"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 120]]],
                [sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                [sym("sht0"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512]]],
                [sym("sht1"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8192]]],
                [sym("sref"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 256]]],
                [sym("stp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
                [sym("root"), sym("i64"), 0],
                [sym("scan"), sym("i64"), 0]
            ],
            [sym("store"), sym("i64"), sym("stp"), 0, sym("sbuf")],
            [sym("store"), sym("i64"), sym("stp"), 8, 4096],
            [sym("store"), sym("i64"), sym("stp"), 16, 0],
            [sym("store"), sym("i64"), sym("stp"), 24, sym("sht0")],
            [sym("store"), sym("i64"), sym("stp"), 32, 32],
            [sym("store"), sym("i64"), sym("stp"), 40, 0],
            [sym("store"), sym("i64"), sym("stp"), 48, 0],
            [sym("store"), sym("i64"), sym("stp"), 56, 0],
            [sym("store"), sym("i64"), sym("stp"), 64, 0],
            [sym("store"), sym("i64"), sym("stp"), 72, sym("sref")],
            [sym("store"), sym("i64"), sym("stp"), 80, 32],
            [sym("store"), sym("i64"), sym("stp"), 88, 0],
            [sym("store"), sym("i64"), sym("stp"), 96, 0],
            [sym("store"), sym("i64"), sym("stp"), 104, sym("sht1")],
            [sym("store"), sym("i64"), sym("stp"), 112, 0],
            [sym("call-void"), "rt_w2p_zero_qwords", sym("sht0"), 256],
            [sym("set!"), sym("root"), [sym("call"), "rt_w2p_xf_val", sym("st"), [sym("val->i64"), sym("v")]]],
            [
                sym("while"),
                [
                    sym("and"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 48], 0],
                    [sym("u<"), sym("scan"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 16]]
                ],
                [
                    sym("let-mv"),
                    [[sym("next_scan"), sym("i64")], [sym("field"), sym("i64")]],
                    [sym("call"), "rt_w2p_xf_pack_loop", sym("st"), sym("scan")],
                    [sym("set!"), sym("scan"), sym("next_scan")],
                    [
                        sym("if"),
                        [sym("!="), sym("field"), 0],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("obj_p"),
                                    sym("i64"),
                                    [sym("+"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0], 48], sym("scan")]
                                ],
                                [
                                    sym("totb"),
                                    sym("i64"),
                                    [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj_p")], 0], 8]
                                ]
                            ],
                            [
                                sym("let-mv"),
                                [[sym("fs"), sym("i64")], [sym("fe"), sym("i64")]],
                                [sym("call"), "rt_w2p_xf_fields", sym("obj_p")],
                                [
                                    sym("let"),
                                    [[sym("f"), sym("i64"), sym("field")]],
                                    [
                                        sym("while"),
                                        [
                                            sym("and"),
                                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 48], 0],
                                            [sym("u<"), sym("f"), sym("fe")]
                                        ],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("fa"),
                                                    sym("i64"),
                                                    [
                                                        sym("+"),
                                                        [sym("+"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0], 48], sym("scan")],
                                                        sym("f")
                                                    ]
                                                ],
                                                [sym("fw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fa")], 0]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym(">"), sym("fw"), 0],
                                                    [sym("!="), [sym("and"), sym("fw"), 7], 0],
                                                    [sym("!="), [sym("and"), sym("fw"), 3], 3]
                                                ],
                                                [
                                                    sym("let"),
                                                    [[sym("nw"), sym("i64"), [sym("call"), "rt_w2p_xf_val", sym("st"), sym("fw")]]],
                                                    [
                                                        sym("store"),
                                                        sym("i64"),
                                                        [
                                                            sym("i64->ptr"),
                                                            [
                                                                sym("+"),
                                                                [sym("+"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0], 48], sym("scan")],
                                                                sym("f")
                                                            ]
                                                        ],
                                                        0,
                                                        sym("nw")
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("f"), [sym("+"), sym("f"), 8]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 48], 0],
                    [
                        sym("or"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 56], 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 112], 0]
                    ]
                ],
                [
                    sym("call"),
                    "rt_w2p_xf_reserve",
                    sym("st"),
                    [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 88], 3]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("status"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 48]],
                    [sym("used"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 16]],
                    [sym("nref"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 88]],
                    [sym("plen"), sym("i64"), [sym("+"), [sym("+"), 24, sym("used")], [sym("shl"), sym("nref"), 3]]],
                    [sym("need"), sym("i64"), [sym("and"), [sym("+"), sym("plen"), 4119], -4096]],
                    [
                        sym("msg"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("status"), 0],
                                [sym("=="), sym("nref"), 0],
                                [sym("!="), sym("allow_small"), 0],
                                [
                                    sym("or"),
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 56], 0],
                                    [sym("u<="), sym("plen"), 262144]
                                ]
                            ],
                            [sym("call"), "rt_w2p_poa_alloc", [sym("call"), "rt_w2p_poa_state"], [sym("+"), 24, sym("plen")]],
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("msg"), 0],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("msg"), 48]],
                        [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0], 48]],
                        sym("used")
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("status"), 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 56], 0]
                        ],
                        [
                            sym("let"),
                            [[sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 8]]],
                            [sym("set!"), sym("msg"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 56, 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("keep"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("arch-id")], 1],
                                            [sym("and"), [sym("+"), sym("need"), 16383], -16384],
                                            sym("need")
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("<"), [sym("call"), "rt_w2p_xf_blk_cls", sym("cap")], 0],
                                        [sym(">="), [sym("-"), sym("cap"), sym("keep")], 65536]
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("sys-void"),
                                            sym("munmap"),
                                            [sym("+"), sym("msg"), sym("keep")],
                                            [sym("-"), sym("cap"), sym("keep")]
                                        ],
                                        [sym("set!"), sym("cap"), sym("keep")]
                                    ]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 0, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 8, sym("cap")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("status"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("msg"),
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("allow_small"), 0], [sym("u<="), sym("plen"), 232]],
                                        [sym("call"), "rt_w2p_smsg_alloc"],
                                        [sym("call"), "rt_w2p_msg_alloc", sym("plen")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("msg"), 0],
                                    [sym("set!"), sym("status"), 2],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym(">"), sym("need"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 0, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 8, sym("need")]
                                            ]
                                        ],
                                        [
                                            sym("memcpy"),
                                            [sym("i64->ptr"), [sym("+"), sym("msg"), 48]],
                                            [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0], 48]],
                                            sym("used")
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("status"), 0],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("msg")],
                            16,
                            [sym("if"), [sym(">"), sym("nref"), 0], [sym("or"), sym("plen"), 288230376151711744], sym("plen")]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 24, sym("root")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 32, sym("used")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 40, sym("nref")],
                        [
                            sym("if"),
                            [sym(">"), sym("nref"), 0],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("msg"), 48], sym("used")]],
                                [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 72]],
                                [sym("shl"), sym("nref"), 3]
                            ]
                        ]
                    ],
                    [
                        sym("call-void"),
                        "rt_w2p_xf_release_refs",
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 72],
                        sym("nref")
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 56], 0],
                    [
                        sym("call-void"),
                        "rt_w2p_xf_blk_release",
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 8]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 64], 0],
                    [
                        sym("call-void"),
                        "rt_w2p_xf_blk_release",
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 24],
                        [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 32], 4]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 96], 0],
                    [
                        sym("sys-void"),
                        sym("munmap"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 72],
                        [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 80], 3]
                    ]
                ],
                [sym("ret"), sym("msg"), sym("status")]
            ]
        ]
    ]

# Rebuilds rt_w2p_xfer_pack_opt from two quoted pieces under the function size cap.
# local
def xa_air_rt_w2p_xfer_pack_opt_form():
    return xa_air_rt_w2p_concat([xa_air_rt_w2p_xfer_pack_opt_piece_1(), xa_air_rt_w2p_xfer_pack_opt_piece_2()])

# Transfer wrapper, errors and the regular in-heap relocation scan.
# local
def xa_air_rt_w2p_xfer_part_06():
    return [
        [
            sym("routine"),
            "rt_w2p_xfer_pack",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w2p_xfer_pack_opt", sym("v"), 0]
        ],
        [
            sym("routine"),
            "rt_w2p_xfer_fail_msg",
            [[sym("status"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("status"), 4], [sym("ret"), [sym("data"), "rt_d_w2p_eb_escape"]]],
            [sym("if"), [sym("=="), sym("status"), 3], [sym("ret"), [sym("data"), "rt_d_w2p_msg_xfer_big"]]],
            [sym("if"), [sym("=="), sym("status"), 1], [sym("ret"), [sym("data"), "rt_d_w2p_msg_xfer_cell"]]],
            [sym("ret"), [sym("data"), "rt_d_w2p_msg_xfer_bad"]]
        ],
        [
            sym("routine"),
            "rt_w2p_xfer_raise",
            [[sym("status"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("if"), [sym("=="), sym("status"), 2], [sym("call-void"), "rt_gc_oom"]],
            [
                sym("let"),
                [[sym("m"), sym("val"), [sym("call"), "rt_w2p_xfer_fail_msg", sym("status")]]],
                [sym("tailcall"), "rt_fatal_str", sym("m")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_reloc_range",
            [[sym("dst"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("p"), sym("i64"), sym("dst")],
                    [sym("end"), sym("i64"), [sym("+"), sym("dst"), sym("n")]],
                    [sym("bias"), sym("i64"), [sym("xor"), sym("dst"), -9223372036854775808]],
                    [sym("has_fut"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("u<"), sym("p"), sym("end")],
                    [
                        sym("let*"),
                        [
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 0]],
                            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]],
                            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 8],
                            [
                                sym("let"),
                                [
                                    [sym("w0"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8]],
                                    [sym("w1"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("<"), sym("w0"), 0], [sym("!="), [sym("and"), sym("w0"), 7], 0]],
                                    [sym("store"), sym("i64"), sym("pp"), 8, [sym("+"), sym("w0"), sym("bias")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("<"), sym("w1"), 0], [sym("!="), [sym("and"), sym("w1"), 7], 0]],
                                    [sym("store"), sym("i64"), sym("pp"), 16, [sym("+"), sym("w1"), sym("bias")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("sub"), 16],
                                [
                                    sym("if"),
                                    [sym("=="), sym("sub"), 104],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("fe0"), sym("i64"), [sym("+"), 16, [sym("shl"), [sym("load"), sym("i64"), sym("pp"), 8], 3]]],
                                            [sym("fe"), sym("i64"), [sym("if"), [sym("u>"), sym("fe0"), sym("totb")], sym("totb"), sym("fe0")]],
                                            [sym("f"), sym("i64"), 16]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("u<"), sym("f"), sym("fe")],
                                            [
                                                sym("let"),
                                                [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), sym("f")]]],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym("<"), sym("w"), 0], [sym("!="), [sym("and"), sym("w"), 7], 0]],
                                                    [sym("store"), sym("i64"), sym("pp"), sym("f"), [sym("+"), sym("w"), sym("bias")]]
                                                ]
                                            ],
                                            [sym("set!"), sym("f"), [sym("+"), sym("f"), 8]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sub"), 232],
                                        [
                                            sym("let"),
                                            [[sym("f"), sym("i64"), 16]],
                                            [
                                                sym("while"),
                                                [sym("u<"), sym("f"), sym("totb")],
                                                [
                                                    sym("let"),
                                                    [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), sym("f")]]],
                                                    [
                                                        sym("if"),
                                                        [sym("and"), [sym("<"), sym("w"), 0], [sym("!="), [sym("and"), sym("w"), 7], 0]],
                                                        [sym("store"), sym("i64"), sym("pp"), sym("f"), [sym("+"), sym("w"), sym("bias")]]
                                                    ]
                                                ],
                                                [sym("set!"), sym("f"), [sym("+"), sym("f"), 8]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("sub"), 168],
                                            [
                                                sym("let"),
                                                [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16]]],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym("<"), sym("w"), 0], [sym("!="), [sym("and"), sym("w"), 7], 0]],
                                                    [sym("store"), sym("i64"), sym("pp"), 16, [sym("+"), sym("w"), sym("bias")]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("sub"), 32],
                                                [
                                                    sym("let"),
                                                    [[sym("f"), sym("i64"), 32]],
                                                    [
                                                        sym("while"),
                                                        [sym("u<"), sym("f"), sym("totb")],
                                                        [
                                                            sym("let"),
                                                            [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), sym("f")]]],
                                                            [
                                                                sym("if"),
                                                                [sym("and"), [sym("<"), sym("w"), 0], [sym("!="), [sym("and"), sym("w"), 7], 0]],
                                                                [sym("store"), sym("i64"), sym("pp"), sym("f"), [sym("+"), sym("w"), sym("bias")]]
                                                            ]
                                                        ],
                                                        [sym("set!"), sym("f"), [sym("+"), sym("f"), 8]]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("=="), sym("sub"), 24],
                                                        [sym("=="), sym("sub"), 40],
                                                        [sym("=="), sym("sub"), 64],
                                                        [sym("=="), sym("sub"), 120],
                                                        [sym("=="), sym("sub"), 152],
                                                        [sym("=="), sym("sub"), 176],
                                                        [sym("=="), sym("sub"), 200]
                                                    ],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("let"),
                                                            [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8]]],
                                                            [
                                                                sym("if"),
                                                                [sym("and"), [sym("<"), sym("w"), 0], [sym("!="), [sym("and"), sym("w"), 7], 0]],
                                                                [sym("store"), sym("i64"), sym("pp"), 8, [sym("+"), sym("w"), sym("bias")]]
                                                            ]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("sub"), 176],
                                                            [
                                                                sym("let"),
                                                                [[sym("pend"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16]]],
                                                                [
                                                                    sym("if"),
                                                                    [sym("and"), [sym("!="), sym("pend"), 0], [sym("!="), sym("pend"), 1], [sym("!="), sym("pend"), 2]],
                                                                    [sym("set!"), sym("has_fut"), 1]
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
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("totb")]]
                    ]
                ],
                [sym("ret"), sym("has_fut")]
            ]
        ]
    ]

# Unpack moving objects and retain shared leaves (or copy them into a capped heap).
# local
def xa_air_rt_w2p_xfer_unpack_routines():
    return [
        [
            sym("routine"),
            "rt_w2p_xf_leaf_sum",
            [[sym("refs"), sym("i64")], [sym("nref"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("sum"), sym("i64"), 0], [sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("nref")],
                    [
                        sym("let"),
                        [[sym("r"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("refs")], sym("i"), 8, 0]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("r"), 7], 3],
                            [
                                sym("set!"),
                                sym("sum"),
                                [
                                    sym("+"),
                                    sym("sum"),
                                    [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("r"), -8]], 16], 8]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("sum")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_leaf_rebase",
            [
                [sym("w"), sym("i64")],
                [sym("refs"), sym("i64")],
                [sym("nref"), sym("i64")],
                [sym("start"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<="), sym("w"), 0],
                        [sym("not"), [sym("or"), [sym("=="), sym("tg"), 2], [sym("=="), sym("tg"), 5]]]
                    ],
                    [sym("ret"), sym("w")]
                ],
                [
                    sym("let"),
                    [[sym("obj"), sym("i64"), [sym("-"), sym("w"), sym("tg")]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0], 4], 0],
                        [sym("ret"), sym("w")]
                    ],
                    [
                        sym("let"),
                        [[sym("i"), sym("i64"), 0], [sym("p"), sym("i64"), sym("start")]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("nref")],
                            [
                                sym("let"),
                                [[sym("r"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("refs")], sym("i"), 8, 0]]],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("r"), 7], 3],
                                    [
                                        sym("let"),
                                        [[sym("m"), sym("i64"), [sym("-"), sym("r"), 3]]],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("+"), sym("m"), 16], sym("obj")],
                                            [sym("ret"), [sym("or"), sym("p"), sym("tg")]]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("p"),
                                            [sym("+"), sym("p"), [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 16], 8]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                [sym("ret"), sym("w")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xf_leaf_copy",
            [
                [sym("dst"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("refs"), sym("i64")],
                [sym("nref"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("end"), sym("i64"), [sym("+"), sym("dst"), sym("n")]],
                    [sym("p"), sym("i64"), sym("end")],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("nref")],
                    [
                        sym("let"),
                        [[sym("r"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("refs")], sym("i"), 8, 0]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("r"), 7], 3],
                            [
                                sym("let*"),
                                [
                                    [sym("obj"), sym("i64"), [sym("+"), [sym("-"), sym("r"), 3], 16]],
                                    [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]],
                                    [sym("sz"), sym("i64"), [sym("shr"), sym("hdr"), 8]]
                                ],
                                [sym("memcpy"), [sym("i64->ptr"), sym("p")], [sym("i64->ptr"), sym("obj")], sym("sz")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, [sym("and"), sym("hdr"), -5]],
                                [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("sz")]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("set!"), sym("p"), sym("dst")],
                [
                    sym("while"),
                    [sym("u<"), sym("p"), sym("end")],
                    [
                        sym("let-mv"),
                        [[sym("fs"), sym("i64")], [sym("fe"), sym("i64")]],
                        [sym("call"), "rt_w2p_xf_fields", sym("p")],
                        [
                            sym("while"),
                            [sym("u<"), sym("fs"), sym("fe")],
                            [
                                sym("let*"),
                                [
                                    [sym("slot"), sym("i64"), [sym("+"), sym("p"), sym("fs")]],
                                    [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("slot")],
                                    0,
                                    [sym("call"), "rt_w2p_xf_leaf_rebase", sym("w"), sym("refs"), sym("nref"), sym("end")]
                                ]
                            ],
                            [sym("set!"), sym("fs"), [sym("+"), sym("fs"), 8]]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("p"),
                        [sym("+"), sym("p"), [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0], 8]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xfer_unpack",
            [[sym("msg"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), sym("msg"), 0],
                [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg")]],
                    [sym("nref"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 40]]
                ],
                [sym("if"), [sym("!="), sym("nref"), 0], [sym("tailcall"), "rt_w2p_xfer_unpack_refs", sym("msg")]],
                [
                    sym("let"),
                    [
                        [sym("root"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 24]],
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 32]]
                    ],
                    [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("i64->val"), sym("root")]]],
                    [
                        sym("let"),
                        [[sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("n")]]],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), sym("dst")],
                            [sym("i64->ptr"), [sym("+"), sym("msg"), 48]],
                            sym("n")
                        ],
                        [sym("call"), "rt_w2p_xf_reloc_range", sym("dst"), sym("n")],
                        [
                            sym("if"),
                            [sym("and"), [sym("<"), sym("root"), 0], [sym("!="), [sym("and"), sym("root"), 7], 0]],
                            [
                                sym("ret"),
                                [sym("i64->val"), [sym("+"), sym("root"), [sym("xor"), sym("dst"), -9223372036854775808]]]
                            ]
                        ],
                        [sym("ret"), [sym("i64->val"), sym("root")]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_xfer_unpack_refs",
            [[sym("msg"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg")]],
                    [sym("root"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 24]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 32]],
                    [sym("nref"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 40]],
                    [sym("refs"), sym("i64"), [sym("+"), [sym("+"), sym("msg"), 48], sym("n")]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("capped"), sym("b1"), [sym("or"), [sym("=="), sym("sb"), 1], [sym("=="), sym("sb"), 2]]],
                    [
                        sym("extra"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("and"), sym("capped"), [sym(">"), sym("nref"), 0]],
                            [sym("call"), "rt_w2p_xf_leaf_sum", sym("refs"), sym("nref")],
                            0
                        ]
                    ],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym(">"), sym("nref"), 0], [sym("not"), sym("capped")]],
                    [sym("call-void"), "rt_w2p_hold_gc_pressure"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("total"), sym("i64"), [sym("+"), sym("n"), sym("extra")]],
                        [
                            sym("dst"),
                            sym("i64"),
                            [sym("if"), [sym("=="), sym("total"), 0], 0, [sym("call"), "rt_alloc", sym("total")]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("n"), 0],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), sym("dst")],
                            [sym("i64->ptr"), [sym("+"), sym("msg"), 48]],
                            sym("n")
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("extra"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w2p_xf_leaf_copy", sym("dst"), sym("n"), sym("refs"), sym("nref")],
                            [
                                sym("set!"),
                                sym("root"),
                                [
                                    sym("call"),
                                    "rt_w2p_xf_leaf_rebase",
                                    sym("root"),
                                    sym("refs"),
                                    sym("nref"),
                                    [sym("+"), sym("dst"), sym("n")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("nref")],
                        [
                            sym("let*"),
                            [
                                [sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("refs")], sym("i"), 8, 0]],
                                [sym("k"), sym("i64"), [sym("and"), sym("e"), 7]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("k"), 1],
                                    [sym("and"), [sym("=="), sym("k"), 3], [sym("not"), sym("capped")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("call"), "rt_w2p_sbin_register", [sym("-"), sym("e"), sym("k")]], 0],
                                    [sym("call-void"), "rt_gc_oom"]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("i64->val"), sym("root")]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_w2p_xf_reloc_range", sym("dst"), sym("n")], 0],
                        [
                            sym("let"),
                            [[sym("p"), sym("i64"), sym("dst")], [sym("end"), sym("i64"), [sym("+"), sym("dst"), sym("n")]]],
                            [
                                sym("while"),
                                [sym("u<"), sym("p"), sym("end")],
                                [
                                    sym("let"),
                                    [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("hdr"), 248], 176],
                                        [
                                            sym("let"),
                                            [[sym("pend"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 16]]],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("!="), sym("pend"), 0], [sym("!="), sym("pend"), 1], [sym("!="), sym("pend"), 2]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("call"), "rt_w1s_fut_weak_reg", sym("p"), sym("pend"), 0], 0],
                                                    [sym("call-void"), "rt_gc_oom"],
                                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 56]], 0, 1]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("p"), [sym("+"), sym("p"), [sym("shr"), sym("hdr"), 8]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("<"), sym("root"), 0], [sym("!="), [sym("and"), sym("root"), 7], 0]],
                        [
                            sym("ret"),
                            [sym("i64->val"), [sym("+"), sym("root"), [sym("xor"), sym("dst"), -9223372036854775808]]]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), sym("root")]]
                ]
            ]
        ]
    ]

# Returns Wave 2 Parallel 5-class transfer block cache and cross-thread pack/unpack routines.
def xa_air_rt_w2p_xfer_routines():
    return xa_air_rt_w2p_concat(
        [
            xa_air_rt_w2p_xfer_part_01(),
            xa_air_rt_w2p_xfer_part_02(),
            xa_air_rt_w2p_xfer_part_03(),
            xa_air_rt_w2p_xfer_fast_value(),
            xa_air_rt_w2p_xfer_part_04(),
            xa_air_rt_w2p_xfer_poa_routines(),
            xa_air_rt_w2p_xfer_part_05(),
            [xa_air_rt_w2p_xfer_pack_opt_form()],
            xa_air_rt_w2p_xfer_part_06(),
            xa_air_rt_w2p_xfer_unpack_routines()
        ]
    )

# Part 1 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_env_get .. rt_w2p_ct_eq (7 routines).
# local
def xa_air_rt_w2p_tcp_part_01():
    return [
        [
            sym("routine"),
            "rt_w2p_env_get",
            [[sym("key_ptr"), sym("i64")], [sym("key_len"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("ep"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("ep"), 0], [sym("ret"), 0, 0]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("ent"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0]]],
                        [sym("if"), [sym("=="), sym("ent"), 0], [sym("ret"), 0, 0]],
                        [
                            sym("let"),
                            [[sym("match"), sym("i64"), 1], [sym("i"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("key_len")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("ce"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ent")], sym("i")]]
                                        ],
                                        [
                                            sym("ck"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("key_ptr")], sym("i")]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("=="), sym("ce"), 0], [sym("!="), sym("ce"), sym("ck")]],
                                        [sym("progn"), [sym("set!"), sym("match"), 0], [sym("break")]]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("match"), 0],
                                [
                                    sym("let"),
                                    [[sym("vptr"), sym("i64"), [sym("+"), sym("ent"), sym("key_len")]], [sym("vlen"), sym("i64"), 0]],
                                    [
                                        sym("while"),
                                        [
                                            sym("!="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("vptr")], sym("vlen")]],
                                            0
                                        ],
                                        [sym("set!"), sym("vlen"), [sym("+"), sym("vlen"), 1]]
                                    ],
                                    [sym("ret"), sym("vptr"), sym("vlen")]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("ep"), [sym("+"), sym("ep"), 8]]
                ],
                [sym("ret"), 0, 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_cookie_get",
            None,
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("vp"), sym("i64")], [sym("vl"), sym("i64")]],
                [sym("call"), "rt_w2p_env_get", [sym("val->i64"), [sym("data"), "rt_d_w2p_env_cookie"]], 18],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("vp"), 0], [sym("<"), sym("vl"), 16], [sym(">"), sym("vl"), 256]],
                    [sym("ret"), 0, 0]
                ],
                [sym("ret"), sym("vp"), sym("vl")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_parse_ipv4",
            [[sym("s_ptr"), sym("i64")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("slen"), 9],
                [
                    sym("let"),
                    [
                        [sym("lc"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w2p_localhost"]]],
                        [sym("eq_p"), sym("i64"), 1],
                        [sym("k"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), 9],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("k")]],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("lc")], sym("k")]]
                            ],
                            [sym("progn"), [sym("set!"), sym("eq_p"), 0], [sym("break")]]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [sym("if"), [sym("!="), sym("eq_p"), 0], [sym("ret"), 16777343]]
                ]
            ],
            [
                sym("let"),
                [
                    [sym("out"), sym("i64"), 0],
                    [sym("shift"), sym("i64"), 0],
                    [sym("pos"), sym("i64"), 0],
                    [sym("oct"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("oct"), 4],
                    [sym("if"), [sym(">="), sym("pos"), sym("slen")], [sym("ret"), -1]],
                    [
                        sym("let"),
                        [
                            [
                                sym("d0"),
                                sym("i64"),
                                [
                                    sym("-"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]],
                                    48
                                ]
                            ]
                        ],
                        [sym("if"), [sym("or"), [sym("<"), sym("d0"), 0], [sym(">"), sym("d0"), 9]], [sym("ret"), -1]],
                        [
                            sym("let"),
                            [[sym("val_o"), sym("i64"), sym("d0")]],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                            [
                                sym("while"),
                                [sym("<"), sym("pos"), sym("slen")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("d"),
                                            sym("i64"),
                                            [
                                                sym("-"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]],
                                                48
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym("or"), [sym("<"), sym("d"), 0], [sym(">"), sym("d"), 9]], [sym("break")]],
                                    [sym("set!"), sym("val_o"), [sym("+"), [sym("*"), sym("val_o"), 10], sym("d")]],
                                    [sym("if"), [sym(">"), sym("val_o"), 255], [sym("ret"), -1]],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                ]
                            ],
                            [sym("set!"), sym("out"), [sym("or"), sym("out"), [sym("shl"), sym("val_o"), sym("shift")]]],
                            [sym("set!"), sym("shift"), [sym("+"), sym("shift"), 8]],
                            [sym("set!"), sym("oct"), [sym("+"), sym("oct"), 1]],
                            [
                                sym("if"),
                                [sym("<"), sym("oct"), 4],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym(">="), sym("pos"), sym("slen")],
                                            [
                                                sym("!="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]],
                                                46
                                            ]
                                        ],
                                        [sym("ret"), -1]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("if"), [sym("!="), sym("pos"), sym("slen")], [sym("ret"), -1]],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_bind_addr",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("vp"), sym("i64")], [sym("vl"), sym("i64")]],
                [sym("call"), "rt_w2p_env_get", [sym("val->i64"), [sym("data"), "rt_d_w2p_env_bind"]], 16],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("vp"), 0], [sym("=="), sym("vl"), 0]],
                    [sym("ret"), 16777343]
                ],
                [
                    sym("let"),
                    [[sym("ip"), sym("i64"), [sym("call"), "rt_w2p_parse_ipv4", sym("vp"), sym("vl")]]],
                    [
                        sym("if"),
                        [sym("<"), sym("ip"), 0],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_bind"]]
                    ],
                    [sym("ret"), sym("ip")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_hmac_sha256_raw",
            [
                [sym("k_ptr"), sym("i64")],
                [sym("k_len"), sym("i64")],
                [sym("m_ptr"), sym("i64")],
                [sym("m_len"), sym("i64")],
                [sym("out32"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_hmac_sha256_raw",
                sym("k_ptr"),
                sym("k_len"),
                sym("m_ptr"),
                sym("m_len"),
                sym("out32")
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_mac",
            [
                [sym("lbl8_ptr"), sym("i64")],
                [sym("n1_ptr"), sym("i64")],
                [sym("n2_ptr"), sym("i64")],
                [sym("out32"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]],
                [sym("call"), "rt_w2p_cookie_get"],
                [sym("if"), [sym("=="), sym("ck_p"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("buf"), sym("ptr"), [sym("alloca"), 72]]],
                    [sym("memcpy"), sym("buf"), [sym("i64->ptr"), sym("lbl8_ptr")], 8],
                    [sym("memcpy"), [sym("ptr+"), sym("buf"), 8], [sym("i64->ptr"), sym("n1_ptr")], 32],
                    [sym("memcpy"), [sym("ptr+"), sym("buf"), 40], [sym("i64->ptr"), sym("n2_ptr")], 32],
                    [
                        sym("call-void"),
                        "rt_w2p_hmac_sha256_raw",
                        sym("ck_p"),
                        sym("ck_l"),
                        [sym("ptr->i64"), sym("buf")],
                        72,
                        sym("out32")
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_ct_eq",
            [[sym("a"), sym("i64")], [sym("b"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("acc"), sym("i64"), 0], [sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("set!"),
                        sym("acc"),
                        [
                            sym("or"),
                            sym("acc"),
                            [
                                sym("xor"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("a")], sym("i")]],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("b")], sym("i")]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), [sym("if"), [sym("=="), sym("acc"), 0], 1, 0]]
            ]
        ]
    ]

# Part 2 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_hs_reg .. rt_w2p_cpend_claim (3 routines).
# local
def xa_air_rt_w2p_tcp_part_02():
    return [
        [
            sym("routine"),
            "rt_w2p_hs_reg",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("slots"), sym("i64"), [sym("sym-addr"), "rt_hs_slots"]],
                    [sym("v"), sym("i64"), [sym("+"), sym("fd"), 1]],
                    [sym("e_bit"), sym("i64"), [sym("shl"), 1, 40]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 32],
                            [
                                sym("let"),
                                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3]]]]],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0], 0],
                                    [
                                        sym("let-mv"),
                                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                        [sym("cas"), sym("i64"), sym("sp"), 0, 0, sym("v")],
                                        [sym("if"), sym("ok"), [sym("ret"), 1]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("start"),
                                sym("i64"),
                                [
                                    sym("and"),
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hs_next"]], 0, 1],
                                    31
                                ]
                            ],
                            [sym("d"), sym("i64"), 0],
                            [sym("ev_done"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("d"), 32],
                            [
                                sym("let*"),
                                [
                                    [sym("idx"), sym("i64"), [sym("and"), [sym("+"), sym("start"), sym("d")], 31]],
                                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("slots"), [sym("shl"), sym("idx"), 3]]]],
                                    [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("cur"), 0], [sym("u<"), sym("cur"), sym("e_bit")]],
                                    [
                                        sym("let-mv"),
                                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                        [sym("cas"), sym("i64"), sym("sp"), 0, sym("cur"), [sym("or"), sym("cur"), sym("e_bit")]],
                                        [
                                            sym("if"),
                                            sym("ok"),
                                            [
                                                sym("progn"),
                                                [sym("sys-void"), sym("shutdown"), [sym("-"), sym("cur"), 1], 2],
                                                [sym("store-rel"), sym("i64"), sym("sp"), 0, [sym("or"), sym("cur"), [sym("shl"), 1, 41]]],
                                                [
                                                    sym("let"),
                                                    [[sym("wt"), sym("i64"), 0]],
                                                    [
                                                        sym("while"),
                                                        [
                                                            sym("and"),
                                                            [sym("<"), sym("wt"), 100000],
                                                            [sym("!="), [sym("load-acq"), sym("i64"), sym("sp"), 0], 0]
                                                        ],
                                                        [sym("sys-void"), sym("sched_yield")],
                                                        [sym("set!"), sym("wt"), [sym("+"), sym("wt"), 1]]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0], 0],
                                                    [
                                                        sym("let-mv"),
                                                        [[sym("o2"), sym("i64")], [sym("ok2"), sym("b1")]],
                                                        [sym("cas"), sym("i64"), sym("sp"), 0, 0, sym("v")],
                                                        [sym("if"), sym("ok2"), [sym("ret"), 1]]
                                                    ]
                                                ],
                                                [sym("set!"), sym("ev_done"), 1],
                                                [sym("break")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("d"), [sym("+"), sym("d"), 1]]
                        ],
                        [sym("if"), [sym("=="), sym("ev_done"), 0], [sym("ret"), 0]]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_hs_rel",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("slots"), sym("i64"), [sym("sym-addr"), "rt_hs_slots"]],
                    [sym("v"), sym("i64"), [sym("+"), sym("fd"), 1]],
                    [sym("e_bit"), sym("i64"), [sym("shl"), 1, 40]],
                    [sym("d_bit"), sym("i64"), [sym("shl"), 1, 41]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 32],
                    [
                        sym("let*"),
                        [
                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3]]]],
                            [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("cur"), sym("v")],
                                [sym("=="), sym("cur"), [sym("or"), sym("v"), sym("e_bit")]],
                                [sym("=="), sym("cur"), [sym("or"), sym("v"), sym("d_bit")]]
                            ],
                            [
                                sym("while"),
                                [sym("=="), 1, 1],
                                [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), sym("sp"), 0]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("cur"), sym("v")],
                                    [
                                        sym("let-mv"),
                                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                        [sym("cas"), sym("i64"), sym("sp"), 0, sym("v"), 0],
                                        [sym("if"), sym("ok"), [sym("ret"), 1]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("cur"), sym("e_bit")], 0],
                                    [sym("progn"), [sym("sys-void"), sym("sched_yield")], [sym("continue")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("cur"), sym("d_bit")], 0],
                                    [sym("progn"), [sym("store-rel"), sym("i64"), sym("sp"), 0, 0], [sym("ret"), 0]]
                                ],
                                [sym("ret"), 0]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_cpend_claim",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tbl"), sym("i64"), [sym("sym-addr"), "rt_conn_pend"]],
                    [
                        sym("s0"),
                        sym("i64"),
                        [
                            sym("and"),
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cpend_next"]], 0, 1],
                            255
                        ]
                    ],
                    [sym("idx"), sym("i64"), [sym("if"), [sym("=="), sym("s0"), 0], 1, sym("s0")]],
                    [sym("d"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("d"), 255],
                    [
                        sym("let*"),
                        [
                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 3]]]],
                            [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), [sym("shr"), sym("cur"), 62], 1], 0],
                            [
                                sym("let*"),
                                [
                                    [sym("ng"), sym("i64"), [sym("and"), [sym("+"), [sym("shr"), sym("cur"), 48], 1], 8191]],
                                    [sym("nv"), sym("i64"), [sym("or"), [sym("shl"), sym("ng"), 48], [sym("shl"), 1, 62]]]
                                ],
                                [
                                    sym("let-mv"),
                                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                    [sym("cas"), sym("i64"), sym("sp"), 0, sym("cur"), sym("nv")],
                                    [sym("if"), sym("ok"), [sym("ret"), [sym("or"), [sym("shl"), sym("ng"), 8], sym("idx")]]]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1]],
                    [sym("if"), [sym(">="), sym("idx"), 256], [sym("set!"), sym("idx"), 1]],
                    [sym("set!"), sym("d"), [sym("+"), sym("d"), 1]]
                ],
                [sym("ret"), 0]
            ]
        ]
    ]

# Part 3 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_read_exact .. rt_w2p_tcp_lock_until (3 routines).
# local
def xa_air_rt_w2p_tcp_part_03():
    return [
        [
            sym("routine"),
            "rt_w2p_read_exact",
            [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("off"), sym("i64"), 0],
                    [sym("pfd"), sym("ptr"), [sym("alloca"), 8]],
                    [sym("ts"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("apfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                    [sym("ats"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("off"), sym("n")],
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
                                [sym("ret"), 0]
                            ],
                            [sym("store"), sym("i32"), sym("pfd"), 0, [sym("trunc"), sym("i32"), sym("fd")]],
                            [sym("store"), sym("i16"), sym("pfd"), 4, [sym("trunc"), sym("i16"), 1]],
                            [sym("store"), sym("i16"), sym("pfd"), 6, [sym("trunc"), sym("i16"), 0]],
                            [sym("store"), sym("i64"), sym("ts"), 0, 0],
                            [sym("store"), sym("i64"), sym("ts"), 8, 100000000],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("prc"),
                                        sym("i64"),
                                        [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1, [sym("ptr->i64"), sym("ts")], 0, 8]
                                    ]
                                ],
                                [sym("if"), [sym("or"), [sym("=="), sym("prc"), 0], [sym("=="), sym("prc"), -4]], [sym("continue")]]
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
                                [sym("ret"), 0]
                            ],
                            [sym("store"), sym("i32"), sym("pfd"), 0, [sym("trunc"), sym("i32"), sym("fd")]],
                            [sym("store"), sym("i16"), sym("pfd"), 4, [sym("trunc"), sym("i16"), 1]],
                            [sym("store"), sym("i16"), sym("pfd"), 6, [sym("trunc"), sym("i16"), 0]],
                            [sym("store"), sym("i64"), sym("ts"), 0, 0],
                            [sym("store"), sym("i64"), sym("ts"), 8, 100000000],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("prc"),
                                        sym("i64"),
                                        [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1, [sym("ptr->i64"), sym("ts")], 0, 8]
                                    ]
                                ],
                                [sym("if"), [sym("or"), [sym("=="), sym("prc"), 0], [sym("=="), sym("prc"), -4]], [sym("continue")]]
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
                                [sym("ret"), 0]
                            ],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("apfd")], 0, [sym("trunc"), sym("i32"), sym("fd")]],
                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("apfd")], 4, [sym("trunc"), sym("i16"), 1]],
                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("apfd")], 6, [sym("trunc"), sym("i16"), 0]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ats")], 0, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ats")], 8, 100000000],
                            [
                                sym("let"),
                                [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("apfd"), 1, sym("ats"), 0, 8]]],
                                [sym("if"), [sym("or"), [sym("=="), sym("prc"), 0], [sym("=="), sym("prc"), -4]], [sym("continue")]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sys"),
                                    sym("read"),
                                    sym("fd"),
                                    [sym("+"), sym("buf"), sym("off")],
                                    [sym("-"), sym("n"), sym("off")]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [sym("if"), [sym("<="), sym("rc"), 0], [sym("ret"), 0]],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_tcp_write_until",
            [
                [sym("fd"), sym("i64")],
                [sym("buf"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("dl_ns"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("off"), sym("i64"), 0],
                    [sym("pfd"), sym("ptr"), [sym("alloca"), 8]],
                    [sym("ts"), sym("ptr"), [sym("alloca"), 16]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("off"), sym("cnt")],
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sys"),
                                    sym("sendto"),
                                    sym("fd"),
                                    [sym("+"), sym("buf"), sym("off")],
                                    [sym("-"), sym("cnt"), sym("off")],
                                    16448,
                                    0,
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("rc"), 0],
                            [sym("progn"), [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]], [sym("continue")]]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [sym("if"), [sym("!="), sym("rc"), -11], [sym("ret"), -1]],
                        [
                            sym("let"),
                            [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("dl_ns")]],
                                [sym("ret"), -1]
                            ],
                            [
                                sym("let"),
                                [[sym("rem"), sym("i64"), [sym("-"), sym("dl_ns"), sym("now")]]],
                                [sym("store"), sym("i64"), sym("ts"), 0, [sym("udiv"), sym("rem"), 1000000000]],
                                [sym("store"), sym("i64"), sym("ts"), 8, [sym("urem"), sym("rem"), 1000000000]],
                                [sym("store"), sym("i32"), sym("pfd"), 0, [sym("trunc"), sym("i32"), sym("fd")]],
                                [sym("store"), sym("i16"), sym("pfd"), 4, [sym("trunc"), sym("i16"), 4]],
                                [sym("store"), sym("i16"), sym("pfd"), 6, [sym("trunc"), sym("i16"), 0]],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("prc"),
                                            sym("i64"),
                                            [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1, [sym("ptr->i64"), sym("ts")], 0, 8]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("prc"), -4], [sym("continue")]],
                                    [sym("if"), [sym("<="), sym("prc"), 0], [sym("ret"), -1]],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("rev"),
                                                sym("i64"),
                                                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("pfd"), 6]], 65535]
                                            ]
                                        ],
                                        [sym("if"), [sym("!="), [sym("and"), sym("rev"), 56], 0], [sym("ret"), -1]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_tcp_lock_until",
            [[sym("lock_ptr"), sym("i64")], [sym("dl_ns"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lp"), sym("ptr"), [sym("i64->ptr"), sym("lock_ptr")]],
                    [sym("ts"), sym("ptr"), [sym("alloca"), 16]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("if"),
                        [sym("=="), [sym("load-acq"), sym("i64"), sym("lp"), 0], 0],
                        [
                            sym("let-mv"),
                            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), sym("lp"), 0, 0, 1],
                            [sym("if"), sym("ok"), [sym("ret"), 0]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("dl_ns")]],
                            [sym("ret"), -1]
                        ],
                        [sym("store"), sym("i64"), sym("ts"), 0, 0],
                        [sym("store"), sym("i64"), sym("ts"), 8, 100000],
                        [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0]
                    ]
                ],
                [sym("ret"), -1]
            ]
        ]
    ]

# Part 4 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_nsec_server_hs .. rt_w2p_peer_lookup (3 routines).
# local
def xa_air_rt_w2p_tcp_part_04():
    return [
        [
            sym("routine"),
            "rt_w2p_nsec_server_hs",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tv"), sym("ptr"), [sym("alloca"), 16]]],
                [sym("store"), sym("i64"), sym("tv"), 0, 5],
                [sym("store"), sym("i64"), sym("tv"), 8, 0],
                [
                    sym("if"),
                    [sym("<"), [sym("sys"), sym("setsockopt"), sym("fd"), 1, 20, [sym("ptr->i64"), sym("tv")], 16], 0],
                    [sym("ret"), 0]
                ],
                [
                    sym("let-mv"),
                    [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]],
                    [sym("call"), "rt_w2p_cookie_get"],
                    [sym("if"), [sym("=="), sym("ck_p"), 0], [sym("ret"), 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("sbuf"), sym("ptr"), [sym("alloca"), 40]],
                        [sym("ns_p"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("sbuf")], 8]],
                        [sym("cbuf"), sym("ptr"), [sym("alloca"), 64]],
                        [sym("nc_p"), sym("i64"), [sym("ptr->i64"), sym("cbuf")]],
                        [sym("cmac_p"), sym("i64"), [sym("+"), sym("nc_p"), 32]],
                        [sym("exp_p"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                        [sym("smac_p"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]]
                    ],
                    [
                        sym("memcpy"),
                        sym("sbuf"),
                        [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_magic"]]],
                        8
                    ],
                    [sym("if"), [sym("!="), [sym("sys"), sym("getrandom"), sym("ns_p"), 32, 0], 32], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [[sym("wn1"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                        [sym("if"), [sym("<"), sym("wn1"), 0], [sym("ret"), 0]],
                        [
                            sym("if"),
                            [
                                sym("<"),
                                [
                                    sym("call"),
                                    "rt_w2p_tcp_write_until",
                                    sym("fd"),
                                    [sym("ptr->i64"), sym("sbuf")],
                                    40,
                                    [sym("+"), sym("wn1"), 5000000000]
                                ],
                                0
                            ],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("rrc"), sym("i64"), -4]],
                        [
                            sym("while"),
                            [sym("=="), sym("rrc"), -4],
                            [sym("set!"), sym("rrc"), [sym("sys"), sym("recvfrom"), sym("fd"), sym("nc_p"), 64, 256, 0, 0]]
                        ],
                        [sym("if"), [sym("!="), sym("rrc"), 64], [sym("ret"), 0]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                "rt_w2p_mac",
                                [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_lbl_c"]],
                                sym("ns_p"),
                                sym("nc_p"),
                                sym("exp_p")
                            ],
                            0
                        ],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_w2p_ct_eq", sym("exp_p"), sym("cmac_p"), 32], 0],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                "rt_w2p_mac",
                                [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_lbl_s"]],
                                sym("nc_p"),
                                sym("ns_p"),
                                sym("smac_p")
                            ],
                            0
                        ],
                        [sym("ret"), 0]
                    ],
                    [sym("if"), [sym("=="), [sym("call"), "rt_w2p_hs_rel", sym("fd")], 0], [sym("ret"), 0]],
                    [
                        sym("let*"),
                        [
                            [sym("cnt_p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_tcp_conn_cnt"]]],
                            [sym("prev"), sym("i64"), [sym("xadd"), sym("i64"), sym("cnt_p"), 0, 1]]
                        ],
                        [
                            sym("if"),
                            [sym("u>="), sym("prev"), 128],
                            [
                                sym("progn"),
                                [sym("xadd"), sym("i64"), sym("cnt_p"), 0, -1],
                                [
                                    sym("let"),
                                    [[sym("wn_c"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("wn_c"), 0],
                                        [
                                            sym("call"),
                                            "rt_w2p_tcp_write_until",
                                            sym("fd"),
                                            [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_magic"]],
                                            8,
                                            [sym("+"), sym("wn_c"), 5000000000]
                                        ]
                                    ]
                                ],
                                [sym("ret"), 0]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("wn2"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("wn2"), 0],
                                    [
                                        sym("<"),
                                        [
                                            sym("call"),
                                            "rt_w2p_tcp_write_until",
                                            sym("fd"),
                                            sym("smac_p"),
                                            32,
                                            [sym("+"), sym("wn2"), 5000000000]
                                        ],
                                        0
                                    ]
                                ],
                                [sym("progn"), [sym("xadd"), sym("i64"), sym("cnt_p"), 0, -1], [sym("ret"), 0]]
                            ]
                        ],
                        [sym("store"), sym("i64"), sym("tv"), 0, 30],
                        [sym("store"), sym("i64"), sym("tv"), 8, 0],
                        [
                            sym("if"),
                            [sym("<"), [sym("sys"), sym("setsockopt"), sym("fd"), 1, 20, [sym("ptr->i64"), sym("tv")], 16], 0],
                            [sym("progn"), [sym("xadd"), sym("i64"), sym("cnt_p"), 0, -1], [sym("ret"), 0]]
                        ],
                        [sym("ret"), 1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_nsec_client_hs",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tv"), sym("ptr"), [sym("alloca"), 16]]],
                [sym("store"), sym("i64"), sym("tv"), 0, 5],
                [sym("store"), sym("i64"), sym("tv"), 8, 0],
                [
                    sym("if"),
                    [sym("<"), [sym("sys"), sym("setsockopt"), sym("fd"), 1, 20, [sym("ptr->i64"), sym("tv")], 16], 0],
                    [sym("ret"), 0]
                ],
                [
                    sym("let-mv"),
                    [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]],
                    [sym("call"), "rt_w2p_cookie_get"],
                    [sym("if"), [sym("=="), sym("ck_p"), 0], [sym("ret"), 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("sbuf"), sym("ptr"), [sym("alloca"), 40]],
                        [sym("ns_p"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("sbuf")], 8]],
                        [sym("cbuf"), sym("ptr"), [sym("alloca"), 64]],
                        [sym("nc_p"), sym("i64"), [sym("ptr->i64"), sym("cbuf")]],
                        [sym("cmac_p"), sym("i64"), [sym("+"), sym("nc_p"), 32]],
                        [sym("smac_rx"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                        [sym("smac_exp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]]
                    ],
                    [
                        sym("let"),
                        [[sym("r1"), sym("i64"), -4]],
                        [
                            sym("while"),
                            [sym("=="), sym("r1"), -4],
                            [
                                sym("set!"),
                                sym("r1"),
                                [sym("sys"), sym("recvfrom"), sym("fd"), [sym("ptr->i64"), sym("sbuf")], 40, 256, 0, 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("r1"), 40],
                            [
                                sym("progn"),
                                [sym("if"), [sym("=="), sym("r1"), 0], [sym("ret"), 2]],
                                [sym("if"), [sym(">"), sym("r1"), 0], [sym("ret"), 4]],
                                [sym("if"), [sym("=="), sym("r1"), -11], [sym("ret"), 3]],
                                [sym("ret"), 5]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), sym("sbuf"), 0],
                            [
                                sym("load"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_magic"]]],
                                0
                            ]
                        ],
                        [sym("ret"), 0]
                    ],
                    [sym("if"), [sym("!="), [sym("sys"), sym("getrandom"), sym("nc_p"), 32, 0], 32], [sym("ret"), 0]],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                "rt_w2p_mac",
                                [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_lbl_c"]],
                                sym("ns_p"),
                                sym("nc_p"),
                                sym("cmac_p")
                            ],
                            0
                        ],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("wn3"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                        [sym("if"), [sym("<"), sym("wn3"), 0], [sym("ret"), 0]],
                        [
                            sym("if"),
                            [
                                sym("<"),
                                [
                                    sym("call"),
                                    "rt_w2p_tcp_write_until",
                                    sym("fd"),
                                    sym("nc_p"),
                                    64,
                                    [sym("+"), sym("wn3"), 5000000000]
                                ],
                                0
                            ],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("r2"), sym("i64"), -4]],
                        [
                            sym("while"),
                            [sym("=="), sym("r2"), -4],
                            [sym("set!"), sym("r2"), [sym("sys"), sym("recvfrom"), sym("fd"), sym("smac_rx"), 32, 256, 0, 0]]
                        ],
                        [sym("if"), [sym("!="), sym("r2"), 32], [sym("ret"), [sym("if"), [sym(">"), sym("r2"), 0], 2, 0]]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                "rt_w2p_mac",
                                [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_lbl_s"]],
                                sym("nc_p"),
                                sym("ns_p"),
                                sym("smac_exp")
                            ],
                            0
                        ],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_w2p_ct_eq", sym("smac_exp"), sym("smac_rx"), 32], 0],
                        [sym("ret"), 0]
                    ],
                    [sym("store"), sym("i64"), sym("tv"), 0, 0],
                    [sym("store"), sym("i64"), sym("tv"), 8, 0],
                    [
                        sym("if"),
                        [sym("<"), [sym("sys"), sym("setsockopt"), sym("fd"), 1, 20, [sym("ptr->i64"), sym("tv")], 16], 0],
                        [sym("ret"), 0]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_peer_lookup",
            [[sym("nid"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("plk"), sym("i64"), [sym("sym-addr"), "rt_peer_lock"]],
                    [sym("bkt"), sym("i64"), [sym("and"), sym("nid"), 255]],
                    [sym("bkts"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_peer_buckets"]]]
                ],
                [sym("call-void"), "rt_spin_lock", sym("plk")],
                [
                    sym("let"),
                    [[sym("cur"), sym("i64"), [sym("loadx"), sym("i64"), sym("bkts"), sym("bkt"), 8, 0]]],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("nid")],
                            [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("plk")], [sym("ret"), sym("cur")]]
                        ],
                        [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24]]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("plk")],
                    [sym("ret"), 0]
                ]
            ]
        ]
    ]

# Part 5 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_validate_wire (1 routine).
# local
def xa_air_rt_w2p_tcp_part_05():
    return [
        [
            sym("routine"),
            "rt_w2p_validate_wire",
            [
                [sym("cur"), sym("i64")],
                [sym("end"), sym("i64")],
                [sym("depth"), sym("i64")],
                [sym("sym_bgt_ptr"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("or"), [sym(">="), sym("depth"), 256], [sym("u>="), sym("cur"), sym("end")]],
                [sym("ret"), 0]
            ],
            [
                sym("let*"),
                [
                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("sym_bgt_ptr")]],
                    [sym("nb"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("bp"), 8], 1]]
                ],
                [sym("if"), [sym("<"), sym("nb"), 0], [sym("ret"), 0]],
                [sym("store"), sym("i64"), sym("bp"), 8, sym("nb")]
            ],
            [
                sym("let"),
                [
                    [
                        sym("op"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cur")], 0]]
                    ]
                ],
                [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1]],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 1],
                    [
                        sym("progn"),
                        [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 8], sym("end")], [sym("ret"), 0]],
                        [
                            sym("let"),
                            [[sym("xv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                            [sym("if"), [sym("!="), [sym("sar"), [sym("shl"), sym("xv"), 3], 3], sym("xv")], [sym("ret"), 0]],
                            [sym("ret"), [sym("+"), sym("cur"), 8]]
                        ]
                    ]
                ],
                [sym("if"), [sym("=="), sym("op"), 0], [sym("ret"), sym("cur")]],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 5],
                    [
                        sym("let"),
                        [
                            [sym("c"), sym("i64"), sym("cur")],
                            [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("sym_bgt_ptr")]],
                            [sym("d1"), sym("i64"), [sym("+"), sym("depth"), 1]]
                        ],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let"),
                                [[sym("handled"), sym("i64"), 0]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("<"), sym("d1"), 256], [sym("u<"), sym("c"), sym("end")]],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("eop"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("c")], 0]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("eop"), 0],
                                            [
                                                sym("let"),
                                                [[sym("nb1"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("bp"), 8], 1]]],
                                                [sym("if"), [sym("<"), sym("nb1"), 0], [sym("ret"), 0]],
                                                [sym("store"), sym("i64"), sym("bp"), 8, sym("nb1")],
                                                [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]],
                                                [sym("set!"), sym("handled"), 1]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("=="), sym("eop"), 1], [sym("u<="), [sym("+"), sym("c"), 9], sym("end")]],
                                                [
                                                    sym("let"),
                                                    [
                                                        [sym("nb1"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("bp"), 8], 1]],
                                                        [sym("xv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 1]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("or"),
                                                            [sym("<"), sym("nb1"), 0],
                                                            [sym("!="), [sym("sar"), [sym("shl"), sym("xv"), 3], 3], sym("xv")]
                                                        ],
                                                        [sym("ret"), 0]
                                                    ],
                                                    [sym("store"), sym("i64"), sym("bp"), 8, sym("nb1")],
                                                    [sym("set!"), sym("c"), [sym("+"), sym("c"), 9]],
                                                    [sym("set!"), sym("handled"), 1]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("handled"), 0],
                                    [
                                        sym("set!"),
                                        sym("c"),
                                        [sym("call"), "rt_w2p_validate_wire", sym("c"), sym("end"), sym("d1"), sym("sym_bgt_ptr")]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("c"), 0], [sym("u>="), sym("c"), sym("end")]],
                                [sym("ret"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("c")], 0]], 5],
                                [
                                    sym("let"),
                                    [[sym("nb2"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("bp"), 8], 1]]],
                                    [sym("if"), [sym("<"), sym("nb2"), 0], [sym("ret"), 0]],
                                    [sym("store"), sym("i64"), sym("bp"), 8, sym("nb2")],
                                    [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("<"), sym("d1"), 256],
                                        [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("c")], 0]], 0]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("nb3"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("bp"), 8], 1]]],
                                        [sym("if"), [sym("<"), sym("nb3"), 0], [sym("ret"), 0]],
                                        [sym("store"), sym("i64"), sym("bp"), 8, sym("nb3")],
                                        [sym("ret"), [sym("+"), sym("c"), 1]]
                                    ],
                                    [
                                        sym("ret"),
                                        [sym("call"), "rt_w2p_validate_wire", sym("c"), sym("end"), sym("d1"), sym("sym_bgt_ptr")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("op"), 3], [sym("=="), sym("op"), 22]],
                    [
                        sym("progn"),
                        [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 4], sym("end")], [sym("ret"), 0]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("n"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0]]
                                ],
                                [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4]]
                            ],
                            [
                                sym("ret"),
                                [
                                    sym("if"),
                                    [sym("u>"), sym("n"), [sym("-"), sym("end"), sym("p0")]],
                                    0,
                                    [sym("+"), sym("p0"), sym("n")]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 4],
                    [
                        sym("progn"),
                        [
                            sym("let"),
                            [[sym("bgt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sym_bgt_ptr")], 0]]],
                            [sym("if"), [sym("<="), sym("bgt"), 0], [sym("ret"), 0]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sym_bgt_ptr")], 0, [sym("-"), sym("bgt"), 1]]
                        ],
                        [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 4], sym("end")], [sym("ret"), 0]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("n"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0]]
                                ],
                                [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("u>"), sym("n"), 4096], [sym("u>"), sym("n"), [sym("-"), sym("end"), sym("p0")]]],
                                [sym("ret"), 0]
                            ],
                            [sym("ret"), [sym("+"), sym("p0"), sym("n")]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("op"), 6], [sym("=="), sym("op"), 7]],
                    [
                        sym("progn"),
                        [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 4], sym("end")], [sym("ret"), 0]],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("cnt0"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0]]
                                ],
                                [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4]],
                                [sym("rem"), sym("i64"), [sym("-"), sym("end"), sym("p0")]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("op"), 7],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("mb"),
                                            sym("i64"),
                                            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sym_bgt_ptr")], 16], sym("cnt0")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<"), sym("mb"), 0], [sym("u>"), sym("cnt0"), [sym("shr"), sym("rem"), 1]]],
                                        [sym("ret"), 0]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sym_bgt_ptr")], 16, sym("mb")],
                                    [sym("set!"), sym("cnt0"), [sym("shl"), sym("cnt0"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u>"), sym("cnt0"), sym("rem")],
                                        [sym("u>"), sym("cnt0"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sym_bgt_ptr")], 8]]
                                    ],
                                    [sym("ret"), 0]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("c"), sym("i64"), sym("p0")], [sym("i"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("cnt0")],
                                    [
                                        sym("set!"),
                                        sym("c"),
                                        [
                                            sym("call"),
                                            "rt_w2p_validate_wire",
                                            sym("c"),
                                            sym("end"),
                                            [sym("+"), sym("depth"), 1],
                                            sym("sym_bgt_ptr")
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("c"), 0], [sym("ret"), 0]],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [sym("ret"), sym("c")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("op"), 8], [sym("=="), sym("op"), 11]],
                    [
                        sym("ret"),
                        [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 8], sym("end")], 0, [sym("+"), sym("cur"), 8]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 2],
                    [
                        sym("progn"),
                        [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 12], sym("end")], [sym("ret"), 0]],
                        [
                            sym("let*"),
                            [
                                [sym("sg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                                [
                                    sym("nl"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 8]]
                                ],
                                [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 12]],
                                [sym("lb"), sym("i64"), [sym("shl"), sym("nl"), 2]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("and"), [sym("!="), sym("sg"), 1], [sym("!="), sym("sg"), -1]],
                                    [sym("=="), sym("nl"), 0],
                                    [sym("u>"), sym("nl"), 65536],
                                    [sym("u>"), sym("lb"), [sym("-"), sym("end"), sym("p0")]]
                                ],
                                [sym("ret"), 0]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("p0")], [sym("-"), sym("nl"), 1], 4, 0],
                                    0
                                ],
                                [sym("ret"), 0]
                            ],
                            [sym("ret"), [sym("+"), sym("p0"), sym("lb")]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("op"), 12],
                        [sym("=="), sym("op"), 21],
                        [sym("=="), sym("op"), 15],
                        [sym("=="), sym("op"), 16],
                        [sym("=="), sym("op"), 17],
                        [sym("=="), sym("op"), 18]
                    ],
                    [
                        sym("progn"),
                        [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 4], sym("end")], [sym("ret"), 0]],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("cnt"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0]]
                                ],
                                [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4]],
                                [
                                    sym("eb"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("=="), sym("op"), 12], [sym("=="), sym("op"), 21]],
                                        8,
                                        [sym("if"), [sym("or"), [sym("=="), sym("op"), 16], [sym("=="), sym("op"), 17]], 4, 1]
                                    ]
                                ],
                                [
                                    sym("maxc"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("=="), sym("op"), 12], [sym("=="), sym("op"), 21]],
                                        33554430,
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("=="), sym("op"), 16], [sym("=="), sym("op"), 17]],
                                            134217724,
                                            [sym("if"), [sym("=="), sym("op"), 15], 67108864, 268435456]
                                        ]
                                    ]
                                ],
                                [sym("db"), sym("i64"), [sym("*"), sym("cnt"), sym("eb")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("u>"), sym("cnt"), sym("maxc")],
                                    [sym("u>"), sym("db"), [sym("-"), sym("end"), sym("p0")]]
                                ],
                                [sym("ret"), 0]
                            ],
                            [sym("ret"), [sym("+"), sym("p0"), sym("db")]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("op"), 13], [sym("=="), sym("op"), 14]],
                    [
                        sym("progn"),
                        [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 4], sym("end")], [sym("ret"), 0]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nf"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0]]
                                ]
                            ],
                            [sym("if"), [sym("u>"), sym("nf"), 33554432], [sym("ret"), 0]],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("c"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_w2p_validate_wire",
                                            [sym("+"), sym("cur"), 4],
                                            sym("end"),
                                            [sym("+"), sym("depth"), 1],
                                            sym("sym_bgt_ptr")
                                        ]
                                    ],
                                    [sym("db"), sym("i64"), [sym("shl"), sym("nf"), 3]]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("c"), 0], [sym("u>"), sym("db"), [sym("-"), sym("end"), sym("c")]]],
                                    [sym("ret"), 0]
                                ],
                                [sym("ret"), [sym("+"), sym("c"), sym("db")]]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ]
    ]

# Part 6 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_tcl_reserve (1 routine).
# local
def xa_air_rt_w2p_tcp_part_06():
    return [
        [
            sym("routine"),
            "rt_w2p_tcl_reserve",
            [[sym("fd"), sym("i64")], [sym("tok"), sym("i64")], [sym("plen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("raw_ab"), sym("i64"), [sym("and"), [sym("+"), sym("plen"), 4119], -4096]],
                    [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]],
                    [
                        sym("ab"),
                        sym("i64"),
                        [sym("if"), [sym("<="), sym("raw_ab"), sym("nsz")], sym("nsz"), sym("raw_ab")]
                    ],
                    [sym("idx"), sym("i64"), [sym("and"), sym("tok"), 255]],
                    [sym("gen"), sym("i64"), [sym("shr"), sym("tok"), 8]],
                    [
                        sym("cslot"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_conn_pend"], [sym("shl"), sym("idx"), 3]]]
                    ],
                    [sym("gptr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_remote_pend"]]],
                    [sym("bms"), sym("i64"), 1],
                    [sym("waited"), sym("i64"), 0],
                    [sym("t0"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]],
                    [sym("pfd"), sym("ptr"), [sym("alloca"), 8]],
                    [sym("ts"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("avail"), sym("ptr"), [sym("alloca"), 8]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("c_ok"), sym("i64"), 0], [sym("after_c"), sym("i64"), 0]],
                        [
                            sym("if"),
                            [sym("=="), sym("idx"), 0],
                            [sym("set!"), sym("c_ok"), 1],
                            [
                                sym("while"),
                                [sym("=="), 1, 1],
                                [
                                    sym("let*"),
                                    [
                                        [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cslot"), 0]],
                                        [sym("cgen"), sym("i64"), [sym("and"), [sym("shr"), sym("cur"), 48], 8191]],
                                        [sym("cnt"), sym("i64"), [sym("and"), sym("cur"), 1099511627775]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("cgen"), sym("gen")],
                                        [sym("progn"), [sym("set!"), sym("c_ok"), 1], [sym("break")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("cnt"), 0], [sym("u>"), [sym("+"), sym("cnt"), sym("ab")], 16777216]],
                                        [sym("break")]
                                    ],
                                    [
                                        sym("let-mv"),
                                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                        [sym("cas"), sym("i64"), sym("cslot"), 0, sym("cur"), [sym("+"), sym("cur"), sym("ab")]],
                                        [
                                            sym("if"),
                                            sym("ok"),
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("c_ok"), 1],
                                                [sym("set!"), sym("after_c"), [sym("+"), sym("cnt"), sym("ab")]],
                                                [sym("break")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("c_ok"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("gp"), sym("i64"), [sym("xadd"), sym("i64"), sym("gptr"), 0, sym("ab")]],
                                    [sym("gtot"), sym("i64"), [sym("+"), sym("gp"), sym("ab")]],
                                    [
                                        sym("cap"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("!="), sym("idx"), 0], [sym("u<="), sym("after_c"), 262144]],
                                            301989888,
                                            268435456
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("u<="), sym("gtot"), sym("cap")], [sym("ret"), 1]],
                                [sym("xadd"), sym("i64"), sym("gptr"), 0, [sym("-"), 0, sym("ab")]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("idx"), 0],
                                    [
                                        sym("while"),
                                        [sym("=="), 1, 1],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cslot"), 0]],
                                                [sym("cgen"), sym("i64"), [sym("and"), [sym("shr"), sym("cur"), 48], 8191]],
                                                [sym("cnt"), sym("i64"), [sym("and"), sym("cur"), 1099511627775]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("or"), [sym("!="), sym("cgen"), sym("gen")], [sym("u<"), sym("cnt"), sym("ab")]],
                                                [sym("break")]
                                            ],
                                            [
                                                sym("let-mv"),
                                                [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                                [sym("cas"), sym("i64"), sym("cslot"), 0, sym("cur"), [sym("-"), sym("cur"), sym("ab")]],
                                                [sym("if"), sym("ok"), [sym("break")]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                            [
                                sym("if"),
                                [sym("and"), [sym(">="), sym("t0"), 0], [sym(">="), sym("now"), 0]],
                                [sym("if"), [sym(">="), [sym("-"), sym("now"), sym("t0")], 30000000000], [sym("ret"), 0]],
                                [sym("if"), [sym(">="), sym("waited"), 30000], [sym("ret"), 0]]
                            ]
                        ],
                        [sym("store"), sym("i32"), sym("pfd"), 0, [sym("trunc"), sym("i32"), sym("fd")]],
                        [
                            sym("impl"),
                            [sym("apple"), [sym("store"), sym("i16"), sym("pfd"), 4, [sym("trunc"), sym("i16"), 0]]],
                            [sym("portable"), [sym("store"), sym("i16"), sym("pfd"), 4, [sym("trunc"), sym("i16"), 8192]]]
                        ],
                        [sym("store"), sym("i16"), sym("pfd"), 6, [sym("trunc"), sym("i16"), 0]],
                        [sym("store"), sym("i64"), sym("ts"), 0, 0],
                        [sym("store"), sym("i64"), sym("ts"), 8, [sym("*"), sym("bms"), 1000000]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("prc"),
                                    sym("i64"),
                                    [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1, [sym("ptr->i64"), sym("ts")], 0, 8]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("prc"), -4], [sym("continue")]],
                            [sym("if"), [sym("<"), sym("prc"), 0], [sym("ret"), 0]],
                            [
                                sym("if"),
                                [sym(">"), sym("prc"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("rev"),
                                            sym("i64"),
                                            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("pfd"), 6]], 65535]
                                        ]
                                    ],
                                    [sym("if"), [sym("!="), [sym("and"), sym("rev"), 56], 0], [sym("ret"), 0]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("rev"), 8192], 0],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), sym("avail"), 0, 0],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("irc"),
                                                        sym("i64"),
                                                        [sym("sys"), sym("ioctl"), sym("fd"), 21531, [sym("ptr->i64"), sym("avail")]]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("and"),
                                                        [sym(">="), sym("irc"), 0],
                                                        [sym("u<"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("avail"), 0]], sym("plen")]
                                                    ],
                                                    [sym("ret"), 0]
                                                ]
                                            ],
                                            [sym("store"), sym("i64"), sym("ts"), 0, 0],
                                            [sym("store"), sym("i64"), sym("ts"), 8, [sym("*"), sym("bms"), 1000000]],
                                            [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("waited"), [sym("+"), sym("waited"), sym("bms")]],
                        [sym("set!"), sym("bms"), [sym("shl"), sym("bms"), 1]],
                        [sym("if"), [sym(">"), sym("bms"), 50], [sym("set!"), sym("bms"), 50]]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ]
    ]

# Part 7 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_tcp_conn_loop (1 routine).
# local
def xa_air_rt_w2p_tcp_part_07():
    return [
        [
            sym("routine"),
            "rt_w2p_tcp_conn_loop",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("cnt_a_i"), sym("i64"), [sym("sym-addr"), "rt_tcp_conn_cnt"]],
                    [sym("hs_ok"), sym("i64"), 0],
                    [sym("tok"), sym("i64"), 0],
                    [sym("claimed"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("u<"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cnt_a_i")], 0], 128],
                    [sym("set!"), sym("hs_ok"), [sym("call"), "rt_w2p_nsec_server_hs", sym("fd")]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("hs_ok"), 1],
                    [sym("call"), "rt_w2p_hs_rel", sym("fd")],
                    [
                        sym("progn"),
                        [sym("set!"), sym("tok"), [sym("call"), "rt_w2p_cpend_claim"]],
                        [sym("set!"), sym("claimed"), 1],
                        [
                            sym("let"),
                            [
                                [sym("hdr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                                [sym("bgt_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24]]]
                            ],
                            [
                                sym("while"),
                                [sym("=="), 1, 1],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("call"), "rt_w2p_read_exact", sym("fd"), sym("hdr_i"), 12], 0],
                                    [sym("break")]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("hdr_i")]],
                                        [sym("plen"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("hp"), 0]]],
                                        [sym("dst_pid"), sym("i64"), [sym("load"), sym("i64"), sym("hp"), 4]]
                                    ],
                                    [sym("if"), [sym("u>"), sym("plen"), 16777216], [sym("break")]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("call"), "rt_w2p_tcl_reserve", sym("fd"), sym("tok"), sym("plen")], 0],
                                        [sym("break")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("msg"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", sym("plen")]]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("msg"), 0],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("raw_ab"), sym("i64"), [sym("and"), [sym("+"), sym("plen"), 4119], -4096]],
                                                    [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]],
                                                    [
                                                        sym("ab"),
                                                        sym("i64"),
                                                        [sym("if"), [sym("<="), sym("raw_ab"), sym("nsz")], sym("nsz"), sym("raw_ab")]
                                                    ],
                                                    [sym("cidx"), sym("i64"), [sym("and"), sym("tok"), 255]],
                                                    [sym("cgen0"), sym("i64"), [sym("shr"), sym("tok"), 8]]
                                                ],
                                                [
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("sym-addr"), "rt_remote_pend"]],
                                                    0,
                                                    [sym("-"), 0, sym("ab")]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("cidx"), 0],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("csp"),
                                                                sym("ptr"),
                                                                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_conn_pend"], [sym("shl"), sym("cidx"), 3]]]
                                                            ]
                                                        ],
                                                        [
                                                            sym("while"),
                                                            [sym("=="), 1, 1],
                                                            [
                                                                sym("let*"),
                                                                [
                                                                    [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("csp"), 0]],
                                                                    [sym("cg"), sym("i64"), [sym("and"), [sym("shr"), sym("cur"), 48], 8191]],
                                                                    [sym("cnt"), sym("i64"), [sym("and"), sym("cur"), 1099511627775]]
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("or"), [sym("!="), sym("cg"), sym("cgen0")], [sym("u<"), sym("cnt"), sym("ab")]],
                                                                    [sym("break")]
                                                                ],
                                                                [
                                                                    sym("let-mv"),
                                                                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                                                    [sym("cas"), sym("i64"), sym("csp"), 0, sym("cur"), [sym("-"), sym("cur"), sym("ab")]],
                                                                    [sym("if"), sym("ok"), [sym("break")]]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [sym("break")]
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("msg")],
                                            16,
                                            [sym("or"), [sym("shl"), 1, 62], [sym("shl"), 1, 61], [sym("shl"), sym("tok"), 32], sym("plen")]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym(">"), sym("plen"), 0],
                                                [
                                                    sym("=="),
                                                    [sym("call"), "rt_w2p_read_exact", sym("fd"), [sym("+"), sym("msg"), 24], sym("plen")],
                                                    0
                                                ]
                                            ],
                                            [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("msg")], [sym("break")]]
                                        ],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bgt_i")], 0, 1024],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bgt_i")], 8, 262144],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bgt_i")], 16, 65536],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("vend"),
                                                    sym("i64"),
                                                    [
                                                        sym("call"),
                                                        "rt_w2p_validate_wire",
                                                        [sym("+"), sym("msg"), 24],
                                                        [sym("+"), [sym("+"), sym("msg"), 24], sym("plen")],
                                                        0,
                                                        sym("bgt_i")
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("vend"), [sym("+"), [sym("+"), sym("msg"), 24], sym("plen")]],
                                                [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("msg")], [sym("break")]]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [sym("dst_node"), sym("i64"), [sym("shr"), sym("dst_pid"), 32]],
                                                [sym("dst_local"), sym("i64"), [sym("and"), sym("dst_pid"), 4294967295]],
                                                [
                                                    sym("my_node"),
                                                    sym("i64"),
                                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("dst_node"), sym("my_node")],
                                                [
                                                    sym("let"),
                                                    [[sym("act"), sym("i64"), [sym("call"), "rt_w2p_actor_lookup", sym("dst_local")]]],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("or"),
                                                            [sym("=="), sym("act"), 0],
                                                            [sym("=="), [sym("call"), "rt_w2p_actor_send_if_alive", sym("act"), sym("msg")], 0]
                                                        ],
                                                        [sym("call-void"), "rt_w2p_msg_free", sym("msg")]
                                                    ]
                                                ],
                                                [sym("call-void"), "rt_w2p_msg_free", sym("msg")]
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
                    [sym("and"), [sym("!="), sym("claimed"), 0], [sym("!="), [sym("and"), sym("tok"), 255], 0]],
                    [
                        sym("let*"),
                        [
                            [sym("idx"), sym("i64"), [sym("and"), sym("tok"), 255]],
                            [
                                sym("sp"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_conn_pend"], [sym("shl"), sym("idx"), 3]]]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let"),
                                [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0]]],
                                [
                                    sym("let-mv"),
                                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                    [
                                        sym("cas"),
                                        sym("i64"),
                                        sym("sp"),
                                        0,
                                        sym("cur"),
                                        [sym("and"), sym("cur"), [sym("xor"), -1, [sym("shl"), 1, 62]]]
                                    ],
                                    [sym("if"), sym("ok"), [sym("break")]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("hs_ok"), 1],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("cnt_a_i")], 0, -1]
                ],
                [sym("sys-void"), sym("close"), sym("fd")],
                [
                    sym("let*"),
                    [
                        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                        [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584]],
                        [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592]],
                        [sym("tid"), sym("i64"), [sym("call"), "rt_pal_thread_handle"]]
                    ],
                    [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
                ]
            ]
        ]
    ]

# Part 8 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_tcp_accept_loop (1 routine).
# local
def xa_air_rt_w2p_tcp_part_08():
    return [
        [
            sym("routine"),
            "rt_w2p_tcp_accept_loop",
            [[sym("lfd"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4]]],
                    [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [sym("pfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                    [sym("pts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
                ],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0, [sym("trunc"), sym("i32"), 1]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 8, 50000000],
                [
                    sym("impl"),
                    [sym("apple"), [sym("call-void"), "rt_pal_fcntl_nonblock", sym("lfd"), 1]],
                    [sym("portable"), [sym("progn")]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [sym("call-void"), "rt_w2p_reap_dead_threads"],
                    [
                        sym("impl"),
                        [
                            sym("apple"),
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0],
                                    0
                                ],
                                [sym("break")]
                            ],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("pfd")], 0, [sym("trunc"), sym("i32"), sym("lfd")]],
                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 4, [sym("trunc"), sym("i16"), 1]],
                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6, [sym("trunc"), sym("i16"), 0]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pts")], 0, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pts")], 8, 100000000],
                            [
                                sym("let"),
                                [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd"), 1, sym("pts"), 0, 8]]],
                                [sym("if"), [sym("or"), [sym("=="), sym("prc"), 0], [sym("=="), sym("prc"), -4]], [sym("continue")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0],
                                    0
                                ],
                                [sym("break")]
                            ]
                        ],
                        [sym("portable"), [sym("progn")]]
                    ],
                    [
                        sym("let"),
                        [[sym("cfd"), sym("i64"), [sym("sys"), sym("accept4"), sym("lfd"), 0, 0, 524288]]],
                        [sym("if"), [sym("=="), sym("cfd"), -4], [sym("continue")]],
                        [
                            sym("impl"),
                            [sym("apple"), [sym("if"), [sym("=="), sym("cfd"), -11], [sym("continue")]]],
                            [sym("portable"), [sym("progn")]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("cfd"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("cfd"), -9], [sym("=="), sym("cfd"), -22], [sym("=="), sym("cfd"), -88]],
                                    [sym("break")]
                                ],
                                [sym("sys-void"), sym("nanosleep"), sym("ts_i"), 0],
                                [sym("continue")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("call"), "rt_w2p_hs_reg", sym("cfd")], 0],
                            [sym("progn"), [sym("sys-void"), sym("close"), sym("cfd")], [sym("continue")]]
                        ],
                        [sym("sys-void"), sym("setsockopt"), sym("cfd"), 6, 1, sym("one_i"), 4],
                        [
                            sym("impl"),
                            [
                                sym("apple"),
                                [
                                    sym("let"),
                                    [[sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("tc"), 0],
                                        [
                                            sym("progn"),
                                            [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                            [sym("sys-void"), sym("close"), sym("cfd")],
                                            [sym("continue")]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592, 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("tid"),
                                                sym("i64"),
                                                [
                                                    sym("call"),
                                                    "rt_pal_thread_spawn_tc_lib",
                                                    [sym("sym-addr"), "rt_w2p_tcp_conn_loop"],
                                                    sym("cfd"),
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
                                                [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                                [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                                [sym("sys-void"), sym("close"), sym("cfd")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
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
                                            [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                            [sym("sys-void"), sym("close"), sym("cfd")],
                                            [sym("continue")]
                                        ]
                                    ],
                                    [sym("sys-void"), sym("mprotect"), sym("stk"), 4096, 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("tc"),
                                                sym("i64"),
                                                [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, [sym("+"), sym("stk"), 131072], 0, 0, 0]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("tc"), 0],
                                            [
                                                sym("progn"),
                                                [sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                                [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                                [sym("sys-void"), sym("close"), sym("cfd")],
                                                [sym("continue")]
                                            ]
                                        ],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584, sym("stk")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592, 2097152],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("tid"),
                                                    sym("i64"),
                                                    [
                                                        sym("call"),
                                                        "rt_pal_spawn_thread",
                                                        [sym("sym-addr"), "rt_w2p_tcp_conn_loop"],
                                                        sym("cfd"),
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
                                                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                                    [sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                                    [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                                    [sym("sys-void"), sym("close"), sym("cfd")]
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
                    sym("let"),
                    [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                    [
                        sym("call-void"),
                        "rt_w2p_dead_push",
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592],
                        sym("tc"),
                        [sym("call"), "rt_pal_thread_handle"]
                    ]
                ]
            ]
        ]
    ]

# Part 9 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_b_node_listen (1 routine).
# local
def xa_air_rt_w2p_tcp_part_09():
    return [
        [
            sym("routine"),
            "rt_b_node_listen",
            [[sym("node_id"), sym("val")], [sym("port"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 8],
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
                sym("let"),
                [
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("node_id")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("port")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wn"), 7], 0], [sym("!="), [sym("and"), sym("wp"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("ni"), sym("i64"), [sym("sar"), sym("wn"), 3]],
                        [sym("pi"), sym("i64"), [sym("sar"), sym("wp"), 3]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("ni"), 0], [sym("=="), sym("ni"), 4294967295]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_id0"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("ni"), 0],
                            [sym("u>"), sym("ni"), 4294967295],
                            [sym("<"), sym("pi"), 0],
                            [sym(">"), sym("pi"), 65535]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]],
                        [sym("call"), "rt_w2p_cookie_get"],
                        [
                            sym("if"),
                            [sym("=="), sym("ck_p"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_cookie"]],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("baddr"), sym("i64"), [sym("call"), "rt_w2p_bind_addr"]]],
                        [sym("call-void"), "rt_w2p_enter_multicore"],
                        [sym("call"), "rt_w2p_actor_ensure_self"],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0, sym("ni")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]], 0, sym("pi")],
                        [
                            sym("let"),
                            [[sym("lid"), sym("i64"), [sym("and"), [sym("tc-load"), sym("thread-kind")], 4294967295]]],
                            [sym("tc-store"), sym("thread-kind"), [sym("or"), [sym("shl"), sym("ni"), 32], sym("lid")]]
                        ],
                        [
                            sym("let"),
                            [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 2, 524289, 0]]],
                            [
                                sym("if"),
                                [sym("<"), sym("fd"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("one"), sym("ptr"), [sym("alloca"), 4]], [sym("sa"), sym("ptr"), [sym("alloca"), 16]]],
                                [sym("store"), sym("i32"), sym("one"), 0, [sym("trunc"), sym("i32"), 1]],
                                [sym("sys-void"), sym("setsockopt"), sym("fd"), 1, 2, [sym("ptr->i64"), sym("one")], 4],
                                [sym("memset"), sym("sa"), [sym("trunc"), sym("i8"), 0], 16],
                                [sym("store"), sym("i16"), sym("sa"), 0, [sym("trunc"), sym("i16"), 2]],
                                [sym("store"), sym("i8"), sym("sa"), 2, [sym("trunc"), sym("i8"), [sym("shr"), sym("pi"), 8]]],
                                [sym("store"), sym("i8"), sym("sa"), 3, [sym("trunc"), sym("i8"), sym("pi")]],
                                [sym("store"), sym("i32"), sym("sa"), 4, [sym("trunc"), sym("i32"), sym("baddr")]],
                                [
                                    sym("if"),
                                    [sym("<"), [sym("sys"), sym("bind"), sym("fd"), [sym("ptr->i64"), sym("sa")], 16], 0],
                                    [
                                        sym("progn"),
                                        [sym("sys-void"), sym("close"), sym("fd")],
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), [sym("sys"), sym("listen"), sym("fd"), 64], 0],
                                    [
                                        sym("progn"),
                                        [sym("sys-void"), sym("close"), sym("fd")],
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0, sym("fd")],
                                [
                                    sym("impl"),
                                    [
                                        sym("apple"),
                                        [
                                            sym("let"),
                                            [[sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("tc"), 0],
                                                [
                                                    sym("progn"),
                                                    [sym("sys-void"), sym("close"), sym("fd")],
                                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                                                    [sym("ret"), [None]]
                                                ]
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
                                                            [sym("sym-addr"), "rt_w2p_tcp_accept_loop"],
                                                            sym("fd"),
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
                                                        [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                                        [sym("sys-void"), sym("close"), sym("fd")],
                                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                                                        [sym("ret"), [None]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("ret"), [sym("true")]]
                                    ],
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
                                                    [sym("sys-void"), sym("close"), sym("fd")],
                                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                                                    [sym("ret"), [None]]
                                                ]
                                            ],
                                            [sym("sys-void"), sym("mprotect"), sym("stk"), 4096, 0],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("tc"),
                                                        sym("i64"),
                                                        [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, [sym("+"), sym("stk"), 131072], 0, 0, 0]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("tc"), 0],
                                                    [
                                                        sym("progn"),
                                                        [sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                                        [sym("sys-void"), sym("close"), sym("fd")],
                                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                                                        [sym("ret"), [None]]
                                                    ]
                                                ],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584, sym("stk")],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592, 2097152],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("tid"),
                                                            sym("i64"),
                                                            [
                                                                sym("call"),
                                                                "rt_pal_spawn_thread",
                                                                [sym("sym-addr"), "rt_w2p_tcp_accept_loop"],
                                                                sym("fd"),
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
                                                            [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                                            [sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                                            [sym("sys-void"), sym("close"), sym("fd")],
                                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                                                            [sym("ret"), [None]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("ret"), [sym("true")]]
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

# Part 10 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_b_node_connect (1 routine).
# local
def xa_air_rt_w2p_tcp_part_10():
    return [
        [
            sym("routine"),
            "rt_b_node_connect",
            [[sym("node_id"), sym("val")], [sym("host"), sym("val")], [sym("port"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 8],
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
                sym("let"),
                [
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("node_id")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("host")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("port")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wn"), 7], 0], [sym("!="), [sym("and"), sym("wp"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wh"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("ni"), sym("i64"), [sym("sar"), sym("wn"), 3]],
                        [sym("pi"), sym("i64"), [sym("sar"), sym("wp"), 3]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("ni"), 0], [sym("=="), sym("ni"), 4294967295]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_id0"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("ni"), 0],
                            [sym("u>"), sym("ni"), 4294967295],
                            [sym("<"), sym("pi"), 1],
                            [sym(">"), sym("pi"), 65535]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]],
                        [sym("call"), "rt_w2p_cookie_get"],
                        [
                            sym("if"),
                            [sym("=="), sym("ck_p"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_cookie"]],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_w2p_enter_multicore"],
                    [sym("call"), "rt_w2p_actor_ensure_self"],
                    [
                        sym("let*"),
                        [
                            [sym("ho"), sym("i64"), [sym("-"), [sym("val->i64"), sym("host")], 2]],
                            [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8]],
                            [sym("ip"), sym("i64"), [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16], sym("hlen")]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("ip"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 2, 524289, 0]]],
                            [
                                sym("if"),
                                [sym("<"), sym("fd"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("one"), sym("ptr"), [sym("alloca"), 4]], [sym("sa"), sym("ptr"), [sym("alloca"), 16]]],
                                [sym("store"), sym("i32"), sym("one"), 0, [sym("trunc"), sym("i32"), 1]],
                                [sym("sys-void"), sym("setsockopt"), sym("fd"), 6, 1, [sym("ptr->i64"), sym("one")], 4],
                                [sym("memset"), sym("sa"), [sym("trunc"), sym("i8"), 0], 16],
                                [sym("store"), sym("i16"), sym("sa"), 0, [sym("trunc"), sym("i16"), 2]],
                                [sym("store"), sym("i8"), sym("sa"), 2, [sym("trunc"), sym("i8"), [sym("shr"), sym("pi"), 8]]],
                                [sym("store"), sym("i8"), sym("sa"), 3, [sym("trunc"), sym("i8"), sym("pi")]],
                                [sym("store"), sym("i32"), sym("sa"), 4, [sym("trunc"), sym("i32"), sym("ip")]],
                                [
                                    sym("while"),
                                    [sym("=="), 1, 1],
                                    [
                                        sym("let"),
                                        [[sym("crc"), sym("i64"), [sym("sys"), sym("connect"), sym("fd"), [sym("ptr->i64"), sym("sa")], 16]]],
                                        [sym("if"), [sym("=="), sym("crc"), -4], [sym("continue")]],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("crc"), 0],
                                            [
                                                sym("progn"),
                                                [sym("sys-void"), sym("close"), sym("fd")],
                                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                                                [sym("ret"), [None]]
                                            ]
                                        ],
                                        [sym("break")]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("hrc"), sym("i64"), [sym("call"), "rt_w2p_nsec_client_hs", sym("fd")]]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("hrc"), 1],
                                        [
                                            sym("progn"),
                                            [sym("sys-void"), sym("close"), sym("fd")],
                                            [
                                                sym("let"),
                                                [[sym("emsg"), sym("val"), [sym("data"), "rt_d_w2p_msg_auth"]]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("hrc"), 2],
                                                    [sym("set!"), sym("emsg"), [sym("data"), "rt_d_w2p_msg_nc_cap"]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("hrc"), 3],
                                                    [sym("set!"), sym("emsg"), [sym("data"), "rt_d_w2p_msg_nc_to"]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("hrc"), 4],
                                                    [sym("set!"), sym("emsg"), [sym("data"), "rt_d_w2p_msg_nc_sh"]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("hrc"), 5],
                                                    [sym("set!"), sym("emsg"), [sym("data"), "rt_d_w2p_msg_nc_rst"]]
                                                ],
                                                [sym("call-void"), "rt_fatal_str", sym("emsg")]
                                            ],
                                            [sym("ret"), [None]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("plk"), sym("i64"), [sym("sym-addr"), "rt_peer_lock"]],
                                        [sym("bkt"), sym("i64"), [sym("and"), sym("ni"), 255]],
                                        [sym("bkts_i"), sym("i64"), [sym("sym-addr"), "rt_peer_buckets"]],
                                        [sym("new_p"), sym("i64"), 0]
                                    ],
                                    [sym("call-void"), "rt_spin_lock", sym("plk")],
                                    [sym("call-void"), "rt_w2p_tc_lock_set", 64],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("cur"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8, 0]
                                            ]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("!="), sym("cur"), 0],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("ni")],
                                                [sym("break")]
                                            ],
                                            [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("cur"), 0],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_w2p_tc_lock_clr", 64],
                                                [sym("call-void"), "rt_spin_unlock", sym("plk")],
                                                [sym("call-void"), "rt_spin_lock", [sym("+"), sym("cur"), 16]],
                                                [
                                                    sym("let"),
                                                    [[sym("old_fd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]],
                                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8, sym("fd")],
                                                    [sym("if"), [sym(">="), sym("old_fd"), 0], [sym("sys-void"), sym("close"), sym("old_fd")]]
                                                ],
                                                [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("cur"), 16]],
                                                [sym("ret"), [sym("true")]]
                                            ]
                                        ],
                                        [sym("set!"), sym("new_p"), [sym("call"), "rt_perm_alloc_try", 32]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("new_p"), 0],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_w2p_tc_lock_clr", 64],
                                                [sym("call-void"), "rt_spin_unlock", sym("plk")],
                                                [sym("sys-void"), sym("close"), sym("fd")],
                                                [sym("call-void"), "rt_gc_oom"],
                                                [sym("ret"), [None]]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("np"), sym("ptr"), [sym("i64->ptr"), sym("new_p")]]],
                                            [sym("store"), sym("i64"), sym("np"), 0, sym("ni")],
                                            [sym("store-rel"), sym("i64"), sym("np"), 8, sym("fd")],
                                            [sym("store"), sym("i64"), sym("np"), 16, 0],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                sym("np"),
                                                24,
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8, 0]
                                            ],
                                            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8, 0, sym("new_p")]
                                        ],
                                        [sym("call-void"), "rt_w2p_tc_lock_clr", 64],
                                        [sym("call-void"), "rt_spin_unlock", sym("plk")],
                                        [sym("ret"), [sym("true")]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Returns Wave 2 Parallel authenticated TCP handshake, wire validation, and node transport routines.
def xa_air_rt_w2p_tcp_routines():
    return xa_air_rt_w2p_concat(
        [
            xa_air_rt_w2p_tcp_part_01(),
            xa_air_rt_w2p_tcp_part_02(),
            xa_air_rt_w2p_tcp_part_03(),
            xa_air_rt_w2p_tcp_part_04(),
            xa_air_rt_w2p_tcp_part_05(),
            xa_air_rt_w2p_tcp_part_06(),
            xa_air_rt_w2p_tcp_part_07(),
            xa_air_rt_w2p_tcp_part_08(),
            xa_air_rt_w2p_tcp_part_09(),
            xa_air_rt_w2p_tcp_part_10()
        ]
    )

# Part 1 of the pool-grow routine bundle assembled by xa-air-rt-w2p-pool-grow-routines: rt_w2p_pool_cap_of .. rt_w2p_pool_chunk_workers (2 routines).
# local
def xa_air_rt_w2p_grow_part_01():
    return [
        [
            sym("routine"),
            "rt_w2p_pool_cap_of",
            [[sym("ncpu"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("lim"), sym("i64"), 7]],
                [sym("impl"), [sym("static"), [sym("set!"), sym("lim"), 15]], [sym("portable"), [sym("progn")]]],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("<="), sym("ncpu"), 1],
                        1,
                        [sym("if"), [sym(">"), sym("ncpu"), sym("lim")], sym("lim"), [sym("-"), sym("ncpu"), 1]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_chunk_workers",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("cap"),
                        sym("i64"),
                        [
                            sym("shr"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0],
                            8
                        ]
                    ]
                ],
                [
                    sym("ret"),
                    [sym("if"), [sym(">"), sym("cap"), 15], 15, [sym("if"), [sym("<"), sym("cap"), 1], 1, sym("cap")]]
                ]
            ]
        ]
    ]

# Part 2 of the pool-grow routine bundle assembled by xa-air-rt-w2p-pool-grow-routines: rt_w2p_pool_grow (1 routine).
# local
def xa_air_rt_w2p_grow_part_02():
    return [
        [
            sym("routine"),
            "rt_w2p_pool_grow",
            [[sym("want"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("iv"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0]
                    ],
                    [sym("cap"), sym("i64"), [sym("shr"), sym("iv"), 8]],
                    [sym("tgt"), sym("i64"), [sym("if"), [sym("<"), sym("want"), sym("cap")], sym("want"), sym("cap")]]
                ],
                [
                    sym("if"),
                    [
                        sym("<="),
                        sym("tgt"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("let"),
                    [[sym("plk"), sym("i64"), [sym("sym-addr"), "rt_pool_lock"]]],
                    [sym("call-void"), "rt_spin_lock", sym("plk")],
                    [
                        sym("let-mv"),
                        [[sym("wsz0"), sym("i64")], [sym("mfl0"), sym("i64")]],
                        [sym("call"), "rt_w2p_pool_nursery_sz"],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nw"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0]
                                ],
                                [
                                    sym("nid"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                                ],
                                [sym("failed"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("nw"), sym("tgt")],
                                [
                                    sym("let"),
                                    [
                                        [sym("blk"), sym("i64"), [sym("sys"), sym("mmap"), 0, 2228224, 3, 34, -1, 0]],
                                        [sym("ns"), sym("i64"), 0],
                                        [sym("wsz"), sym("i64"), sym("wsz0")],
                                        [sym("mfl"), sym("i64"), sym("mfl0")]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<="), sym("blk"), 0], [sym("u>"), sym("blk"), -4096]],
                                        [sym("progn"), [sym("set!"), sym("failed"), 1], [sym("break")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), [sym("sys"), sym("mprotect"), sym("blk"), 4096, 0], 0],
                                        [
                                            sym("progn"),
                                            [sym("sys-void"), sym("munmap"), sym("blk"), 2228224],
                                            [sym("set!"), sym("failed"), 1],
                                            [sym("break")]
                                        ]
                                    ],
                                    [sym("set!"), sym("ns"), [sym("sys"), sym("mmap"), 0, sym("wsz"), 3, sym("mfl"), -1, 0]],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("or"), [sym("<="), sym("ns"), 0], [sym("u>"), sym("ns"), -4096]],
                                            [sym("!="), sym("mfl"), 34]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("wsz"), 16777216],
                                            [sym("set!"), sym("mfl"), 34],
                                            [sym("set!"), sym("ns"), [sym("sys"), sym("mmap"), 0, sym("wsz"), 3, 34, -1, 0]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<="), sym("ns"), 0], [sym("u>"), sym("ns"), -4096]],
                                        [
                                            sym("progn"),
                                            [sym("sys-void"), sym("munmap"), sym("blk"), 2228224],
                                            [sym("set!"), sym("failed"), 1],
                                            [sym("break")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("mfl"), 16418],
                                        [sym("call-void"), "rt_w1s_thp_hint", sym("ns"), sym("wsz"), 0]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("os"), sym("i64"), 0], [sym("oe"), sym("i64"), 0]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("mfl"), 16418],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("osz"), sym("i64"), [sym("shl"), sym("wsz"), 1]],
                                                    [sym("om"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("osz"), 3, 16418, -1, 0]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym(">"), sym("om"), 0], [sym("u<="), sym("om"), -4096]],
                                                    [
                                                        sym("progn"),
                                                        [sym("set!"), sym("os"), sym("om")],
                                                        [sym("set!"), sym("oe"), [sym("+"), sym("om"), sym("osz")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("lid"), sym("i64"), [sym("call"), "rt_w2p_alloc_local_id"]],
                                                [sym("tc"), sym("i64"), [sym("+"), sym("blk"), 2097152]],
                                                [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]
                                            ],
                                            [sym("store"), sym("i64"), sym("tp"), 0, sym("tc")],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                sym("tp"),
                                                8,
                                                [sym("or"), [sym("shl"), sym("nid"), 32], [sym("and"), sym("lid"), 4294967295]]
                                            ],
                                            [sym("store"), sym("i64"), sym("tp"), 16, sym("ns")],
                                            [sym("store"), sym("i64"), sym("tp"), 24, [sym("+"), sym("ns"), sym("wsz")]],
                                            [sym("store"), sym("i64"), sym("tp"), 32, sym("wsz")],
                                            [sym("store"), sym("i64"), sym("tp"), 40, sym("os")],
                                            [sym("store"), sym("i64"), sym("tp"), 48, sym("oe")],
                                            [sym("store"), sym("i64"), sym("tp"), 56, sym("os")],
                                            [sym("store"), sym("i64"), sym("tp"), 64, 0],
                                            [sym("store"), sym("i64"), sym("tp"), 72, 0],
                                            [sym("store"), sym("i64"), sym("tp"), 80, sym("wsz")],
                                            [sym("store"), sym("i64"), sym("tp"), 120, 0],
                                            [sym("store"), sym("i64"), sym("tp"), 136, 0],
                                            [sym("store"), sym("val"), sym("tp"), 232, [None]],
                                            [sym("store"), sym("val"), sym("tp"), 240, [None]],
                                            [sym("store"), sym("val"), sym("tp"), 248, [None]],
                                            [sym("store"), sym("val"), sym("tp"), 256, [None]],
                                            [sym("store"), sym("i64"), sym("tp"), 272, 2],
                                            [sym("store"), sym("i64"), sym("tp"), 504, [sym("+"), sym("blk"), 131072]],
                                            [sym("store"), sym("val"), sym("tp"), 65480, [None]],
                                            [sym("store"), sym("i64"), sym("tp"), 69648, 0],
                                            [
                                                sym("store-rel"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]],
                                                0,
                                                [sym("+"), sym("nw"), 1]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("tid"), sym("i64"), 0]],
                                                [
                                                    sym("impl"),
                                                    [
                                                        sym("apple"),
                                                        [
                                                            sym("let*"),
                                                            [
                                                                [sym("hout"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                                                                [
                                                                    sym("rc"),
                                                                    sym("i64"),
                                                                    [
                                                                        sym("call"),
                                                                        "rt_pal_thread_spawn_tc_lib",
                                                                        [sym("sym-addr"), "rt_pool_worker_entry"],
                                                                        0,
                                                                        sym("tc"),
                                                                        sym("hout"),
                                                                        0
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                sym("set!"),
                                                                sym("tid"),
                                                                [
                                                                    sym("if"),
                                                                    [sym("<"), sym("rc"), 0],
                                                                    sym("rc"),
                                                                    [
                                                                        sym("if"),
                                                                        [
                                                                            sym("=="),
                                                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                                                                            0
                                                                        ],
                                                                        0,
                                                                        [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hout")], 0], [sym("shl"), 1, 63]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("android"),
                                                        [
                                                            sym("let*"),
                                                            [
                                                                [sym("hout"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                                                                [
                                                                    sym("rc"),
                                                                    sym("i64"),
                                                                    [
                                                                        sym("call"),
                                                                        "rt_pal_thread_spawn_tc",
                                                                        [sym("sym-addr"), "rt_pool_worker_entry"],
                                                                        0,
                                                                        sym("tc"),
                                                                        sym("hout")
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                sym("set!"),
                                                                sym("tid"),
                                                                [
                                                                    sym("if"),
                                                                    [sym("<"), sym("rc"), 0],
                                                                    sym("rc"),
                                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hout")], 0]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("portable"),
                                                        [
                                                            sym("set!"),
                                                            sym("tid"),
                                                            [
                                                                sym("call"),
                                                                "rt_pal_spawn_thread",
                                                                [sym("sym-addr"), "rt_pool_worker_entry"],
                                                                0,
                                                                sym("blk"),
                                                                2097152,
                                                                sym("tc"),
                                                                0
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("u>"), sym("tid"), -4096],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("store-rel"),
                                                            sym("i64"),
                                                            [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]],
                                                            0,
                                                            sym("nw")
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("oe"), sym("os")]],
                                                            [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]]
                                                        ],
                                                        [sym("sys-void"), sym("munmap"), sym("ns"), sym("wsz")],
                                                        [sym("sys-void"), sym("munmap"), sym("blk"), 2228224],
                                                        [sym("set!"), sym("failed"), 1],
                                                        [sym("break")]
                                                    ]
                                                ],
                                                [
                                                    sym("impl"),
                                                    [sym("static"), [sym("progn")]],
                                                    [
                                                        sym("linux"),
                                                        [
                                                            sym("let"),
                                                            [
                                                                [
                                                                    sym("ep"),
                                                                    sym("ptr"),
                                                                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_lib_pool_thr"], [sym("shl"), sym("nw"), 4]]]
                                                                ]
                                                            ],
                                                            [sym("store"), sym("i64"), sym("ep"), 0, sym("tid")],
                                                            [sym("store"), sym("i64"), sym("ep"), 8, sym("tc")]
                                                        ]
                                                    ],
                                                    [
                                                        sym("android"),
                                                        [
                                                            sym("let"),
                                                            [
                                                                [
                                                                    sym("ep"),
                                                                    sym("ptr"),
                                                                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_lib_pool_thr"], [sym("shl"), sym("nw"), 4]]]
                                                                ]
                                                            ],
                                                            [sym("store"), sym("i64"), sym("ep"), 0, sym("tid")],
                                                            [sym("store"), sym("i64"), sym("ep"), 8, sym("tc")]
                                                        ]
                                                    ],
                                                    [
                                                        sym("apple"),
                                                        [
                                                            sym("if"),
                                                            [sym("!="), sym("tid"), 0],
                                                            [
                                                                sym("let"),
                                                                [
                                                                    [
                                                                        sym("ep"),
                                                                        sym("ptr"),
                                                                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_lib_pool_thr"], [sym("shl"), sym("nw"), 4]]]
                                                                    ]
                                                                ],
                                                                [sym("store"), sym("i64"), sym("ep"), 0, sym("tid")],
                                                                [sym("store"), sym("i64"), sym("ep"), 8, sym("tc")]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("nw"), [sym("+"), sym("nw"), 1]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("failed"), 0],
                                [
                                    sym("store-rel"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]],
                                    0,
                                    [sym("or"), 1, [sym("shl"), sym("nw"), 8]]
                                ]
                            ],
                            [sym("call-void"), "rt_spin_unlock", sym("plk")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 3 of the pool-grow routine bundle assembled by xa-air-rt-w2p-pool-grow-routines: rt_w2p_pool_park_trim (1 routine).
# local
def xa_air_rt_w2p_grow_part_03():
    return [
        [
            sym("routine"),
            "rt_w2p_pool_park_trim",
            [[sym("trim_gen"), sym("i64")], [sym("gen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("impl"), [sym("static"), [sym("progn")]], [sym("portable"), [sym("ret"), -1]]],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("trim_gen"), 0], [sym("=="), sym("trim_gen"), sym("gen")]],
                [sym("ret"), sym("trim_gen")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0],
                    0
                ],
                [sym("ret"), -1]
            ],
            [
                sym("let*"),
                [
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                    [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                    [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                    [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
                    [sym("ks"), sym("i64"), [sym("and"), [sym("+"), sym("ns"), 3145727], -2097152]],
                    [sym("nlen"), sym("i64"), [sym("and"), [sym("-"), sym("ne"), sym("ks")], -4096]],
                    [sym("olen"), sym("i64"), [sym("and"), [sym("-"), sym("oe"), sym("os")], -4096]]
                ],
                [sym("if"), [sym("=="), sym("ns"), 0], [sym("ret"), -1]],
                [
                    sym("if"),
                    [sym("and"), [sym("u>"), sym("ne"), sym("ks")], [sym(">"), sym("nlen"), 0]],
                    [
                        sym("if"),
                        [sym("!="), [sym("sys"), sym("madvise"), sym("ks"), sym("nlen"), 4], 0],
                        [sym("ret"), -1]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("os"), 0],
                        [sym("u>"), sym("oe"), sym("os")],
                        [sym(">"), sym("olen"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("sys"), sym("madvise"), sym("os"), sym("olen"), 4], 0],
                        [sym("ret"), -1]
                    ]
                ],
                [sym("call-void"), "rt_w2p_poa_drop", [sym("+"), [sym("tc-load"), sym("base")], 69952]],
                [sym("ret"), sym("gen")]
            ]
        ]
    ]

# Returns Wave 2 Parallel dynamic work-steal pool growth and idle worker parking routines.
def xa_air_rt_w2p_pool_grow_routines():
    return xa_air_rt_w2p_concat([xa_air_rt_w2p_grow_part_01(), xa_air_rt_w2p_grow_part_02(), xa_air_rt_w2p_grow_part_03()])

