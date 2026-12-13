# [Alien pure view (python) | 34 fns, 0 structs | 0 effectful]
from __future__ import annotations
from typing import Annotated
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Enforce the foreign-memory capability gate and marshal scalar values.
# local
def xa_air_rt_pal_ffi_scalars():
    return [
        [
            sym("routine"),
            "rt_ffi_sb_cap_val",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_sb_cap_err"],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_ffi_sb_cap_i64",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_sb_cap_err"],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_ffi_trap_msg",
            [[sym("msg"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_fatal_str", sym("msg")]
        ],
        [
            sym("routine"),
            "rt_ffi_i64_to_val",
            [[sym("x"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_i64_to_val", sym("x")]
        ],
        [
            sym("routine"),
            "rt_ffi_u64_to_val",
            [[sym("x"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_u64_to_val", sym("x")]
        ],
        [
            sym("routine"),
            "rt_ffi_val_to_i64",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_val_to_raw_i64", sym("v")]
        ],
        [
            sym("routine"),
            "rt_ffi_val_to_u64",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 0],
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
                [
                    sym("if"),
                    [sym("!="), sym("tg"), 6],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("obj"), sym("i64"), [sym("-"), sym("w"), 6]],
                        [sym("sign"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]],
                        [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("sign"), 0], [sym("u>"), sym("nl"), 2]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_int_ovf"]],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("u"), sym("i64"), 0]],
                        [
                            sym("if"),
                            [sym(">"), sym("nl"), 0],
                            [
                                sym("let"),
                                [[sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("obj"), 24]]]],
                                [sym("set!"), sym("u"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), 0]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("nl"), 2],
                                    [
                                        sym("set!"),
                                        sym("u"),
                                        [
                                            sym("or"),
                                            sym("u"),
                                            [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), 4]], 32]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("u")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_val_to_i32",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("x"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("v")]]],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("x"), -2147483648], [sym(">"), sym("x"), 2147483647]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_int_ovf"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("ret"), sym("x")]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_val_to_u32",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("x"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("v")]]],
                [
                    sym("if"),
                    [sym("u>"), sym("x"), 4294967295],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_int_ovf"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("ret"), sym("x")]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_val_to_f64",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_f64_unbox", sym("v")]
        ],
        [
            sym("routine"),
            "rt_ffi_val_to_f32",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("f32")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("d"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("v")]]],
                [sym("ret"), [sym("f64->f32"), sym("d")]]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_val_to_bool",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), [sym("val->i64"), sym("v")], 7], [sym("ret"), 0], [sym("ret"), 1]]
        ],
        [
            sym("routine"),
            "rt_ffi_box_f64",
            [[sym("x"), sym("f64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_f64_box", sym("x")]
        ],
        [
            sym("routine"),
            "rt_ffi_bool_to_val",
            [[sym("b"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("b"), 0],
                [sym("ret"), [None]],
                [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0]]
            ]
        ]
    ]

# Marshal C strings and unwind temporary allocations.
# local
def xa_air_rt_pal_ffi_strings_and_cleanup():
    return [
        [
            sym("routine"),
            "rt_ffi_cstr_to_val",
            [[sym("p"), sym("i64")]],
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
                [sym("=="), sym("p"), 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("let"),
                [[sym("n"), sym("i64"), 0], [sym("found"), sym("i64"), 0]],
                [
                    sym("impl"),
                    [
                        sym("wasm32"),
                        [
                            sym("let"),
                            [[sym("top"), sym("i64"), [sym("shl"), [sym("call"), "rt_wasm_memory_size"], 16]]],
                            [
                                sym("if"),
                                [sym("u>="), sym("p"), sym("top")],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("n"), 16777216],
                                [
                                    sym("if"),
                                    [sym("u>="), sym("n"), [sym("-"), sym("top"), sym("p")]],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("n")]], 0]
                                        ],
                                        0
                                    ],
                                    [sym("progn"), [sym("set!"), sym("found"), 1], [sym("break")]]
                                ],
                                [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                            ]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("while"),
                            [sym("<"), sym("n"), 16777216],
                            [
                                sym("if"),
                                [sym("u<"), [sym("+"), sym("p"), sym("n")], sym("p")],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_ptr_ovf"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("n")]], 0]
                                    ],
                                    0
                                ],
                                [sym("progn"), [sym("set!"), sym("found"), 1], [sym("break")]]
                            ],
                            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("found"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_cstr_term"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("n")]],
                        [sym("dst"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2], 16]]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("n"), 0],
                        [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("p")], sym("n")]
                    ],
                    [sym("ret"), sym("s")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_cbytes_to_val",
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
            [sym("if"), [sym("=="), sym("n"), 0], [sym("tailcall"), "rt_str_alloc", 0]],
            [
                sym("if"),
                [sym("=="), sym("p"), 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                    [sym("ret"), [None]]
                ]
            ],
            [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
            [
                sym("let*"),
                [
                    [sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("n")]],
                    [sym("dst"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2], 16]]
                ],
                [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("p")], sym("n")],
                [sym("ret"), sym("s")]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_val_to_cstr_buf",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_i64"]
            ],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("obj"), sym("i64"), [sym("-"), sym("w"), 2]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]],
                        [sym("src"), sym("i64"), [sym("+"), sym("obj"), 16]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("slen"), 268435456],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("u<="), [sym("+"), sym("i"), 8], sym("slen")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("x"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("src"), sym("i")]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [
                                        sym("and"),
                                        [sym("and"), [sym("-"), sym("x"), 72340172838076673], [sym("xor"), sym("x"), -1]],
                                        -9187201950435737472
                                    ],
                                    0
                                ],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_cstr_nul"]],
                                    [sym("ret"), 0]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("slen")],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("src"), sym("i")]], 0]
                                ],
                                0
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_cstr_nul"]],
                                [sym("ret"), 0]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("if"),
                        [sym("u<"), sym("slen"), 1024],
                        [
                            sym("let*"),
                            [
                                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                [
                                    sym("top"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70080]], 0]
                                ],
                                [sym("need"), sym("i64"), [sym("and"), [sym("+"), sym("slen"), 32], -16]]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym(">="), sym("top"), 0], [sym("u<="), [sym("+"), sym("top"), sym("need")], 2048]],
                                [
                                    sym("let"),
                                    [[sym("node"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 70144], sym("top")]]],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("node")],
                                        0,
                                        [sym("tc-load"), sym("ffi-cleanup-top")]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("node")], 8, 0],
                                    [sym("tc-store"), sym("ffi-cleanup-top"), sym("node")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("tc"), 70080]],
                                        0,
                                        [sym("+"), sym("top"), sym("need")]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("slen"), 0],
                                        [
                                            sym("memcpy"),
                                            [sym("i64->ptr"), [sym("+"), sym("node"), 16]],
                                            [sym("i64->ptr"), sym("src")],
                                            sym("slen")
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("node"), 16], sym("slen")]],
                                        0,
                                        [sym("trunc"), sym("i8"), 0]
                                    ],
                                    [sym("ret"), [sym("+"), sym("node"), 16]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("tot"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), sym("slen"), 17], 4095], -4096]],
                            [sym("m"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", sym("tot")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0]]
                        ],
                        [
                            sym("let"),
                            [[sym("prev"), sym("i64"), [sym("tc-load"), sym("ffi-cleanup-top")]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 0, sym("prev")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 8, sym("tot")],
                            [sym("tc-store"), sym("ffi-cleanup-top"), sym("m")]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("slen"), 0],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), sym("m"), 16]],
                                [sym("i64->ptr"), sym("src")],
                                sym("slen")
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("m"), 16], sym("slen")]],
                            0,
                            [sym("trunc"), sym("i8"), 0]
                        ],
                        [sym("ret"), [sym("+"), sym("m"), 16]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_cleanup_free_node",
            [[sym("node"), sym("i64")], [sym("sz"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("sz"), 0],
                [
                    sym("let"),
                    [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 70080]],
                        0,
                        [sym("-"), sym("node"), [sym("+"), sym("tc"), 70144]]
                    ],
                    [sym("ret")]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("sz"), 1],
                [
                    sym("let"),
                    [
                        [sym("np"), sym("ptr"), [sym("i64->ptr"), sym("node")]],
                        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
                    ],
                    [sym("store"), sym("i64"), sym("np"), 16, 0],
                    [sym("store"), sym("i64"), sym("np"), 24, 0],
                    [sym("store"), sym("i64"), sym("np"), 32, 0],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 74224]],
                        0,
                        [sym("load"), sym("i64"), sym("np"), 40]
                    ],
                    [sym("ret")]
                ]
            ],
            [sym("call-void"), "rt_pal_munmap_raw", sym("node"), sym("sz")]
        ],
        [
            sym("routine"),
            "rt_ffi_cleanup_pop_one",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("cur"), sym("i64"), [sym("tc-load"), sym("ffi-cleanup-top")]]],
                [
                    sym("if"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let"),
                        [
                            [sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                            [sym("sz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                        ],
                        [sym("tc-store"), sym("ffi-cleanup-top"), sym("prev")],
                        [sym("call-void"), "rt_ffi_cleanup_free_node", sym("cur"), sym("sz")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_cleanup_unwind",
            [[sym("target_top"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("cur"), sym("i64"), [sym("tc-load"), sym("ffi-cleanup-top")]]],
                [
                    sym("while"),
                    [sym("and"), [sym("!="), sym("cur"), 0], [sym("!="), sym("cur"), sym("target_top")]],
                    [
                        sym("let"),
                        [
                            [sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                            [sym("sz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                        ],
                        [sym("tc-store"), sym("ffi-cleanup-top"), sym("prev")],
                        [sym("call-void"), "rt_ffi_cleanup_free_node", sym("cur"), sym("sz")],
                        [sym("set!"), sym("cur"), sym("prev")]
                    ]
                ],
                [sym("tc-store"), sym("ffi-cleanup-top"), sym("target_top")]
            ]
        ]
    ]

# Track FFI errors and implement checked pointer arithmetic.
# local
def xa_air_rt_pal_ffi_errors_and_pointers():
    return [
        [
            sym("routine"),
            "rt_lib_err_active_add",
            [[sym("delta"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("xadd"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_err_active"]],
                        0,
                        sym("delta")
                    ],
                    [sym("ret")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_set_last_err",
            [[sym("msg_ptr"), sym("i64")], [sym("msg_len"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("dst"), sym("i64"), [sym("+"), sym("tc"), 65536]],
                    [
                        sym("n"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("<"), sym("msg_len"), 0],
                            0,
                            [sym("if"), [sym(">"), sym("msg_len"), 1023], 1023, sym("msg_len")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("msg_ptr"), 0], [sym(">"), sym("n"), 0]],
                    [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("msg_ptr")], sym("n")]
                ],
                [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), [sym("+"), sym("dst"), sym("n")]],
                    0,
                    [sym("trunc"), sym("i8"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("ffi-last-err")], 0],
                    [
                        sym("progn"),
                        [sym("tc-store"), sym("ffi-last-err"), 1],
                        [sym("call-void"), "rt_lib_err_active_add", 1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_clear_last_err",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("tc-load"), sym("ffi-last-err")], 0],
                [
                    sym("progn"),
                    [sym("tc-store"), sym("ffi-last-err"), 0],
                    [sym("call-void"), "rt_lib_err_active_add", -1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_set_last_err_val",
            [[sym("v"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_ffi_handle_poison_busy"],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 2],
                    [
                        sym("let*"),
                        [
                            [sym("obj"), sym("i64"), [sym("-"), sym("w"), 2]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]]
                        ],
                        [sym("call-void"), "rt_ffi_set_last_err", [sym("+"), sym("obj"), 16], sym("slen")],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("fb"), sym("i64"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_ffi_generic_err"]], 2]],
                        [sym("fblen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fb")], 8]]
                    ],
                    [sym("call-void"), "rt_ffi_set_last_err", [sym("+"), sym("fb"), 16], sym("fblen")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_ptr_add_raw",
            [[sym("p"), sym("i64")], [sym("off"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("p"), 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                    [sym("ret"), 0]
                ]
            ],
            [
                sym("impl"),
                [
                    sym("wasm32"),
                    [
                        sym("let"),
                        [[sym("top"), sym("i64"), [sym("shl"), [sym("call"), "rt_wasm_memory_size"], 16]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("u>"), sym("p"), sym("top")],
                                [sym("and"), [sym(">="), sym("off"), 0], [sym("u>"), sym("off"), [sym("-"), sym("top"), sym("p")]]],
                                [sym("and"), [sym("<"), sym("off"), 0], [sym("u>"), [sym("-"), 0, sym("off")], sym("p")]]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                                [sym("ret"), 0]
                            ]
                        ]
                    ]
                ],
                [sym("portable"), [sym("progn")]]
            ],
            [
                sym("let"),
                [[sym("res"), sym("i64"), [sym("+"), sym("p"), sym("off")]]],
                [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("off"), 0], [sym("u<"), sym("res"), sym("p")]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_ptr_ovf"]],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("<"), sym("off"), 0], [sym("u>"), sym("res"), sym("p")]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_ptr_ovf"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("ret"), sym("res")]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_ptr_add",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("wasm32"), [sym("progn")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                            [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                                [sym(">"), sym("wp"), 0]
                            ],
                            [
                                sym("let"),
                                [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym(">="), sym("sum"), 0],
                                        [
                                            sym("if"),
                                            [sym(">="), sym("wo"), 0],
                                            [sym(">="), sym("sum"), sym("wp")],
                                            [sym("<="), sym("sum"), sym("wp")]
                                        ]
                                    ],
                                    [sym("ret"), [sym("i64->val"), sym("sum")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("res"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [sym("tailcall"), "rt_ffi_u64_to_val", sym("res")]
            ]
        ]
    ]

# Read and write foreign byte buffers and decode foreign strings.
# local
def xa_air_rt_pal_ffi_bytes_and_strings():
    return [
        [
            sym("routine"),
            "rt_ffi_read_bytes",
            [[sym("pv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("if"), [sym(">"), sym("n"), 0], [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")]],
                [
                    sym("let*"),
                    [
                        [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16, sym("n")], 7], -8]],
                        [sym("raw"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("raw")]]
                    ],
                    [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 248]],
                    [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                    [
                        sym("if"),
                        [sym(">"), sym("n"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8], 0],
                            [
                                sym("impl"),
                                [sym("aarch64"), [sym("call"), "rt_ffi_memcpy_raw", [sym("+"), sym("raw"), 16], sym("p"), sym("n")]],
                                [
                                    sym("portable"),
                                    [
                                        sym("memcpy"),
                                        [sym("i64->ptr"), [sym("+"), sym("raw"), 16]],
                                        [sym("i64->ptr"), sym("p")],
                                        sym("n")
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("raw"), 5]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_bytes",
            [[sym("pv"), sym("val")], [sym("capv"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("impl"),
                [sym("wasm32"), [sym("tailcall"), "rt_ffi_write_bytes_slow", sym("pv"), sym("capv"), sym("b")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                            [sym("wc"), sym("i64"), [sym("val->i64"), sym("capv")]],
                            [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wc")], 7], 0],
                                [sym(">"), sym("wp"), 0],
                                [sym("u<="), sym("wc"), 2147483648]
                            ],
                            [
                                sym("let"),
                                [[sym("tg"), sym("i64"), [sym("and"), sym("wb"), 7]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tg"), 2],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("obj"), sym("i64"), [sym("-"), sym("wb"), 2]],
                                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("u<="), sym("n"), [sym("shr"), sym("wc"), 3]],
                                            [
                                                sym("tailcall"),
                                                "rt_ffi_memcpy_raw",
                                                [sym("shr"), sym("wp"), 3],
                                                [sym("+"), sym("obj"), 16],
                                                sym("n")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("tg"), 5],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("obj"), sym("i64"), [sym("-"), sym("wb"), 5]],
                                                [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("and"), sym("hdr"), 248], 248],
                                                [
                                                    sym("let"),
                                                    [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]]],
                                                    [
                                                        sym("if"),
                                                        [sym("u<="), sym("n"), [sym("shr"), sym("wc"), 3]],
                                                        [
                                                            sym("tailcall"),
                                                            "rt_ffi_memcpy_raw",
                                                            [sym("shr"), sym("wp"), 3],
                                                            [sym("+"), sym("obj"), 16],
                                                            sym("n")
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
            [sym("tailcall"), "rt_ffi_write_bytes_slow", sym("pv"), sym("capv"), sym("b")]
        ],
        [
            sym("routine"),
            "rt_ffi_write_bytes_slow",
            [[sym("pv"), sym("val")], [sym("capv"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("cap"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("capv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("w"), sym("i64"), [sym("val->i64"), sym("b")]],
                        [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tg"), 5],
                        [
                            sym("let*"),
                            [
                                [sym("obj"), sym("i64"), [sym("-"), sym("w"), 5]],
                                [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("hdr"), 248], 248],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_not_u8v_or_str"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("<"), sym("cap"), 0], [sym("u>"), sym("n"), sym("cap")]],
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
                                        [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
                                        [
                                            sym("memcpy"),
                                            [sym("i64->ptr"), sym("p")],
                                            [sym("i64->ptr"), [sym("+"), sym("obj"), 16]],
                                            sym("n")
                                        ]
                                    ]
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("tg"), 2],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_not_u8v_or_str"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("obj"), sym("i64"), [sym("-"), sym("w"), 2]],
                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("cap"), 0], [sym("u>"), sym("n"), sym("cap")]],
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
                                [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("p")],
                                    [sym("i64->ptr"), [sym("+"), sym("obj"), 16]],
                                    sym("n")
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_str",
            [[sym("pv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("if"), [sym(">"), sym("n"), 0], [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")]],
                [
                    sym("let*"),
                    [
                        [sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("n")]],
                        [sym("dst"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2], 16]]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("n"), 0],
                        [
                            sym("impl"),
                            [sym("aarch64"), [sym("call"), "rt_ffi_memcpy_raw", sym("dst"), sym("p"), sym("n")]],
                            [
                                sym("portable"),
                                [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("p")], sym("n")]
                            ]
                        ]
                    ],
                    [sym("ret"), sym("s")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_cstr",
            [[sym("pv"), sym("val")], [sym("maxv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("max_n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("maxv")]]
                ],
                [sym("if"), [sym("=="), sym("p"), 0], [sym("ret"), [None]]],
                [
                    sym("if"),
                    [sym("<"), sym("max_n"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("lim"), sym("i64"), [sym("if"), [sym(">"), sym("max_n"), 16777216], 16777216, sym("max_n")]],
                        [sym("top"), sym("i64"), 0],
                        [sym("n"), sym("i64"), 0],
                        [sym("found"), sym("i64"), 0]
                    ],
                    [
                        sym("impl"),
                        [
                            sym("wasm32"),
                            [sym("set!"), sym("top"), [sym("shl"), [sym("call"), "rt_wasm_memory_size"], 16]],
                            [
                                sym("if"),
                                [sym("u>"), sym("p"), sym("top")],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                                    [sym("ret"), [None]]
                                ]
                            ]
                        ],
                        [sym("portable"), [sym("progn")]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("n"), sym("lim")],
                        [
                            sym("let"),
                            [[sym("addr"), sym("i64"), [sym("+"), sym("p"), sym("n")]]],
                            [
                                sym("if"),
                                [sym("and"), [sym(">"), sym("n"), 0], [sym("u<"), sym("addr"), sym("p")]],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_ptr_ovf"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("impl"),
                                [
                                    sym("wasm32"),
                                    [
                                        sym("if"),
                                        [sym("u>="), sym("addr"), sym("top")],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                                            [sym("ret"), [None]]
                                        ]
                                    ]
                                ],
                                [sym("portable"), [sym("progn")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("addr")], 0]],
                                    0
                                ],
                                [sym("progn"), [sym("set!"), sym("found"), 1], [sym("break")]]
                            ]
                        ],
                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("found"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_cstr_term"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("n")]],
                            [sym("dst"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2], 16]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("n"), 0],
                            [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("p")], sym("n")]
                        ],
                        [sym("ret"), sym("s")]
                    ]
                ]
            ]
        ]
    ]

# Read and write foreign i64 and f64 values.
# Non-allocating (nogc) fixed-width scalar FFI reads/writes (`ffi-read-i64-fx`, `ffi-read-i32`, `ffi-read-u32`, `ffi-write-i32`).
# Unlike `rt_ffi_read_i64`, `rt_ffi_read_i64_fx` traps on 61-bit fixnum overflow instead of allocating a BigInt,
# preserving `nogc` and `no-heap-regs` across FFI callers.
# local
def xa_air_rt_pal_ffi_i32_and_fx_scalars():
    return [
        [
            sym("routine"),
            "rt_ffi_read_i64_fx",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("x"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]], 0]],
                                    [sym("s"), sym("i64"), [sym("shl"), sym("x"), 3]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("sar"), sym("s"), 3], sym("x")],
                                    [sym("ret"), [sym("i64->val"), sym("s")]]
                                ],
                                [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_int_ovf"]],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                [
                    sym("let*"),
                    [
                        [sym("x"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("addr")], 0]],
                        [sym("s"), sym("i64"), [sym("shl"), sym("x"), 3]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("sar"), sym("s"), 3], sym("x")],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_int_ovf"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), sym("s")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_i32",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("w"), sym("i32"), [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]], 0]]],
                                [sym("ret"), [sym("i64->val"), [sym("shl"), [sym("sext"), sym("i64"), sym("w")], 3]]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                [
                    sym("let"),
                    [[sym("w"), sym("i32"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("addr")], 0]]],
                    [sym("ret"), [sym("i64->val"), [sym("shl"), [sym("sext"), sym("i64"), sym("w")], 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_u32",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("w"), sym("i32"), [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]], 0]]],
                                [sym("ret"), [sym("i64->val"), [sym("shl"), [sym("zext"), sym("i64"), sym("w")], 3]]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                [
                    sym("let"),
                    [[sym("w"), sym("i32"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("addr")], 0]]],
                    [sym("ret"), [sym("i64->val"), [sym("shl"), [sym("zext"), sym("i64"), sym("w")], 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_i32",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]],
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), [sym("or"), sym("wp"), sym("wo")], sym("wv")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]],
                            [sym("iv"), sym("i64"), [sym("sar"), sym("wv"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ],
                                [sym("u<="), [sym("+"), sym("iv"), 2147483648], 6442450943]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i32"),
                                    [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]],
                                    0,
                                    [sym("trunc"), sym("i32"), sym("iv")]
                                ],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]],
                    [sym("x"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("x"), -2147483648], [sym(">"), sym("x"), 4294967295]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_int_ovf"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("addr")], 0, [sym("trunc"), sym("i32"), sym("x")]],
                [sym("ret"), [None]]
            ]
        ]
    ]

# Builtin (ffi-read-i64 p off): signed 64-bit load.
# local
def xa_air_rt_pal_ffi_wide_scalars():
    return [
        [
            sym("routine"),
            "rt_ffi_read_i64",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("x"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]], 0]],
                                    [sym("s"), sym("i64"), [sym("shl"), sym("x"), 3]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("sar"), sym("s"), 3], sym("x")],
                                    [sym("ret"), [sym("i64->val"), sym("s")]]
                                ],
                                [sym("tailcall"), "rt_i64_to_val", sym("x")]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                [
                    sym("let"),
                    [[sym("x"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("addr")], 0]]],
                    [sym("tailcall"), "rt_ffi_i64_to_val", sym("x")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_i64",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]],
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), [sym("or"), sym("wp"), sym("wo")], sym("wv")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]],
                                    0,
                                    [sym("sar"), sym("wv"), 3]
                                ],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                [
                    sym("let"),
                    [[sym("x"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("v")]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("addr")], 0, sym("x")],
                    [sym("ret"), [None]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_f64",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            [
                                sym("tailcall"),
                                "rt_f64_box",
                                [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]], 0]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                [
                    sym("let"),
                    [[sym("x"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("addr")], 0]]],
                    [sym("tailcall"), "rt_f64_box", sym("x")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_f64",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("x"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("v")]]],
                                [sym("store"), sym("f64"), [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]], 0, sym("x")],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                [
                    sym("let"),
                    [[sym("x"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("v")]]],
                    [sym("store"), sym("f64"), [sym("i64->ptr"), sym("addr")], 0, sym("x")],
                    [sym("ret"), [None]]
                ]
            ]
        ]
    ]

# Secret key storage outside the moving GC heap: a page-aligned anonymous mapping excluded from core dumps and
# dropped from fork children, plus a wipe that the optimizer can never merge, sink or delete.
# local
def xa_air_rt_pal_ffi_secret_memory():
    return [
        [
            sym("routine"),
            "rt_ffi_secret_alloc",
            [[sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]], [sym("lk"), sym("i64"), 0]],
                [
                    sym("if"),
                    [sym("<"), sym("n"), 0],
                    [sym("progn"), [sym("set!"), sym("n"), [sym("-"), 0, sym("n")]], [sym("set!"), sym("lk"), 1]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("sz"), sym("i64"), [sym("and"), [sym("+"), sym("n"), 4095], -4096]],
                        [sym("m"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", sym("sz")]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                        [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                    ],
                    [sym("call"), "rt_pal_madvise", sym("m"), sym("sz"), 16],
                    [sym("call"), "rt_pal_madvise", sym("m"), sym("sz"), 18],
                    [
                        sym("if"),
                        [sym("!="), sym("lk"), 0],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("m")],
                            0,
                            [sym("call"), "rt_pal_mlock", sym("m"), sym("sz")]
                        ]
                    ],
                    [sym("tailcall"), "rt_ffi_u64_to_val", sym("m")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_zeroize",
            [[sym("pv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("d"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("d"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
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
                        [sym("call"), "rt_ffi_ptr_add_raw", sym("d"), sym("n")],
                        [
                            sym("let"),
                            [[sym("i"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [
                                    sym("and"),
                                    [sym("<"), sym("i"), sym("n")],
                                    [sym("!="), [sym("and"), [sym("+"), sym("d"), sym("i")], 7], 0]
                                ],
                                [
                                    sym("store-rel"),
                                    sym("i8"),
                                    [sym("i64->ptr"), [sym("+"), sym("d"), sym("i")]],
                                    0,
                                    [sym("trunc"), sym("i8"), 0]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [
                                sym("while"),
                                [sym("<="), [sym("+"), sym("i"), 8], sym("n")],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("d"), sym("i")]], 0, 0],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("n")],
                                [
                                    sym("store-rel"),
                                    sym("i8"),
                                    [sym("i64->ptr"), [sym("+"), sym("d"), sym("i")]],
                                    0,
                                    [sym("trunc"), sym("i8"), 0]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ],
                        [sym("fence")]
                    ]
                ],
                [sym("tailcall"), "rt_ffi_i64_to_val", sym("n")]
            ]
        ]
    ]

# Read and write foreign u8 values and provide byte copy and fill.
# local
def xa_air_rt_pal_ffi_byte_memory():
    return [
        [
            sym("routine"),
            "rt_ffi_read_u8",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("b"), sym("i8"), [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]], 0]]],
                                [sym("ret"), [sym("i64->val"), [sym("shl"), [sym("zext"), sym("i64"), sym("b")], 3]]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("b"), sym("i8"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("addr")], 0]]],
                    [sym("ret"), [sym("i64->val"), [sym("shl"), [sym("zext"), sym("i64"), sym("b")], 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_u8",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")], [sym("bv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("bv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), [sym("or"), sym("wp"), sym("wo")], sym("wb")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]],
                            [sym("bi"), sym("i64"), [sym("sar"), sym("wb"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [
                                    sym("and"),
                                    [sym(">"), sym("sum"), 0],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("wo"), 0],
                                        [sym(">="), sym("sum"), sym("wp")],
                                        [sym("<="), sym("sum"), sym("wp")]
                                    ]
                                ],
                                [sym("and"), [sym(">="), sym("bi"), 0], [sym("<="), sym("bi"), 255]]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]],
                                    0,
                                    [sym("trunc"), sym("i8"), sym("bi")]
                                ],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]],
                    [sym("bi"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("bv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("bi"), 0], [sym(">"), sym("bi"), 255]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_int_ovf"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("addr")], 0, [sym("trunc"), sym("i8"), sym("bi")]],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_memcpy",
            [[sym("dstv"), sym("val")], [sym("srcv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("dstv")]],
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("srcv")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), [sym("or"), [sym("or"), sym("wd"), sym("ws")], sym("wn")], 7], 0],
                        [sym("<="), sym("wd"), 0],
                        [sym("<="), sym("ws"), 0],
                        [sym("u>"), sym("wn"), 2147483648]
                    ],
                    [sym("tailcall"), "rt_ffi_memcpy_slow", sym("dstv"), sym("srcv"), sym("nv")]
                ],
                [
                    sym("tailcall"),
                    "rt_ffi_memcpy_raw",
                    [sym("shr"), sym("wd"), 3],
                    [sym("shr"), sym("ws"), 3],
                    [sym("shr"), sym("wn"), 3]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_memset",
            [[sym("dstv"), sym("val")], [sym("bv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("d"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("dstv")]],
                    [sym("bi"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("bv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("d"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("bi"), 0], [sym(">"), sym("bi"), 255]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_int_ovf"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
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
                        [sym("call"), "rt_ffi_ptr_add_raw", sym("d"), sym("n")],
                        [
                            sym("let"),
                            [
                                [sym("i"), sym("i64"), 0],
                                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
                                [sym("bb"), sym("i8"), [sym("trunc"), sym("i8"), sym("bi")]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("n")],
                                [sym("store"), sym("i8"), sym("dp"), sym("i"), sym("bb")],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_ffi_i64_to_val", sym("n")]
            ]
        ]
    ]

# Copy foreign f64 arrays to and from runtime vectors.
# local
def xa_air_rt_pal_ffi_f64_vectors():
    return [
        [
            sym("routine"),
            "rt_ffi_read_f64_vec",
            [[sym("pv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 33554432]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("n"), 0],
                    [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), [sym("shl"), sym("n"), 3]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("n"), 3]]],
                        [sym("raw"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("raw")]]
                    ],
                    [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 56]],
                    [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                    [
                        sym("if"),
                        [sym(">"), sym("n"), 0],
                        [
                            sym("impl"),
                            [
                                sym("aarch64"),
                                [sym("call"), "rt_ffi_memcpy_raw", [sym("+"), sym("raw"), 16], sym("p"), [sym("shl"), sym("n"), 3]]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("+"), sym("raw"), 16]],
                                    [sym("i64->ptr"), sym("p")],
                                    [sym("shl"), sym("n"), 3]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("raw"), 5]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_f64_vec_into",
            [[sym("dstv"), sym("val")], [sym("pv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("wd"), sym("i64"), [sym("val->i64"), sym("dstv")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wd"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wd")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("ov"), sym("i64"), [sym("-"), sym("wd"), 5]],
                        [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("hdr"), 248], 56],
                        [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wd")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("nchk"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]],
                            [sym("dlen0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("nchk"), 0], [sym("!="), sym("nchk"), sym("dlen0")]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ],
                    [sym("tailcall"), "rt_ffi_read_f64_vec", sym("pv"), sym("nv")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_ffi_read_f64_vec_into",
            [[sym("dstv"), sym("val")], [sym("pv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("wd"), sym("i64"), [sym("val->i64"), sym("dstv")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wd"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wd")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("ov"), sym("i64"), [sym("-"), sym("wd"), 5]],
                        [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("hdr"), 248], 56],
                        [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wd")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("nchk"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]],
                            [
                                sym("dlen0"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wd"), 5]], 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("nchk"), 0], [sym("!="), sym("nchk"), sym("dlen0")]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                            [sym("lo"), sym("i64"), [sym("select"), [sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("or"), [sym("u<"), sym("ov"), sym("lo")], [sym("u>="), sym("ov"), sym("ne")]],
                                [
                                    sym("or"),
                                    [sym("!="), sym("ab"), 0],
                                    [sym("!="), [sym("tc-load"), sym("arena-depth")], 0],
                                    [
                                        sym("and"),
                                        [sym("!="), [sym("tc-load"), sym("sandbox")], 0],
                                        [sym("!="), [sym("tc-load"), sym("sandbox")], 3]
                                    ],
                                    [sym("u<"), sym("ov"), [sym("tc-load"), sym("old-start")]],
                                    [sym("u>="), sym("ov"), [sym("tc-load"), sym("old-bump")]]
                                ]
                            ],
                            [sym("tailcall"), "rt_ffi_read_f64_vec", sym("pv"), sym("nv")]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                            [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]],
                            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("p"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("n"), 0], [sym("!="), sym("n"), sym("dlen")]],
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
                                [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), [sym("shl"), sym("n"), 3]],
                                [
                                    sym("impl"),
                                    [
                                        sym("aarch64"),
                                        [sym("call"), "rt_ffi_memcpy_raw", [sym("+"), sym("ov"), 16], sym("p"), [sym("shl"), sym("n"), 3]]
                                    ],
                                    [
                                        sym("portable"),
                                        [
                                            sym("memcpy"),
                                            [sym("i64->ptr"), [sym("+"), sym("ov"), 16]],
                                            [sym("i64->ptr"), sym("p")],
                                            [sym("shl"), sym("n"), 3]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("dstv")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_f64_vec",
            [[sym("pv"), sym("val")], [sym("capv"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("cap"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("capv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("w"), 7], 5],
                        [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("w")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ov"), sym("i64"), [sym("-"), sym("w"), 5]],
                            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("hdr"), 248], 56],
                            [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("w")]
                        ],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8]]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("cap"), 0], [sym("u>"), sym("n"), sym("cap")]],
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
                                    [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), [sym("shl"), sym("n"), 3]],
                                    [
                                        sym("impl"),
                                        [
                                            sym("aarch64"),
                                            [sym("call"), "rt_ffi_memcpy_raw", sym("p"), [sym("+"), sym("ov"), 16], [sym("shl"), sym("n"), 3]]
                                        ],
                                        [
                                            sym("portable"),
                                            [
                                                sym("memcpy"),
                                                [sym("i64->ptr"), sym("p")],
                                                [sym("i64->ptr"), [sym("+"), sym("ov"), 16]],
                                                [sym("shl"), sym("n"), 3]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("tailcall"), "rt_ffi_i64_to_val", sym("n")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Copy foreign i64 arrays to and from runtime vectors.
# local
def xa_air_rt_pal_ffi_i64_vectors():
    return [
        [
            sym("routine"),
            "rt_ffi_read_i64_vec",
            [[sym("pv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 33554432]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("n"), 0],
                    [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), [sym("shl"), sym("n"), 3]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("n"), 3]]],
                        [sym("raw"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("raw")]]
                    ],
                    [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 136]],
                    [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                    [
                        sym("if"),
                        [sym(">"), sym("n"), 0],
                        [
                            sym("impl"),
                            [
                                sym("aarch64"),
                                [sym("call"), "rt_ffi_memcpy_raw", [sym("+"), sym("raw"), 16], sym("p"), [sym("shl"), sym("n"), 3]]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("+"), sym("raw"), 16]],
                                    [sym("i64->ptr"), sym("p")],
                                    [sym("shl"), sym("n"), 3]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("raw"), 5]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_i64_vec",
            [[sym("pv"), sym("val")], [sym("capv"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("cap"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("capv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("w"), 7], 5],
                        [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ov"), sym("i64"), [sym("-"), sym("w"), 5]],
                            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("hdr"), 248], 136],
                            [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
                        ],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8]]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("cap"), 0], [sym("u>"), sym("n"), sym("cap")]],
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
                                    [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), [sym("shl"), sym("n"), 3]],
                                    [
                                        sym("impl"),
                                        [
                                            sym("aarch64"),
                                            [sym("call"), "rt_ffi_memcpy_raw", sym("p"), [sym("+"), sym("ov"), 16], [sym("shl"), sym("n"), 3]]
                                        ],
                                        [
                                            sym("portable"),
                                            [
                                                sym("memcpy"),
                                                [sym("i64->ptr"), sym("p")],
                                                [sym("i64->ptr"), [sym("+"), sym("ov"), 16]],
                                                [sym("shl"), sym("n"), 3]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("tailcall"), "rt_ffi_i64_to_val", sym("n")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Supply the AVX2 and NEON variants of the foreign f64 dot kernel.
# local
def xa_air_rt_pal_ffi_dot_avx():
    return [
        [
            sym("routine"),
            "rt_pal_f64_dot_avx",
            [[sym("pa"), sym("ptr")], [sym("pb"), sym("ptr")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("y0"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y1"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y2"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y3"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("lim32"), sym("i64"), [sym("and"), sym("m"), -32]],
                            [sym("res"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim32")],
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 0],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 0],
                                    sym("y0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y1"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 32],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 32],
                                    sym("y1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y2"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 64],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 64],
                                    sym("y2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y3"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 96],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 96],
                                    sym("y3")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 128],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 128],
                                    sym("y0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y1"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 160],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 160],
                                    sym("y1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y2"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 192],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 192],
                                    sym("y2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y3"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 224],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 224],
                                    sym("y3")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 256]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 256]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 32]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("y0"),
                                    [
                                        sym("vfma"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 0],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 0],
                                        sym("y0")
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("y1"),
                                    [
                                        sym("vfma"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 32],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 32],
                                        sym("y1")
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("y2"),
                                    [
                                        sym("vfma"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 64],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 64],
                                        sym("y2")
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("y3"),
                                    [
                                        sym("vfma"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 96],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 96],
                                        sym("y3")
                                    ]
                                ],
                                [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 128]],
                                [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 128]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                            ]
                        ],
                        [sym("set!"), sym("y0"), [sym("vadd"), sym("y0"), sym("y1")]],
                        [sym("set!"), sym("y2"), [sym("vadd"), sym("y2"), sym("y3")]],
                        [sym("set!"), sym("y0"), [sym("vadd"), sym("y0"), sym("y2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 0],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 0],
                                    sym("y0")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 32]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("hi"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("y0"), 1]],
                                [sym("lo"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("y0"), 0]]
                            ],
                            [sym("vzeroupper")],
                            [
                                sym("let"),
                                [[sym("x"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("lo"), sym("hi")]]],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                                    [
                                        sym("progn"),
                                        [
                                            sym("set!"),
                                            sym("x"),
                                            [
                                                sym("vadd"),
                                                sym("x"),
                                                [
                                                    sym("vmul"),
                                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                                        [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("res"),
                                    [sym("fadd"), [sym("vget"), sym("f64"), sym("x"), 0], [sym("vget"), sym("f64"), sym("x"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("k"), sym("m")],
                                    [
                                        sym("set!"),
                                        sym("res"),
                                        [
                                            sym("fadd"),
                                            sym("res"),
                                            [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], [sym("load"), sym("f64"), sym("cb"), 0]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("a0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("res"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("set!"),
                                sym("a0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0],
                                    sym("a0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 16],
                                    sym("b0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a1"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 32],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 32],
                                    sym("a1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b1"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 48],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 48],
                                    sym("b1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a2"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 64],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 64],
                                    sym("a2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b2"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 80],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 80],
                                    sym("b2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a3"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 96],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 96],
                                    sym("a3")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b3"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 112],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 112],
                                    sym("b3")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 128]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 128]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                        ],
                        [sym("set!"), sym("a0"), [sym("vadd"), sym("a0"), sym("a1")]],
                        [sym("set!"), sym("b0"), [sym("vadd"), sym("b0"), sym("b1")]],
                        [sym("set!"), sym("a2"), [sym("vadd"), sym("a2"), sym("a3")]],
                        [sym("set!"), sym("b2"), [sym("vadd"), sym("b2"), sym("b3")]],
                        [sym("set!"), sym("a0"), [sym("vadd"), sym("a0"), sym("a2")]],
                        [sym("set!"), sym("b0"), [sym("vadd"), sym("b0"), sym("b2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                            [
                                sym("set!"),
                                sym("a0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0],
                                    sym("a0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 16],
                                    sym("b0")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 32]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [
                            sym("let"),
                            [[sym("x"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("a0"), sym("b0")]]],
                            [
                                sym("if"),
                                [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                                [
                                    sym("progn"),
                                    [
                                        sym("set!"),
                                        sym("x"),
                                        [
                                            sym("vadd"),
                                            sym("x"),
                                            [
                                                sym("vmul"),
                                                [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                                [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                                    [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("res"),
                                [sym("fadd"), [sym("vget"), sym("f64"), sym("x"), 0], [sym("vget"), sym("f64"), sym("x"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("k"), sym("m")],
                                [
                                    sym("set!"),
                                    sym("res"),
                                    [
                                        sym("fadd"),
                                        sym("res"),
                                        [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], [sym("load"), sym("f64"), sym("cb"), 0]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("res"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("set!"),
                                sym("res"),
                                [
                                    sym("fadd"),
                                    sym("res"),
                                    [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], [sym("load"), sym("f64"), sym("cb"), 0]]
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 8]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 8]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ]
            ]
        ]
    ]

# Supply the SSE and portable variants of the foreign f64 dot kernel.
# local
def xa_air_rt_pal_ffi_dot_sse():
    return [
        [
            sym("routine"),
            "rt_pal_f64_dot_sse",
            [[sym("pa"), sym("ptr")], [sym("pb"), sym("ptr")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("x0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("x1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("x2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("x3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim8"), sym("i64"), [sym("and"), sym("m"), -8]],
                            [sym("res"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim8")],
                            [
                                sym("set!"),
                                sym("x0"),
                                [
                                    sym("vadd"),
                                    sym("x0"),
                                    [
                                        sym("vmul"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("x1"),
                                [
                                    sym("vadd"),
                                    sym("x1"),
                                    [
                                        sym("vmul"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 16]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("x2"),
                                [
                                    sym("vadd"),
                                    sym("x2"),
                                    [
                                        sym("vmul"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 32],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 32]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("x3"),
                                [
                                    sym("vadd"),
                                    sym("x3"),
                                    [
                                        sym("vmul"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 48],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 48]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 64]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 64]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                        ],
                        [sym("set!"), sym("x0"), [sym("vadd"), sym("x0"), sym("x1")]],
                        [sym("set!"), sym("x2"), [sym("vadd"), sym("x2"), sym("x3")]],
                        [sym("set!"), sym("x0"), [sym("vadd"), sym("x0"), sym("x2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                            [
                                sym("set!"),
                                sym("x0"),
                                [
                                    sym("vadd"),
                                    sym("x0"),
                                    [
                                        sym("vmul"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                        ],
                        [
                            sym("set!"),
                            sym("res"),
                            [sym("fadd"), [sym("vget"), sym("f64"), sym("x0"), 0], [sym("vget"), sym("f64"), sym("x0"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("set!"),
                                sym("res"),
                                [
                                    sym("fadd"),
                                    sym("res"),
                                    [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], [sym("load"), sym("f64"), sym("cb"), 0]]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("a0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("res"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("set!"),
                                sym("a0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0],
                                    sym("a0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 16],
                                    sym("b0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a1"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 32],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 32],
                                    sym("a1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b1"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 48],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 48],
                                    sym("b1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a2"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 64],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 64],
                                    sym("a2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b2"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 80],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 80],
                                    sym("b2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a3"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 96],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 96],
                                    sym("a3")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b3"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 112],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 112],
                                    sym("b3")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 128]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 128]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                        ],
                        [sym("set!"), sym("a0"), [sym("vadd"), sym("a0"), sym("a1")]],
                        [sym("set!"), sym("b0"), [sym("vadd"), sym("b0"), sym("b1")]],
                        [sym("set!"), sym("a2"), [sym("vadd"), sym("a2"), sym("a3")]],
                        [sym("set!"), sym("b2"), [sym("vadd"), sym("b2"), sym("b3")]],
                        [sym("set!"), sym("a0"), [sym("vadd"), sym("a0"), sym("a2")]],
                        [sym("set!"), sym("b0"), [sym("vadd"), sym("b0"), sym("b2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                            [
                                sym("set!"),
                                sym("a0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0],
                                    sym("a0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 16],
                                    sym("b0")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 32]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [
                            sym("let"),
                            [[sym("x"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("a0"), sym("b0")]]],
                            [
                                sym("if"),
                                [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                                [
                                    sym("progn"),
                                    [
                                        sym("set!"),
                                        sym("x"),
                                        [
                                            sym("vadd"),
                                            sym("x"),
                                            [
                                                sym("vmul"),
                                                [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                                [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                                    [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("res"),
                                [sym("fadd"), [sym("vget"), sym("f64"), sym("x"), 0], [sym("vget"), sym("f64"), sym("x"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("k"), sym("m")],
                                [
                                    sym("set!"),
                                    sym("res"),
                                    [
                                        sym("fadd"),
                                        sym("res"),
                                        [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], [sym("load"), sym("f64"), sym("cb"), 0]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("res"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("set!"),
                                sym("res"),
                                [
                                    sym("fadd"),
                                    sym("res"),
                                    [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], [sym("load"), sym("f64"), sym("cb"), 0]]
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 8]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 8]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ]
            ]
        ]
    ]

# Single-pass AVX2+FMA3 (x86-64) / NEON (AArch64) fused dot(a,b) and norm2(b) kernel (m >= 4).
# Loads b[i] once into vector registers and drives 4 independent FMA chains for dot and 4 for norm2.
# Win64 allocates only xmm0..xmm5, too few for those eight live 256-bit accumulators, so it runs the 4-chain
# rt_pal_f64_dot_avx twice (dot(a,b), then dot(b,b)): same lane split and summation order, bit-identical results.
# local
def xa_air_rt_pal_ffi_dot_norm_avx():
    return [
        [
            sym("routine"),
            "rt_pal_f64_dot_norm_avx",
            [[sym("pa"), sym("ptr")], [sym("pb"), sym("ptr")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("f64"), sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64-pc-windows-msvc"),
                    [
                        sym("let"),
                        [
                            [sym("dres"), sym("f64"), [sym("call"), "rt_pal_f64_dot_avx", sym("pa"), sym("pb"), sym("m")]],
                            [sym("nres"), sym("f64"), [sym("call"), "rt_pal_f64_dot_avx", sym("pb"), sym("pb"), sym("m")]]
                        ],
                        [sym("ret"), sym("dres"), sym("nres")]
                    ]
                ],
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("d0"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("d1"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("d2"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("d3"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("n0"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("n1"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("n2"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("n3"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("dres"), sym("f64"), [sym("f"), 0.0]],
                            [sym("nres"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("let"),
                                [[sym("vb0"), [sym("vec"), sym("f64"), 4], [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("d0"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 0], sym("vb0"), sym("d0")]
                                ],
                                [sym("set!"), sym("n0"), [sym("vfma"), sym("vb0"), sym("vb0"), sym("n0")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("vb1"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 32]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("d1"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 32], sym("vb1"), sym("d1")]
                                ],
                                [sym("set!"), sym("n1"), [sym("vfma"), sym("vb1"), sym("vb1"), sym("n1")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("vb2"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 64]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("d2"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 64], sym("vb2"), sym("d2")]
                                ],
                                [sym("set!"), sym("n2"), [sym("vfma"), sym("vb2"), sym("vb2"), sym("n2")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("vb3"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 96]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("d3"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 96], sym("vb3"), sym("d3")]
                                ],
                                [sym("set!"), sym("n3"), [sym("vfma"), sym("vb3"), sym("vb3"), sym("n3")]]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 128]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 128]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                        ],
                        [sym("set!"), sym("d0"), [sym("vadd"), sym("d0"), sym("d1")]],
                        [sym("set!"), sym("d2"), [sym("vadd"), sym("d2"), sym("d3")]],
                        [sym("set!"), sym("d0"), [sym("vadd"), sym("d0"), sym("d2")]],
                        [sym("set!"), sym("n0"), [sym("vadd"), sym("n0"), sym("n1")]],
                        [sym("set!"), sym("n2"), [sym("vadd"), sym("n2"), sym("n3")]],
                        [sym("set!"), sym("n0"), [sym("vadd"), sym("n0"), sym("n2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                            [
                                sym("let"),
                                [[sym("vb"), [sym("vec"), sym("f64"), 4], [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("d0"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 0], sym("vb"), sym("d0")]
                                ],
                                [sym("set!"), sym("n0"), [sym("vfma"), sym("vb"), sym("vb"), sym("n0")]]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 32]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("dhi"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("d0"), 1]],
                                [sym("dlo"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("d0"), 0]],
                                [sym("nhi"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("n0"), 1]],
                                [sym("nlo"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("n0"), 0]]
                            ],
                            [sym("vzeroupper")],
                            [
                                sym("let"),
                                [
                                    [sym("dx"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("dlo"), sym("dhi")]],
                                    [sym("nx"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("nlo"), sym("nhi")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                                    [
                                        sym("let"),
                                        [[sym("vb"), [sym("vec"), sym("f64"), 2], [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]]],
                                        [
                                            sym("set!"),
                                            sym("dx"),
                                            [
                                                sym("vadd"),
                                                sym("dx"),
                                                [sym("vmul"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0], sym("vb")]
                                            ]
                                        ],
                                        [sym("set!"), sym("nx"), [sym("vadd"), sym("nx"), [sym("vmul"), sym("vb"), sym("vb")]]],
                                        [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                                        [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("dres"),
                                    [sym("fadd"), [sym("vget"), sym("f64"), sym("dx"), 0], [sym("vget"), sym("f64"), sym("dx"), 1]]
                                ],
                                [
                                    sym("set!"),
                                    sym("nres"),
                                    [sym("fadd"), [sym("vget"), sym("f64"), sym("nx"), 0], [sym("vget"), sym("f64"), sym("nx"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("k"), sym("m")],
                                    [
                                        sym("let"),
                                        [[sym("sb"), sym("f64"), [sym("load"), sym("f64"), sym("cb"), 0]]],
                                        [
                                            sym("set!"),
                                            sym("dres"),
                                            [sym("fadd"), sym("dres"), [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], sym("sb")]]
                                        ],
                                        [sym("set!"), sym("nres"), [sym("fadd"), sym("nres"), [sym("fmul"), sym("sb"), sym("sb")]]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("dres"), sym("nres")]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("d0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("d1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("d2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("d3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("n0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("n1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("n2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("n3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim8"), sym("i64"), [sym("and"), sym("m"), -8]],
                            [sym("dres"), sym("f64"), [sym("f"), 0.0]],
                            [sym("nres"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim8")],
                            [
                                sym("let"),
                                [[sym("vb0"), [sym("vec"), sym("f64"), 2], [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("d0"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0], sym("vb0"), sym("d0")]
                                ],
                                [sym("set!"), sym("n0"), [sym("vfma"), sym("vb0"), sym("vb0"), sym("n0")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("vb1"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 16]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("d1"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 16], sym("vb1"), sym("d1")]
                                ],
                                [sym("set!"), sym("n1"), [sym("vfma"), sym("vb1"), sym("vb1"), sym("n1")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("vb2"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 32]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("d2"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 32], sym("vb2"), sym("d2")]
                                ],
                                [sym("set!"), sym("n2"), [sym("vfma"), sym("vb2"), sym("vb2"), sym("n2")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("vb3"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 48]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("d3"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 48], sym("vb3"), sym("d3")]
                                ],
                                [sym("set!"), sym("n3"), [sym("vfma"), sym("vb3"), sym("vb3"), sym("n3")]]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 64]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 64]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                        ],
                        [sym("set!"), sym("d0"), [sym("vadd"), sym("d0"), sym("d1")]],
                        [sym("set!"), sym("d2"), [sym("vadd"), sym("d2"), sym("d3")]],
                        [sym("set!"), sym("d0"), [sym("vadd"), sym("d0"), sym("d2")]],
                        [sym("set!"), sym("n0"), [sym("vadd"), sym("n0"), sym("n1")]],
                        [sym("set!"), sym("n2"), [sym("vadd"), sym("n2"), sym("n3")]],
                        [sym("set!"), sym("n0"), [sym("vadd"), sym("n0"), sym("n2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                            [
                                sym("let"),
                                [[sym("vb"), [sym("vec"), sym("f64"), 2], [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("d0"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0], sym("vb"), sym("d0")]
                                ],
                                [sym("set!"), sym("n0"), [sym("vfma"), sym("vb"), sym("vb"), sym("n0")]]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                        ],
                        [
                            sym("set!"),
                            sym("dres"),
                            [sym("fadd"), [sym("vget"), sym("f64"), sym("d0"), 0], [sym("vget"), sym("f64"), sym("d0"), 1]]
                        ],
                        [
                            sym("set!"),
                            sym("nres"),
                            [sym("fadd"), [sym("vget"), sym("f64"), sym("n0"), 0], [sym("vget"), sym("f64"), sym("n0"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("let"),
                                [[sym("sb"), sym("f64"), [sym("load"), sym("f64"), sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("dres"),
                                    [sym("fadd"), sym("dres"), [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], sym("sb")]]
                                ],
                                [sym("set!"), sym("nres"), [sym("fadd"), sym("nres"), [sym("fmul"), sym("sb"), sym("sb")]]]
                            ]
                        ],
                        [sym("ret"), sym("dres"), sym("nres")]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("dres"), sym("f64"), [sym("f"), 0.0]],
                            [sym("nres"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("let"),
                                [[sym("sb"), sym("f64"), [sym("load"), sym("f64"), sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("dres"),
                                    [sym("fadd"), sym("dres"), [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], sym("sb")]]
                                ],
                                [sym("set!"), sym("nres"), [sym("fadd"), sym("nres"), [sym("fmul"), sym("sb"), sym("sb")]]]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 8]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 8]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("dres"), sym("nres")]
                    ]
                ]
            ]
        ]
    ]

# Supply the SSE and portable fused dot and norm kernel and its result boxing.
# local
def xa_air_rt_pal_ffi_dot_norm_sse():
    return [
        [
            sym("routine"),
            "rt_pal_f64_dot_norm_sse",
            [[sym("pa"), sym("ptr")], [sym("pb"), sym("ptr")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("f64"), sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("d0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("d1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("n0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("n1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim4"), sym("i64"), [sym("and"), sym("m"), -4]],
                            [sym("dres"), sym("f64"), [sym("f"), 0.0]],
                            [sym("nres"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim4")],
                            [
                                sym("let"),
                                [[sym("vb0"), [sym("vec"), sym("f64"), 2], [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("d0"),
                                    [
                                        sym("vadd"),
                                        sym("d0"),
                                        [sym("vmul"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0], sym("vb0")]
                                    ]
                                ],
                                [sym("set!"), sym("n0"), [sym("vadd"), sym("n0"), [sym("vmul"), sym("vb0"), sym("vb0")]]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("vb1"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 16]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("d1"),
                                    [
                                        sym("vadd"),
                                        sym("d1"),
                                        [sym("vmul"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 16], sym("vb1")]
                                    ]
                                ],
                                [sym("set!"), sym("n1"), [sym("vadd"), sym("n1"), [sym("vmul"), sym("vb1"), sym("vb1")]]]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 32]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [sym("set!"), sym("d0"), [sym("vadd"), sym("d0"), sym("d1")]],
                        [sym("set!"), sym("n0"), [sym("vadd"), sym("n0"), sym("n1")]],
                        [
                            sym("if"),
                            [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                            [
                                sym("let"),
                                [[sym("vb"), [sym("vec"), sym("f64"), 2], [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("d0"),
                                    [
                                        sym("vadd"),
                                        sym("d0"),
                                        [sym("vmul"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0], sym("vb")]
                                    ]
                                ],
                                [sym("set!"), sym("n0"), [sym("vadd"), sym("n0"), [sym("vmul"), sym("vb"), sym("vb")]]],
                                [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                                [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("dres"),
                            [sym("fadd"), [sym("vget"), sym("f64"), sym("d0"), 0], [sym("vget"), sym("f64"), sym("d0"), 1]]
                        ],
                        [
                            sym("set!"),
                            sym("nres"),
                            [sym("fadd"), [sym("vget"), sym("f64"), sym("n0"), 0], [sym("vget"), sym("f64"), sym("n0"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("let"),
                                [[sym("sb"), sym("f64"), [sym("load"), sym("f64"), sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("dres"),
                                    [sym("fadd"), sym("dres"), [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], sym("sb")]]
                                ],
                                [sym("set!"), sym("nres"), [sym("fadd"), sym("nres"), [sym("fmul"), sym("sb"), sym("sb")]]]
                            ]
                        ],
                        [sym("ret"), sym("dres"), sym("nres")]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("d0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("d1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("d2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("d3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("n0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("n1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("n2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("n3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim8"), sym("i64"), [sym("and"), sym("m"), -8]],
                            [sym("dres"), sym("f64"), [sym("f"), 0.0]],
                            [sym("nres"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim8")],
                            [
                                sym("let"),
                                [[sym("vb0"), [sym("vec"), sym("f64"), 2], [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("d0"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0], sym("vb0"), sym("d0")]
                                ],
                                [sym("set!"), sym("n0"), [sym("vfma"), sym("vb0"), sym("vb0"), sym("n0")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("vb1"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 16]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("d1"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 16], sym("vb1"), sym("d1")]
                                ],
                                [sym("set!"), sym("n1"), [sym("vfma"), sym("vb1"), sym("vb1"), sym("n1")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("vb2"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 32]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("d2"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 32], sym("vb2"), sym("d2")]
                                ],
                                [sym("set!"), sym("n2"), [sym("vfma"), sym("vb2"), sym("vb2"), sym("n2")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("vb3"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 48]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("d3"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 48], sym("vb3"), sym("d3")]
                                ],
                                [sym("set!"), sym("n3"), [sym("vfma"), sym("vb3"), sym("vb3"), sym("n3")]]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 64]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 64]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                        ],
                        [sym("set!"), sym("d0"), [sym("vadd"), sym("d0"), sym("d1")]],
                        [sym("set!"), sym("d2"), [sym("vadd"), sym("d2"), sym("d3")]],
                        [sym("set!"), sym("d0"), [sym("vadd"), sym("d0"), sym("d2")]],
                        [sym("set!"), sym("n0"), [sym("vadd"), sym("n0"), sym("n1")]],
                        [sym("set!"), sym("n2"), [sym("vadd"), sym("n2"), sym("n3")]],
                        [sym("set!"), sym("n0"), [sym("vadd"), sym("n0"), sym("n2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                            [
                                sym("let"),
                                [[sym("vb"), [sym("vec"), sym("f64"), 2], [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("d0"),
                                    [sym("vfma"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0], sym("vb"), sym("d0")]
                                ],
                                [sym("set!"), sym("n0"), [sym("vfma"), sym("vb"), sym("vb"), sym("n0")]]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                        ],
                        [
                            sym("set!"),
                            sym("dres"),
                            [sym("fadd"), [sym("vget"), sym("f64"), sym("d0"), 0], [sym("vget"), sym("f64"), sym("d0"), 1]]
                        ],
                        [
                            sym("set!"),
                            sym("nres"),
                            [sym("fadd"), [sym("vget"), sym("f64"), sym("n0"), 0], [sym("vget"), sym("f64"), sym("n0"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("let"),
                                [[sym("sb"), sym("f64"), [sym("load"), sym("f64"), sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("dres"),
                                    [sym("fadd"), sym("dres"), [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], sym("sb")]]
                                ],
                                [sym("set!"), sym("nres"), [sym("fadd"), sym("nres"), [sym("fmul"), sym("sb"), sym("sb")]]]
                            ]
                        ],
                        [sym("ret"), sym("dres"), sym("nres")]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("dres"), sym("f64"), [sym("f"), 0.0]],
                            [sym("nres"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("let"),
                                [[sym("sb"), sym("f64"), [sym("load"), sym("f64"), sym("cb"), 0]]],
                                [
                                    sym("set!"),
                                    sym("dres"),
                                    [sym("fadd"), sym("dres"), [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], sym("sb")]]
                                ],
                                [sym("set!"), sym("nres"), [sym("fadd"), sym("nres"), [sym("fmul"), sym("sb"), sym("sb")]]]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 8]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 8]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("dres"), sym("nres")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_f64_box2",
            [[sym("x"), sym("f64")], [sym("y"), sym("f64")]],
            sym("->"),
            [sym("val"), sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 32]]],
                [
                    sym("if"),
                    [sym("u<="), sym("nxt"), [sym("hl-get")]],
                    [
                        sym("progn"),
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                            [sym("store"), sym("i64"), sym("pp"), 0, 4312],
                            [sym("store"), sym("f64"), sym("pp"), 8, sym("x")],
                            [sym("store"), sym("i64"), sym("pp"), 16, 4312],
                            [sym("store"), sym("f64"), sym("pp"), 24, sym("y")],
                            [
                                sym("ret"),
                                [sym("i64->val"), [sym("or"), sym("cur"), 5]],
                                [sym("i64->val"), [sym("or"), [sym("+"), sym("cur"), 16], 5]]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("xb"), sym("i64"), [sym("f64->bits"), sym("x")]],
                            [sym("yb"), sym("i64"), [sym("f64->bits"), sym("y")]],
                            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 32]],
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                        ],
                        [sym("store"), sym("i64"), sym("pp"), 0, 4312],
                        [sym("store"), sym("i64"), sym("pp"), 8, sym("xb")],
                        [sym("store"), sym("i64"), sym("pp"), 16, 4312],
                        [sym("store"), sym("i64"), sym("pp"), 24, sym("yb")],
                        [
                            sym("ret"),
                            [sym("i64->val"), [sym("or"), sym("p"), 5]],
                            [sym("i64->val"), [sym("or"), [sym("+"), sym("p"), 16], 5]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Expose pointer-based dot operations and foreign buffer allocation.
# local
def xa_air_rt_pal_ffi_dot_and_allocation():
    return [
        [
            sym("routine"),
            "rt_ffi_f64_dot_ptr_u",
            [[sym("ap"), sym("val")], [sym("bp"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("tc-load"), sym("sandbox")], 0],
                [sym("call-void"), "rt_w1s_chk_cap", 512]
            ],
            [
                sym("let"),
                [
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("ap")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("bp")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wa"), [sym("or"), sym("wb"), sym("wn")]], 7], 0],
                        [sym(">="), [sym("or"), sym("wa"), sym("wb")], 0]
                    ],
                    [
                        sym("let"),
                        [[sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                                [sym("ret"), [sym("f"), 0.0]]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("f"), 0.0]]],
                        [
                            sym("let"),
                            [
                                [sym("a"), sym("i64"), [sym("sar"), sym("wa"), 3]],
                                [sym("b"), sym("i64"), [sym("sar"), sym("wb"), 3]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("a"), 0], [sym("=="), sym("b"), 0]],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                                    [sym("ret"), [sym("f"), 0.0]]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("n"), 4],
                                    [
                                        sym("!="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                        0
                                    ]
                                ],
                                [
                                    sym("tailcall"),
                                    "rt_pal_f64_dot_avx",
                                    [sym("i64->ptr"), sym("a")],
                                    [sym("i64->ptr"), sym("b")],
                                    sym("n")
                                ],
                                [
                                    sym("tailcall"),
                                    "rt_pal_f64_dot_sse",
                                    [sym("i64->ptr"), sym("a")],
                                    [sym("i64->ptr"), sym("b")],
                                    sym("n")
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("a"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("ap")]],
                    [sym("b"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("bp")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [sym("f"), 0.0]]
                    ]
                ],
                [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("f"), 0.0]]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("a"), 0], [sym("=="), sym("b"), 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [sym("f"), 0.0]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("a"), [sym("shl"), sym("n"), 3]],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("b"), [sym("shl"), sym("n"), 3]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">="), sym("n"), 4],
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                            0
                        ]
                    ],
                    [
                        sym("tailcall"),
                        "rt_pal_f64_dot_avx",
                        [sym("i64->ptr"), sym("a")],
                        [sym("i64->ptr"), sym("b")],
                        sym("n")
                    ],
                    [
                        sym("tailcall"),
                        "rt_pal_f64_dot_sse",
                        [sym("i64->ptr"), sym("a")],
                        [sym("i64->ptr"), sym("b")],
                        sym("n")
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_f64_dot_ptr",
            [[sym("ap"), sym("val")], [sym("bp"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_f64_box",
                [sym("call"), "rt_ffi_f64_dot_ptr_u", sym("ap"), sym("bp"), sym("nv")]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_f64_dot_norm_ptr",
            [[sym("ap"), sym("val")], [sym("bp"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val"), sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("tc-load"), sym("sandbox")], 0],
                [sym("call-void"), "rt_w1s_chk_cap", 512]
            ],
            [
                sym("let"),
                [
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("ap")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("bp")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wa"), [sym("or"), sym("wb"), sym("wn")]], 7], 0],
                        [sym(">="), [sym("or"), sym("wa"), sym("wb")], 0]
                    ],
                    [
                        sym("let"),
                        [[sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                                [sym("ret"), [None], [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("n"), 0],
                            [sym("tailcall"), "rt_pal_f64_box2", [sym("f"), 0.0], [sym("f"), 0.0]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("a"), sym("i64"), [sym("sar"), sym("wa"), 3]],
                                [sym("b"), sym("i64"), [sym("sar"), sym("wb"), 3]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("a"), 0], [sym("=="), sym("b"), 0]],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                                    [sym("ret"), [None], [None]]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("n"), 4],
                                    [
                                        sym("!="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                        0
                                    ]
                                ],
                                [
                                    sym("let-mv"),
                                    [[sym("d"), sym("f64")], [sym("n2"), sym("f64")]],
                                    [
                                        sym("call"),
                                        "rt_pal_f64_dot_norm_avx",
                                        [sym("i64->ptr"), sym("a")],
                                        [sym("i64->ptr"), sym("b")],
                                        sym("n")
                                    ],
                                    [sym("tailcall"), "rt_pal_f64_box2", sym("d"), sym("n2")]
                                ],
                                [
                                    sym("let-mv"),
                                    [[sym("d"), sym("f64")], [sym("n2"), sym("f64")]],
                                    [
                                        sym("call"),
                                        "rt_pal_f64_dot_norm_sse",
                                        [sym("i64->ptr"), sym("a")],
                                        [sym("i64->ptr"), sym("b")],
                                        sym("n")
                                    ],
                                    [sym("tailcall"), "rt_pal_f64_box2", sym("d"), sym("n2")]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("a"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("ap")]],
                    [sym("b"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("bp")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None], [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("n"), 0],
                    [sym("tailcall"), "rt_pal_f64_box2", [sym("f"), 0.0], [sym("f"), 0.0]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("a"), 0], [sym("=="), sym("b"), 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None], [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("a"), [sym("shl"), sym("n"), 3]],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("b"), [sym("shl"), sym("n"), 3]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">="), sym("n"), 4],
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                            0
                        ]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("d"), sym("f64")], [sym("n2"), sym("f64")]],
                        [
                            sym("call"),
                            "rt_pal_f64_dot_norm_avx",
                            [sym("i64->ptr"), sym("a")],
                            [sym("i64->ptr"), sym("b")],
                            sym("n")
                        ],
                        [sym("tailcall"), "rt_pal_f64_box2", sym("d"), sym("n2")]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("d"), sym("f64")], [sym("n2"), sym("f64")]],
                        [
                            sym("call"),
                            "rt_pal_f64_dot_norm_sse",
                            [sym("i64->ptr"), sym("a")],
                            [sym("i64->ptr"), sym("b")],
                            sym("n")
                        ],
                        [sym("tailcall"), "rt_pal_f64_box2", sym("d"), sym("n2")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_alloc_buf",
            [[sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("sz"), sym("i64"), [sym("and"), [sym("+"), sym("n"), 4095], -4096]],
                        [sym("m"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", sym("sz")]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                        [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                    ],
                    [sym("tailcall"), "rt_ffi_u64_to_val", sym("m")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_free_buf",
            [[sym("pv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("sz"), sym("i64"), [sym("and"), [sym("+"), sym("n"), 4095], -4096]]],
                    [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("sz")],
                    [sym("call"), "rt_pal_munmap", sym("p"), sym("sz")],
                    [sym("ret"), [None]]
                ]
            ]
        ]
    ]

# Read and write file descriptors directly into foreign memory.
# local
def xa_air_rt_pal_ffi_fd_buffers():
    return [
        [
            sym("routine"),
            "rt_b_sys_fd_read_ptr",
            [[sym("fdv"), sym("val")], [sym("pv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("fd"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("fdv")]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("fd"), 0], [sym(">"), sym("fd"), 2147483647]],
                    [sym("tailcall"), "rt_ffi_i64_to_val", -9]
                ],
                [sym("if"), [sym("=="), sym("n"), 0], [sym("tailcall"), "rt_ffi_i64_to_val", 0]],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
                [
                    sym("let"),
                    [[sym("r"), sym("i64"), -4]],
                    [
                        sym("while"),
                        [sym("=="), sym("r"), -4],
                        [sym("set!"), sym("r"), [sym("call"), "rt_pal_read", sym("fd"), sym("p"), sym("n")]]
                    ],
                    [sym("tailcall"), "rt_ffi_i64_to_val", sym("r")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sys_fd_read_exact_ptr",
            [[sym("fdv"), sym("val")], [sym("pv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("fd"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("fdv")]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("fd"), 0], [sym(">"), sym("fd"), 2147483647]],
                    [sym("tailcall"), "rt_ffi_i64_to_val", -9]
                ],
                [sym("if"), [sym("=="), sym("n"), 0], [sym("tailcall"), "rt_ffi_i64_to_val", 0]],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
                [
                    sym("let"),
                    [[sym("got"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("got"), sym("n")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("r"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_pal_read",
                                        sym("fd"),
                                        [sym("+"), sym("p"), sym("got")],
                                        [sym("-"), sym("n"), sym("got")]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("r"), -4], [sym("continue")]],
                            [sym("if"), [sym("<"), sym("r"), 0], [sym("tailcall"), "rt_ffi_i64_to_val", sym("r")]],
                            [
                                sym("if"),
                                [sym("=="), sym("r"), 0],
                                [
                                    sym("if"),
                                    [sym("=="), sym("got"), 0],
                                    [sym("tailcall"), "rt_ffi_i64_to_val", 0],
                                    [sym("tailcall"), "rt_ffi_i64_to_val", -1]
                                ]
                            ],
                            [sym("set!"), sym("got"), [sym("+"), sym("got"), sym("r")]]
                        ]
                    ],
                    [sym("tailcall"), "rt_ffi_i64_to_val", sym("got")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sys_fd_write_ptr",
            [[sym("fdv"), sym("val")], [sym("pv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("fd"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("fdv")]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("fd"), 0], [sym(">"), sym("fd"), 2147483647]],
                    [sym("tailcall"), "rt_ffi_i64_to_val", -9]
                ],
                [sym("if"), [sym("=="), sym("n"), 0], [sym("tailcall"), "rt_ffi_i64_to_val", 0]],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
                [
                    sym("let"),
                    [[sym("sent"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("sent"), sym("n")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("w"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_pal_write",
                                        sym("fd"),
                                        [sym("+"), sym("p"), sym("sent")],
                                        [sym("-"), sym("n"), sym("sent")]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("w"), -4], [sym("continue")]],
                            [sym("if"), [sym("<"), sym("w"), 0], [sym("tailcall"), "rt_ffi_i64_to_val", sym("w")]],
                            [sym("if"), [sym("=="), sym("w"), 0], [sym("tailcall"), "rt_ffi_i64_to_val", -5]],
                            [sym("set!"), sym("sent"), [sym("+"), sym("sent"), sym("w")]]
                        ]
                    ],
                    [sym("tailcall"), "rt_ffi_i64_to_val", sym("sent")]
                ]
            ]
        ]
    ]

# GC-rooted single-instance FFI state cell (rt_ffi_state_root in rt_static_roots_start..end).
# local
def xa_air_rt_pal_ffi_state():
    return [
        [
            sym("routine"),
            "rt_ffi_state_get",
            None,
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
                [sym("!="), [sym("tc-load"), sym("non-main")], 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_state_thread"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("ret"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ffi_state_root"]], 0]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_state_set",
            [[sym("v"), sym("val")]],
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
                [sym("!="), [sym("tc-load"), sym("non-main")], 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_state_thread"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("let"),
                [[sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
                [
                    sym("if"),
                    [sym(">"), sym("depth"), 0],
                    [
                        sym("let"),
                        [
                            [sym("arr"), sym("i64"), [sym("+"), [sym("tc-load"), sym("base")], 63424]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("depth")],
                            [
                                sym("let"),
                                [[sym("ent"), sym("i64"), [sym("+"), sym("arr"), [sym("shl"), sym("i"), 5]]]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("ent")],
                                    16,
                                    [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16], 1]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ]
                ]
            ],
            [sym("store"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ffi_state_root"]], 0, sym("v")],
            [sym("ret"), sym("v")]
        ]
    ]

# Return FFI value marshaling, cleanup unwind, error buffer, and foreign-memory builtins (§3.2). Every builtin that
# reads, writes, copies, allocates or frees foreign memory (and the raw-pointer sys-fd-*-ptr ones) starts with the
# Tier-1 gate (sandbox == 2 tail-calls rt_ffi_sb_cap_val): a host closure handed to a sandbox reaches these entries
# past every static check. So do the c-str marshalers (rt_ffi_val_to_cstr_buf, rt_ffi_cstr_to_val), behind the gate
# air-lower emits ahead of every extern-c call and ffi-callback address. ffi-ptr-add, ffi-null-ptr, ffi-ptr-null?
# and the scalar marshalers only compute, compare or convert integers and floats.
def xa_air_rt_pal_ffi_routines():
    __th_1 = xa_air_rt_pal_ffi_fd_buffers()
    __th_2 = xa_append_fast(xa_air_rt_pal_ffi_state(), __th_1)
    __th_3 = xa_append_fast(xa_air_rt_pal_ffi_dot_and_allocation(), __th_2)
    __th_4 = xa_append_fast(xa_air_rt_pal_ffi_dot_norm_sse(), __th_3)
    __th_5 = xa_append_fast(xa_air_rt_pal_ffi_dot_norm_avx(), __th_4)
    __th_6 = xa_append_fast(xa_air_rt_pal_ffi_dot_sse(), __th_5)
    __th_7 = xa_append_fast(xa_air_rt_pal_ffi_dot_avx(), __th_6)
    __th_8 = xa_append_fast(xa_air_rt_pal_ffi_i64_vectors(), __th_7)
    __th_9 = xa_append_fast(xa_air_rt_pal_ffi_f64_vectors(), __th_8)
    __th_10 = xa_append_fast(xa_air_rt_pal_ffi_byte_memory(), __th_9)
    __th_11 = xa_append_fast(xa_air_rt_pal_ffi_secret_memory(), __th_10)
    __th_12 = xa_append_fast(xa_air_rt_pal_ffi_i32_and_fx_scalars(), __th_11)
    __th_13 = xa_append_fast(xa_air_rt_pal_ffi_wide_scalars(), __th_12)
    __th_14 = xa_append_fast(xa_air_rt_pal_ffi_bytes_and_strings(), __th_13)
    __th_15 = xa_append_fast(xa_air_rt_pal_ffi_errors_and_pointers(), __th_14)
    __th_16 = xa_append_fast(xa_air_rt_pal_ffi_strings_and_cleanup(), __th_15)
    return xa_append_fast(xa_air_rt_pal_ffi_scalars(), __th_16)

# Scan the remaining JSON string with bounded word loads, then copy only after validation.
# local
def xa_air_rt_pal_ffi_json_long():
    return [
        [
            sym("routine"),
            "rt_ffi_scan_copy_json_str_long",
            [
                [sym("d"), sym("i64")],
                [sym("room"), sym("i64")],
                [sym("s"), sym("i64")],
                [sym("start"), sym("i64")],
                [sym("end"), sym("i64")],
                [sym("j"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s")]]],
                [
                    sym("impl"),
                    [
                        sym("x86-64"),
                        [
                            sym("if"),
                            [sym("<="), [sym("+"), sym("j"), 16], sym("end")],
                            [
                                sym("let"),
                                [
                                    [sym("v32"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 32]],
                                    [sym("q"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 34]],
                                    [sym("b"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 92]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<="), [sym("+"), sym("j"), 16], sym("end")],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("w"),
                                                [sym("vec"), sym("i8"), 16],
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("j")]
                                            ],
                                            [
                                                sym("hit"),
                                                sym("i64"),
                                                [
                                                    sym("vmask"),
                                                    [
                                                        sym("vor"),
                                                        [sym("vgt"), sym("v32"), sym("w")],
                                                        [sym("vor"), [sym("veq"), sym("w"), sym("q")], [sym("veq"), sym("w"), sym("b")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("hit"), 0],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("j"), [sym("+"), sym("j"), [sym("ctz"), sym("hit")]]],
                                                [sym("break")]
                                            ]
                                        ],
                                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 16]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("j"), 8], sym("end")],
                            [
                                sym("let*"),
                                [
                                    [sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), sym("j")]],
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
                                        sym("progn"),
                                        [sym("set!"), sym("j"), [sym("+"), sym("j"), [sym("shr"), [sym("ctz"), sym("hit")], 3]]],
                                        [sym("break")]
                                    ]
                                ],
                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("end")],
                    [
                        sym("let"),
                        [[sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("j")]]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("b"), 32],
                                [sym(">="), sym("b"), 128],
                                [sym("=="), sym("b"), 34],
                                [sym("=="), sym("b"), 92]
                            ],
                            [sym("break")]
                        ]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [sym("if"), [sym("=="), sym("j"), sym("end")], [sym("ret"), [sym("fix-word"), -16]]],
                [
                    sym("if"),
                    [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("j")]], 34],
                    [sym("ret"), [sym("fix-word"), -8]]
                ],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("-"), sym("j"), sym("start")]]],
                    [sym("if"), [sym(">"), sym("n"), sym("room")], [sym("ret"), [sym("fix-word"), -32]]],
                    [
                        sym("tailcall"),
                        "rt_ffi_json_copy_span",
                        sym("d"),
                        [sym("+"), sym("s"), sym("start")],
                        sym("n"),
                        [sym("+"), sym("j"), 1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_json_copy_span",
            [[sym("d"), sym("i64")], [sym("s"), sym("i64")], [sym("n"), sym("i64")], [sym("next"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("n"), 0], [sym("=="), sym("d"), sym("s")]],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("next"), 3]]]
            ],
            [
                sym("let"),
                [
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u<="), [sym("+"), sym("s"), sym("n")], sym("d")],
                        [sym("u<="), [sym("+"), sym("d"), sym("n")], sym("s")]
                    ],
                    [sym("memcpy"), sym("dp"), sym("sp"), sym("n")],
                    [
                        sym("if"),
                        [sym("u>"), sym("d"), sym("s")],
                        [
                            sym("progn"),
                            [
                                sym("while"),
                                [sym(">="), sym("n"), 8],
                                [sym("set!"), sym("n"), [sym("-"), sym("n"), 8]],
                                [sym("store"), sym("i64"), sym("dp"), sym("n"), [sym("load"), sym("i64"), sym("sp"), sym("n")]]
                            ],
                            [
                                sym("while"),
                                [sym(">"), sym("n"), 0],
                                [sym("set!"), sym("n"), [sym("-"), sym("n"), 1]],
                                [sym("store"), sym("i8"), sym("dp"), sym("n"), [sym("load"), sym("i8"), sym("sp"), sym("n")]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("i"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<="), [sym("+"), sym("i"), 8], sym("n")],
                                [sym("store"), sym("i64"), sym("dp"), sym("i"), [sym("load"), sym("i64"), sym("sp"), sym("i")]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("n")],
                                [sym("store"), sym("i8"), sym("dp"), sym("i"), [sym("load"), sym("i8"), sym("sp"), sym("i")]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("next"), 3]]]
        ]
    ]

# Emit the gated JSON scan-copy entry and its cold checked BigInt path.
# local
def xa_air_rt_pal_ffi_json_entry():
    return [
        [
            sym("routine"),
            "rt_ffi_scan_copy_json_str",
            [
                [sym("dpv"), sym("val")],
                [sym("dov"), sym("val")],
                [sym("dcv"), sym("val")],
                [sym("spv"), sym("val")],
                [sym("sov"), sym("val")],
                [sym("sev"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("dpv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("dov")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("dcv")]],
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("spv")]],
                    [sym("wl"), sym("i64"), [sym("val->i64"), sym("sov")]],
                    [sym("we"), sym("i64"), [sym("val->i64"), sym("sev")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("or"), [sym("or"), sym("wd"), sym("wo")], sym("wc")],
                                    [sym("or"), [sym("or"), sym("ws"), sym("wl")], sym("we")]
                                ],
                                7
                            ],
                            0
                        ],
                        [
                            sym("<"),
                            [
                                sym("or"),
                                [sym("or"), [sym("-"), sym("wd"), 8], sym("wd")],
                                [sym("or"), [sym("-"), sym("ws"), 8], sym("ws")]
                            ],
                            0
                        ],
                        [sym("u>"), sym("wo"), sym("wc")],
                        [sym("u>="), [sym("or"), sym("wc"), sym("we")], 2147483648],
                        [sym("u>"), sym("wl"), sym("we")]
                    ],
                    [
                        sym("tailcall"),
                        "rt_ffi_scan_copy_json_str_slow",
                        sym("dpv"),
                        sym("dov"),
                        sym("dcv"),
                        sym("spv"),
                        sym("sov"),
                        sym("sev")
                    ]
                ],
                [sym("if"), [sym("=="), sym("wl"), sym("we")], [sym("ret"), [sym("fix-word"), -16]]],
                [
                    sym("let*"),
                    [
                        [sym("s_cur"), sym("i64"), [sym("shr"), [sym("+"), sym("ws"), sym("wl")], 3]],
                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s_cur")]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), 0]], 34],
                        [sym("ret"), [sym("fix-word"), -16]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("d"), sym("i64"), [sym("shr"), [sym("+"), sym("wd"), sym("wo")], 3]],
                            [sym("room"), sym("i64"), [sym("shr"), [sym("-"), sym("wc"), sym("wo")], 3]]
                        ],
                        [
                            sym("impl"),
                            [
                                sym("x86-64"),
                                [
                                    sym("if"),
                                    [sym(">="), [sym("-"), sym("we"), sym("wl")], 136],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("w"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 1]],
                                            [sym("v32"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 32]],
                                            [sym("q"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 34]],
                                            [sym("b"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 92]],
                                            [
                                                sym("hit"),
                                                sym("i64"),
                                                [
                                                    sym("vmask"),
                                                    [
                                                        sym("vor"),
                                                        [sym("vgt"), sym("v32"), sym("w")],
                                                        [sym("vor"), [sym("veq"), sym("w"), sym("q")], [sym("veq"), sym("w"), sym("b")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("hit"), 0],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("s"), sym("i64"), [sym("shr"), sym("ws"), 3]],
                                                    [sym("start"), sym("i64"), [sym("+"), [sym("shr"), sym("wl"), 3], 1]]
                                                ],
                                                [
                                                    sym("tailcall"),
                                                    "rt_ffi_scan_copy_json_str_long",
                                                    sym("d"),
                                                    sym("room"),
                                                    sym("s"),
                                                    sym("start"),
                                                    [sym("shr"), sym("we"), 3],
                                                    [sym("+"), sym("start"), 16]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("n"), sym("i64"), [sym("ctz"), sym("hit")]]],
                                            [
                                                sym("if"),
                                                [
                                                    sym("!="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), [sym("+"), sym("n"), 1]]],
                                                    34
                                                ],
                                                [sym("ret"), [sym("fix-word"), -8]]
                                            ],
                                            [sym("if"), [sym("u>"), sym("n"), sym("room")], [sym("ret"), [sym("fix-word"), -32]]],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("n"), 0],
                                                [
                                                    sym("let"),
                                                    [
                                                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
                                                        [sym("p"), sym("ptr"), [sym("ptr+"), sym("sp"), 1]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("n"), 1],
                                                        [sym("store"), sym("i8"), sym("dp"), 0, [sym("load"), sym("i8"), sym("p"), 0]],
                                                        [
                                                            sym("if"),
                                                            [sym("<"), sym("n"), 4],
                                                            [
                                                                sym("let"),
                                                                [
                                                                    [sym("a"), sym("i16"), [sym("load"), sym("i16"), sym("p"), 0]],
                                                                    [sym("z"), sym("i16"), [sym("load"), sym("i16"), sym("p"), [sym("-"), sym("n"), 2]]]
                                                                ],
                                                                [sym("store"), sym("i16"), sym("dp"), 0, sym("a")],
                                                                [sym("store"), sym("i16"), sym("dp"), [sym("-"), sym("n"), 2], sym("z")]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("<"), sym("n"), 8],
                                                                [
                                                                    sym("let"),
                                                                    [
                                                                        [sym("a"), sym("i32"), [sym("load"), sym("i32"), sym("p"), 0]],
                                                                        [sym("z"), sym("i32"), [sym("load"), sym("i32"), sym("p"), [sym("-"), sym("n"), 4]]]
                                                                    ],
                                                                    [sym("store"), sym("i32"), sym("dp"), 0, sym("a")],
                                                                    [sym("store"), sym("i32"), sym("dp"), [sym("-"), sym("n"), 4], sym("z")]
                                                                ],
                                                                [
                                                                    sym("let"),
                                                                    [
                                                                        [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0]],
                                                                        [sym("z"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("-"), sym("n"), 8]]]
                                                                    ],
                                                                    [sym("store"), sym("i64"), sym("dp"), 0, sym("a")],
                                                                    [sym("store"), sym("i64"), sym("dp"), [sym("-"), sym("n"), 8], sym("z")]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("ret"), [sym("fix-word"), [sym("+"), sym("wl"), [sym("shl"), [sym("+"), sym("n"), 2], 3]]]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("s"), sym("i64"), [sym("shr"), sym("ws"), 3]],
                                        [sym("start"), sym("i64"), [sym("+"), [sym("shr"), sym("wl"), 3], 1]]
                                    ],
                                    [
                                        sym("tailcall"),
                                        "rt_ffi_scan_copy_json_str_long",
                                        sym("d"),
                                        sym("room"),
                                        sym("s"),
                                        sym("start"),
                                        [sym("shr"), sym("we"), 3],
                                        sym("start")
                                    ]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("let"),
                                    [
                                        [sym("s"), sym("i64"), [sym("shr"), sym("ws"), 3]],
                                        [sym("start"), sym("i64"), [sym("+"), [sym("shr"), sym("wl"), 3], 1]]
                                    ],
                                    [
                                        sym("tailcall"),
                                        "rt_ffi_scan_copy_json_str_long",
                                        sym("d"),
                                        sym("room"),
                                        sym("s"),
                                        sym("start"),
                                        [sym("shr"), sym("we"), 3],
                                        sym("start")
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_scan_copy_json_str_slow",
            [
                [sym("dpv"), sym("val")],
                [sym("dov"), sym("val")],
                [sym("dcv"), sym("val")],
                [sym("spv"), sym("val")],
                [sym("sov"), sym("val")],
                [sym("sev"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("d"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("dpv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("dov")]],
                    [sym("cap"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("dcv")]],
                    [sym("s"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("spv")]],
                    [sym("lo"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("sov")]],
                    [sym("end"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("sev")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("d"), 0], [sym("=="), sym("s"), 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u>"), sym("off"), sym("cap")],
                        [sym("u>"), sym("cap"), 268435456],
                        [sym("u>"), sym("lo"), sym("end")],
                        [sym("u>"), sym("end"), 268435456]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("d"), sym("cap")],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("end")],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("lo"), sym("end")],
                        [
                            sym("!="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("lo")]],
                            34
                        ]
                    ],
                    [sym("ret"), [sym("fix-word"), -16]]
                ],
                [
                    sym("tailcall"),
                    "rt_ffi_scan_copy_json_str_long",
                    [sym("+"), sym("d"), sym("off")],
                    [sym("-"), sym("cap"), sym("off")],
                    sym("s"),
                    [sym("+"), sym("lo"), 1],
                    sym("end"),
                    [sym("+"), sym("lo"), 1]
                ]
            ]
        ]
    ]

# Share the unchecked decimal loop after both fast and cold paths have validated the spans.
# local
def xa_air_rt_pal_ffi_parse_i64_body():
    return [
        [sym("if"), [sym("=="), sym("pos"), sym("end")], [sym("ret"), [sym("fix-word"), -16]]],
        [
            sym("let*"),
            [
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s")]],
                [sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]],
                [sym("neg"), sym("i64"), 0],
                [sym("acc"), sym("i64"), 0]
            ],
            [
                sym("if"),
                [sym("=="), sym("b"), 45],
                [
                    sym("progn"),
                    [sym("set!"), sym("neg"), 1],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                    [sym("if"), [sym("=="), sym("pos"), sym("end")], [sym("ret"), [sym("fix-word"), -16]]],
                    [sym("set!"), sym("b"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]
                ]
            ],
            [sym("set!"), sym("b"), [sym("-"), sym("b"), 48]],
            [sym("if"), [sym("u>"), sym("b"), 9], [sym("ret"), [sym("fix-word"), -16]]],
            [
                sym("while"),
                [sym("u<="), sym("b"), 9],
                [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10], sym("b")]],
                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                [sym("if"), [sym("=="), sym("pos"), sym("end")], [sym("break")]],
                [
                    sym("set!"),
                    sym("b"),
                    [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]], 48]
                ]
            ],
            [sym("if"), [sym("!="), sym("neg"), 0], [sym("set!"), sym("acc"), [sym("-"), 0, sym("acc")]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out")], 0, sym("acc")],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
        ]
    ]

# Emit the gated decimal parser with no calls on the fixnum path and checked pointer math otherwise.
# local
def xa_air_rt_pal_ffi_parse_i64_routines():
    return [
        xa_append_fast(
            [
                sym("routine"),
                "rt_ffi_parse_i64_to",
                [
                    [sym("sv"), sym("val")],
                    [sym("pv"), sym("val")],
                    [sym("ev"), sym("val")],
                    [sym("ov"), sym("val")],
                    [sym("ofv"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("tailcall"), "rt_ffi_sb_cap_val"]
                ]
            ],
            [
                xa_append_fast(
                    [
                        sym("let*"),
                        [
                            [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
                            [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                            [sym("we"), sym("i64"), [sym("val->i64"), sym("ev")]],
                            [sym("wo"), sym("i64"), [sym("val->i64"), sym("ov")]],
                            [sym("wf"), sym("i64"), [sym("val->i64"), sym("ofv")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [
                                    sym("!="),
                                    [
                                        sym("and"),
                                        [
                                            sym("or"),
                                            [sym("or"), sym("ws"), sym("wp")],
                                            [sym("or"), sym("we"), [sym("or"), sym("wo"), sym("wf")]]
                                        ],
                                        7
                                    ],
                                    0
                                ],
                                [
                                    sym("<"),
                                    [
                                        sym("or"),
                                        [sym("or"), [sym("-"), sym("ws"), 8], sym("ws")],
                                        [sym("or"), [sym("-"), sym("wo"), 8], sym("wo")]
                                    ],
                                    0
                                ],
                                [sym("u>"), sym("wp"), sym("we")],
                                [sym("u>"), sym("we"), 2147483648],
                                [sym("<="), sym("wf"), [sym("-"), 0, sym("wo")]]
                            ],
                            [
                                sym("tailcall"),
                                "rt_ffi_parse_i64_to_slow",
                                sym("sv"),
                                sym("pv"),
                                sym("ev"),
                                sym("ov"),
                                sym("ofv")
                            ]
                        ]
                    ],
                    [
                        xa_append_fast(
                            [
                                sym("let*"),
                                [
                                    [sym("s"), sym("i64"), [sym("shr"), sym("ws"), 3]],
                                    [sym("pos"), sym("i64"), [sym("shr"), sym("wp"), 3]],
                                    [sym("end"), sym("i64"), [sym("shr"), sym("we"), 3]],
                                    [sym("out"), sym("i64"), [sym("+"), [sym("shr"), sym("wo"), 3], [sym("sar"), sym("wf"), 3]]]
                                ]
                            ],
                            xa_air_rt_pal_ffi_parse_i64_body()
                        )
                    ]
                )
            ]
        ),
        xa_append_fast(
            [
                sym("routine"),
                "rt_ffi_parse_i64_to_slow",
                [
                    [sym("sv"), sym("val")],
                    [sym("pv"), sym("val")],
                    [sym("ev"), sym("val")],
                    [sym("ov"), sym("val")],
                    [sym("ofv"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")]
            ],
            [
                xa_append_fast(
                    [
                        sym("let*"),
                        [
                            [sym("s"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("sv")]],
                            [sym("pos"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                            [sym("end"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("ev")]],
                            [sym("base"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                            [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("ofv")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("s"), 0], [sym("=="), sym("base"), 0]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("u>"), sym("pos"), sym("end")], [sym("u>"), sym("end"), 268435456]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("end")]
                    ],
                    [
                        xa_append_fast(
                            [
                                sym("let"),
                                [[sym("out"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("base"), sym("off")]]],
                                [sym("call"), "rt_ffi_ptr_add_raw", sym("out"), 8]
                            ],
                            xa_air_rt_pal_ffi_parse_i64_body()
                        )
                    ]
                )
            ]
        )
    ]

# Shared JSON float parser kernel reached via `tailcall` from both the fast and cold entrypoints.
# Validates `[-]DIGITS[.DIGITS][(e|E)[+|-]DIGITS]`, accumulates up to 18 significant digits into
# an unboxed i64 mantissa, scales by 10^|e10| computed inline via IEEE-754 square-and-multiply with
# saturating short-circuit to +/-Inf or +/-0.0, and stores raw 8 bytes at `out`. Returns `(fix-word -16)`
# (user-visible `-2`) on any syntax error without writing to `out`, else `(fix-word (shl pos 3))`.
# Kept in an out-of-line helper so the fast/slow entrypoints compile 100% frameless.
# local
def xa_air_rt_pal_ffi_parse_f64_core_body():
    return [
        [sym("if"), [sym("=="), sym("pos"), sym("end")], [sym("ret"), [sym("fix-word"), -16]]],
        [
            sym("let*"),
            [
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s")]],
                [sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]],
                [sym("neg"), sym("i64"), 0],
                [sym("m"), sym("i64"), 0],
                [sym("ndig"), sym("i64"), 0],
                [sym("e10"), sym("i64"), 0]
            ],
            [
                sym("if"),
                [sym("=="), sym("b"), 45],
                [
                    sym("progn"),
                    [sym("set!"), sym("neg"), 1],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                    [sym("if"), [sym("=="), sym("pos"), sym("end")], [sym("ret"), [sym("fix-word"), -16]]],
                    [sym("set!"), sym("b"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]
                ]
            ],
            [sym("if"), [sym("u>"), [sym("-"), sym("b"), 48], 9], [sym("ret"), [sym("fix-word"), -16]]],
            [
                sym("while"),
                [sym("<"), sym("pos"), sym("end")],
                [
                    sym("let"),
                    [
                        [
                            sym("d"),
                            sym("i64"),
                            [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]], 48]
                        ]
                    ],
                    [sym("if"), [sym("u>"), sym("d"), 9], [sym("break")]],
                    [
                        sym("if"),
                        [sym("<"), sym("ndig"), 18],
                        [
                            sym("if"),
                            [sym("or"), [sym("!="), sym("m"), 0], [sym("!="), sym("d"), 0]],
                            [
                                sym("progn"),
                                [sym("set!"), sym("m"), [sym("+"), [sym("*"), sym("m"), 10], sym("d")]],
                                [sym("set!"), sym("ndig"), [sym("+"), sym("ndig"), 1]]
                            ]
                        ],
                        [sym("set!"), sym("e10"), [sym("+"), sym("e10"), 1]]
                    ],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                ]
            ],
            [
                sym("if"),
                [sym("<"), sym("pos"), sym("end")],
                [
                    sym("if"),
                    [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]], 46],
                    [
                        sym("progn"),
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                        [
                            sym("let"),
                            [[sym("frac_start"), sym("i64"), sym("pos")]],
                            [
                                sym("while"),
                                [sym("<"), sym("pos"), sym("end")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("d"),
                                            sym("i64"),
                                            [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]], 48]
                                        ]
                                    ],
                                    [sym("if"), [sym("u>"), sym("d"), 9], [sym("break")]],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("ndig"), 18],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("or"), [sym("!="), sym("m"), 0], [sym("!="), sym("d"), 0]],
                                                [
                                                    sym("progn"),
                                                    [sym("set!"), sym("m"), [sym("+"), [sym("*"), sym("m"), 10], sym("d")]],
                                                    [sym("set!"), sym("ndig"), [sym("+"), sym("ndig"), 1]]
                                                ]
                                            ],
                                            [sym("set!"), sym("e10"), [sym("-"), sym("e10"), 1]]
                                        ]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("pos"), sym("frac_start")], [sym("ret"), [sym("fix-word"), -16]]]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("<"), sym("pos"), sym("end")],
                [
                    sym("let"),
                    [[sym("ec"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("ec"), 101], [sym("=="), sym("ec"), 69]],
                        [
                            sym("let"),
                            [[sym("es"), sym("i64"), 0], [sym("ev"), sym("i64"), 0], [sym("esaw"), sym("i64"), 0]],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                            [sym("if"), [sym("=="), sym("pos"), sym("end")], [sym("ret"), [sym("fix-word"), -16]]],
                            [
                                sym("let"),
                                [[sym("eb"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("eb"), 45],
                                    [sym("progn"), [sym("set!"), sym("es"), 1], [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]],
                                    [sym("if"), [sym("=="), sym("eb"), 43], [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("pos"), sym("end")], [sym("ret"), [sym("fix-word"), -16]]],
                            [
                                sym("while"),
                                [sym("<"), sym("pos"), sym("end")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("d"),
                                            sym("i64"),
                                            [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]], 48]
                                        ]
                                    ],
                                    [sym("if"), [sym("u>"), sym("d"), 9], [sym("break")]],
                                    [sym("set!"), sym("esaw"), 1],
                                    [
                                        sym("if"),
                                        [sym("<="), sym("ev"), 1000000000],
                                        [sym("set!"), sym("ev"), [sym("+"), [sym("*"), sym("ev"), 10], sym("d")]]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("esaw"), 0], [sym("ret"), [sym("fix-word"), -16]]],
                            [sym("if"), [sym("!="), sym("es"), 0], [sym("set!"), sym("ev"), [sym("-"), 0, sym("ev")]]],
                            [sym("set!"), sym("e10"), [sym("+"), sym("e10"), sym("ev")]]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("m"), 0],
                [
                    sym("progn"),
                    [
                        sym("store"),
                        sym("f64"),
                        [sym("i64->ptr"), sym("out")],
                        0,
                        [sym("bits->f64"), [sym("if"), [sym("!="), sym("neg"), 0], -9223372036854775808, 0]]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                ]
            ],
            [
                sym("let"),
                [[sym("val"), sym("f64"), [sym("i64->f64"), sym("m")]]],
                [
                    sym("if"),
                    [sym(">"), sym("e10"), 309],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("f64"),
                            [sym("i64->ptr"), sym("out")],
                            0,
                            [sym("bits->f64"), [sym("if"), [sym("!="), sym("neg"), 0], -4503599627370496, 9218868437227405312]]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("e10"), -342],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("f64"),
                            [sym("i64->ptr"), sym("out")],
                            0,
                            [sym("bits->f64"), [sym("if"), [sym("!="), sym("neg"), 0], -9223372036854775808, 0]]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("e10"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("ae"),
                                sym("i64"),
                                [sym("if"), [sym("<"), sym("e10"), 0], [sym("-"), 0, sym("e10")], sym("e10")]
                            ],
                            [sym("pow"), sym("f64"), [sym("bits->f64"), 4607182418800017408]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("e10"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym(">="), sym("ae"), 256],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("val"), [sym("fdiv"), sym("val"), [sym("bits->f64"), 8436737289693151036]]],
                                        [sym("set!"), sym("ae"), [sym("-"), sym("ae"), 256]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 1], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 4621819117588971520]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 2], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 4636737291354636288]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 4], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 4666723172467343360]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 8], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 4726483295884279808]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 16], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 4846369599423283200]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 32], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 5085611494797045271]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 64], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 5564284217833028085]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 128], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 6521906365687930162]]]
                                ],
                                [sym("set!"), sym("val"), [sym("fdiv"), sym("val"), sym("pow")]]
                            ],
                            [
                                sym("let"),
                                [[sym("big256"), sym("i64"), [sym("if"), [sym(">"), sym("ae"), 256], 1, 0]]],
                                [sym("if"), [sym("!="), sym("big256"), 0], [sym("set!"), sym("ae"), [sym("-"), sym("ae"), 256]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 1], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 4621819117588971520]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 2], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 4636737291354636288]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 4], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 4666723172467343360]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 8], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 4726483295884279808]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 16], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 4846369599423283200]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 32], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 5085611494797045271]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 64], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 5564284217833028085]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 128], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 6521906365687930162]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("ae"), 256], 0],
                                    [sym("set!"), sym("pow"), [sym("fmul"), sym("pow"), [sym("bits->f64"), 8436737289693151036]]]
                                ],
                                [sym("set!"), sym("val"), [sym("fmul"), sym("val"), sym("pow")]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("big256"), 0],
                                    [sym("set!"), sym("val"), [sym("fmul"), sym("val"), [sym("bits->f64"), 8436737289693151036]]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("neg"), 0],
                    [
                        sym("set!"),
                        sym("val"),
                        [sym("bits->f64"), [sym("xor"), [sym("f64->bits"), sym("val")], -9223372036854775808]]
                    ]
                ],
                [sym("store"), sym("f64"), [sym("i64->ptr"), sym("out")], 0, sym("val")],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
            ]
        ]
    ]

# Emit the gated f64 decimal parser: a frameless common-case inline fast path (1..15 digits,
# optional fraction, no exponent, 1-load `rt_d_pow10_16` scaling), a cold slow path, and the
# full-range out-of-line parse kernel (`rt_ffi_parse_f64_core`).
# local
def xa_air_rt_pal_ffi_parse_f64_routines():
    return [
        [
            sym("routine"),
            "rt_ffi_parse_f64_to",
            [
                [sym("sv"), sym("val")],
                [sym("pv"), sym("val")],
                [sym("ev"), sym("val")],
                [sym("ov"), sym("val")],
                [sym("ofv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("we"), sym("i64"), [sym("val->i64"), sym("ev")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("ov")]],
                    [sym("wf"), sym("i64"), [sym("val->i64"), sym("ofv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("or"), sym("ws"), sym("wp")],
                                    [sym("or"), sym("we"), [sym("or"), sym("wo"), sym("wf")]]
                                ],
                                7
                            ],
                            0
                        ],
                        [
                            sym("<"),
                            [
                                sym("or"),
                                [sym("or"), [sym("-"), sym("ws"), 8], sym("ws")],
                                [sym("or"), [sym("-"), sym("wo"), 8], sym("wo")]
                            ],
                            0
                        ],
                        [sym("u>"), sym("wp"), sym("we")],
                        [sym("u>"), sym("we"), 2147483648],
                        [sym("<="), sym("wf"), [sym("-"), 0, sym("wo")]]
                    ],
                    [
                        sym("tailcall"),
                        "rt_ffi_parse_f64_to_slow",
                        sym("sv"),
                        sym("pv"),
                        sym("ev"),
                        sym("ov"),
                        sym("ofv")
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("s"), sym("i64"), [sym("shr"), sym("ws"), 3]],
                        [sym("pos0"), sym("i64"), [sym("shr"), sym("wp"), 3]],
                        [sym("end"), sym("i64"), [sym("shr"), sym("we"), 3]],
                        [sym("out"), sym("i64"), [sym("+"), [sym("shr"), sym("wo"), 3], [sym("sar"), sym("wf"), 3]]]
                    ],
                    [sym("if"), [sym("=="), sym("pos0"), sym("end")], [sym("ret"), [sym("fix-word"), -16]]],
                    [
                        sym("let"),
                        [[sym("cur"), sym("i64"), sym("pos0")], [sym("m"), sym("i64"), 0], [sym("nf"), sym("i64"), 0]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("b"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("cur")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("b"), 45],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("nf"), 1],
                                    [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1]],
                                    [sym("if"), [sym("=="), sym("cur"), sym("end")], [sym("ret"), [sym("fix-word"), -16]]],
                                    [
                                        sym("set!"),
                                        sym("b"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("cur")]]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("u>"), [sym("-"), sym("b"), 48], 9], [sym("ret"), [sym("fix-word"), -16]]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("cur"), sym("end")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("d"),
                                        sym("i64"),
                                        [
                                            sym("-"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("cur")]],
                                            48
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("u>"), sym("d"), 9], [sym("break")]],
                                [sym("set!"), sym("m"), [sym("+"), [sym("*"), sym("m"), 10], sym("d")]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("m"), 1000000000000000],
                                    [sym("tailcall"), "rt_ffi_parse_f64_core", sym("s"), sym("pos0"), sym("end"), sym("out")]
                                ],
                                [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("cur"), sym("end")],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("cur")]],
                                    46
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("cur"), sym("end")],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("d"),
                                                    sym("i64"),
                                                    [
                                                        sym("-"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("cur")]],
                                                        48
                                                    ]
                                                ]
                                            ],
                                            [sym("if"), [sym("u>"), sym("d"), 9], [sym("break")]],
                                            [sym("set!"), sym("m"), [sym("+"), [sym("*"), sym("m"), 10], sym("d")]],
                                            [sym("set!"), sym("nf"), [sym("+"), sym("nf"), 2]],
                                            [
                                                sym("if"),
                                                [sym("or"), [sym(">="), sym("m"), 1000000000000000], [sym(">="), sym("nf"), 32]],
                                                [sym("tailcall"), "rt_ffi_parse_f64_core", sym("s"), sym("pos0"), sym("end"), sym("out")]
                                            ],
                                            [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1]]
                                        ]
                                    ],
                                    [sym("if"), [sym("<"), sym("nf"), 2], [sym("ret"), [sym("fix-word"), -16]]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("cur"), sym("end")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ec"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("cur")]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("ec"), 101], [sym("=="), sym("ec"), 69]],
                                    [sym("tailcall"), "rt_ffi_parse_f64_core", sym("s"), sym("pos0"), sym("end"), sym("out")]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("val"), sym("f64"), [sym("i64->f64"), sym("m")]],
                                [sym("fdig"), sym("i64"), [sym("shr"), sym("nf"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("fdig"), 0],
                                [
                                    sym("set!"),
                                    sym("val"),
                                    [
                                        sym("fdiv"),
                                        sym("val"),
                                        [
                                            sym("load"),
                                            sym("f64"),
                                            [
                                                sym("i64->ptr"),
                                                [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pow10_16"]], [sym("shl"), sym("fdig"), 3]]
                                            ],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("nf"), 1], 0],
                                [
                                    sym("set!"),
                                    sym("val"),
                                    [sym("bits->f64"), [sym("xor"), [sym("f64->bits"), sym("val")], -9223372036854775808]]
                                ]
                            ],
                            [sym("store"), sym("f64"), [sym("i64->ptr"), sym("out")], 0, sym("val")],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cur"), 3]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_parse_f64_to_slow",
            [
                [sym("sv"), sym("val")],
                [sym("pv"), sym("val")],
                [sym("ev"), sym("val")],
                [sym("ov"), sym("val")],
                [sym("ofv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("s"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("sv")]],
                    [sym("pos"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    [sym("end"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("ev")]],
                    [sym("base"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("ofv")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("s"), 0], [sym("=="), sym("base"), 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("u>"), sym("pos"), sym("end")], [sym("u>"), sym("end"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("end")],
                [
                    sym("let"),
                    [[sym("out"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("base"), sym("off")]]],
                    [sym("call"), "rt_ffi_ptr_add_raw", sym("out"), 8],
                    [sym("tailcall"), "rt_ffi_parse_f64_core", sym("s"), sym("pos"), sym("end"), sym("out")]
                ]
            ]
        ],
        xa_append_fast(
            [
                sym("routine"),
                "rt_ffi_parse_f64_core",
                [
                    [sym("s"), sym("i64")],
                    [sym("pos"), sym("i64")],
                    [sym("end"), sym("i64")],
                    [sym("out"), sym("i64")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")]
            ],
            xa_air_rt_pal_ffi_parse_f64_core_body()
        )
    ]

# Cold slow paths for the zero-copy FFI scan, span-eq, copy-at, and memcpy entrypoints.
# Kept out-of-line so the hot entrypoints contain zero calls and compile 100% frameless.
# local
def xa_air_rt_pal_ffi_scan_slow_routines():
    return [
        [
            sym("routine"),
            "rt_ffi_scan_slow",
            [
                [sym("pv"), sym("val")],
                [sym("sv"), sym("val")],
                [sym("ev"), sym("val")],
                [sym("mode"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("lo"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("sv")]],
                    [sym("hi"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("ev")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("p"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("or"), [sym("<"), sym("lo"), 0], [sym("<"), sym("hi"), sym("lo")]],
                        [sym("u>"), sym("hi"), 268435456]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("if"), [sym(">"), sym("hi"), 0], [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("hi")]],
                [
                    sym("if"),
                    [sym("=="), sym("mode"), 0],
                    [sym("tailcall"), "rt_w1d_json_special", sym("p"), sym("lo"), sym("hi")],
                    [sym("tailcall"), "rt_w1d_skip_ws_rest", sym("p"), sym("lo"), sym("hi")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_span_eq_slow",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")], [sym("litv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("wl"), sym("i64"), [sym("val->i64"), sym("litv")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wl"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wl"), 2]], 8]],
                        [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                        [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("p"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("off"), 0], [sym("u>"), sym("n"), 268435456]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]],
                        [sym("if"), [sym(">"), sym("n"), 0], [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), sym("n")]],
                        [
                            sym("tailcall"),
                            "rt_w1d_eq_bytes_val",
                            sym("addr"),
                            sym("n"),
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("litv")], 2], 16],
                            sym("n")
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_copy_at_slow",
            [
                [sym("dpv"), sym("val")],
                [sym("dov"), sym("val")],
                [sym("spv"), sym("val")],
                [sym("sov"), sym("val")],
                [sym("nv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("dp"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("dpv")]],
                    [sym("doff"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("dov")]],
                    [sym("sp"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("spv")]],
                    [sym("soff"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("sov")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("dp"), 0], [sym("=="), sym("sp"), 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("d"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("dp"), sym("doff")]],
                        [sym("s"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("sp"), sym("soff")]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("d"), 0], [sym("=="), sym("s"), 0]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("n"), 0],
                        [
                            sym("progn"),
                            [sym("call"), "rt_ffi_ptr_add_raw", sym("d"), sym("n")],
                            [sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("n")]
                        ]
                    ],
                    [sym("tailcall"), "rt_ffi_memcpy_raw", sym("d"), sym("s"), sym("n")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_memcpy_slow",
            [[sym("dstv"), sym("val")], [sym("srcv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("d"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("dstv")]],
                    [sym("s"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("srcv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("d"), 0], [sym("=="), sym("s"), 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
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
                        [sym("call"), "rt_ffi_ptr_add_raw", sym("d"), sym("n")],
                        [sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("n")]
                    ]
                ],
                [sym("tailcall"), "rt_ffi_memcpy_raw", sym("d"), sym("s"), sym("n")]
            ]
        ]
    ]

# Zero-copy FFI scan, span-eq & short-span memcpy routines (tier-1 sandbox=2 gated, bounds/wrap checked).
# Frameless foreign-buffer byte-equality comparison (`ffi-memeq p1 o1 p2 o2 n`) delegating to SIMD `rt_w1d_eq_bytes_val`.
# local
def xa_air_rt_pal_ffi_memeq_routines():
    return [
        [
            sym("routine"),
            "rt_ffi_memeq_slow",
            [
                [sym("p1v"), sym("val")],
                [sym("o1v"), sym("val")],
                [sym("p2v"), sym("val")],
                [sym("o2v"), sym("val")],
                [sym("nv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p1"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("p1v")]],
                    [sym("o1"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("o1v")]],
                    [sym("p2"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("p2v")]],
                    [sym("o2"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("o2v")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("p1"), 0], [sym("=="), sym("p2"), 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("n"), 0], [sym("u>"), sym("n"), 268435456]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("a1"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p1"), sym("o1")]],
                        [sym("a2"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p2"), sym("o2")]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("a1"), 0], [sym("=="), sym("a2"), 0]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("n"), 0],
                        [
                            sym("progn"),
                            [sym("call"), "rt_ffi_ptr_add_raw", sym("a1"), sym("n")],
                            [sym("call"), "rt_ffi_ptr_add_raw", sym("a2"), sym("n")]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("true")]]],
                    [sym("tailcall"), "rt_w1d_eq_bytes_val", sym("a1"), sym("n"), sym("a2"), sym("n")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_memeq",
            [
                [sym("p1v"), sym("val")],
                [sym("o1v"), sym("val")],
                [sym("p2v"), sym("val")],
                [sym("o2v"), sym("val")],
                [sym("nv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp1"), sym("i64"), [sym("val->i64"), sym("p1v")]],
                    [sym("wo1"), sym("i64"), [sym("val->i64"), sym("o1v")]],
                    [sym("wp2"), sym("i64"), [sym("val->i64"), sym("p2v")]],
                    [sym("wo2"), sym("i64"), [sym("val->i64"), sym("o2v")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("or"), sym("wp1"), sym("wo1")],
                                    [sym("or"), sym("wp2"), [sym("or"), sym("wo2"), sym("wn")]]
                                ],
                                7
                            ],
                            0
                        ],
                        [sym("<="), sym("wp1"), 0],
                        [sym("<="), sym("wp2"), 0],
                        [sym("<="), sym("wo1"), [sym("-"), 0, sym("wp1")]],
                        [sym("<="), sym("wo2"), [sym("-"), 0, sym("wp2")]],
                        [sym("u>"), sym("wn"), 2147483648]
                    ],
                    [sym("tailcall"), "rt_ffi_memeq_slow", sym("p1v"), sym("o1v"), sym("p2v"), sym("o2v"), sym("nv")]
                ],
                [
                    sym("let"),
                    [
                        [sym("n"), sym("i64"), [sym("shr"), sym("wn"), 3]],
                        [sym("a1"), sym("i64"), [sym("+"), [sym("shr"), sym("wp1"), 3], [sym("sar"), sym("wo1"), 3]]],
                        [sym("a2"), sym("i64"), [sym("+"), [sym("shr"), sym("wp2"), 3], [sym("sar"), sym("wo2"), 3]]]
                    ],
                    [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("true")]]],
                    [
                        sym("if"),
                        [sym("=="), sym("n"), 4],
                        [
                            sym("ret"),
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("a1")], 0]],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("a2")], 0]]
                                ],
                                [sym("true")],
                                [None]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u<="), sym("n"), 8],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("u>="), sym("n"), 4],
                                [
                                    sym("ret"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [
                                                sym("=="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("a1")], 0]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("a2")], 0]]
                                            ],
                                            [
                                                sym("=="),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i32"), [sym("i64->ptr"), sym("a1")], [sym("-"), sym("n"), 4]]
                                                ],
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i32"), [sym("i64->ptr"), sym("a2")], [sym("-"), sym("n"), 4]]
                                                ]
                                            ]
                                        ],
                                        [sym("true")],
                                        [None]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("u>="), sym("n"), 2],
                                [
                                    sym("ret"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [
                                                sym("=="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("a1")], 0]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("a2")], 0]]
                                            ],
                                            [
                                                sym("=="),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i16"), [sym("i64->ptr"), sym("a1")], [sym("-"), sym("n"), 2]]
                                                ],
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i16"), [sym("i64->ptr"), sym("a2")], [sym("-"), sym("n"), 2]]
                                                ]
                                            ]
                                        ],
                                        [sym("true")],
                                        [None]
                                    ]
                                ]
                            ],
                            [
                                sym("ret"),
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("a1")], 0]],
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("a2")], 0]]
                                    ],
                                    [sym("true")],
                                    [None]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u<="), sym("n"), 32],
                        [
                            sym("let"),
                            [
                                [sym("p1"), sym("ptr"), [sym("i64->ptr"), sym("a1")]],
                                [sym("p2"), sym("ptr"), [sym("i64->ptr"), sym("a2")]]
                            ],
                            [
                                sym("if"),
                                [sym("u<="), sym("n"), 16],
                                [
                                    sym("ret"),
                                    [
                                        sym("if"),
                                        [
                                            sym("=="),
                                            [
                                                sym("or"),
                                                [sym("xor"), [sym("load"), sym("i64"), sym("p1"), 0], [sym("load"), sym("i64"), sym("p2"), 0]],
                                                [
                                                    sym("xor"),
                                                    [sym("load"), sym("i64"), sym("p1"), [sym("-"), sym("n"), 8]],
                                                    [sym("load"), sym("i64"), sym("p2"), [sym("-"), sym("n"), 8]]
                                                ]
                                            ],
                                            0
                                        ],
                                        [sym("true")],
                                        [None]
                                    ]
                                ],
                                [
                                    sym("ret"),
                                    [
                                        sym("if"),
                                        [
                                            sym("=="),
                                            [
                                                sym("or"),
                                                [
                                                    sym("or"),
                                                    [sym("xor"), [sym("load"), sym("i64"), sym("p1"), 0], [sym("load"), sym("i64"), sym("p2"), 0]],
                                                    [sym("xor"), [sym("load"), sym("i64"), sym("p1"), 8], [sym("load"), sym("i64"), sym("p2"), 8]]
                                                ],
                                                [
                                                    sym("or"),
                                                    [
                                                        sym("xor"),
                                                        [sym("load"), sym("i64"), sym("p1"), [sym("-"), sym("n"), 16]],
                                                        [sym("load"), sym("i64"), sym("p2"), [sym("-"), sym("n"), 16]]
                                                    ],
                                                    [
                                                        sym("xor"),
                                                        [sym("load"), sym("i64"), sym("p1"), [sym("-"), sym("n"), 8]],
                                                        [sym("load"), sym("i64"), sym("p2"), [sym("-"), sym("n"), 8]]
                                                    ]
                                                ]
                                            ],
                                            0
                                        ],
                                        [sym("true")],
                                        [None]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_eq_bytes_val", sym("a1"), sym("n"), sym("a2"), sym("n")]
                ]
            ]
        ]
    ]

# Portable stubs for the x86-64 BMI1/BMI2 LEB128/ZigZag hardware leaves on non-x86-64-SysV targets.
def xa_air_rt_pal_ffi_bmi2_nonx64_stubs():
    return [
        [
            sym("routine"),
            "rt_ffi_bmi2_probe",
            [[sym("dummy"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 2]
        ],
        [
            sym("routine"),
            "rt_ffi_leb128_dec_bmi2",
            [
                [sym("s"), sym("i64")],
                [sym("pos"), sym("i64")],
                [sym("end"), sym("i64")],
                [sym("dst"), sym("i64")],
                [sym("mc"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), [sym("fix-word"), -8]]
        ],
        [
            sym("routine"),
            "rt_ffi_leb128_enc_bmi2",
            [
                [sym("src"), sym("i64")],
                [sym("mc"), sym("i64")],
                [sym("out"), sym("i64")],
                [sym("pos"), sym("i64")],
                [sym("cap"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), [sym("fix-word"), -8]]
        ]
    ]

# Frameless LEB128 and ZigZag varint decoders writing full 64-bit words directly to foreign memory. Every
# `(data "rt_d_ffi_bmi2_flags")` site lowers to its own 8-byte cell, so only the `_core` routines read the BMI2 flag
# (each probes once and keeps its own copy); the builtins tail-call them instead of testing a cell nothing writes.
# local
def xa_air_rt_pal_ffi_leb128_read_routines():
    return [
        [
            sym("routine"),
            "rt_ffi_read_leb128_core",
            [
                [sym("s"), sym("i64")],
                [sym("pos"), sym("i64")],
                [sym("end"), sym("i64")],
                [sym("out"), sym("i64")],
                [sym("zz"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let*"),
                        [
                            [sym("fp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_ffi_bmi2_flags"]]]],
                            [sym("bf"), sym("i64"), [sym("load"), sym("i64"), sym("fp"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("bf"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("bf"), [sym("call"), "rt_ffi_bmi2_probe", 0]],
                                [sym("store"), sym("i64"), sym("fp"), 0, sym("bf")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("bf"), 1],
                            [
                                sym("tailcall"),
                                "rt_ffi_leb128_dec_bmi2",
                                sym("s"),
                                sym("pos"),
                                sym("end"),
                                sym("out"),
                                [sym("if"), [sym("=="), sym("zz"), 0], -1, -2]
                            ]
                        ]
                    ]
                ],
                [sym("portable"), [sym("progn")]]
            ],
            [sym("if"), [sym(">="), sym("pos"), sym("end")], [sym("ret"), [sym("fix-word"), -8]]],
            [
                sym("let"),
                [
                    [
                        sym("b0"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("pos")]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("b0"), 128],
                    [
                        sym("let"),
                        [
                            [
                                sym("v0"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("zz"), 0],
                                    sym("b0"),
                                    [sym("xor"), [sym("shr"), sym("b0"), 1], [sym("-"), 0, [sym("and"), sym("b0"), 1]]]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out")], 0, sym("v0")],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), 1], 3]]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("acc"), sym("i64"), [sym("and"), sym("b0"), 127]],
                        [sym("p"), sym("i64"), [sym("+"), sym("pos"), 1]],
                        [sym("sh"), sym("i64"), 7]
                    ],
                    [
                        sym("if"),
                        [sym(">="), [sym("-"), sym("end"), sym("pos")], 10],
                        [
                            sym("let"),
                            [
                                [
                                    sym("w"),
                                    sym("i64"),
                                    [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s")], sym("pos")], 8]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("sh"), 56],
                                [
                                    sym("let"),
                                    [[sym("b"), sym("i64"), [sym("and"), sym("w"), 255]]],
                                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                                    [
                                        sym("set!"),
                                        sym("acc"),
                                        [sym("or"), sym("acc"), [sym("shl"), [sym("and"), sym("b"), 127], sym("sh")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("b"), 128],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("!="), sym("zz"), 0],
                                                [
                                                    sym("set!"),
                                                    sym("acc"),
                                                    [sym("xor"), [sym("shr"), sym("acc"), 1], [sym("-"), 0, [sym("and"), sym("acc"), 1]]]
                                                ]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out")], 0, sym("acc")],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("p"), 3]]]
                                        ]
                                    ],
                                    [sym("set!"), sym("w"), [sym("shr"), sym("w"), 8]],
                                    [sym("set!"), sym("sh"), [sym("+"), sym("sh"), 7]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("sh"), 63],
                        [sym("if"), [sym(">="), sym("p"), sym("end")], [sym("ret"), [sym("fix-word"), -8]]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("b"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("p")]]
                                ]
                            ],
                            [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                            [
                                sym("set!"),
                                sym("acc"),
                                [sym("or"), sym("acc"), [sym("shl"), [sym("and"), sym("b"), 127], sym("sh")]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("b"), 128], 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("zz"), 0],
                                        [
                                            sym("set!"),
                                            sym("acc"),
                                            [sym("xor"), [sym("shr"), sym("acc"), 1], [sym("-"), 0, [sym("and"), sym("acc"), 1]]]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out")], 0, sym("acc")],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("p"), 3]]]
                                ]
                            ],
                            [sym("set!"), sym("sh"), [sym("+"), sym("sh"), 7]]
                        ]
                    ],
                    [sym("if"), [sym(">="), sym("p"), sym("end")], [sym("ret"), [sym("fix-word"), -8]]],
                    [
                        sym("let"),
                        [
                            [
                                sym("b9"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("p")]]
                            ]
                        ],
                        [sym("if"), [sym("u>"), sym("b9"), 1], [sym("ret"), [sym("fix-word"), -8]]],
                        [sym("set!"), sym("acc"), [sym("or"), sym("acc"), [sym("shl"), sym("b9"), 63]]],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                        [
                            sym("if"),
                            [sym("!="), sym("zz"), 0],
                            [
                                sym("set!"),
                                sym("acc"),
                                [sym("xor"), [sym("shr"), sym("acc"), 1], [sym("-"), 0, [sym("and"), sym("acc"), 1]]]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out")], 0, sym("acc")],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("p"), 3]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_leb128_slow",
            [
                [sym("sv"), sym("val")],
                [sym("pv"), sym("val")],
                [sym("ev"), sym("val")],
                [sym("ov"), sym("val")],
                [sym("ofv"), sym("val")],
                [sym("zz"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("s"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("sv")]],
                    [sym("pos"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    [sym("end"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("ev")]],
                    [sym("base"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("ofv")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("s"), 0], [sym("=="), sym("base"), 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("pos"), 0],
                        [sym("u>"), sym("pos"), sym("end")],
                        [sym("u>"), sym("end"), 268435456]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("end")],
                [
                    sym("let"),
                    [[sym("out"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("base"), sym("off")]]],
                    [
                        sym("if"),
                        [sym("=="), sym("out"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [sym("call"), "rt_ffi_ptr_add_raw", sym("out"), 8],
                    [
                        sym("tailcall"),
                        "rt_ffi_read_leb128_core",
                        sym("s"),
                        sym("pos"),
                        sym("end"),
                        sym("out"),
                        sym("zz")
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_leb128_to",
            [
                [sym("sv"), sym("val")],
                [sym("pv"), sym("val")],
                [sym("ev"), sym("val")],
                [sym("ov"), sym("val")],
                [sym("ofv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("we"), sym("i64"), [sym("val->i64"), sym("ev")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("ov")]],
                    [sym("wf"), sym("i64"), [sym("val->i64"), sym("ofv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("or"), sym("ws"), sym("wp")],
                                    [sym("or"), sym("we"), [sym("or"), sym("wo"), sym("wf")]]
                                ],
                                7
                            ],
                            0
                        ],
                        [sym("<="), sym("ws"), 0],
                        [sym("<="), sym("wo"), 0],
                        [sym("<="), sym("wf"), [sym("-"), 0, sym("wo")]],
                        [sym("u>"), sym("wp"), sym("we")],
                        [sym("u>"), sym("we"), 2147483648]
                    ],
                    [
                        sym("tailcall"),
                        "rt_ffi_read_leb128_slow",
                        sym("sv"),
                        sym("pv"),
                        sym("ev"),
                        sym("ov"),
                        sym("ofv"),
                        0
                    ]
                ],
                [
                    sym("tailcall"),
                    "rt_ffi_read_leb128_core",
                    [sym("shr"), sym("ws"), 3],
                    [sym("shr"), sym("wp"), 3],
                    [sym("shr"), sym("we"), 3],
                    [sym("+"), [sym("shr"), sym("wo"), 3], [sym("sar"), sym("wf"), 3]],
                    0
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_zigzag_to",
            [
                [sym("sv"), sym("val")],
                [sym("pv"), sym("val")],
                [sym("ev"), sym("val")],
                [sym("ov"), sym("val")],
                [sym("ofv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("we"), sym("i64"), [sym("val->i64"), sym("ev")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("ov")]],
                    [sym("wf"), sym("i64"), [sym("val->i64"), sym("ofv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("or"), sym("ws"), sym("wp")],
                                    [sym("or"), sym("we"), [sym("or"), sym("wo"), sym("wf")]]
                                ],
                                7
                            ],
                            0
                        ],
                        [sym("<="), sym("ws"), 0],
                        [sym("<="), sym("wo"), 0],
                        [sym("<="), sym("wf"), [sym("-"), 0, sym("wo")]],
                        [sym("u>"), sym("wp"), sym("we")],
                        [sym("u>"), sym("we"), 2147483648]
                    ],
                    [
                        sym("tailcall"),
                        "rt_ffi_read_leb128_slow",
                        sym("sv"),
                        sym("pv"),
                        sym("ev"),
                        sym("ov"),
                        sym("ofv"),
                        1
                    ]
                ],
                [
                    sym("tailcall"),
                    "rt_ffi_read_leb128_core",
                    [sym("shr"), sym("ws"), 3],
                    [sym("shr"), sym("wp"), 3],
                    [sym("shr"), sym("we"), 3],
                    [sym("+"), [sym("shr"), sym("wo"), 3], [sym("sar"), sym("wf"), 3]],
                    1
                ]
            ]
        ]
    ]

# Frameless LEB128 and ZigZag varint encoders writing directly to foreign buffers (atomic on buffer full).
# local
def xa_air_rt_pal_ffi_leb128_write_routines():
    return [
        [
            sym("routine"),
            "rt_ffi_write_leb128_core",
            [
                [sym("out"), sym("i64")],
                [sym("pos"), sym("i64")],
                [sym("cap"), sym("i64")],
                [sym("u"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let*"),
                        [
                            [sym("fp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_ffi_bmi2_flags"]]]],
                            [sym("bf"), sym("i64"), [sym("load"), sym("i64"), sym("fp"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("bf"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("bf"), [sym("call"), "rt_ffi_bmi2_probe", 0]],
                                [sym("store"), sym("i64"), sym("fp"), 0, sym("bf")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("bf"), 1],
                            [sym("tailcall"), "rt_ffi_leb128_enc_bmi2", sym("u"), -1, sym("out"), sym("pos"), sym("cap")]
                        ]
                    ]
                ],
                [sym("portable"), [sym("progn")]]
            ],
            [sym("if"), [sym(">="), sym("pos"), sym("cap")], [sym("ret"), [sym("fix-word"), -8]]],
            [
                sym("if"),
                [sym("u<"), sym("u"), 128],
                [
                    sym("progn"),
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("out")],
                        sym("pos"),
                        [sym("trunc"), sym("i8"), sym("u")]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), 1], 3]]]
                ]
            ],
            [
                sym("if"),
                [sym(">="), [sym("-"), sym("cap"), sym("pos")], 10],
                [
                    sym("let"),
                    [[sym("p"), sym("i64"), sym("pos")], [sym("v"), sym("i64"), sym("u")]],
                    [
                        sym("while"),
                        [sym("u>="), sym("v"), 128],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("out")],
                            sym("p"),
                            [sym("trunc"), sym("i8"), [sym("or"), [sym("and"), sym("v"), 127], 128]]
                        ],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                        [sym("set!"), sym("v"), [sym("shr"), sym("v"), 7]]
                    ],
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("out")],
                        sym("p"),
                        [sym("trunc"), sym("i8"), sym("v")]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("p"), 1], 3]]]
                ]
            ],
            [
                sym("let"),
                [[True, sym("i64"), sym("u")], [sym("need"), sym("i64"), 1]],
                [
                    sym("while"),
                    [sym("u>="), True, 128],
                    [sym("set!"), True, [sym("shr"), True, 7]],
                    [sym("set!"), sym("need"), [sym("+"), sym("need"), 1]]
                ],
                [
                    sym("if"),
                    [sym(">"), [sym("+"), sym("pos"), sym("need")], sym("cap")],
                    [sym("ret"), [sym("fix-word"), -8]]
                ],
                [
                    sym("let"),
                    [[sym("p"), sym("i64"), sym("pos")], [sym("v"), sym("i64"), sym("u")]],
                    [
                        sym("while"),
                        [sym("u>="), sym("v"), 128],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("out")],
                            sym("p"),
                            [sym("trunc"), sym("i8"), [sym("or"), [sym("and"), sym("v"), 127], 128]]
                        ],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                        [sym("set!"), sym("v"), [sym("shr"), sym("v"), 7]]
                    ],
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("out")],
                        sym("p"),
                        [sym("trunc"), sym("i8"), sym("v")]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("p"), 1], 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_leb128_slow",
            [
                [sym("ov"), sym("val")],
                [sym("pv"), sym("val")],
                [sym("cv"), sym("val")],
                [sym("vv"), sym("val")],
                [sym("zz"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("out"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                    [sym("pos"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    [sym("cap"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("cv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("out"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("pos"), 0],
                        [sym("u>"), sym("pos"), sym("cap")],
                        [sym("u>"), sym("cap"), 268435456]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("out"), sym("cap")],
                [
                    sym("if"),
                    [sym("=="), sym("zz"), 0],
                    [
                        sym("let"),
                        [[sym("u"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("vv")]]],
                        [sym("tailcall"), "rt_ffi_write_leb128_core", sym("out"), sym("pos"), sym("cap"), sym("u")]
                    ],
                    [
                        sym("let"),
                        [[sym("v"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("vv")]]],
                        [
                            sym("tailcall"),
                            "rt_ffi_write_leb128_core",
                            sym("out"),
                            sym("pos"),
                            sym("cap"),
                            [sym("xor"), [sym("shl"), sym("v"), 1], [sym("sar"), sym("v"), 63]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_leb128",
            [[sym("ov"), sym("val")], [sym("pv"), sym("val")], [sym("cv"), sym("val")], [sym("vv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("ov")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("cv")]],
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("vv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [sym("and"), [sym("or"), [sym("or"), sym("wo"), sym("wp")], [sym("or"), sym("wc"), sym("wv")]], 7],
                            0
                        ],
                        [sym("<="), sym("wo"), 0],
                        [sym("<"), sym("wv"), 0],
                        [sym("u>"), sym("wp"), sym("wc")],
                        [sym("u>"), sym("wc"), 2147483648]
                    ],
                    [sym("tailcall"), "rt_ffi_write_leb128_slow", sym("ov"), sym("pv"), sym("cv"), sym("vv"), 0]
                ],
                [
                    sym("tailcall"),
                    "rt_ffi_write_leb128_core",
                    [sym("shr"), sym("wo"), 3],
                    [sym("shr"), sym("wp"), 3],
                    [sym("shr"), sym("wc"), 3],
                    [sym("shr"), sym("wv"), 3]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_zigzag",
            [[sym("ov"), sym("val")], [sym("pv"), sym("val")], [sym("cv"), sym("val")], [sym("vv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("ov")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("cv")]],
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("vv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [sym("and"), [sym("or"), [sym("or"), sym("wo"), sym("wp")], [sym("or"), sym("wc"), sym("wv")]], 7],
                            0
                        ],
                        [sym("<="), sym("wo"), 0],
                        [sym("u>"), sym("wp"), sym("wc")],
                        [sym("u>"), sym("wc"), 2147483648]
                    ],
                    [sym("tailcall"), "rt_ffi_write_leb128_slow", sym("ov"), sym("pv"), sym("cv"), sym("vv"), 1]
                ],
                [
                    sym("let"),
                    [[sym("v"), sym("i64"), [sym("sar"), sym("wv"), 3]]],
                    [
                        sym("tailcall"),
                        "rt_ffi_write_leb128_core",
                        [sym("shr"), sym("wo"), 3],
                        [sym("shr"), sym("wp"), 3],
                        [sym("shr"), sym("wc"), 3],
                        [sym("xor"), [sym("shl"), sym("v"), 1], [sym("sar"), sym("v"), 63]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_zigzag_from_slow",
            [
                [sym("sv"), sym("val")],
                [sym("sfv"), sym("val")],
                [sym("ov"), sym("val")],
                [sym("pv"), sym("val")],
                [sym("cv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("s"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("sv")]],
                    [sym("sf"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("sfv")]],
                    [sym("out"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                    [sym("pos"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    [sym("cap"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("cv")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("s"), 0], [sym("=="), sym("out"), 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("pos"), 0],
                        [sym("u>"), sym("pos"), sym("cap")],
                        [sym("u>"), sym("cap"), 268435456]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("out"), sym("cap")],
                [
                    sym("let"),
                    [[sym("saddr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("sf")]]],
                    [
                        sym("if"),
                        [sym("=="), sym("saddr"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [sym("call"), "rt_ffi_ptr_add_raw", sym("saddr"), 8],
                    [
                        sym("let"),
                        [[sym("v"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("saddr")], 0]]],
                        [
                            sym("tailcall"),
                            "rt_ffi_write_leb128_core",
                            sym("out"),
                            sym("pos"),
                            sym("cap"),
                            [sym("xor"), [sym("shl"), sym("v"), 1], [sym("sar"), sym("v"), 63]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_zigzag_from",
            [
                [sym("sv"), sym("val")],
                [sym("sfv"), sym("val")],
                [sym("ov"), sym("val")],
                [sym("pv"), sym("val")],
                [sym("cv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
                    [sym("wsf"), sym("i64"), [sym("val->i64"), sym("sfv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("ov")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("cv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("or"), sym("ws"), sym("wsf")],
                                    [sym("or"), sym("wo"), [sym("or"), sym("wp"), sym("wc")]]
                                ],
                                7
                            ],
                            0
                        ],
                        [sym("<="), sym("ws"), 0],
                        [sym("<="), sym("wo"), 0],
                        [sym("<="), sym("wsf"), [sym("-"), 0, sym("ws")]],
                        [sym("u>"), sym("wp"), sym("wc")],
                        [sym("u>"), sym("wc"), 2147483648]
                    ],
                    [
                        sym("tailcall"),
                        "rt_ffi_write_zigzag_from_slow",
                        sym("sv"),
                        sym("sfv"),
                        sym("ov"),
                        sym("pv"),
                        sym("cv")
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("v"),
                            sym("i64"),
                            [
                                sym("load"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), [sym("shr"), sym("ws"), 3], [sym("sar"), sym("wsf"), 3]]],
                                0
                            ]
                        ]
                    ],
                    [
                        sym("tailcall"),
                        "rt_ffi_write_leb128_core",
                        [sym("shr"), sym("wo"), 3],
                        [sym("shr"), sym("wp"), 3],
                        [sym("shr"), sym("wc"), 3],
                        [sym("xor"), [sym("shl"), sym("v"), 1], [sym("sar"), sym("v"), 63]]
                    ]
                ]
            ]
        ]
    ]

# Bulk frameless non-overlapping ZigZag LEB128 array decoder (`ffi-read-zigzag-array`).
# Source and destination buffers must not overlap (same contract as `ffi-memcpy` / `ffi-copy-at`).
# local
def xa_air_rt_pal_ffi_leb128_read_array_routines():
    return [
        [
            sym("routine"),
            "rt_ffi_read_zigzag_arr_core",
            [
                [sym("s"), sym("i64")],
                [sym("pos"), sym("i64")],
                [sym("end"), sym("i64")],
                [sym("dst"), sym("i64")],
                [sym("cnt"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let*"),
                        [
                            [sym("fp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_ffi_bmi2_flags"]]]],
                            [sym("bf"), sym("i64"), [sym("load"), sym("i64"), sym("fp"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("bf"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("bf"), [sym("call"), "rt_ffi_bmi2_probe", 0]],
                                [sym("store"), sym("i64"), sym("fp"), 0, sym("bf")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("bf"), 1],
                            [
                                sym("tailcall"),
                                "rt_ffi_leb128_dec_bmi2",
                                sym("s"),
                                sym("pos"),
                                sym("end"),
                                sym("dst"),
                                sym("cnt")
                            ]
                        ]
                    ]
                ],
                [sym("portable"), [sym("progn")]]
            ],
            [
                sym("let"),
                [
                    [sym("p"), sym("i64"), sym("pos")],
                    [sym("d"), sym("i64"), sym("dst")],
                    [sym("rem"), sym("i64"), sym("cnt")],
                    [sym("safe"), sym("i64"), [sym("-"), sym("end"), 10]]
                ],
                [
                    sym("while"),
                    [sym("and"), [sym(">"), sym("rem"), 0], [sym("<="), sym("p"), sym("safe")]],
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s")], sym("p")]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("w"), 128], 0],
                            [
                                sym("let"),
                                [[sym("b0"), sym("i64"), [sym("and"), sym("w"), 127]]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("d")],
                                    0,
                                    [sym("xor"), [sym("shr"), sym("b0"), 1], [sym("-"), 0, [sym("and"), sym("b0"), 1]]]
                                ],
                                [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("acc"), sym("i64"), [sym("and"), sym("w"), 127]],
                                    [sym("rw"), sym("i64"), [sym("shr"), sym("w"), 8]],
                                    [sym("sh"), sym("i64"), 7],
                                    [sym("done"), sym("i64"), 0]
                                ],
                                [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                                [
                                    sym("while"),
                                    [sym("and"), [sym("<"), sym("sh"), 56], [sym("=="), sym("done"), 0]],
                                    [
                                        sym("let"),
                                        [[sym("b"), sym("i64"), [sym("and"), sym("rw"), 255]]],
                                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                                        [
                                            sym("set!"),
                                            sym("acc"),
                                            [sym("or"), sym("acc"), [sym("shl"), [sym("and"), sym("b"), 127], sym("sh")]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("b"), 128],
                                            [sym("set!"), sym("done"), 1],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("rw"), [sym("shr"), sym("rw"), 8]],
                                                [sym("set!"), sym("sh"), [sym("+"), sym("sh"), 7]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("done"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("b8"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("p")]]
                                            ]
                                        ],
                                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                                        [sym("set!"), sym("acc"), [sym("or"), sym("acc"), [sym("shl"), [sym("and"), sym("b8"), 127], 56]]],
                                        [
                                            sym("if"),
                                            [sym(">="), sym("b8"), 128],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("b9"),
                                                        sym("i64"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("p")]]
                                                    ]
                                                ],
                                                [sym("if"), [sym("u>"), sym("b9"), 1], [sym("ret"), [sym("fix-word"), -8]]],
                                                [sym("set!"), sym("acc"), [sym("or"), sym("acc"), [sym("shl"), sym("b9"), 63]]],
                                                [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("d")],
                                    0,
                                    [sym("xor"), [sym("shr"), sym("acc"), 1], [sym("-"), 0, [sym("and"), sym("acc"), 1]]]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("d"), [sym("+"), sym("d"), 8]],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("rem"), 0],
                    [sym("if"), [sym(">="), sym("p"), sym("end")], [sym("ret"), [sym("fix-word"), -8]]],
                    [
                        sym("let"),
                        [
                            [
                                sym("b0"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("p")]]
                            ]
                        ],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                        [
                            sym("if"),
                            [sym("<"), sym("b0"), 128],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("d")],
                                0,
                                [sym("xor"), [sym("shr"), sym("b0"), 1], [sym("-"), 0, [sym("and"), sym("b0"), 1]]]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("acc"), sym("i64"), [sym("and"), sym("b0"), 127]],
                                    [sym("sh"), sym("i64"), 7],
                                    [sym("done"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("and"), [sym("<"), sym("sh"), 63], [sym("=="), sym("done"), 0]],
                                    [sym("if"), [sym(">="), sym("p"), sym("end")], [sym("ret"), [sym("fix-word"), -8]]],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("b"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("p")]]
                                            ]
                                        ],
                                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                                        [
                                            sym("set!"),
                                            sym("acc"),
                                            [sym("or"), sym("acc"), [sym("shl"), [sym("and"), sym("b"), 127], sym("sh")]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("b"), 128], 0],
                                            [sym("set!"), sym("done"), 1],
                                            [sym("set!"), sym("sh"), [sym("+"), sym("sh"), 7]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("done"), 0],
                                    [
                                        sym("progn"),
                                        [sym("if"), [sym(">="), sym("p"), sym("end")], [sym("ret"), [sym("fix-word"), -8]]],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("b9"),
                                                    sym("i64"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s")], sym("p")]]
                                                ]
                                            ],
                                            [sym("if"), [sym("u>"), sym("b9"), 1], [sym("ret"), [sym("fix-word"), -8]]],
                                            [sym("set!"), sym("acc"), [sym("or"), sym("acc"), [sym("shl"), sym("b9"), 63]]],
                                            [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("d")],
                                    0,
                                    [sym("xor"), [sym("shr"), sym("acc"), 1], [sym("-"), 0, [sym("and"), sym("acc"), 1]]]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("d"), [sym("+"), sym("d"), 8]],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]]
                ],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("p"), 3]]]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_zigzag_arr_slow",
            [
                [sym("sv"), sym("val")],
                [sym("pv"), sym("val")],
                [sym("ev"), sym("val")],
                [sym("dv"), sym("val")],
                [sym("cv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("s"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("sv")]],
                    [sym("pos"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    [sym("end"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("ev")]],
                    [sym("dst"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("dv")]],
                    [sym("cnt"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("cv")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("s"), 0], [sym("=="), sym("dst"), 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("pos"), 0],
                        [sym("u>"), sym("pos"), sym("end")],
                        [sym("u>"), sym("end"), 268435456],
                        [sym("<"), sym("cnt"), 0],
                        [sym("u>"), sym("cnt"), 33554432]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("s"), sym("end")],
                [
                    sym("if"),
                    [sym(">"), sym("cnt"), 0],
                    [sym("call"), "rt_ffi_ptr_add_raw", sym("dst"), [sym("shl"), sym("cnt"), 3]]
                ],
                [
                    sym("tailcall"),
                    "rt_ffi_read_zigzag_arr_core",
                    sym("s"),
                    sym("pos"),
                    sym("end"),
                    sym("dst"),
                    sym("cnt")
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_zigzag_array",
            [
                [sym("sv"), sym("val")],
                [sym("pv"), sym("val")],
                [sym("ev"), sym("val")],
                [sym("dv"), sym("val")],
                [sym("cv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("we"), sym("i64"), [sym("val->i64"), sym("ev")]],
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("dv")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("cv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("or"), sym("ws"), sym("wp")],
                                    [sym("or"), sym("we"), [sym("or"), sym("wd"), sym("wc")]]
                                ],
                                7
                            ],
                            0
                        ],
                        [sym("<="), sym("ws"), 0],
                        [sym("<="), sym("wd"), 0],
                        [sym("u>"), sym("wp"), sym("we")],
                        [sym("u>"), sym("we"), 2147483648],
                        [sym("u>"), sym("wc"), 268435456]
                    ],
                    [
                        sym("tailcall"),
                        "rt_ffi_read_zigzag_arr_slow",
                        sym("sv"),
                        sym("pv"),
                        sym("ev"),
                        sym("dv"),
                        sym("cv")
                    ]
                ],
                [
                    sym("tailcall"),
                    "rt_ffi_read_zigzag_arr_core",
                    [sym("shr"), sym("ws"), 3],
                    [sym("shr"), sym("wp"), 3],
                    [sym("shr"), sym("we"), 3],
                    [sym("shr"), sym("wd"), 3],
                    [sym("shr"), sym("wc"), 3]
                ]
            ]
        ]
    ]

# Bulk frameless non-overlapping ZigZag LEB128 array encoder (`ffi-write-zigzag-array`).
# local
def xa_air_rt_pal_ffi_leb128_write_array_routines():
    return [
        [
            sym("routine"),
            "rt_ffi_write_zigzag_arr_core",
            [
                [sym("src"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("out"), sym("i64")],
                [sym("pos"), sym("i64")],
                [sym("cap"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let*"),
                        [
                            [sym("fp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_ffi_bmi2_flags"]]]],
                            [sym("bf"), sym("i64"), [sym("load"), sym("i64"), sym("fp"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("bf"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("bf"), [sym("call"), "rt_ffi_bmi2_probe", 0]],
                                [sym("store"), sym("i64"), sym("fp"), 0, sym("bf")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("bf"), 1],
                            [
                                sym("tailcall"),
                                "rt_ffi_leb128_enc_bmi2",
                                sym("src"),
                                sym("cnt"),
                                sym("out"),
                                sym("pos"),
                                sym("cap")
                            ]
                        ]
                    ]
                ],
                [sym("portable"), [sym("progn")]]
            ],
            [
                sym("let"),
                [
                    [sym("s"), sym("i64"), sym("src")],
                    [sym("rem"), sym("i64"), sym("cnt")],
                    [sym("p"), sym("i64"), sym("pos")]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("rem"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("sv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s")], 0]],
                            [sym("u"), sym("i64"), [sym("xor"), [sym("shl"), sym("sv"), 1], [sym("sar"), sym("sv"), 63]]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("<"), sym("p"), sym("cap")], [sym("u<"), sym("u"), 128]],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("out")],
                                    sym("p"),
                                    [sym("trunc"), sym("i8"), sym("u")]
                                ],
                                [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym(">="), [sym("-"), sym("cap"), sym("p")], 10],
                                [
                                    sym("progn"),
                                    [
                                        sym("while"),
                                        [sym("u>="), sym("u"), 128],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("out")],
                                            sym("p"),
                                            [sym("trunc"), sym("i8"), [sym("or"), [sym("and"), sym("u"), 127], 128]]
                                        ],
                                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                                        [sym("set!"), sym("u"), [sym("shr"), sym("u"), 7]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("out")],
                                        sym("p"),
                                        [sym("trunc"), sym("i8"), sym("u")]
                                    ],
                                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]
                                ],
                                [
                                    sym("let"),
                                    [[True, sym("i64"), sym("u")], [sym("need"), sym("i64"), 1]],
                                    [
                                        sym("while"),
                                        [sym("u>="), True, 128],
                                        [sym("set!"), True, [sym("shr"), True, 7]],
                                        [sym("set!"), sym("need"), [sym("+"), sym("need"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), [sym("+"), sym("p"), sym("need")], sym("cap")],
                                        [sym("ret"), [sym("fix-word"), -8]]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("u>="), sym("u"), 128],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("out")],
                                            sym("p"),
                                            [sym("trunc"), sym("i8"), [sym("or"), [sym("and"), sym("u"), 127], 128]]
                                        ],
                                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                                        [sym("set!"), sym("u"), [sym("shr"), sym("u"), 7]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("out")],
                                        sym("p"),
                                        [sym("trunc"), sym("i8"), sym("u")]
                                    ],
                                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("s"), [sym("+"), sym("s"), 8]],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]]
                ],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("p"), 3]]]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_zigzag_arr_slow",
            [
                [sym("sv"), sym("val")],
                [sym("cv"), sym("val")],
                [sym("ov"), sym("val")],
                [sym("pv"), sym("val")],
                [sym("capv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("s"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("sv")]],
                    [sym("cnt"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("cv")]],
                    [sym("out"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                    [sym("pos"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    [sym("cap"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("capv")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("s"), 0], [sym("=="), sym("out"), 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("cnt"), 0],
                        [sym("u>"), sym("cnt"), 33554432],
                        [sym("<"), sym("pos"), 0],
                        [sym("u>"), sym("pos"), sym("cap")],
                        [sym("u>"), sym("cap"), 268435456]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("cnt"), 0],
                    [sym("call"), "rt_ffi_ptr_add_raw", sym("s"), [sym("shl"), sym("cnt"), 3]]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("out"), sym("cap")],
                [
                    sym("tailcall"),
                    "rt_ffi_write_zigzag_arr_core",
                    sym("s"),
                    sym("cnt"),
                    sym("out"),
                    sym("pos"),
                    sym("cap")
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_zigzag_array",
            [
                [sym("sv"), sym("val")],
                [sym("cv"), sym("val")],
                [sym("ov"), sym("val")],
                [sym("pv"), sym("val")],
                [sym("capv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("cv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("ov")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wcap"), sym("i64"), [sym("val->i64"), sym("capv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("or"), sym("ws"), sym("wc")],
                                    [sym("or"), sym("wo"), [sym("or"), sym("wp"), sym("wcap")]]
                                ],
                                7
                            ],
                            0
                        ],
                        [sym("<="), sym("ws"), 0],
                        [sym("<="), sym("wo"), 0],
                        [sym("u>"), sym("wc"), 268435456],
                        [sym("u>"), sym("wp"), sym("wcap")],
                        [sym("u>"), sym("wcap"), 2147483648]
                    ],
                    [
                        sym("tailcall"),
                        "rt_ffi_write_zigzag_arr_slow",
                        sym("sv"),
                        sym("cv"),
                        sym("ov"),
                        sym("pv"),
                        sym("capv")
                    ]
                ],
                [
                    sym("tailcall"),
                    "rt_ffi_write_zigzag_arr_core",
                    [sym("shr"), sym("ws"), 3],
                    [sym("shr"), sym("wc"), 3],
                    [sym("shr"), sym("wo"), 3],
                    [sym("shr"), sym("wp"), 3],
                    [sym("shr"), sym("wcap"), 3]
                ]
            ]
        ]
    ]

# Zero-division SWAR8 decimal i64 formatter writing signed 64-bit ASCII digits into foreign memory (`ffi-write-i64-dec`).
# local
def xa_air_rt_pal_ffi_write_i64_dec_routines():
    return [
        [
            sym("routine"),
            "rt_ffi_write_i64_dec_core",
            [
                [sym("out"), sym("i64")],
                [sym("pos"), sym("i64")],
                [sym("cap"), sym("i64")],
                [sym("v"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("neg"), sym("i64"), [sym("if"), [sym("<"), sym("v"), 0], 1, 0]],
                    [sym("m"), sym("i64"), [sym("if"), [sym("<"), sym("v"), 0], [sym("-"), 0, sym("v")], sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("u<"), sym("m"), 100000000],
                    [
                        sym("let*"),
                        [
                            [sym("d"), sym("i64"), xa_air_rt_w1n_dlen8(sym("m"))],
                            [sym("need"), sym("i64"), [sym("+"), sym("d"), sym("neg")]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), [sym("+"), sym("pos"), sym("need")], sym("cap")],
                            [sym("ret"), [sym("fix-word"), -8]]
                        ],
                        [
                            sym("let"),
                            [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("out"), sym("pos")]]]],
                            [
                                sym("if"),
                                [sym("!="), sym("neg"), 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i8"), sym("p"), 0, [sym("trunc"), sym("i8"), 45]],
                                    [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 1]]
                                ]
                            ],
                            xa_air_rt_w1n_put_d8(sym("p"), sym("m"), sym("d")),
                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), sym("need")], 3]]]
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
                                [sym("need"), sym("i64"), [sym("+"), [sym("+"), sym("hd"), 8], sym("neg")]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), [sym("+"), sym("pos"), sym("need")], sym("cap")],
                                [sym("ret"), [sym("fix-word"), -8]]
                            ],
                            [
                                sym("let"),
                                [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("out"), sym("pos")]]]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("neg"), 0],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i8"), sym("p"), 0, [sym("trunc"), sym("i8"), 45]],
                                        [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 1]]
                                    ]
                                ],
                                xa_air_rt_w1n_put_d8(sym("p"), sym("hi"), sym("hd")),
                                [
                                    sym("let*"),
                                    xa_air_rt_w1n_swar8_binds(sym("lo"), sym("dw_lo")),
                                    [sym("store"), sym("i64"), sym("p"), sym("hd"), sym("dw_lo")]
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), sym("need")], 3]]]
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
                                [sym("need"), sym("i64"), [sym("+"), [sym("+"), sym("td"), 16], sym("neg")]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), [sym("+"), sym("pos"), sym("need")], sym("cap")],
                                [sym("ret"), [sym("fix-word"), -8]]
                            ],
                            [
                                sym("let"),
                                [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("out"), sym("pos")]]]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("neg"), 0],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i8"), sym("p"), 0, [sym("trunc"), sym("i8"), 45]],
                                        [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 1]]
                                    ]
                                ],
                                xa_air_rt_w1n_put_d8(sym("p"), sym("top"), sym("td")),
                                [
                                    sym("let*"),
                                    xa_air_rt_w1n_swar8_binds(sym("mid"), sym("dw_mid")),
                                    [sym("store"), sym("i64"), sym("p"), sym("td"), sym("dw_mid")]
                                ],
                                [
                                    sym("let*"),
                                    xa_air_rt_w1n_swar8_binds(sym("lo"), sym("dw_lo")),
                                    [sym("store"), sym("i64"), sym("p"), [sym("+"), sym("td"), 8], sym("dw_lo")]
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), sym("need")], 3]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_i64_dec_slow",
            [[sym("ov"), sym("val")], [sym("pv"), sym("val")], [sym("cv"), sym("val")], [sym("vv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("out"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("ov")]],
                    [sym("pos"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("pv")]],
                    [sym("cap"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("cv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("out"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("pos"), 0],
                        [sym("u>"), sym("pos"), sym("cap")],
                        [sym("u>"), sym("cap"), 268435456]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("out"), sym("cap")],
                [
                    sym("let"),
                    [[sym("v"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("vv")]]],
                    [sym("tailcall"), "rt_ffi_write_i64_dec_core", sym("out"), sym("pos"), sym("cap"), sym("v")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_i64_dec",
            [[sym("ov"), sym("val")], [sym("pv"), sym("val")], [sym("cv"), sym("val")], [sym("vv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("ov")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("cv")]],
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("vv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [sym("and"), [sym("or"), [sym("or"), sym("wo"), sym("wp")], [sym("or"), sym("wc"), sym("wv")]], 7],
                            0
                        ],
                        [sym("<="), sym("wo"), 0],
                        [sym("u>"), sym("wp"), sym("wc")],
                        [sym("u>"), sym("wc"), 2147483648]
                    ],
                    [sym("tailcall"), "rt_ffi_write_i64_dec_slow", sym("ov"), sym("pv"), sym("cv"), sym("vv")]
                ],
                [
                    sym("tailcall"),
                    "rt_ffi_write_i64_dec_core",
                    [sym("shr"), sym("wo"), 3],
                    [sym("shr"), sym("wp"), 3],
                    [sym("shr"), sym("wc"), 3],
                    [sym("sar"), sym("wv"), 3]
                ]
            ]
        ]
    ]

# Builtins (ffi-read/write-f32, ffi-read/write-u32-be, ffi-read/write-u64-be): IEEE-754 binary32 & big-endian scalar FFI.
# local
def xa_air_rt_pal_ffi_be_f32_routines():
    return [
        [
            sym("routine"),
            "rt_ffi_read_f32",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            [
                                sym("tailcall"),
                                "rt_f64_box",
                                [sym("f32->f64"), [sym("load"), sym("f32"), [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]], 0]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                [
                    sym("tailcall"),
                    "rt_f64_box",
                    [sym("f32->f64"), [sym("load"), sym("f32"), [sym("i64->ptr"), sym("addr")], 0]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_f32",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("bits"), sym("i32"), [sym("call"), "rt_w1d_val_to_f32_bits", sym("v")]]],
                                [sym("store"), sym("i32"), [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]], 0, sym("bits")],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                [
                    sym("let"),
                    [[sym("bits"), sym("i32"), [sym("call"), "rt_w1d_val_to_f32_bits", sym("v")]]],
                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("addr")], 0, sym("bits")],
                    [sym("ret"), [None]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_u32_be",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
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
                                            [sym("bswap32"), [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]], 0]]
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
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                [
                    sym("ret"),
                    [
                        sym("i64->val"),
                        [
                            sym("shl"),
                            [
                                sym("zext"),
                                sym("i64"),
                                [sym("bswap32"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("addr")], 0]]
                            ],
                            3
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_u32_be",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]],
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), [sym("or"), sym("wp"), sym("wo")], sym("wv")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]],
                            [sym("iv"), sym("i64"), [sym("sar"), sym("wv"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ],
                                [sym("u<="), sym("iv"), 4294967295]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i32"),
                                    [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]],
                                    0,
                                    [sym("bswap32"), [sym("trunc"), sym("i32"), sym("iv")]]
                                ],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]],
                    [sym("x"), sym("i64"), [sym("call"), "rt_ffi_val_to_u32", sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 4],
                [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("addr")],
                    0,
                    [sym("bswap32"), [sym("trunc"), sym("i32"), sym("x")]]
                ],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_read_u64_be",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                        [sym(">"), sym("wp"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("x"),
                                        sym("i64"),
                                        [sym("bswap64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]], 0]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("u<"), sym("x"), 1152921504606846976],
                                    [sym("ret"), [sym("i64->val"), [sym("shl"), sym("x"), 3]]]
                                ],
                                [sym("tailcall"), "rt_u64_to_val", sym("x")]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                [
                    sym("tailcall"),
                    "rt_ffi_u64_to_val",
                    [sym("bswap64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("addr")], 0]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_write_u64_be",
            [[sym("pv"), sym("val")], [sym("offv"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]],
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("or"), [sym("or"), sym("wp"), sym("wo")], sym("wv")], 7], 0],
                        [sym(">"), sym("wp"), 0],
                        [sym(">="), sym("wv"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sum"), sym("i64"), [sym("+"), sym("wp"), sym("wo")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sum"), 0],
                                [
                                    sym("if"),
                                    [sym(">="), sym("wo"), 0],
                                    [sym(">="), sym("sum"), sym("wp")],
                                    [sym("<="), sym("sum"), sym("wp")]
                                ]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("sar"), sym("sum"), 3]],
                                    0,
                                    [sym("bswap64"), [sym("shr"), sym("wv"), 3]]
                                ],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("offv")]],
                    [sym("addr"), sym("i64"), [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("off")]],
                    [sym("x"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("addr"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("addr"), 8],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("addr")], 0, [sym("bswap64"), sym("x")]],
                [sym("ret"), [None]]
            ]
        ]
    ]

# Scan routines for foreign-memory JSON parsing, copy-at, memeq, and LEB128/ZigZag codecs.
def xa_air_rt_pal_ffi_scan_routines():
    return xa_append_fast(
        [
            [
                sym("routine"),
                "rt_ffi_memcpy_raw",
                [[sym("d"), sym("i64")], [sym("s"), sym("i64")], [sym("n"), sym("i64")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("if"),
                    [sym("u>"), sym("n"), 64],
                    [
                        sym("impl"),
                        [
                            sym("aarch64"),
                            [
                                sym("let"),
                                [
                                    [sym("dp"), sym("i64"), sym("d")],
                                    [sym("sp"), sym("i64"), sym("s")],
                                    [sym("rem"), sym("i64"), sym("n")]
                                ],
                                [
                                    sym("while"),
                                    [sym("u>="), sym("rem"), 64],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("sv"), sym("ptr"), [sym("i64->ptr"), sym("sp")]],
                                            [sym("dv"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                                            [sym("v0"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sv"), 0]],
                                            [sym("v1"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sv"), 16]],
                                            [sym("v2"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sv"), 32]],
                                            [sym("v3"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sv"), 48]]
                                        ],
                                        [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dv"), 0, sym("v0")],
                                        [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dv"), 16, sym("v1")],
                                        [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dv"), 32, sym("v2")],
                                        [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dv"), 48, sym("v3")],
                                        [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 64]],
                                        [sym("set!"), sym("dp"), [sym("+"), sym("dp"), 64]],
                                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 64]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("rem"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("sv"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("+"), sym("s"), sym("n")], 64]]],
                                            [sym("dv"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("+"), sym("d"), sym("n")], 64]]],
                                            [sym("v0"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sv"), 0]],
                                            [sym("v1"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sv"), 16]],
                                            [sym("v2"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sv"), 32]],
                                            [sym("v3"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sv"), 48]]
                                        ],
                                        [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dv"), 0, sym("v0")],
                                        [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dv"), 16, sym("v1")],
                                        [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dv"), 32, sym("v2")],
                                        [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dv"), 48, sym("v3")]
                                    ]
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("progn"),
                                [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("n")],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                            ]
                        ]
                    ]
                ],
                [sym("if"), [sym("<="), sym("n"), 0], [sym("ret"), [sym("fix-word"), 0]]],
                [
                    sym("let"),
                    [
                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s")]]
                    ],
                    [
                        sym("if"),
                        [sym("u<="), sym("n"), 8],
                        [
                            sym("if"),
                            [sym("u>="), sym("n"), 4],
                            [
                                sym("let"),
                                [
                                    [sym("a0"), sym("i32"), [sym("load"), sym("i32"), sym("sp"), 0]],
                                    [sym("a1"), sym("i32"), [sym("load"), sym("i32"), sym("sp"), [sym("-"), sym("n"), 4]]]
                                ],
                                [sym("store"), sym("i32"), sym("dp"), 0, sym("a0")],
                                [sym("store"), sym("i32"), sym("dp"), [sym("-"), sym("n"), 4], sym("a1")],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                            ],
                            [
                                sym("if"),
                                [sym("u>="), sym("n"), 2],
                                [
                                    sym("let"),
                                    [
                                        [sym("a0"), sym("i16"), [sym("load"), sym("i16"), sym("sp"), 0]],
                                        [sym("a1"), sym("i16"), [sym("load"), sym("i16"), sym("sp"), [sym("-"), sym("n"), 2]]]
                                    ],
                                    [sym("store"), sym("i16"), sym("dp"), 0, sym("a0")],
                                    [sym("store"), sym("i16"), sym("dp"), [sym("-"), sym("n"), 2], sym("a1")],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                                ],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i8"), sym("dp"), 0, [sym("load"), sym("i8"), sym("sp"), 0]],
                                    [sym("ret"), [sym("fix-word"), 8]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u<="), sym("n"), 16],
                        [
                            sym("let"),
                            [
                                [sym("b0"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 0]],
                                [sym("b1"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("n"), 8]]]
                            ],
                            [sym("store"), sym("i64"), sym("dp"), 0, sym("b0")],
                            [sym("store"), sym("i64"), sym("dp"), [sym("-"), sym("n"), 8], sym("b1")],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u<="), sym("n"), 32],
                        [
                            sym("impl"),
                            [
                                sym("x86-64"),
                                [
                                    sym("let"),
                                    [
                                        [sym("v0"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 0]],
                                        [
                                            sym("v1"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("n"), 16]]
                                        ]
                                    ],
                                    [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), 0, sym("v0")],
                                    [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), [sym("-"), sym("n"), 16], sym("v1")],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                                ]
                            ],
                            [
                                sym("aarch64"),
                                [
                                    sym("let"),
                                    [
                                        [sym("v0"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 0]],
                                        [
                                            sym("v1"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("n"), 16]]
                                        ]
                                    ],
                                    [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), 0, sym("v0")],
                                    [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), [sym("-"), sym("n"), 16], sym("v1")],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("let"),
                                    [
                                        [sym("q0"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 0]],
                                        [sym("q1"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]],
                                        [sym("q2"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("n"), 16]]],
                                        [sym("q3"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("n"), 8]]]
                                    ],
                                    [sym("store"), sym("i64"), sym("dp"), 0, sym("q0")],
                                    [sym("store"), sym("i64"), sym("dp"), 8, sym("q1")],
                                    [sym("store"), sym("i64"), sym("dp"), [sym("-"), sym("n"), 16], sym("q2")],
                                    [sym("store"), sym("i64"), sym("dp"), [sym("-"), sym("n"), 8], sym("q3")],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("impl"),
                        [
                            sym("x86-64"),
                            [
                                sym("let"),
                                [
                                    [sym("v0"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 0]],
                                    [sym("v1"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 16]],
                                    [
                                        sym("v2"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("n"), 32]]
                                    ],
                                    [
                                        sym("v3"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("n"), 16]]
                                    ]
                                ],
                                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), 0, sym("v0")],
                                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), 16, sym("v1")],
                                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), [sym("-"), sym("n"), 32], sym("v2")],
                                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), [sym("-"), sym("n"), 16], sym("v3")],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                            ]
                        ],
                        [
                            sym("aarch64"),
                            [
                                sym("let"),
                                [
                                    [sym("v0"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 0]],
                                    [sym("v1"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 16]],
                                    [
                                        sym("v2"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("n"), 32]]
                                    ],
                                    [
                                        sym("v3"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("n"), 16]]
                                    ]
                                ],
                                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), 0, sym("v0")],
                                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), 16, sym("v1")],
                                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), [sym("-"), sym("n"), 32], sym("v2")],
                                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), [sym("-"), sym("n"), 16], sym("v3")],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("let"),
                                [
                                    [sym("q0"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 0]],
                                    [sym("q1"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]],
                                    [sym("q2"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]],
                                    [sym("q3"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24]],
                                    [sym("q4"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("n"), 32]]],
                                    [sym("q5"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("n"), 24]]],
                                    [sym("q6"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("n"), 16]]],
                                    [sym("q7"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("n"), 8]]]
                                ],
                                [sym("store"), sym("i64"), sym("dp"), 0, sym("q0")],
                                [sym("store"), sym("i64"), sym("dp"), 8, sym("q1")],
                                [sym("store"), sym("i64"), sym("dp"), 16, sym("q2")],
                                [sym("store"), sym("i64"), sym("dp"), 24, sym("q3")],
                                [sym("store"), sym("i64"), sym("dp"), [sym("-"), sym("n"), 32], sym("q4")],
                                [sym("store"), sym("i64"), sym("dp"), [sym("-"), sym("n"), 24], sym("q5")],
                                [sym("store"), sym("i64"), sym("dp"), [sym("-"), sym("n"), 16], sym("q6")],
                                [sym("store"), sym("i64"), sym("dp"), [sym("-"), sym("n"), 8], sym("q7")],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_ffi_find_json_special",
                [[sym("pv"), sym("val")], [sym("sv"), sym("val")], [sym("ev"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("tailcall"), "rt_ffi_sb_cap_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                        [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
                        [sym("we"), sym("i64"), [sym("val->i64"), sym("ev")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), [sym("or"), [sym("or"), sym("wp"), sym("ws")], sym("we")], 7], 0],
                            [sym("<="), sym("wp"), 0],
                            [sym("<"), sym("ws"), 0],
                            [sym("<"), sym("we"), sym("ws")],
                            [sym("u>"), sym("we"), 2147483648]
                        ],
                        [sym("tailcall"), "rt_ffi_scan_slow", sym("pv"), sym("sv"), sym("ev"), 0]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("p"), sym("i64"), [sym("shr"), sym("wp"), 3]],
                            [sym("lo"), sym("i64"), [sym("shr"), sym("ws"), 3]],
                            [sym("hi"), sym("i64"), [sym("shr"), sym("we"), 3]]
                        ],
                        [sym("if"), [sym("=="), sym("lo"), sym("hi")], [sym("ret"), sym("ev")]],
                        [
                            sym("impl"),
                            [
                                sym("x86-64"),
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("lo"), 16], sym("hi")],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("w"),
                                                [sym("vec"), sym("i8"), 16],
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], [sym("i64->ptr"), sym("p")], sym("lo")]
                                            ],
                                            [sym("v32"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 32]],
                                            [sym("qv"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 34]],
                                            [sym("sv2"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 92]],
                                            [
                                                sym("hit"),
                                                sym("i64"),
                                                [
                                                    sym("vmask"),
                                                    [
                                                        sym("vor"),
                                                        [sym("vgt"), sym("v32"), sym("w")],
                                                        [sym("vor"), [sym("veq"), sym("w"), sym("qv")], [sym("veq"), sym("w"), sym("sv2")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("hit"), 0],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("lo"), [sym("ctz"), sym("hit")]], 3]]]
                                        ],
                                        [sym("set!"), sym("lo"), [sym("+"), sym("lo"), 16]],
                                        [sym("if"), [sym("=="), sym("lo"), sym("hi")], [sym("ret"), sym("ev")]]
                                    ]
                                ],
                                [sym("tailcall"), "rt_w1d_json_special", sym("p"), sym("lo"), sym("hi")]
                            ],
                            [sym("portable"), [sym("tailcall"), "rt_w1d_json_special", sym("p"), sym("lo"), sym("hi")]]
                        ]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_ffi_skip_json_ws",
                [[sym("pv"), sym("val")], [sym("sv"), sym("val")], [sym("ev"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("tailcall"), "rt_ffi_sb_cap_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                        [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
                        [sym("we"), sym("i64"), [sym("val->i64"), sym("ev")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), [sym("or"), [sym("or"), sym("wp"), sym("ws")], sym("we")], 7], 0],
                            [sym("<="), sym("wp"), 0],
                            [sym("<"), sym("ws"), 0],
                            [sym("<"), sym("we"), sym("ws")],
                            [sym("u>"), sym("we"), 2147483648]
                        ],
                        [sym("tailcall"), "rt_ffi_scan_slow", sym("pv"), sym("sv"), sym("ev"), 1]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("p"), sym("i64"), [sym("shr"), sym("wp"), 3]],
                            [sym("lo"), sym("i64"), [sym("shr"), sym("ws"), 3]],
                            [sym("hi"), sym("i64"), [sym("shr"), sym("we"), 3]]
                        ],
                        [sym("if"), [sym("=="), sym("lo"), sym("hi")], [sym("ret"), sym("sv")]],
                        [
                            sym("if"),
                            [
                                sym(">"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("lo")]],
                                32
                            ],
                            [sym("ret"), sym("sv")]
                        ],
                        [sym("tailcall"), "rt_w1d_skip_ws_rest", sym("p"), sym("lo"), sym("hi")]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_ffi_span_eq",
                [[sym("pv"), sym("val")], [sym("offv"), sym("val")], [sym("litv"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("tailcall"), "rt_ffi_sb_cap_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("wp"), sym("i64"), [sym("val->i64"), sym("pv")]],
                        [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]],
                        [sym("wl"), sym("i64"), [sym("val->i64"), sym("litv")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wl"), 7], 2],
                            [sym("!="), [sym("and"), [sym("or"), sym("wp"), sym("wo")], 7], 0],
                            [sym("<="), sym("wp"), 0],
                            [sym("<"), sym("wo"), 0]
                        ],
                        [sym("tailcall"), "rt_ffi_span_eq_slow", sym("pv"), sym("offv"), sym("litv")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("lobj"), sym("i64"), [sym("-"), sym("wl"), 2]],
                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lobj")], 8]]
                        ],
                        [
                            sym("if"),
                            [sym("u>"), sym("n"), 268435456],
                            [sym("tailcall"), "rt_ffi_span_eq_slow", sym("pv"), sym("offv"), sym("litv")]
                        ],
                        [
                            sym("tailcall"),
                            "rt_w1d_eq_bytes_val",
                            [sym("+"), [sym("shr"), sym("wp"), 3], [sym("shr"), sym("wo"), 3]],
                            sym("n"),
                            [sym("+"), sym("lobj"), 16],
                            sym("n")
                        ]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_ffi_copy_at",
                [
                    [sym("dpv"), sym("val")],
                    [sym("dov"), sym("val")],
                    [sym("spv"), sym("val")],
                    [sym("sov"), sym("val")],
                    [sym("nv"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("tailcall"), "rt_ffi_sb_cap_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("wdp"), sym("i64"), [sym("val->i64"), sym("dpv")]],
                        [sym("wdo"), sym("i64"), [sym("val->i64"), sym("dov")]],
                        [sym("wsp"), sym("i64"), [sym("val->i64"), sym("spv")]],
                        [sym("wso"), sym("i64"), [sym("val->i64"), sym("sov")]],
                        [sym("wn"), sym("i64"), [sym("val->i64"), sym("nv")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [
                                sym("!="),
                                [
                                    sym("and"),
                                    [
                                        sym("or"),
                                        [sym("or"), [sym("or"), sym("wdp"), sym("wdo")], [sym("or"), sym("wsp"), sym("wso")]],
                                        sym("wn")
                                    ],
                                    7
                                ],
                                0
                            ],
                            [
                                sym("<"),
                                [
                                    sym("or"),
                                    [sym("or"), [sym("-"), sym("wdp"), 8], sym("wdp")],
                                    [sym("or"), [sym("-"), sym("wsp"), 8], sym("wsp")]
                                ],
                                0
                            ],
                            [sym("u>"), sym("wn"), 2147483648]
                        ],
                        [sym("tailcall"), "rt_ffi_copy_at_slow", sym("dpv"), sym("dov"), sym("spv"), sym("sov"), sym("nv")]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("d"), sym("i64"), [sym("+"), [sym("shr"), sym("wdp"), 3], [sym("sar"), sym("wdo"), 3]]],
                            [sym("s"), sym("i64"), [sym("+"), [sym("shr"), sym("wsp"), 3], [sym("sar"), sym("wso"), 3]]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("d"), 0], [sym("<="), sym("s"), 0]],
                            [sym("tailcall"), "rt_ffi_copy_at_slow", sym("dpv"), sym("dov"), sym("spv"), sym("sov"), sym("nv")]
                        ],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("shr"), sym("wn"), 3]]],
                            [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("fix-word"), 0]]],
                            [
                                sym("if"),
                                [sym("u<="), sym("n"), 16],
                                [
                                    sym("let"),
                                    [
                                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
                                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u<="), sym("n"), 8],
                                        [
                                            sym("if"),
                                            [sym("u>="), sym("n"), 4],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("a0"), sym("i32"), [sym("load"), sym("i32"), sym("sp"), 0]],
                                                    [sym("a1"), sym("i32"), [sym("load"), sym("i32"), sym("sp"), [sym("-"), sym("n"), 4]]]
                                                ],
                                                [sym("store"), sym("i32"), sym("dp"), 0, sym("a0")],
                                                [sym("store"), sym("i32"), sym("dp"), [sym("-"), sym("n"), 4], sym("a1")],
                                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("u>="), sym("n"), 2],
                                                [
                                                    sym("let"),
                                                    [
                                                        [sym("a0"), sym("i16"), [sym("load"), sym("i16"), sym("sp"), 0]],
                                                        [sym("a1"), sym("i16"), [sym("load"), sym("i16"), sym("sp"), [sym("-"), sym("n"), 2]]]
                                                    ],
                                                    [sym("store"), sym("i16"), sym("dp"), 0, sym("a0")],
                                                    [sym("store"), sym("i16"), sym("dp"), [sym("-"), sym("n"), 2], sym("a1")],
                                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                                                ],
                                                [
                                                    sym("progn"),
                                                    [sym("store"), sym("i8"), sym("dp"), 0, [sym("load"), sym("i8"), sym("sp"), 0]],
                                                    [sym("ret"), [sym("fix-word"), 8]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [sym("b0"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 0]],
                                            [sym("b1"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("n"), 8]]]
                                        ],
                                        [sym("store"), sym("i64"), sym("dp"), 0, sym("b0")],
                                        [sym("store"), sym("i64"), sym("dp"), [sym("-"), sym("n"), 8], sym("b1")],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                                    ]
                                ]
                            ],
                            [sym("tailcall"), "rt_ffi_memcpy_raw", sym("d"), sym("s"), sym("n")]
                        ]
                    ]
                ]
            ]
        ],
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                xa_append_fast(xa_air_rt_pal_ffi_scan_slow_routines(), __th_11)
                                                                                        )(xa_append_fast(xa_air_rt_pal_ffi_json_entry(), __th_10))
                                                                                )(xa_append_fast(xa_air_rt_pal_ffi_json_long(), __th_9))
                                                                        )(xa_append_fast(xa_air_rt_pal_ffi_parse_f64_routines(), __th_8))
                                                                )(xa_append_fast(xa_air_rt_pal_ffi_parse_i64_routines(), __th_7))
                                                        )(xa_append_fast(xa_air_rt_pal_ffi_memeq_routines(), __th_6))
                                                )(xa_append_fast(xa_air_rt_pal_ffi_leb128_read_routines(), __th_5))
                                        )(xa_append_fast(xa_air_rt_pal_ffi_leb128_write_routines(), __th_4))
                                )(xa_append_fast(xa_air_rt_pal_ffi_leb128_read_array_routines(), __th_3))
                        )(xa_append_fast(xa_air_rt_pal_ffi_leb128_write_array_routines(), __th_2))
                )(xa_append_fast(xa_air_rt_pal_ffi_write_i64_dec_routines(), __th_1))
        )(xa_air_rt_pal_ffi_be_f32_routines())
    )

