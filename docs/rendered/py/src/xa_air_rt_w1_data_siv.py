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

# Static data for AES-256-GCM-SIV and the lazily mapped non-moving SecretSlot table.
def xa_air_rt_w1d_siv_data():
    return [
        [
            sym("data"),
            "rt_d_sslot_hdr",
            "raw",
            [
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0
            ]
        ],
        [
            sym("data"),
            "rt_d_sslot_bad",
            "string",
            "secret-slot: invalid handle, length, algorithm, or table full\n"
        ],
        [sym("data"), "rt_d_eb_wrong_thr", "string", "ext-bytes: wrong-thread\n"],
        [sym("data"), "rt_d_eb_revoked", "string", "ext-bytes: revoked\n"],
        [sym("data"), "rt_d_eb_len_max", "string", "ext-bytes: length-exceeds-max\n"],
        [
            sym("data"),
            "rt_d_eb_escape",
            "string",
            "ext-bytes: cannot escape thread-local host-mapped view\n"
        ],
        [
            sym("data"),
            "rt_d_eb_bad_thr",
            "string",
            "ext-bytes: host registration/wrap rejected on this thread\n"
        ]
    ]

# local
def xa_air_rt_w1d_siv_core():
    return [
        [
            sym("routine"),
            "rt_w1d_siv_rev16",
            [[sym("src"), sym("i64")], [sym("dst"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]], [sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 16],
                    [
                        sym("store"),
                        sym("i8"),
                        sym("dst"),
                        sym("i"),
                        [sym("load"), sym("i8"), sym("sp"), [sym("-"), 15, sym("i")]]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_siv_mulx_ghash",
            [[sym("h"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("lsb"),
                        sym("i64"),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("h"), 15]], 1]
                    ],
                    [sym("mask"), sym("i64"), [sym("-"), 0, sym("lsb")]],
                    [sym("i"), sym("i64"), 15]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("i"), 0],
                    [
                        sym("let"),
                        [
                            [sym("cur"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("h"), sym("i")]]],
                            [
                                sym("prev"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("h"), [sym("-"), sym("i"), 1]]]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("h"),
                            sym("i"),
                            [
                                sym("trunc"),
                                sym("i8"),
                                [sym("or"), [sym("shr"), sym("cur"), 1], [sym("shl"), [sym("and"), sym("prev"), 1], 7]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("-"), sym("i"), 1]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("b0"),
                            sym("i64"),
                            [sym("shr"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("h"), 0]], 1]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i8"),
                        sym("h"),
                        0,
                        [sym("trunc"), sym("i8"), [sym("xor"), sym("b0"), [sym("and"), 225, sym("mask")]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_siv_pv_buf",
            [[sym("acc"), sym("ptr")], [sym("h"), sym("ptr")], [sym("p"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("blk"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("rev"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("off"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("off"), 16], sym("n")],
                    [sym("call-void"), "rt_w1d_siv_rev16", [sym("+"), sym("p"), sym("off")], sym("rev")],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("acc"),
                        0,
                        [
                            sym("xor"),
                            [sym("load"), sym("i64"), sym("acc"), 0],
                            [sym("bswap64"), [sym("load"), sym("i64"), sym("rev"), 0]]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("acc"),
                        8,
                        [
                            sym("xor"),
                            [sym("load"), sym("i64"), sym("acc"), 8],
                            [sym("bswap64"), [sym("load"), sym("i64"), sym("rev"), 8]]
                        ]
                    ],
                    [sym("call-void"), "rt_w1d_ghash_mul_sw", sym("acc"), sym("h")],
                    [sym("set!"), sym("off"), [sym("+"), sym("off"), 16]]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("off"), sym("n")],
                    [
                        sym("let"),
                        [[sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("off")]]],
                        [sym("store"), sym("i64"), sym("blk"), 0, 0],
                        [sym("store"), sym("i64"), sym("blk"), 8, 0],
                        [sym("memcpy"), sym("blk"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("off")]], sym("rem")],
                        [sym("call-void"), "rt_w1d_siv_rev16", [sym("ptr->i64"), sym("blk")], sym("rev")],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("acc"),
                            0,
                            [
                                sym("xor"),
                                [sym("load"), sym("i64"), sym("acc"), 0],
                                [sym("bswap64"), [sym("load"), sym("i64"), sym("rev"), 0]]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("acc"),
                            8,
                            [
                                sym("xor"),
                                [sym("load"), sym("i64"), sym("acc"), 8],
                                [sym("bswap64"), [sym("load"), sym("i64"), sym("rev"), 8]]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_ghash_mul_sw", sym("acc"), sym("h")]
                    ]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("blk"), 16],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rev"), 16]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_siv_ctr_sw",
            [
                [sym("rk"), sym("ptr")],
                [sym("ctr"), sym("ptr")],
                [sym("ip"), sym("i64")],
                [sym("ilen"), sym("i64")],
                [sym("op"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ks"), sym("ptr"), [sym("alloca"), 16]], [sym("off"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("off"), sym("ilen")],
                    [
                        sym("call-void"),
                        "rt_w1d_aes_enc_sw",
                        sym("rk"),
                        14,
                        [sym("ptr->i64"), sym("ctr")],
                        [sym("ptr->i64"), sym("ks")]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("c32"),
                                sym("i64"),
                                [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ctr"), 0]], 1]
                            ]
                        ],
                        [sym("store"), sym("i32"), sym("ctr"), 0, [sym("trunc"), sym("i32"), sym("c32")]]
                    ],
                    [
                        sym("let"),
                        [[sym("rem"), sym("i64"), [sym("-"), sym("ilen"), sym("off")]], [sym("k"), sym("i64"), 0]],
                        [sym("if"), [sym(">"), sym("rem"), 16], [sym("set!"), sym("rem"), 16]],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("rem")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [
                                                    sym("load"),
                                                    sym("i8"),
                                                    [sym("i64->ptr"), [sym("+"), sym("ip"), [sym("+"), sym("off"), sym("k")]]],
                                                    0
                                                ]
                                            ],
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ks"), sym("k")]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), [sym("+"), sym("op"), [sym("+"), sym("off"), sym("k")]]],
                                    0,
                                    [sym("trunc"), sym("i8"), sym("b")]
                                ]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ]
                    ],
                    [sym("set!"), sym("off"), [sym("+"), sym("off"), 16]]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 16]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_siv_tag_sw",
            [
                [sym("h"), sym("ptr")],
                [sym("rk"), sym("ptr")],
                [sym("np"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("alen"), sym("i64")],
                [sym("pp"), sym("i64")],
                [sym("plen"), sym("i64")],
                [sym("out_tag"), sym("ptr")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("acc"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("accb"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("lblk"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("s"), sym("ptr"), [sym("alloca"), 16]]
                ],
                [sym("store"), sym("i64"), sym("acc"), 0, 0],
                [sym("store"), sym("i64"), sym("acc"), 8, 0],
                [sym("call-void"), "rt_w1d_siv_pv_buf", sym("acc"), sym("h"), sym("ap"), sym("alen")],
                [sym("call-void"), "rt_w1d_siv_pv_buf", sym("acc"), sym("h"), sym("pp"), sym("plen")],
                [sym("store"), sym("i64"), sym("lblk"), 0, [sym("shl"), sym("alen"), 3]],
                [sym("store"), sym("i64"), sym("lblk"), 8, [sym("shl"), sym("plen"), 3]],
                [sym("call-void"), "rt_w1d_siv_pv_buf", sym("acc"), sym("h"), [sym("ptr->i64"), sym("lblk")], 16],
                [
                    sym("store"),
                    sym("i64"),
                    sym("accb"),
                    0,
                    [sym("bswap64"), [sym("load"), sym("i64"), sym("acc"), 0]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("accb"),
                    8,
                    [sym("bswap64"), [sym("load"), sym("i64"), sym("acc"), 8]]
                ],
                [sym("call-void"), "rt_w1d_siv_rev16", [sym("ptr->i64"), sym("accb")], sym("s")],
                [
                    sym("store"),
                    sym("i64"),
                    sym("s"),
                    0,
                    [
                        sym("xor"),
                        [sym("load"), sym("i64"), sym("s"), 0],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("np")], 0]
                    ]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("s"),
                    8,
                    [
                        sym("trunc"),
                        sym("i32"),
                        [
                            sym("xor"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("s"), 8]],
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("np")], 8]]
                        ]
                    ]
                ],
                [
                    sym("store"),
                    sym("i8"),
                    sym("s"),
                    15,
                    [
                        sym("trunc"),
                        sym("i8"),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("s"), 15]], 127]
                    ]
                ],
                [
                    sym("call-void"),
                    "rt_w1d_aes_enc_sw",
                    sym("rk"),
                    14,
                    [sym("ptr->i64"), sym("s")],
                    [sym("ptr->i64"), sym("out_tag")]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("acc"), 16],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("accb"), 16],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("lblk"), 16],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("s"), 16]
            ]
        ]
    ]

# local
def xa_air_rt_w1d_siv_drivers():
    return [
        [
            sym("routine"),
            "rt_w1d_aes256_gcm_siv_sw_inner",
            [[sym("ctx"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline")],
            [
                sym("let*"),
                [
                    [sym("kp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 0]],
                    [sym("np"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 8]],
                    [sym("ap"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 16]],
                    [sym("alen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 24]],
                    [sym("ip"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 32]],
                    [sym("ilen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40]],
                    [sym("op"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 48]],
                    [sym("tagp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 56]],
                    [sym("isdec"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 64]],
                    [sym("rk"), sym("ptr"), [sym("alloca"), 240]],
                    [sym("blk"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("tmp"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("akey"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("ekey"), sym("ptr"), [sym("alloca"), 32]],
                    [sym("h"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("ctr"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("etag"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("bi"), sym("i64"), 0],
                    [sym("ok"), sym("i64"), 1]
                ],
                [sym("call-void"), "rt_w1d_aes256_expand_sw", sym("kp"), sym("rk")],
                [sym("memcpy"), [sym("ptr+"), sym("blk"), 4], [sym("i64->ptr"), sym("np")], 12],
                [
                    sym("while"),
                    [sym("<"), sym("bi"), 6],
                    [sym("store"), sym("i32"), sym("blk"), 0, [sym("trunc"), sym("i32"), sym("bi")]],
                    [
                        sym("call-void"),
                        "rt_w1d_aes_enc_sw",
                        sym("rk"),
                        14,
                        [sym("ptr->i64"), sym("blk")],
                        [sym("ptr->i64"), sym("tmp")]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("bi"), 2],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("akey"),
                            [sym("shl"), sym("bi"), 3],
                            [sym("load"), sym("i64"), sym("tmp"), 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("ekey"),
                            [sym("shl"), [sym("-"), sym("bi"), 2], 3],
                            [sym("load"), sym("i64"), sym("tmp"), 0]
                        ]
                    ],
                    [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1]]
                ],
                [sym("call-void"), "rt_w1d_aes256_expand_sw", [sym("ptr->i64"), sym("ekey")], sym("rk")],
                [sym("call-void"), "rt_w1d_siv_rev16", [sym("ptr->i64"), sym("akey")], sym("h")],
                [sym("call-void"), "rt_w1d_siv_mulx_ghash", sym("h")],
                [sym("store"), sym("i64"), sym("h"), 0, [sym("bswap64"), [sym("load"), sym("i64"), sym("h"), 0]]],
                [sym("store"), sym("i64"), sym("h"), 8, [sym("bswap64"), [sym("load"), sym("i64"), sym("h"), 8]]],
                [
                    sym("if"),
                    [sym("=="), sym("isdec"), 0],
                    [
                        sym("progn"),
                        [
                            sym("call-void"),
                            "rt_w1d_siv_tag_sw",
                            sym("h"),
                            sym("rk"),
                            sym("np"),
                            sym("ap"),
                            sym("alen"),
                            sym("ip"),
                            sym("ilen"),
                            sym("etag")
                        ],
                        [sym("memcpy"), [sym("i64->ptr"), sym("tagp")], sym("etag"), 16],
                        [sym("memcpy"), sym("ctr"), sym("etag"), 16],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("ctr"),
                            15,
                            [
                                sym("trunc"),
                                sym("i8"),
                                [sym("or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ctr"), 15]], 128]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_siv_ctr_sw", sym("rk"), sym("ctr"), sym("ip"), sym("ilen"), sym("op")]
                    ],
                    [
                        sym("progn"),
                        [sym("memcpy"), sym("ctr"), [sym("i64->ptr"), sym("tagp")], 16],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("ctr"),
                            15,
                            [
                                sym("trunc"),
                                sym("i8"),
                                [sym("or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ctr"), 15]], 128]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_siv_ctr_sw", sym("rk"), sym("ctr"), sym("ip"), sym("ilen"), sym("op")],
                        [
                            sym("call-void"),
                            "rt_w1d_siv_tag_sw",
                            sym("h"),
                            sym("rk"),
                            sym("np"),
                            sym("ap"),
                            sym("alen"),
                            sym("op"),
                            sym("ilen"),
                            sym("etag")
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w1d_aead_tag_eq", [sym("ptr->i64"), sym("etag")], sym("tagp")], 1],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym(">"), sym("ilen"), 0],
                                    [sym("memset"), [sym("i64->ptr"), sym("op")], [sym("trunc"), sym("i8"), 0], sym("ilen")]
                                ],
                                [sym("set!"), sym("ok"), 0]
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 240],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("blk"), 16],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tmp"), 16],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("akey"), 16],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ekey"), 32],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("h"), 16],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ctr"), 16],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("etag"), 16],
                [sym("ret"), sym("ok")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_aes256_gcm_siv_sw",
            [[sym("ctx"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ok"), sym("i64"), [sym("call"), "rt_w1d_aes256_gcm_siv_sw_inner", sym("ctx")]]],
                [sym("call-void"), "rt_w1d_aes_scrub_stack"],
                [sym("ret"), sym("ok")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_aes256_gcm_siv_run",
            [
                [sym("kp"), sym("i64")],
                [sym("np"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("alen"), sym("i64")],
                [sym("ip"), sym("i64")],
                [sym("ilen"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("tagp"), sym("i64")],
                [sym("isdec"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("flags"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]],
                    [sym("ctx"), sym("ptr"), [sym("alloca"), 80]]
                ],
                [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                [sym("store"), sym("i64"), sym("ctx"), 8, sym("np")],
                [sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
                [sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                [sym("store"), sym("i64"), sym("ctx"), 32, sym("ip")],
                [sym("store"), sym("i64"), sym("ctx"), 40, sym("ilen")],
                [sym("store"), sym("i64"), sym("ctx"), 48, sym("op")],
                [sym("store"), sym("i64"), sym("ctx"), 56, sym("tagp")],
                [sym("store"), sym("i64"), sym("ctx"), 64, sym("isdec")],
                [sym("store"), sym("i64"), sym("ctx"), 72, sym("flags")],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("flags"), 2], 0],
                    [
                        sym("let"),
                        [[sym("r"), sym("i64"), [sym("call"), "rt_aead_aes256_gcm_siv_hw", [sym("ptr->i64"), sym("ctx")]]]],
                        [sym("if"), [sym(">="), sym("r"), 0], [sym("ret"), sym("r")]]
                    ]
                ],
                [sym("ret"), [sym("call"), "rt_w1d_aes256_gcm_siv_sw", sym("ctx")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_aes256_gcm_siv_seal",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("pt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pt")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wk"), 7], 2],
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wn"), 7], 2],
                            [sym("or"), [sym("!="), [sym("and"), sym("wa"), 7], 2], [sym("!="), [sym("and"), sym("wp"), 7], 2]]
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8], 32],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2]], 8], 12],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("alen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2]], 8]],
                        [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym(">"), sym("plen"), 68719476736], [sym(">"), sym("alen"), 68719476736]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("+"), 1, [sym("shr"), [sym("+"), sym("alen"), sym("plen")], 4]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("plen"), 16]]],
                            [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]]
                        ],
                        [
                            sym("call"),
                            "rt_w1d_aes256_gcm_siv_run",
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2], 16],
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2], 16],
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2], 16],
                            sym("alen"),
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("pt")], 2], 16],
                            sym("plen"),
                            sym("op"),
                            [sym("+"), sym("op"), sym("plen")],
                            0
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_aes256_gcm_siv_open",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("ct"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("ct")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wk"), 7], 2],
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wn"), 7], 2],
                            [sym("or"), [sym("!="), [sym("and"), sym("wa"), 7], 2], [sym("!="), [sym("and"), sym("wc"), 7], 2]]
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8], 32],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2]], 8], 12],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("alen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2]], 8]],
                        [
                            sym("clen0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2]], 8]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("clen0"), 16], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [[sym("clen"), sym("i64"), [sym("-"), sym("clen0"), 16]]],
                        [
                            sym("if"),
                            [sym("or"), [sym(">"), sym("clen"), 68719476736], [sym(">"), sym("alen"), 68719476736]],
                            [sym("ret"), [None]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                [sym("+"), 1, [sym("shr"), [sym("+"), sym("alen"), sym("clen")], 4]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("clen")]],
                                [sym("cp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("ct")], 2], 16]],
                                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                                [
                                    sym("ok"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1d_aes256_gcm_siv_run",
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2], 16],
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2], 16],
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2], 16],
                                        sym("alen"),
                                        sym("cp"),
                                        sym("clen"),
                                        sym("op"),
                                        [sym("+"), sym("cp"), sym("clen")],
                                        1
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("ok"), 1], [sym("ret"), sym("out")], [sym("ret"), [None]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Core SecretSlot header, allocator spinlock, per-slot seqlock write helpers, and lazy table allocator.
# local
def xa_air_rt_w1d_sslot_core():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_hdr",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline")],
            [sym("ret"), [sym("val->i64"), [sym("data"), "rt_d_sslot_hdr"]]]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_lock",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("wasm32"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]]],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let-mv"),
                                [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                [sym("cas"), sym("i64"), sym("lp"), 0, 0, 1],
                                [sym("if"), sym("ok"), [sym("break")]]
                            ],
                            [sym("spin-hint")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_unlock",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("wasm32"), [sym("ret")]],
                [
                    sym("portable"),
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]], 0, 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_slot_wlock",
            [[sym("sp"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("wasm32"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let"),
                            [[sym("s"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 112]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("s"), 1], 0],
                                [
                                    sym("let-mv"),
                                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                    [sym("cas"), sym("i64"), sym("sp"), 112, sym("s"), [sym("+"), sym("s"), 1]],
                                    [sym("if"), sym("ok"), [sym("ret"), sym("s")]]
                                ]
                            ]
                        ],
                        [sym("spin-hint")]
                    ],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_slot_wunlock",
            [[sym("sp"), sym("ptr")], [sym("s"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("wasm32"), [sym("ret")]],
                [sym("portable"), [sym("store-rel"), sym("i64"), sym("sp"), 112, [sym("+"), sym("s"), 2]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_table",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
                    [sym("tbl"), sym("i64"), [sym("load"), sym("i64"), sym("hdr"), 8]]
                ],
                [sym("if"), [sym("!="), sym("tbl"), 0], [sym("ret"), sym("tbl")]],
                [
                    sym("let"),
                    [[sym("m"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", 524288]]],
                    [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), 0]],
                    [sym("call"), "rt_pal_madvise", sym("m"), 524288, 16],
                    [sym("call"), "rt_pal_madvise", sym("m"), 524288, 18],
                    [sym("store"), sym("i64"), sym("hdr"), 16, 1],
                    [sym("store"), sym("i64"), sym("hdr"), 24, 0],
                    [sym("store-rel"), sym("i64"), sym("hdr"), 8, sym("m")],
                    [sym("ret"), sym("m")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_alloc_copy",
            [[sym("src"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_w1d_sslot_lock"],
            [
                sym("let*"),
                [
                    [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
                    [sym("tbl"), sym("i64"), [sym("call"), "rt_w1d_sslot_table"]],
                    [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("hdr"), 24]],
                    [sym("k"), sym("i64"), 0],
                    [sym("h"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("tbl"), 0],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), 4096],
                        [
                            sym("let*"),
                            [
                                [sym("idx"), sym("i64"), [sym("and"), [sym("+"), sym("cur"), sym("k")], 4095]],
                                [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7]]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0], 0],
                                [
                                    sym("let"),
                                    [[sym("seq"), sym("i64"), [sym("call"), "rt_w1d_sslot_slot_wlock", sym("sp")]]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0], 0],
                                        [
                                            sym("let"),
                                            [[sym("g"), sym("i64"), [sym("load"), sym("i64"), sym("hdr"), 16]]],
                                            [sym("store"), sym("i64"), sym("hdr"), 16, [sym("+"), sym("g"), 1]],
                                            [sym("store"), sym("i64"), sym("hdr"), 24, [sym("and"), [sym("+"), sym("idx"), 1], 4095]],
                                            [sym("store"), sym("i64"), sym("sp"), 8, sym("n")],
                                            [sym("memcpy"), [sym("ptr+"), sym("sp"), 16], [sym("i64->ptr"), sym("src")], sym("n")],
                                            [sym("store-rel"), sym("i64"), sym("sp"), 0, sym("g")],
                                            [sym("call-void"), "rt_w1d_sslot_slot_wunlock", sym("sp"), sym("seq")],
                                            [sym("set!"), sym("h"), [sym("or"), [sym("shl"), sym("g"), 12], sym("idx")]],
                                            [sym("set!"), sym("k"), 4096]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_w1d_sslot_slot_wunlock", sym("sp"), sym("seq")],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_w1d_sslot_unlock"],
                [sym("ret"), sym("h")]
            ]
        ]
    ]

# Lock-free seqlock SecretSlot readers (`rt_w1d_sslot_meta_len`, `rt_w1d_sslot_read`) with zero atomic writes.
# local
def xa_air_rt_w1d_sslot_read():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_meta_len",
            [[sym("h"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<="), sym("h"), 0], [sym("ret"), -1]],
            [
                sym("let"),
                [
                    [sym("idx"), sym("i64"), [sym("and"), sym("h"), 4095]],
                    [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym(">="), sym("idx"), 4096], [sym("<="), sym("gen"), 0]],
                    [sym("ret"), -1]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("tbl"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]], 8]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), -1]],
                    [
                        sym("let"),
                        [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7]]]]],
                        [
                            sym("impl"),
                            [
                                sym("wasm32"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                    [
                                        sym("let"),
                                        [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]]],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym(">="), sym("n"), 1], [sym("<="), sym("n"), 96]],
                                            [sym("ret"), sym("n")]
                                        ]
                                    ]
                                ],
                                [sym("ret"), -1]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                                        0
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                        [
                                            sym("let"),
                                            [[sym("ln"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]]],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym(">="), sym("ln"), 1], [sym("<="), sym("ln"), 96]],
                                                [sym("ret"), sym("ln")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("=="), 1, 1],
                                        [
                                            sym("let"),
                                            [[sym("s1"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 112]]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), sym("s1"), 1], 0],
                                                [sym("progn"), [sym("spin-hint")], [sym("continue")]]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("n"), sym("i64"), -1]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                                    [
                                                        sym("let"),
                                                        [[sym("ln"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]]],
                                                        [
                                                            sym("if"),
                                                            [sym("and"), [sym(">="), sym("ln"), 1], [sym("<="), sym("ln"), 96]],
                                                            [sym("set!"), sym("n"), sym("ln")]
                                                        ]
                                                    ]
                                                ],
                                                [sym("impl"), [sym("x86-64"), [sym("progn")]], [sym("portable"), [sym("fence")]]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 112], sym("s1")],
                                                    [sym("ret"), sym("n")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), -1]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_read",
            [[sym("h"), sym("i64")], [sym("dst"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<="), sym("h"), 0], [sym("ret"), -1]],
            [
                sym("let"),
                [
                    [sym("idx"), sym("i64"), [sym("and"), sym("h"), 4095]],
                    [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym(">="), sym("idx"), 4096], [sym("<="), sym("gen"), 0]],
                    [sym("ret"), -1]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("tbl"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]], 8]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), -1]],
                    [
                        sym("let"),
                        [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7]]]]],
                        [
                            sym("impl"),
                            [
                                sym("wasm32"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                    [
                                        sym("let"),
                                        [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]]],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym(">="), sym("n"), 1], [sym("<="), sym("n"), 96]],
                                            [
                                                sym("progn"),
                                                [sym("memcpy"), sym("dst"), [sym("ptr+"), sym("sp"), 16], sym("n")],
                                                [sym("ret"), sym("n")]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), -1]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                                        0
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                        [
                                            sym("let"),
                                            [[sym("ln"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]]],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym(">="), sym("ln"), 1], [sym("<="), sym("ln"), 96]],
                                                [
                                                    sym("progn"),
                                                    [sym("memcpy"), sym("dst"), [sym("ptr+"), sym("sp"), 16], sym("ln")],
                                                    [sym("ret"), sym("ln")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("=="), 1, 1],
                                        [
                                            sym("let"),
                                            [[sym("s1"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 112]]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), sym("s1"), 1], 0],
                                                [sym("progn"), [sym("spin-hint")], [sym("continue")]]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("n"), sym("i64"), -1]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                                    [
                                                        sym("let"),
                                                        [[sym("ln"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]]],
                                                        [
                                                            sym("if"),
                                                            [sym("and"), [sym(">="), sym("ln"), 1], [sym("<="), sym("ln"), 96]],
                                                            [
                                                                sym("progn"),
                                                                [sym("memcpy"), sym("dst"), [sym("ptr+"), sym("sp"), 16], sym("ln")],
                                                                [sym("set!"), sym("n"), sym("ln")]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [sym("impl"), [sym("x86-64"), [sym("progn")]], [sym("portable"), [sym("fence")]]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 112], sym("s1")],
                                                    [sym("ret"), sym("n")]
                                                ],
                                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("dst"), 96]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), -1]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_borrow",
            [[sym("h"), sym("i64")], [sym("want"), sym("i64")], [sym("kbuf"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<="), sym("h"), 0], [sym("ret"), 0]],
            [
                sym("let"),
                [
                    [
                        sym("tbl"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]], 8]
                    ],
                    [sym("mc"), sym("i64"), 0]
                ],
                [
                    sym("impl"),
                    [sym("wasm32"), [sym("progn")]],
                    [
                        sym("portable"),
                        [
                            sym("set!"),
                            sym("mc"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("mc"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("!="), sym("tbl"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("sp"),
                                        sym("ptr"),
                                        [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 4095], 7]]]
                                    ],
                                    [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym(">"), sym("gen"), 0],
                                        [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                        [sym("=="), [sym("load"), sym("i64"), sym("sp"), 8], sym("want")]
                                    ],
                                    [sym("ret"), [sym("+"), [sym("ptr->i64"), sym("sp")], 16]]
                                ]
                            ]
                        ],
                        [sym("ret"), 0]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("kbuf")], sym("want")],
                [sym("ret"), [sym("ptr->i64"), sym("kbuf")]]
            ],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
            [sym("ret"), 0]
        ]
    ]

# Raw-pointer HMAC helper for SecretSlot SHA-256/384/512 (isolated shard for Phase 0 function caps).
# local
def xa_air_rt_w1d_sslot_hmac_core():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_hmac_raw",
            [
                [sym("alg"), sym("i64")],
                [sym("kp"), sym("i64")],
                [sym("klen"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("mlen"), sym("i64")],
                [sym("op"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("alg"), 1],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_hmac_sha256_raw", sym("kp"), sym("klen"), sym("mp"), sym("mlen"), sym("op")],
                    [sym("ret"), 32]
                ]
            ],
            [
                sym("let"),
                [
                    [sym("olen"), sym("i64"), [sym("if"), [sym("=="), sym("alg"), 2], 48, 64]],
                    [sym("kblk"), sym("ptr"), [sym("alloca"), 128]],
                    [sym("ipad"), sym("ptr"), [sym("alloca"), 128]],
                    [sym("opad"), sym("ptr"), [sym("alloca"), 128]],
                    [sym("inner"), sym("ptr"), [sym("alloca"), 64]],
                    [sym("obuf"), sym("ptr"), [sym("alloca"), 192]],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("memset"), sym("kblk"), [sym("trunc"), sym("i8"), 0], 128],
                [
                    sym("if"),
                    [sym(">"), sym("klen"), 128],
                    [
                        sym("call-void"),
                        "rt_w1d_sha512_raw",
                        sym("kp"),
                        sym("klen"),
                        [sym("ptr->i64"), sym("kblk")],
                        sym("olen")
                    ],
                    [sym("memcpy"), sym("kblk"), [sym("i64->ptr"), sym("kp")], sym("klen")]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 128],
                    [
                        sym("let"),
                        [[sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("kblk"), sym("i")]]]],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("ipad"),
                            sym("i"),
                            [sym("trunc"), sym("i8"), [sym("xor"), sym("b"), 54]]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("opad"),
                            sym("i"),
                            [sym("trunc"), sym("i8"), [sym("xor"), sym("b"), 92]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("ilen"), sym("i64"), [sym("+"), 128, sym("mlen")]],
                        [
                            sym("ibuf"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("<="), sym("ilen"), 512],
                                [sym("ptr->i64"), [sym("alloca"), 512]],
                                [sym("call"), "rt_pal_mmap_anon", [sym("and"), [sym("+"), sym("ilen"), 4095], -4096]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("ibuf"), 0], [sym("u>"), sym("ibuf"), -4096]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kblk"), 128],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ipad"), 128],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("opad"), 128],
                            [sym("ret"), 0]
                        ]
                    ],
                    [sym("memcpy"), [sym("i64->ptr"), sym("ibuf")], sym("ipad"), 128],
                    [
                        sym("if"),
                        [sym(">"), sym("mlen"), 0],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("ibuf"), 128]],
                            [sym("i64->ptr"), sym("mp")],
                            sym("mlen")
                        ]
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_sha512_raw",
                        sym("ibuf"),
                        sym("ilen"),
                        [sym("ptr->i64"), sym("inner")],
                        sym("olen")
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_aead_zero_buf",
                        [sym("i64->ptr"), sym("ibuf")],
                        [sym("and"), [sym("+"), sym("ilen"), 7], -8]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("ilen"), 512],
                        [sym("call"), "rt_pal_munmap", sym("ibuf"), [sym("and"), [sym("+"), sym("ilen"), 4095], -4096]]
                    ]
                ],
                [sym("memcpy"), sym("obuf"), sym("opad"), 128],
                [sym("memcpy"), [sym("ptr+"), sym("obuf"), 128], sym("inner"), sym("olen")],
                [
                    sym("call-void"),
                    "rt_w1d_sha512_raw",
                    [sym("ptr->i64"), sym("obuf")],
                    [sym("+"), 128, sym("olen")],
                    sym("op"),
                    sym("olen")
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kblk"), 128],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ipad"), 128],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("opad"), 128],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("inner"), 64],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("obuf"), 192],
                [sym("ret"), sym("olen")]
            ]
        ]
    ]

# local
def xa_air_rt_w1d_sslot_builtins():
    return [
        [
            sym("routine"),
            "rt_b_secret_slot_from_bytes",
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
                    [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("n"), 1], [sym(">"), sym("n"), 96]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("h"),
                                sym("i64"),
                                [sym("call"), "rt_w1d_sslot_alloc_copy", [sym("+"), [sym("-"), sym("ws"), 2], 16], sym("n")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("h"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("h"), 3]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_from_ffi",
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
                    [sym("or"), [sym("<"), sym("n"), 1], [sym(">"), sym("n"), 96]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
                [
                    sym("let"),
                    [[sym("h"), sym("i64"), [sym("call"), "rt_w1d_sslot_alloc_copy", sym("p"), sym("n")]]],
                    [
                        sym("if"),
                        [sym("=="), sym("h"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("h"), 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_random",
            [[sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [
                sym("let"),
                [[sym("wn"), sym("i64"), [sym("val->i64"), sym("nv")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wn"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("n"), 1], [sym(">"), sym("n"), 96]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("buf"), sym("ptr"), [sym("alloca"), 96]], [sym("off"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("off"), sym("n")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("got"),
                                        sym("i64"),
                                        [
                                            sym("sys"),
                                            sym("getrandom"),
                                            [sym("+"), [sym("ptr->i64"), sym("buf")], sym("off")],
                                            [sym("-"), sym("n"), sym("off")],
                                            0
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("=="), sym("got"), -4], [sym("continue")]],
                                [
                                    sym("if"),
                                    [sym("<="), sym("got"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 96],
                                        [sym("call-void"), "rt_w1s_io_err"],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("got")]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("h"),
                                    sym("i64"),
                                    [sym("call"), "rt_w1d_sslot_alloc_copy", [sym("ptr->i64"), sym("buf")], sym("n")]
                                ]
                            ],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 96],
                            [
                                sym("if"),
                                [sym("=="), sym("h"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("h"), 3]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_len",
            [[sym("hv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wh"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("call"), "rt_w1d_sslot_meta_len", [sym("sar"), sym("wh"), 3]]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("n"), 1], [sym(">"), sym("n"), 96]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_live_p",
            [[sym("hv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wh"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym(">"), [sym("call"), "rt_w1d_sslot_meta_len", [sym("sar"), sym("wh"), 3]], 0],
                    [sym("ret"), [sym("true")]],
                    [sym("ret"), [None]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_slice",
            [[sym("hv"), sym("val")], [sym("offv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wh"), 7], 0],
                        [sym("or"), [sym("!="), [sym("and"), sym("wo"), 7], 0], [sym("!="), [sym("and"), sym("wn"), 7], 0]]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("off"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3]],
                        [sym("tmp"), sym("ptr"), [sym("alloca"), 96]],
                        [sym("sn"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("wh"), 3], sym("tmp")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("sn"), 1],
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [
                                    sym("or"),
                                    [sym("<"), sym("n"), 1],
                                    [
                                        sym("or"),
                                        [sym(">"), sym("off"), sym("sn")],
                                        [sym(">"), sym("n"), [sym("-"), sym("sn"), sym("off")]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tmp"), 96],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("nh"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_w1d_sslot_alloc_copy",
                                    [sym("+"), [sym("ptr->i64"), sym("tmp")], sym("off")],
                                    sym("n")
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tmp"), 96],
                        [
                            sym("if"),
                            [sym("=="), sym("nh"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("nh"), 3]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_concat",
            [[sym("h1v"), sym("val")], [sym("h2v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("w1"), sym("i64"), [sym("val->i64"), sym("h1v")]],
                    [sym("w2"), sym("i64"), [sym("val->i64"), sym("h2v")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("w1"), 7], 0], [sym("!="), [sym("and"), sym("w2"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("b1"), sym("ptr"), [sym("alloca"), 96]],
                        [sym("b2"), sym("ptr"), [sym("alloca"), 96]],
                        [sym("n1"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("w1"), 3], sym("b1")]],
                        [sym("n2"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("w2"), 3], sym("b2")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("n1"), 1],
                            [sym("or"), [sym("<"), sym("n2"), 1], [sym(">"), [sym("+"), sym("n1"), sym("n2")], 96]]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b1"), 96],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b2"), 96],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [sym("memcpy"), [sym("ptr+"), sym("b1"), sym("n1")], sym("b2"), sym("n2")],
                    [
                        sym("let"),
                        [
                            [
                                sym("nh"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_w1d_sslot_alloc_copy",
                                    [sym("ptr->i64"), sym("b1")],
                                    [sym("+"), sym("n1"), sym("n2")]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b1"), 96],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b2"), 96],
                        [
                            sym("if"),
                            [sym("=="), sym("nh"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("nh"), 3]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_wipe",
            [[sym("hv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wh"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3]],
                        [sym("idx"), sym("i64"), [sym("and"), sym("h"), 4095]],
                        [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12]],
                        [sym("wiped"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym(">"), sym("h"), 0], [sym("<"), sym("idx"), 4096], [sym(">"), sym("gen"), 0]],
                        [
                            sym("let*"),
                            [
                                [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
                                [sym("tbl"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 8]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("tbl"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7]]]],
                                        [sym("seq"), sym("i64"), [sym("call"), "rt_w1d_sslot_slot_wlock", sym("sp")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_w1d_aead_zero_buf", [sym("ptr+"), sym("sp"), 16], 96],
                                            [sym("store-rel"), sym("i64"), sym("sp"), 8, 0],
                                            [sym("store-rel"), sym("i64"), sym("sp"), 0, 0],
                                            [sym("fence")],
                                            [sym("set!"), sym("wiped"), 1]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_w1d_sslot_slot_wunlock", sym("sp"), sym("seq")]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("ctbl"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 32]],
                                    [sym("smask"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 40]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("ctbl"), 0], [sym("!="), sym("smask"), 0]],
                                    [
                                        sym("let"),
                                        [[sym("sh"), sym("i64"), 0]],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("sh"), 16],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), sym("smask"), [sym("shl"), 1, sym("sh")]], 0],
                                                [
                                                    sym("let"),
                                                    [
                                                        [sym("sbase"), sym("i64"), [sym("+"), sym("ctbl"), [sym("shl"), sym("sh"), 15]]],
                                                        [sym("k"), sym("i64"), 0]
                                                    ],
                                                    [
                                                        sym("while"),
                                                        [sym("<"), sym("k"), 16],
                                                        [
                                                            sym("let"),
                                                            [[sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sbase"), [sym("shl"), sym("k"), 11]]]]],
                                                            [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("ep")],
                                                            [
                                                                sym("if"),
                                                                [sym("=="), [sym("load"), sym("i64"), sym("ep"), 0], sym("h")],
                                                                [
                                                                    sym("progn"),
                                                                    [sym("store-rel"), sym("i64"), sym("ep"), 0, 0],
                                                                    [sym("store-rel"), sym("i64"), sym("ep"), 16, 0],
                                                                    [
                                                                        sym("if"),
                                                                        [sym("=="), [sym("load"), sym("i64"), sym("ep"), 32], 0],
                                                                        [sym("call-void"), "rt_w1d_sslot_ent_zero", sym("ep")]
                                                                    ]
                                                                ]
                                                            ],
                                                            [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("ep")]
                                                        ],
                                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("sh"), [sym("+"), sym("sh"), 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("wiped"), 1], [sym("ret"), [sym("true")]], [sym("ret"), [None]]]
                ]
            ]
        ]
    ]

# Per-entry lock/zero/shard helpers for the 16-shard MADV_DONTDUMP | MADV_WIPEONFORK AES-GCM/TLS1.3 cache.
# local
def xa_air_rt_w1d_sslot_gcm_sync():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_shard",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("wasm32"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("b"), sym("i64"), [sym("tc-load"), sym("base")]]],
                        [sym("ret"), [sym("and"), [sym("+"), [sym("shr"), sym("b"), 14], [sym("shr"), sym("b"), 18]], 15]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_mark_shard",
            [[sym("sh"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
                    [sym("bit"), sym("i64"), [sym("shl"), 1, sym("sh")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load-acq"), sym("i64"), sym("hdr"), 40], sym("bit")], 0],
                    [sym("ret")]
                ],
                [
                    sym("impl"),
                    [
                        sym("wasm32"),
                        [
                            sym("store"),
                            sym("i64"),
                            sym("hdr"),
                            40,
                            [sym("or"), [sym("load"), sym("i64"), sym("hdr"), 40], sym("bit")]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let"),
                                [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 40]]],
                                [sym("if"), [sym("!="), [sym("and"), sym("cur"), sym("bit")], 0], [sym("break")]],
                                [
                                    sym("let-mv"),
                                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                    [sym("cas"), sym("i64"), sym("hdr"), 40, sym("cur"), [sym("or"), sym("cur"), sym("bit")]],
                                    [sym("if"), sym("ok"), [sym("progn"), [sym("fence")], [sym("break")]]]
                                ]
                            ],
                            [sym("spin-hint")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_ent_lock",
            [[sym("e"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("wasm32"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                            0
                        ],
                        [sym("ret")]
                    ],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let-mv"),
                            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), sym("e"), 56, 0, 1],
                            [sym("if"), sym("ok"), [sym("break")]]
                        ],
                        [sym("spin-hint")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_ent_unlock",
            [[sym("e"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("wasm32"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                            0
                        ],
                        [sym("ret")]
                    ],
                    [sym("store-rel"), sym("i64"), sym("e"), 56, 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_ent_zero",
            [[sym("e"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("e"), 56],
            [sym("call-void"), "rt_w1d_aead_zero_buf", [sym("ptr+"), sym("e"), 64], 1984],
            [sym("fence")]
        ]
    ]

# Pre-expanded 16-shard MADV_DONTDUMP | MADV_WIPEONFORK AES-GCM cache table + release + exact byte-length wipe.
# local
def xa_air_rt_w1d_sslot_gcm_cache():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_gcm_has_cache",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("x86-64"), [sym("ret"), 1]],
                [sym("aarch64"), [sym("ret"), 1]],
                [sym("portable"), [sym("ret"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_zero_bytes",
            [[sym("p"), sym("ptr")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("n8"), sym("i64"), [sym("and"), sym("n"), -8]],
                    [sym("base"), sym("i64"), [sym("ptr->i64"), sym("p")]]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("n8"), 0],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("p"), sym("n8")]
                ],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), sym("n8")]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("n")],
                        [
                            sym("store-rel"),
                            sym("i8"),
                            [sym("i64->ptr"), [sym("+"), sym("base"), sym("i")]],
                            0,
                            [sym("trunc"), sym("i8"), 0]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("fence")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_gcm_table",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
                    [sym("ctbl"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 32]]
                ],
                [sym("if"), [sym("!="), sym("ctbl"), 0], [sym("ret"), sym("ctbl")]],
                [sym("call-void"), "rt_w1d_sslot_lock"],
                [
                    sym("let"),
                    [[sym("c2"), sym("i64"), [sym("load"), sym("i64"), sym("hdr"), 32]]],
                    [
                        sym("if"),
                        [sym("!="), sym("c2"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1d_sslot_unlock"], [sym("ret"), sym("c2")]]
                    ],
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", 524288]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                            [sym("progn"), [sym("call-void"), "rt_w1d_sslot_unlock"], [sym("ret"), 0]]
                        ],
                        [sym("call"), "rt_pal_madvise", sym("m"), 524288, 16],
                        [sym("call"), "rt_pal_madvise", sym("m"), 524288, 18],
                        [sym("store-rel"), sym("i64"), sym("hdr"), 32, sym("m")],
                        [sym("call-void"), "rt_w1d_sslot_unlock"],
                        [sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_gcm_release",
            [[sym("ep"), sym("i64")], [sym("mode"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("ep"), 0], [sym("ret")]],
            [
                sym("let"),
                [[sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]]],
                [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                [
                    sym("let"),
                    [[sym("u"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("e"), 32], 1]]],
                    [sym("store"), sym("i64"), sym("e"), 32, sym("u")],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), sym("e"), 0], 0],
                        [sym("if"), [sym("=="), sym("u"), 0], [sym("call-void"), "rt_w1d_sslot_ent_zero", sym("e")]],
                        [sym("if"), [sym("=="), sym("mode"), 1], [sym("store-rel"), sym("i64"), sym("e"), 16, 2]]
                    ]
                ],
                [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
            ]
        ]
    ]

# Sharded zero-global-lock AES-GCM cache acquisition (`rt_w1d_sslot_gcm_acquire`).
# local
def xa_air_rt_w1d_sslot_gcm_acq():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_gcm_acquire",
            [
                [sym("h"), sym("i64")],
                [sym("alg"), sym("i64")],
                [sym("fl"), sym("i64")],
                [sym("kbuf"), sym("ptr")],
                [sym("info"), sym("ptr")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("store"), sym("i64"), sym("info"), 0, 0],
            [sym("store"), sym("i64"), sym("info"), 8, 0],
            [sym("if"), [sym("<="), sym("h"), 0], [sym("ret"), -1]],
            [
                sym("let*"),
                [
                    [
                        sym("wantk"),
                        sym("i64"),
                        [sym("if"), [sym("or"), [sym("=="), sym("alg"), 1], [sym("=="), sym("alg"), 5]], 16, 32]
                    ],
                    [sym("idx"), sym("i64"), [sym("and"), sym("h"), 4095]],
                    [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12]],
                    [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
                    [sym("tbl"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 8]],
                    [sym("hasc"), sym("i64"), 0]
                ],
                [
                    sym("impl"),
                    [sym("x86-64"), [sym("set!"), sym("hasc"), 1]],
                    [sym("aarch64"), [sym("if"), [sym("!="), sym("alg"), 5], [sym("set!"), sym("hasc"), 1]]],
                    [sym("portable"), [sym("set!"), sym("hasc"), 0]]
                ],
                [sym("if"), [sym("or"), [sym("<="), sym("gen"), 0], [sym("=="), sym("tbl"), 0]], [sym("ret"), -1]],
                [
                    sym("let"),
                    [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7]]]]],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("hasc"), 0], [sym("!="), [sym("and"), sym("fl"), 2], 0]],
                        [
                            sym("let*"),
                            [
                                [sym("c0"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 32]],
                                [
                                    sym("ctbl"),
                                    sym("i64"),
                                    [sym("if"), [sym("!="), sym("c0"), 0], sym("c0"), [sym("call"), "rt_w1d_sslot_gcm_table"]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("ctbl"), 0],
                                [
                                    sym("let"),
                                    [[sym("sh"), sym("i64"), 0], [sym("st_p"), sym("i64"), 1], [sym("k"), sym("i64"), 0]],
                                    [
                                        sym("impl"),
                                        [sym("wasm32"), [sym("progn")]],
                                        [
                                            sym("portable"),
                                            [
                                                sym("let"),
                                                [[sym("b"), sym("i64"), [sym("tc-load"), sym("base")]]],
                                                [
                                                    sym("set!"),
                                                    sym("sh"),
                                                    [sym("and"), [sym("+"), [sym("shr"), sym("b"), 14], [sym("shr"), sym("b"), 18]], 15]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("!="),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                                                    0
                                                ],
                                                [sym("set!"), sym("st_p"), 0]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("sbase"), sym("i64"), [sym("+"), sym("ctbl"), [sym("shl"), sym("sh"), 15]]]],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), 4],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("ep"),
                                                        sym("i64"),
                                                        [
                                                            sym("+"),
                                                            sym("sbase"),
                                                            [sym("shl"), [sym("and"), [sym("+"), [sym("+"), sym("h"), sym("alg")], sym("k")], 15], 11]
                                                        ]
                                                    ],
                                                    [sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("and"),
                                                        [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 0], sym("h")],
                                                        [
                                                            sym("and"),
                                                            [sym("=="), [sym("load"), sym("i64"), sym("e"), 8], sym("alg")],
                                                            [
                                                                sym("and"),
                                                                [sym("=="), [sym("load"), sym("i64"), sym("e"), 24], sym("fl")],
                                                                [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 16], 2]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), sym("st_p"), 0],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                                            [
                                                                sym("progn"),
                                                                [sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                                [sym("store"), sym("i64"), sym("info"), 8, 2],
                                                                [sym("ret"), sym("wantk")]
                                                            ],
                                                            [sym("ret"), -1]
                                                        ],
                                                        [
                                                            sym("progn"),
                                                            [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                                                            [
                                                                sym("if"),
                                                                [
                                                                    sym("and"),
                                                                    [sym("=="), [sym("load"), sym("i64"), sym("e"), 0], sym("h")],
                                                                    [
                                                                        sym("and"),
                                                                        [sym("=="), [sym("load"), sym("i64"), sym("e"), 8], sym("alg")],
                                                                        [
                                                                            sym("and"),
                                                                            [sym("=="), [sym("load"), sym("i64"), sym("e"), 24], sym("fl")],
                                                                            [sym("=="), [sym("load"), sym("i64"), sym("e"), 16], 2]
                                                                        ]
                                                                    ]
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0], sym("gen")],
                                                                    [
                                                                        sym("progn"),
                                                                        [sym("store"), sym("i64"), sym("e"), 32, [sym("+"), [sym("load"), sym("i64"), sym("e"), 32], 1]],
                                                                        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        [sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                                        [sym("store"), sym("i64"), sym("info"), 8, 2],
                                                                        [sym("ret"), sym("wantk")]
                                                                    ],
                                                                    [sym("progn"), [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")], [sym("ret"), -1]]
                                                                ]
                                                            ],
                                                            [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("call"), "rt_w1d_sslot_meta_len", sym("h")], sym("wantk")],
                                            [sym("ret"), -1]
                                        ],
                                        [sym("call-void"), "rt_w1d_sslot_mark_shard", sym("sh")],
                                        [sym("set!"), sym("k"), 0],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), 4],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("ep"),
                                                        sym("i64"),
                                                        [
                                                            sym("+"),
                                                            sym("sbase"),
                                                            [sym("shl"), [sym("and"), [sym("+"), [sym("+"), sym("h"), sym("alg")], sym("k")], 15], 11]
                                                        ]
                                                    ],
                                                    [sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 32], 0],
                                                    [
                                                        sym("progn"),
                                                        [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), [sym("load"), sym("i64"), sym("e"), 32], 0],
                                                            [
                                                                sym("let"),
                                                                [[sym("got"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("kbuf")]]],
                                                                [
                                                                    sym("if"),
                                                                    [
                                                                        sym("and"),
                                                                        [sym("=="), sym("got"), sym("wantk")],
                                                                        [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0], sym("gen")]
                                                                    ],
                                                                    [
                                                                        sym("progn"),
                                                                        [
                                                                            sym("if"),
                                                                            [sym("!="), [sym("load"), sym("i64"), sym("e"), 16], 0],
                                                                            [sym("call-void"), "rt_w1d_sslot_ent_zero", sym("e")]
                                                                        ],
                                                                        [sym("store"), sym("i64"), sym("e"), 8, sym("alg")],
                                                                        [sym("store"), sym("i64"), sym("e"), 24, sym("fl")],
                                                                        [sym("store"), sym("i64"), sym("e"), 32, 1],
                                                                        [sym("store-rel"), sym("i64"), sym("e"), 16, 1],
                                                                        [sym("store-rel"), sym("i64"), sym("e"), 0, sym("h")],
                                                                        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        [sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                                        [sym("store"), sym("i64"), sym("info"), 8, 1],
                                                                        [sym("ret"), sym("wantk")]
                                                                    ],
                                                                    [
                                                                        sym("progn"),
                                                                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                                                                        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        [sym("ret"), -1]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("got"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("kbuf")]]],
                        [
                            sym("if"),
                            [sym("=="), sym("got"), sym("wantk")],
                            [sym("ret"), sym("wantk")],
                            [sym("progn"), [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96], [sym("ret"), -1]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Shared zero-GC AEAD executor for SecretSlot (algs 1..4) and both str-returning and FBIP u8-vec-into entrypoints.
# local
def xa_air_rt_w1d_sslot_aead():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_aead_exec",
            [
                [sym("alg"), sym("i64")],
                [sym("h"), sym("i64")],
                [sym("np"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("alen"), sym("i64")],
                [sym("ip"), sym("i64")],
                [sym("plen"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("tagp"), sym("i64")],
                [sym("isdec"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline")],
            [
                sym("let"),
                [[sym("kbuf"), sym("ptr"), [sym("alloca"), 96]]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("alg"), 1], [sym("=="), sym("alg"), 2]],
                    [
                        sym("let*"),
                        [
                            [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]],
                            [sym("info"), sym("ptr"), [sym("alloca"), 16]],
                            [
                                sym("klen"),
                                sym("i64"),
                                [sym("call"), "rt_w1d_sslot_gcm_acquire", sym("h"), sym("alg"), sym("fl"), sym("kbuf"), sym("info")]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("klen"), 0], [sym("ret"), -1]],
                        [
                            sym("let*"),
                            [
                                [sym("cep"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0]],
                                [sym("cmode"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 8]],
                                [sym("ctx"), sym("ptr"), [sym("alloca"), 112]]
                            ],
                            [sym("store"), sym("i64"), sym("ctx"), 0, [sym("ptr->i64"), sym("kbuf")]],
                            [sym("store"), sym("i64"), sym("ctx"), 8, sym("np")],
                            [sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
                            [sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                            [sym("store"), sym("i64"), sym("ctx"), 32, sym("ip")],
                            [sym("store"), sym("i64"), sym("ctx"), 40, sym("plen")],
                            [sym("store"), sym("i64"), sym("ctx"), 48, sym("op")],
                            [sym("store"), sym("i64"), sym("ctx"), 56, sym("tagp")],
                            [sym("store"), sym("i64"), sym("ctx"), 64, sym("isdec")],
                            [sym("store"), sym("i64"), sym("ctx"), 72, sym("fl")],
                            [sym("store"), sym("i64"), sym("ctx"), 80, 12],
                            [sym("store"), sym("i64"), sym("ctx"), 88, sym("cep")],
                            [sym("store"), sym("i64"), sym("ctx"), 96, sym("cmode")],
                            [sym("store"), sym("i64"), sym("ctx"), 104, 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ok"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("fl"), 2], 0],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("alg"), 1],
                                                [sym("call"), "rt_aead_aes128_gcm_hw", [sym("ptr->i64"), sym("ctx")]],
                                                [sym("call"), "rt_aead_aes256_gcm_hw", [sym("ptr->i64"), sym("ctx")]]
                                            ],
                                            [sym("call"), "rt_w1d_aes_gcm_sw", sym("ctx"), [sym("if"), [sym("=="), sym("alg"), 1], 10, 14]]
                                        ]
                                    ],
                                    [sym("mc"), sym("i64"), 0]
                                ],
                                [
                                    sym("impl"),
                                    [sym("wasm32"), [sym("progn")]],
                                    [
                                        sym("portable"),
                                        [
                                            sym("set!"),
                                            sym("mc"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("cep"), 0],
                                        [sym("or"), [sym("!="), sym("cmode"), 2], [sym("!="), sym("mc"), 0]]
                                    ],
                                    [sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("cmode"), 2],
                                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 32]
                                ],
                                [sym("ret"), sym("ok")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("kp"), sym("i64"), [sym("call"), "rt_w1d_sslot_borrow", sym("h"), 32, sym("kbuf")]],
                        [sym("ok"), sym("i64"), 0]
                    ],
                    [sym("if"), [sym("=="), sym("kp"), 0], [sym("ret"), -1]],
                    [
                        sym("if"),
                        [sym("=="), sym("alg"), 3],
                        [
                            sym("let"),
                            [[sym("otk"), sym("ptr"), [sym("alloca"), 64]], [sym("tried"), sym("i64"), 0]],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1d_aead_hw_flags"], 68], 0],
                                [
                                    sym("let"),
                                    [[sym("ctx"), sym("ptr"), [sym("alloca"), 88]]],
                                    [sym("call-void"), "rt_w1d_cc_ctx_init", sym("ctx"), sym("kp"), sym("np"), sym("ap"), sym("alen")],
                                    [
                                        sym("set!"),
                                        sym("ok"),
                                        [sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("ip"), sym("plen"), sym("op"), sym("isdec")]
                                    ],
                                    [sym("set!"), sym("tried"), 1]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tried"), 0],
                                [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tried"), 0],
                                [
                                    sym("if"),
                                    [sym("=="), sym("isdec"), 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym(">"), sym("plen"), 0],
                                            [
                                                sym("call-void"),
                                                "rt_w1d_chacha20_xor_sw",
                                                sym("kp"),
                                                sym("np"),
                                                1,
                                                sym("ip"),
                                                sym("plen"),
                                                sym("op")
                                            ]
                                        ],
                                        [
                                            sym("call-void"),
                                            "rt_w1d_poly1305_aead",
                                            sym("otk"),
                                            sym("ap"),
                                            sym("alen"),
                                            sym("op"),
                                            sym("plen"),
                                            sym("tagp")
                                        ],
                                        [sym("set!"), sym("ok"), 1]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("tag"), sym("ptr"), [sym("alloca"), 16]]],
                                        [
                                            sym("call-void"),
                                            "rt_w1d_poly1305_aead",
                                            sym("otk"),
                                            sym("ap"),
                                            sym("alen"),
                                            sym("ip"),
                                            sym("plen"),
                                            [sym("ptr->i64"), sym("tag")]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("call"), "rt_w1d_aead_tag_eq", [sym("ptr->i64"), sym("tag")], sym("tagp")], 1],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("if"),
                                                    [sym(">"), sym("plen"), 0],
                                                    [
                                                        sym("call-void"),
                                                        "rt_w1d_chacha20_xor_sw",
                                                        sym("kp"),
                                                        sym("np"),
                                                        1,
                                                        sym("ip"),
                                                        sym("plen"),
                                                        sym("op")
                                                    ]
                                                ],
                                                [sym("set!"), sym("ok"), 1]
                                            ]
                                        ],
                                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tried"), 0],
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("ok"),
                            [
                                sym("call"),
                                "rt_w1d_aes256_gcm_siv_run",
                                sym("kp"),
                                sym("np"),
                                sym("ap"),
                                sym("alen"),
                                sym("ip"),
                                sym("plen"),
                                sym("op"),
                                sym("tagp"),
                                sym("isdec")
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("kp"), [sym("ptr->i64"), sym("kbuf")]],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 32]
                    ],
                    [sym("ret"), sym("ok")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_aead_seal",
            [
                [sym("algv"), sym("val")],
                [sym("hv"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("pt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wa0"), sym("i64"), [sym("val->i64"), sym("algv")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pt")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wa0"), 7], 0], [sym("!="), [sym("and"), sym("wh"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wn"), 7], 2],
                        [sym("or"), [sym("!="), [sym("and"), sym("wa"), 7], 2], [sym("!="), [sym("and"), sym("wp"), 7], 2]]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("alg"), sym("i64"), [sym("sar"), sym("wa0"), 3]],
                        [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("alg"), 1], [sym(">"), sym("alg"), 4]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2]], 8], 12],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("alen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2]], 8]],
                            [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 2]], 8]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym(">"), sym("plen"), 68719476704], [sym(">"), sym("alen"), 68719476736]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                [sym("+"), 1, [sym("shr"), [sym("+"), sym("alen"), sym("plen")], 4]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("plen"), 16]]],
                                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1d_sslot_aead_exec",
                                        sym("alg"),
                                        sym("h"),
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2], 16],
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2], 16],
                                        sym("alen"),
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("pt")], 2], 16],
                                        sym("plen"),
                                        sym("op"),
                                        [sym("+"), sym("op"), sym("plen")],
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("rc"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_aead_open",
            [
                [sym("algv"), sym("val")],
                [sym("hv"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("ct"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wa0"), sym("i64"), [sym("val->i64"), sym("algv")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("ct")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wa0"), 7], 0], [sym("!="), [sym("and"), sym("wh"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wn"), 7], 2],
                        [sym("or"), [sym("!="), [sym("and"), sym("wa"), 7], 2], [sym("!="), [sym("and"), sym("wc"), 7], 2]]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("alg"), sym("i64"), [sym("sar"), sym("wa0"), 3]],
                        [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("alg"), 1], [sym(">"), sym("alg"), 4]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2]], 8], 12],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("alen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2]], 8]],
                            [
                                sym("clen0"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2]], 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("clen0"), 16],
                                [sym(">"), sym("alen"), 68719476736],
                                [sym(">"), [sym("-"), sym("clen0"), 16], 68719476704]
                            ],
                            [sym("ret"), [None]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                [sym("+"), 1, [sym("shr"), [sym("+"), sym("alen"), [sym("-"), sym("clen0"), 16]], 4]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("clen"), sym("i64"), [sym("-"), sym("clen0"), 16]],
                                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("clen")]],
                                [sym("cp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("ct")], 2], 16]],
                                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1d_sslot_aead_exec",
                                        sym("alg"),
                                        sym("h"),
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2], 16],
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2], 16],
                                        sym("alen"),
                                        sym("cp"),
                                        sym("clen"),
                                        sym("op"),
                                        [sym("+"), sym("cp"), sym("clen")],
                                        1
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("rc"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("rc"), 1], [sym("ret"), sym("out")], [sym("ret"), [None]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Pure FBIP `!u8-vec` in-place AEAD builtins (`secret-slot-aead-seal-into` and `secret-slot-aead-open-into`).
# local
def xa_air_rt_w1d_sslot_aead_into():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_aead_into",
            [
                [sym("affine"), sym("i64")],
                [sym("isdec"), sym("i64")],
                [sym("dst"), sym("val")],
                [sym("algv"), sym("val")],
                [sym("hv"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("src"), sym("val")],
                [sym("slenv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                    [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]],
                    [sym("wa0"), sym("i64"), [sym("val->i64"), sym("algv")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
                    [sym("wsl"), sym("i64"), [sym("val->i64"), sym("slenv")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5], 248], 248],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), [sym("or"), sym("wa0"), sym("wh")], sym("wsl")], 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wn"), 7], 2], [sym("!="), [sym("and"), sym("wa"), 7], 2]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("alg"), sym("i64"), [sym("sar"), sym("wa0"), 3]],
                        [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3]],
                        [sym("slen"), sym("i64"), [sym("sar"), sym("wsl"), 3]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                        [sym("srclen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3]],
                        [sym("alen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("alg"), 1], [sym(">"), sym("alg"), 4]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2]], 8], 12],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("slen"), 0], [sym(">"), sym("slen"), sym("srclen")]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("isdec"), 1], [sym("<"), sym("slen"), 16]],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("plen"),
                                sym("i64"),
                                [sym("if"), [sym("=="), sym("isdec"), 0], sym("slen"), [sym("-"), sym("slen"), 16]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym(">"), sym("plen"), 68719476704], [sym(">"), sym("alen"), 68719476736]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("isdec"), 0],
                            [
                                sym("if"),
                                [sym(">"), [sym("+"), sym("plen"), 16], sym("dlen")],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [sym("if"), [sym(">"), sym("plen"), sym("dlen")], [sym("tailcall"), "rt_prim_oob_val"]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                                [sym("reuse"), sym("i64"), 0],
                                [sym("obj"), sym("i64"), 0],
                                [sym("dobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [
                                        sym("or"),
                                        [
                                            sym("and"),
                                            [sym("=="), [sym("tc-load"), sym("arena-base")], 0],
                                            [
                                                sym("and"),
                                                [sym("u>="), sym("dobj"), [sym("tc-load"), sym("nursery-start")]],
                                                [sym("u<"), sym("dobj"), [sym("tc-load"), sym("nursery-end")]]
                                            ]
                                        ],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", sym("dobj")], 1]
                                    ]
                                ],
                                [sym("set!"), sym("reuse"), 1]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("sb"), 2],
                                [
                                    sym("call-void"),
                                    "rt_w1d_sb_charge",
                                    [
                                        sym("+"),
                                        [sym("+"), 1, [sym("shr"), [sym("+"), sym("alen"), sym("plen")], 4]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("reuse"), 0],
                                            [sym("shr"), [sym("and"), [sym("+"), sym("dlen"), 23], -8], 6],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("reuse"), 1],
                                [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("dst")], 5]],
                                [
                                    sym("let"),
                                    [[sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("dlen"), 23], -8]]],
                                    [sym("set!"), sym("obj"), [sym("call"), "rt_alloc", sym("total")]],
                                    [
                                        sym("let"),
                                        [[sym("dsrc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5]]],
                                        [
                                            sym("memcpy"),
                                            [sym("i64->ptr"), [sym("+"), sym("obj"), 8]],
                                            [sym("i64->ptr"), [sym("+"), sym("dsrc"), 8]],
                                            [sym("-"), sym("total"), 8]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("obj")],
                                            0,
                                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dsrc")], 0], -5]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("obj"), 5]]],
                                    [sym("ip"), sym("i64"), [sym("+"), [sym("val->i64"), sym("src")], 11]],
                                    [sym("op"), sym("i64"), [sym("+"), [sym("val->i64"), sym("res")], 11]],
                                    [
                                        sym("tagp"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("isdec"), 0],
                                            [sym("+"), sym("op"), sym("plen")],
                                            [sym("+"), sym("ip"), sym("plen")]
                                        ]
                                    ],
                                    [
                                        sym("rc"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_w1d_sslot_aead_exec",
                                            sym("alg"),
                                            sym("h"),
                                            [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2], 16],
                                            [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2], 16],
                                            sym("alen"),
                                            sym("ip"),
                                            sym("plen"),
                                            sym("op"),
                                            sym("tagp"),
                                            sym("isdec")
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("rc"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [sym("if"), [sym("=="), sym("isdec"), 0], [sym("ret"), sym("res")]],
                                [sym("if"), [sym("=="), sym("rc"), 1], [sym("ret"), sym("res")]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym(">"), sym("plen"), 0], [sym("!="), sym("alg"), 3]],
                                    [sym("call-void"), "rt_w1d_sslot_zero_bytes", [sym("i64->ptr"), sym("op")], sym("plen")]
                                ],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_aead_seal_into",
            [
                [sym("dst"), sym("val")],
                [sym("alg"), sym("val")],
                [sym("h"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("src"), sym("val")],
                [sym("slen"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_sslot_aead_into",
                0,
                0,
                sym("dst"),
                sym("alg"),
                sym("h"),
                sym("nonce"),
                sym("aad"),
                sym("src"),
                sym("slen")
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_secret_slot_aead_seal_into",
            [
                [sym("dst"), sym("val")],
                [sym("alg"), sym("val")],
                [sym("h"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("src"), sym("val")],
                [sym("slen"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_sslot_aead_into",
                1,
                0,
                sym("dst"),
                sym("alg"),
                sym("h"),
                sym("nonce"),
                sym("aad"),
                sym("src"),
                sym("slen")
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_aead_open_into",
            [
                [sym("dst"), sym("val")],
                [sym("alg"), sym("val")],
                [sym("h"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("src"), sym("val")],
                [sym("slen"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_sslot_aead_into",
                0,
                1,
                sym("dst"),
                sym("alg"),
                sym("h"),
                sym("nonce"),
                sym("aad"),
                sym("src"),
                sym("slen")
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_secret_slot_aead_open_into",
            [
                [sym("dst"), sym("val")],
                [sym("alg"), sym("val")],
                [sym("h"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("src"), sym("val")],
                [sym("slen"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_sslot_aead_into",
                1,
                1,
                sym("dst"),
                sym("alg"),
                sym("h"),
                sym("nonce"),
                sym("aad"),
                sym("src"),
                sym("slen")
            ]
        ]
    ]

# Cached RFC 8446 TLS 1.3 record key derivation and MADV_DONTDUMP cache acquisition helpers.
# local
def xa_air_rt_w1d_sslot_tls13_core():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_tls13_kdf",
            [
                [sym("halg"), sym("i64")],
                [sym("sec"), sym("ptr")],
                [sym("hl"), sym("i64")],
                [sym("kl"), sym("i64")],
                [sym("kout"), sym("ptr")],
                [sym("ivout"), sym("ptr")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("mbuf"), sym("ptr"), [sym("alloca"), 16]], [sym("obuf"), sym("ptr"), [sym("alloca"), 64]]],
                [sym("store"), sym("i8"), sym("mbuf"), 0, [sym("trunc"), sym("i8"), 0]],
                [sym("store"), sym("i8"), sym("mbuf"), 1, [sym("trunc"), sym("i8"), sym("kl")]],
                [sym("store"), sym("i8"), sym("mbuf"), 2, [sym("trunc"), sym("i8"), 9]],
                [sym("store"), sym("i8"), sym("mbuf"), 3, [sym("trunc"), sym("i8"), 116]],
                [sym("store"), sym("i8"), sym("mbuf"), 4, [sym("trunc"), sym("i8"), 108]],
                [sym("store"), sym("i8"), sym("mbuf"), 5, [sym("trunc"), sym("i8"), 115]],
                [sym("store"), sym("i8"), sym("mbuf"), 6, [sym("trunc"), sym("i8"), 49]],
                [sym("store"), sym("i8"), sym("mbuf"), 7, [sym("trunc"), sym("i8"), 51]],
                [sym("store"), sym("i8"), sym("mbuf"), 8, [sym("trunc"), sym("i8"), 32]],
                [sym("store"), sym("i8"), sym("mbuf"), 9, [sym("trunc"), sym("i8"), 107]],
                [sym("store"), sym("i8"), sym("mbuf"), 10, [sym("trunc"), sym("i8"), 101]],
                [sym("store"), sym("i8"), sym("mbuf"), 11, [sym("trunc"), sym("i8"), 121]],
                [sym("store"), sym("i8"), sym("mbuf"), 12, [sym("trunc"), sym("i8"), 0]],
                [sym("store"), sym("i8"), sym("mbuf"), 13, [sym("trunc"), sym("i8"), 1]],
                [
                    sym("call"),
                    "rt_w1d_sslot_hmac_raw",
                    sym("halg"),
                    [sym("ptr->i64"), sym("sec")],
                    sym("hl"),
                    [sym("ptr->i64"), sym("mbuf")],
                    14,
                    [sym("ptr->i64"), sym("obuf")]
                ],
                [sym("memcpy"), sym("kout"), sym("obuf"), sym("kl")],
                [sym("store"), sym("i8"), sym("mbuf"), 1, [sym("trunc"), sym("i8"), 12]],
                [sym("store"), sym("i8"), sym("mbuf"), 2, [sym("trunc"), sym("i8"), 8]],
                [sym("store"), sym("i8"), sym("mbuf"), 9, [sym("trunc"), sym("i8"), 105]],
                [sym("store"), sym("i8"), sym("mbuf"), 10, [sym("trunc"), sym("i8"), 118]],
                [sym("store"), sym("i8"), sym("mbuf"), 11, [sym("trunc"), sym("i8"), 0]],
                [sym("store"), sym("i8"), sym("mbuf"), 12, [sym("trunc"), sym("i8"), 1]],
                [
                    sym("call"),
                    "rt_w1d_sslot_hmac_raw",
                    sym("halg"),
                    [sym("ptr->i64"), sym("sec")],
                    sym("hl"),
                    [sym("ptr->i64"), sym("mbuf")],
                    13,
                    [sym("ptr->i64"), sym("obuf")]
                ],
                [sym("memcpy"), sym("ivout"), sym("obuf"), 12],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("mbuf"), 16],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("obuf"), 64]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_tls13_acquire",
            [
                [sym("h"), sym("i64")],
                [sym("suite"), sym("i64")],
                [sym("dir"), sym("i64")],
                [sym("fl"), sym("i64")],
                [sym("sbuf"), sym("ptr")],
                [sym("ivout"), sym("ptr")],
                [sym("kbuf"), sym("ptr")],
                [sym("info"), sym("ptr")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("store"), sym("i64"), sym("info"), 0, 0],
            [sym("store"), sym("i64"), sym("info"), 8, 0],
            [
                sym("let*"),
                [
                    [sym("hl"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 2], 48, 32]],
                    [sym("wantp"), sym("i64"), [sym("shl"), sym("hl"), 1]],
                    [sym("kl"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 1], 16, 32]],
                    [sym("calg"), sym("i64"), [sym("+"), [sym("if"), [sym("=="), sym("dir"), 0], 10, 20], sym("suite")]],
                    [sym("soff"), sym("i64"), [sym("if"), [sym("=="), sym("dir"), 0], 0, sym("hl")]],
                    [
                        sym("gcm_hw"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("or"), [sym("=="), sym("suite"), 1], [sym("=="), sym("suite"), 2]],
                                [
                                    sym("and"),
                                    [sym("!="), [sym("call"), "rt_w1d_sslot_gcm_has_cache"], 0],
                                    [sym("!="), [sym("and"), sym("fl"), 2], 0]
                                ]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_w1d_sslot_meta_len", sym("h")], sym("wantp")],
                    [sym("ret"), -1]
                ],
                [
                    sym("let*"),
                    [
                        [sym("idx"), sym("i64"), [sym("and"), sym("h"), 4095]],
                        [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12]],
                        [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
                        [sym("tbl"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 8]]
                    ],
                    [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), -1]],
                    [
                        sym("let"),
                        [
                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7]]]],
                            [sym("ctbl"), sym("i64"), [sym("call"), "rt_w1d_sslot_gcm_table"]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("ctbl"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("sh"), sym("i64"), [sym("call"), "rt_w1d_sslot_shard"]],
                                    [sym("sbase"), sym("i64"), [sym("+"), sym("ctbl"), [sym("shl"), sym("sh"), 15]]],
                                    [sym("k"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), 4],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("ep"),
                                                sym("i64"),
                                                [sym("+"), sym("sbase"), [sym("shl"), [sym("and"), [sym("+"), sym("h"), sym("k")], 15], 11]]
                                            ],
                                            [sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 0], sym("h")],
                                                [
                                                    sym("and"),
                                                    [sym("=="), [sym("load"), sym("i64"), sym("e"), 8], sym("calg")],
                                                    [
                                                        sym("and"),
                                                        [sym("=="), [sym("load"), sym("i64"), sym("e"), 24], sym("fl")],
                                                        [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 16], 2]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("and"),
                                                        [sym("=="), [sym("load"), sym("i64"), sym("e"), 0], sym("h")],
                                                        [
                                                            sym("and"),
                                                            [sym("=="), [sym("load"), sym("i64"), sym("e"), 8], sym("calg")],
                                                            [
                                                                sym("and"),
                                                                [sym("=="), [sym("load"), sym("i64"), sym("e"), 24], sym("fl")],
                                                                [sym("=="), [sym("load"), sym("i64"), sym("e"), 16], 2]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0], sym("gen")],
                                                        [
                                                            sym("progn"),
                                                            [sym("store"), sym("i64"), sym("e"), 32, [sym("+"), [sym("load"), sym("i64"), sym("e"), 32], 1]],
                                                            [sym("memcpy"), sym("ivout"), [sym("ptr+"), sym("e"), 40], 12],
                                                            [
                                                                sym("if"),
                                                                [sym("=="), sym("gcm_hw"), 0],
                                                                [sym("memcpy"), sym("kbuf"), [sym("ptr+"), sym("e"), 64], sym("kl")]
                                                            ],
                                                            [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                            [sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                            [sym("store"), sym("i64"), sym("info"), 8, 2],
                                                            [sym("ret"), sym("hl")]
                                                        ],
                                                        [sym("progn"), [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")], [sym("ret"), -1]]
                                                    ]
                                                ],
                                                [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ],
                                [sym("call-void"), "rt_w1d_sslot_mark_shard", sym("sh")],
                                [
                                    sym("let"),
                                    [[sym("pass"), sym("i64"), 0], [sym("full"), sym("ptr"), [sym("alloca"), 96]]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("pass"), 2],
                                        [sym("set!"), sym("k"), 0],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), 4],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("ep"),
                                                        sym("i64"),
                                                        [sym("+"), sym("sbase"), [sym("shl"), [sym("and"), [sym("+"), sym("h"), sym("k")], 15], 11]]
                                                    ],
                                                    [sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]],
                                                    [sym("eh0"), sym("i64"), [sym("load-acq"), sym("i64"), sym("e"), 0]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("and"),
                                                        [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 32], 0],
                                                        [
                                                            sym("or"),
                                                            [sym("!="), sym("pass"), 0],
                                                            [sym("or"), [sym("=="), sym("eh0"), 0], [sym("!="), sym("eh0"), sym("h")]]
                                                        ]
                                                    ],
                                                    [
                                                        sym("progn"),
                                                        [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), [sym("load"), sym("i64"), sym("e"), 32], 0],
                                                            [
                                                                sym("let"),
                                                                [[sym("got"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("full")]]],
                                                                [
                                                                    sym("if"),
                                                                    [
                                                                        sym("and"),
                                                                        [sym("=="), sym("got"), sym("wantp")],
                                                                        [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0], sym("gen")]
                                                                    ],
                                                                    [
                                                                        sym("progn"),
                                                                        [
                                                                            sym("if"),
                                                                            [sym("!="), [sym("load"), sym("i64"), sym("e"), 16], 0],
                                                                            [sym("call-void"), "rt_w1d_sslot_ent_zero", sym("e")]
                                                                        ],
                                                                        [sym("store"), sym("i64"), sym("e"), 8, sym("calg")],
                                                                        [sym("store"), sym("i64"), sym("e"), 24, sym("fl")],
                                                                        [sym("store"), sym("i64"), sym("e"), 32, 1],
                                                                        [sym("store-rel"), sym("i64"), sym("e"), 16, 1],
                                                                        [sym("store-rel"), sym("i64"), sym("e"), 0, sym("h")],
                                                                        [sym("memcpy"), sym("sbuf"), [sym("ptr+"), sym("full"), sym("soff")], sym("hl")],
                                                                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("full"), 96],
                                                                        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        [sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                                        [sym("store"), sym("i64"), sym("info"), 8, 1],
                                                                        [sym("ret"), sym("hl")]
                                                                    ],
                                                                    [
                                                                        sym("progn"),
                                                                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("full"), 96],
                                                                        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        [sym("ret"), -1]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ],
                                        [sym("set!"), sym("pass"), [sym("+"), sym("pass"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("full"), sym("ptr"), [sym("alloca"), 96]],
                                [sym("got"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("full")]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("got"), sym("wantp")],
                                [
                                    sym("progn"),
                                    [sym("memcpy"), sym("sbuf"), [sym("ptr+"), sym("full"), sym("soff")], sym("hl")],
                                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("full"), 96],
                                    [sym("ret"), sym("hl")]
                                ],
                                [sym("progn"), [sym("call-void"), "rt_w1d_aead_zero_buf", sym("full"), 96], [sym("ret"), -1]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Cached RFC 8446 TLS 1.3 record AEAD executor and `secret-slot-tls13-{seal,open}` builtin entrypoints.
# local
def xa_air_rt_w1d_sslot_tls13_ops():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_tls13_exec",
            [
                [sym("suite"), sym("i64")],
                [sym("h"), sym("i64")],
                [sym("dir"), sym("i64")],
                [sym("seq"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("alen"), sym("i64")],
                [sym("ip"), sym("i64")],
                [sym("plen"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("tagp"), sym("i64")],
                [sym("isdec"), sym("i64")],
                [sym("tail_ict"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline")],
            [
                sym("let*"),
                [
                    [sym("hl"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 2], 48, 32]],
                    [sym("halg"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 2], 2, 1]],
                    [sym("kl"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 1], 16, 32]],
                    [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]],
                    [
                        sym("gcm_hw"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("or"), [sym("=="), sym("suite"), 1], [sym("=="), sym("suite"), 2]],
                                [
                                    sym("and"),
                                    [sym("!="), [sym("call"), "rt_w1d_sslot_gcm_has_cache"], 0],
                                    [sym("!="), [sym("and"), sym("fl"), 2], 0]
                                ]
                            ],
                            1,
                            0
                        ]
                    ],
                    [sym("sbuf"), sym("ptr"), [sym("alloca"), 48]],
                    [sym("ivbuf"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("kbuf"), sym("ptr"), [sym("alloca"), 32]],
                    [sym("nonce"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("info"), sym("ptr"), [sym("alloca"), 16]],
                    [
                        sym("rc"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_w1d_sslot_tls13_acquire",
                            sym("h"),
                            sym("suite"),
                            sym("dir"),
                            sym("fl"),
                            sym("sbuf"),
                            sym("ivbuf"),
                            sym("kbuf"),
                            sym("info")
                        ]
                    ]
                ],
                [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), -1]],
                [
                    sym("let"),
                    [
                        [sym("cep"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0]],
                        [sym("cmode"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 8]],
                        [sym("ok"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("cmode"), 2],
                        [
                            sym("progn"),
                            [
                                sym("call-void"),
                                "rt_w1d_sslot_tls13_kdf",
                                sym("halg"),
                                sym("sbuf"),
                                sym("hl"),
                                sym("kl"),
                                sym("kbuf"),
                                sym("ivbuf")
                            ],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("sbuf"), 48],
                            [
                                sym("if"),
                                [sym("=="), sym("cmode"), 1],
                                [
                                    sym("let"),
                                    [[sym("ce"), sym("ptr"), [sym("i64->ptr"), sym("cep")]]],
                                    [sym("memcpy"), [sym("ptr+"), sym("ce"), 40], sym("ivbuf"), 12],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("gcm_hw"), 0],
                                        [sym("memcpy"), [sym("ptr+"), sym("ce"), 64], sym("kbuf"), sym("kl")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("store"), sym("i32"), sym("nonce"), 0, [sym("load"), sym("i32"), sym("ivbuf"), 0]],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("nonce"),
                        4,
                        [
                            sym("trunc"),
                            sym("i32"),
                            [
                                sym("xor"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ivbuf"), 4]],
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("bswap32"), [sym("trunc"), sym("i32"), [sym("shr"), sym("seq"), 32]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("nonce"),
                        8,
                        [
                            sym("trunc"),
                            sym("i32"),
                            [
                                sym("xor"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ivbuf"), 8]],
                                [sym("zext"), sym("i64"), [sym("bswap32"), [sym("trunc"), sym("i32"), sym("seq")]]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("e_ip"), sym("i64"), sym("ip")],
                            [sym("e_plen"), sym("i64"), sym("plen")],
                            [sym("e_tail"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("tail_ict"), 0],
                            [
                                sym("if"),
                                [sym("=="), sym("gcm_hw"), 1],
                                [sym("set!"), sym("e_tail"), sym("tail_ict")],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym(">"), sym("plen"), 0],
                                        [sym("memcpy"), [sym("i64->ptr"), sym("op")], [sym("i64->ptr"), sym("ip")], sym("plen")]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), [sym("+"), sym("op"), sym("plen")]],
                                        0,
                                        [sym("trunc"), sym("i8"), [sym("and"), sym("tail_ict"), 255]]
                                    ],
                                    [sym("set!"), sym("e_ip"), sym("op")],
                                    [sym("set!"), sym("e_plen"), [sym("+"), sym("plen"), 1]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("suite"), 1], [sym("=="), sym("suite"), 2]],
                            [
                                sym("let"),
                                [[sym("ctx"), sym("ptr"), [sym("alloca"), 112]]],
                                [sym("store"), sym("i64"), sym("ctx"), 0, [sym("ptr->i64"), sym("kbuf")]],
                                [sym("store"), sym("i64"), sym("ctx"), 8, [sym("ptr->i64"), sym("nonce")]],
                                [sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
                                [sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                                [sym("store"), sym("i64"), sym("ctx"), 32, sym("e_ip")],
                                [sym("store"), sym("i64"), sym("ctx"), 40, sym("e_plen")],
                                [sym("store"), sym("i64"), sym("ctx"), 48, sym("op")],
                                [sym("store"), sym("i64"), sym("ctx"), 56, sym("tagp")],
                                [sym("store"), sym("i64"), sym("ctx"), 64, sym("isdec")],
                                [sym("store"), sym("i64"), sym("ctx"), 72, sym("fl")],
                                [sym("store"), sym("i64"), sym("ctx"), 80, 12],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("ctx"),
                                    88,
                                    [sym("if"), [sym("=="), sym("gcm_hw"), 1], sym("cep"), 0]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("ctx"),
                                    96,
                                    [sym("if"), [sym("=="), sym("gcm_hw"), 1], sym("cmode"), 0]
                                ],
                                [sym("store"), sym("i64"), sym("ctx"), 104, sym("e_tail")],
                                [
                                    sym("set!"),
                                    sym("ok"),
                                    [
                                        sym("call"),
                                        "rt_w1d_aes_gcm_dispatch",
                                        sym("ctx"),
                                        [sym("if"), [sym("=="), sym("suite"), 1], 10, 14]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("kp"), sym("i64"), [sym("ptr->i64"), sym("kbuf")]],
                                    [sym("np"), sym("i64"), [sym("ptr->i64"), sym("nonce")]],
                                    [sym("otk"), sym("ptr"), [sym("alloca"), 64]],
                                    [sym("tried"), sym("i64"), 0]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("fl"), 68], 0],
                                    [
                                        sym("let"),
                                        [[sym("ctx"), sym("ptr"), [sym("alloca"), 88]]],
                                        [sym("call-void"), "rt_w1d_cc_ctx_init", sym("ctx"), sym("kp"), sym("np"), sym("ap"), sym("alen")],
                                        [
                                            sym("set!"),
                                            sym("ok"),
                                            [sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("e_ip"), sym("e_plen"), sym("op"), sym("isdec")]
                                        ],
                                        [sym("set!"), sym("tried"), 1]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tried"), 0],
                                    [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tried"), 0],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("isdec"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym(">"), sym("e_plen"), 0],
                                                [
                                                    sym("call-void"),
                                                    "rt_w1d_chacha20_xor_sw",
                                                    sym("kp"),
                                                    sym("np"),
                                                    1,
                                                    sym("e_ip"),
                                                    sym("e_plen"),
                                                    sym("op")
                                                ]
                                            ],
                                            [
                                                sym("call-void"),
                                                "rt_w1d_poly1305_aead",
                                                sym("otk"),
                                                sym("ap"),
                                                sym("alen"),
                                                sym("op"),
                                                sym("e_plen"),
                                                sym("tagp")
                                            ],
                                            [sym("set!"), sym("ok"), 1]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("tag"), sym("ptr"), [sym("alloca"), 16]]],
                                            [
                                                sym("call-void"),
                                                "rt_w1d_poly1305_aead",
                                                sym("otk"),
                                                sym("ap"),
                                                sym("alen"),
                                                sym("e_ip"),
                                                sym("e_plen"),
                                                [sym("ptr->i64"), sym("tag")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("call"), "rt_w1d_aead_tag_eq", [sym("ptr->i64"), sym("tag")], sym("tagp")], 1],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("if"),
                                                        [sym(">"), sym("e_plen"), 0],
                                                        [
                                                            sym("call-void"),
                                                            "rt_w1d_chacha20_xor_sw",
                                                            sym("kp"),
                                                            sym("np"),
                                                            1,
                                                            sym("e_ip"),
                                                            sym("e_plen"),
                                                            sym("op")
                                                        ]
                                                    ],
                                                    [sym("set!"), sym("ok"), 1]
                                                ]
                                            ],
                                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tried"), 0],
                                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("cep"), 0],
                        [sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("!="), sym("cmode"), 2], [sym("=="), sym("gcm_hw"), 0]],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 32]
                    ],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ivbuf"), 16],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("nonce"), 16],
                    [sym("ret"), sym("ok")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_tls13_seal",
            [
                [sym("sv"), sym("val")],
                [sym("hv"), sym("val")],
                [sym("seqv"), sym("val")],
                [sym("ictv"), sym("val")],
                [sym("body"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
                    [sym("wq"), sym("i64"), [sym("val->i64"), sym("seqv")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("ictv")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("body")]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), [sym("or"), sym("ws"), sym("wh")], [sym("or"), sym("wq"), sym("wi")]], 7],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wb"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("suite"), sym("i64"), [sym("sar"), sym("ws"), 3]],
                        [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3]],
                        [sym("seq"), sym("i64"), [sym("sar"), sym("wq"), 3]],
                        [sym("ict"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                        [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("suite"), 1],
                            [sym(">"), sym("suite"), 3],
                            [sym("<"), sym("seq"), 0],
                            [sym("<"), sym("ict"), 0],
                            [sym(">"), sym("ict"), 255],
                            [sym(">"), sym("plen"), 16384]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), [sym("+"), sym("plen"), 6], 4]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("plen"), 22]]],
                            [sym("bp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("body")], 2], 16]],
                            [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                            [sym("wlen"), sym("i64"), [sym("+"), sym("plen"), 17]]
                        ],
                        [sym("store"), sym("i8"), [sym("i64->ptr"), sym("op")], 0, [sym("trunc"), sym("i8"), 23]],
                        [sym("store"), sym("i8"), [sym("i64->ptr"), sym("op")], 1, [sym("trunc"), sym("i8"), 3]],
                        [sym("store"), sym("i8"), [sym("i64->ptr"), sym("op")], 2, [sym("trunc"), sym("i8"), 3]],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("op")],
                            3,
                            [sym("trunc"), sym("i8"), [sym("shr"), sym("wlen"), 8]]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("op")],
                            4,
                            [sym("trunc"), sym("i8"), [sym("and"), sym("wlen"), 255]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1d_sslot_tls13_exec",
                                        sym("suite"),
                                        sym("h"),
                                        0,
                                        sym("seq"),
                                        sym("op"),
                                        5,
                                        sym("bp"),
                                        sym("plen"),
                                        [sym("+"), sym("op"), 5],
                                        [sym("+"), sym("op"), [sym("+"), 6, sym("plen")]],
                                        0,
                                        [sym("+"), 256, sym("ict")]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("rc"), 1],
                                [
                                    sym("progn"),
                                    [
                                        sym("call-void"),
                                        "rt_w1d_sslot_zero_bytes",
                                        [sym("i64->ptr"), sym("op")],
                                        [sym("+"), sym("plen"), 22]
                                    ],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_tls13_open",
            [
                [sym("sv"), sym("val")],
                [sym("hv"), sym("val")],
                [sym("seqv"), sym("val")],
                [sym("rec"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
                    [sym("wq"), sym("i64"), [sym("val->i64"), sym("seqv")]],
                    [sym("wr"), sym("i64"), [sym("val->i64"), sym("rec")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), [sym("or"), sym("ws"), sym("wh")], sym("wq")], 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wr"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("suite"), sym("i64"), [sym("sar"), sym("ws"), 3]],
                        [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3]],
                        [sym("seq"), sym("i64"), [sym("sar"), sym("wq"), 3]],
                        [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wr"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("suite"), 1], [sym(">"), sym("suite"), 3], [sym("<"), sym("seq"), 0]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("rlen"), 22], [sym(">"), sym("rlen"), 16645]],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("let"),
                        [[sym("clen"), sym("i64"), [sym("-"), sym("rlen"), 21]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), [sym("+"), 5, sym("clen")], 4]]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("clen")]],
                                [sym("rp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("rec")], 2], 16]],
                                [sym("rpp"), sym("ptr"), [sym("i64->ptr"), sym("rp")]],
                                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                                [sym("b0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rpp"), 0]]],
                                [sym("b1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rpp"), 1]]],
                                [sym("b2"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rpp"), 2]]],
                                [
                                    sym("wlen"),
                                    sym("i64"),
                                    [
                                        sym("or"),
                                        [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rpp"), 3]], 8],
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rpp"), 4]]
                                    ]
                                ],
                                [
                                    sym("hbad"),
                                    sym("i64"),
                                    [
                                        sym("or"),
                                        [sym("or"), [sym("xor"), sym("b0"), 23], [sym("xor"), sym("b1"), 3]],
                                        [sym("or"), [sym("xor"), sym("b2"), 3], [sym("xor"), sym("wlen"), [sym("-"), sym("rlen"), 5]]]
                                    ]
                                ],
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1d_sslot_tls13_exec",
                                        sym("suite"),
                                        sym("h"),
                                        1,
                                        sym("seq"),
                                        sym("rp"),
                                        5,
                                        [sym("+"), sym("rp"), 5],
                                        sym("clen"),
                                        sym("op"),
                                        [sym("+"), sym("rp"), [sym("+"), 5, sym("clen")]],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("rc"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("=="), sym("rc"), 1], [sym("=="), sym("hbad"), 0]],
                                [
                                    sym("let"),
                                    [[sym("i"), sym("i64"), [sym("-"), sym("clen"), 1]]],
                                    [
                                        sym("while"),
                                        [
                                            sym("and"),
                                            [sym(">="), sym("i"), 0],
                                            [
                                                sym("=="),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("op"), sym("i")]], 0]
                                                ],
                                                0
                                            ]
                                        ],
                                        [sym("set!"), sym("i"), [sym("-"), sym("i"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("i"), 0],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_w1d_sslot_zero_bytes", [sym("i64->ptr"), sym("op")], sym("clen")],
                                            [sym("tailcall"), "rt_b_cons", [sym("fix-word"), 0], [sym("data"), "rt_d_empty"]]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("ict"),
                                                    sym("i64"),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("op"), sym("i")]], 0]
                                                    ]
                                                ],
                                                [sym("j"), sym("i64"), sym("i")]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("j"), sym("clen")],
                                                [
                                                    sym("store"),
                                                    sym("i8"),
                                                    [sym("i64->ptr"), [sym("+"), sym("op"), sym("j")]],
                                                    0,
                                                    [sym("trunc"), sym("i8"), 0]
                                                ],
                                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("i"), 0],
                                                [
                                                    sym("tailcall"),
                                                    "rt_b_cons",
                                                    [sym("fix-word"), [sym("shl"), sym("ict"), 3]],
                                                    [sym("data"), "rt_d_empty"]
                                                ],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("store"),
                                                        sym("i64"),
                                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("out")], 2]],
                                                        8,
                                                        sym("i")
                                                    ],
                                                    [sym("tailcall"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("ict"), 3]], sym("out")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("clen"), 0],
                                [sym("call-void"), "rt_w1d_sslot_zero_bytes", [sym("i64->ptr"), sym("op")], sym("clen")]
                            ],
                            [sym("ret"), [None]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# local
def xa_air_rt_w1d_sslot_kdf():
    return [
        [
            sym("routine"),
            "rt_b_secret_slot_hmac_into",
            [[sym("algv"), sym("val")], [sym("hv"), sym("val")], [sym("msg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wa0"), sym("i64"), [sym("val->i64"), sym("algv")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wa0"), 7], 0], [sym("!="), [sym("and"), sym("wh"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wm"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("alg"), sym("i64"), [sym("sar"), sym("wa0"), 3]],
                        [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("alg"), 1], [sym(">"), sym("alg"), 3]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("mlen"), 6]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("kbuf"), sym("ptr"), [sym("alloca"), 96]],
                            [sym("obuf"), sym("ptr"), [sym("alloca"), 64]],
                            [
                                sym("klen"),
                                sym("i64"),
                                [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("wh"), 3], sym("kbuf")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("klen"), 1],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("olen"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1d_sslot_hmac_raw",
                                        sym("alg"),
                                        [sym("ptr->i64"), sym("kbuf")],
                                        sym("klen"),
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("msg")], 2], 16],
                                        sym("mlen"),
                                        [sym("ptr->i64"), sym("obuf")]
                                    ]
                                ],
                                [
                                    sym("nh"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym(">"), sym("olen"), 0],
                                        [sym("call"), "rt_w1d_sslot_alloc_copy", [sym("ptr->i64"), sym("obuf")], sym("olen")],
                                        0
                                    ]
                                ]
                            ],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("obuf"), 64],
                            [
                                sym("if"),
                                [sym("=="), sym("nh"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("nh"), 3]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_hkdf_expand",
            [
                [sym("algv"), sym("val")],
                [sym("hv"), sym("val")],
                [sym("info"), sym("val")],
                [sym("olenv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wa0"), sym("i64"), [sym("val->i64"), sym("algv")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("info")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("olenv")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wa0"), 7], 0],
                        [sym("or"), [sym("!="), [sym("and"), sym("wh"), 7], 0], [sym("!="), [sym("and"), sym("wo"), 7], 0]]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wi"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("alg"), sym("i64"), [sym("sar"), sym("wa0"), 3]],
                        [sym("olen"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("ilen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wi"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("alg"), 1],
                            [sym(">"), sym("alg"), 3],
                            [sym("<"), sym("olen"), 1],
                            [sym(">"), sym("olen"), 96],
                            [sym(">"), sym("ilen"), 400]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", 16]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("kbuf"), sym("ptr"), [sym("alloca"), 96]],
                            [
                                sym("klen"),
                                sym("i64"),
                                [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("wh"), 3], sym("kbuf")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("klen"), 1],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("hlen"),
                                    sym("i64"),
                                    [sym("if"), [sym("=="), sym("alg"), 1], 32, [sym("if"), [sym("=="), sym("alg"), 2], 48, 64]]
                                ],
                                [sym("tprev"), sym("ptr"), [sym("alloca"), 64]],
                                [sym("mbuf"), sym("ptr"), [sym("alloca"), 512]],
                                [sym("okm"), sym("ptr"), [sym("alloca"), 128]],
                                [sym("pos"), sym("i64"), 0],
                                [sym("ctr"), sym("i64"), 1]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("pos"), sym("olen")],
                                [
                                    sym("let"),
                                    [[sym("ml"), sym("i64"), 0]],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("ctr"), 1],
                                        [
                                            sym("progn"),
                                            [sym("memcpy"), sym("mbuf"), sym("tprev"), sym("hlen")],
                                            [sym("set!"), sym("ml"), sym("hlen")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("ilen"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("memcpy"),
                                                [sym("ptr+"), sym("mbuf"), sym("ml")],
                                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("info")], 2], 16]],
                                                sym("ilen")
                                            ],
                                            [sym("set!"), sym("ml"), [sym("+"), sym("ml"), sym("ilen")]]
                                        ]
                                    ],
                                    [sym("store"), sym("i8"), sym("mbuf"), sym("ml"), [sym("trunc"), sym("i8"), sym("ctr")]],
                                    [sym("set!"), sym("ml"), [sym("+"), sym("ml"), 1]],
                                    [
                                        sym("call"),
                                        "rt_w1d_sslot_hmac_raw",
                                        sym("alg"),
                                        [sym("ptr->i64"), sym("kbuf")],
                                        sym("klen"),
                                        [sym("ptr->i64"), sym("mbuf")],
                                        sym("ml"),
                                        [sym("ptr->i64"), sym("tprev")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("take"), sym("i64"), [sym("-"), sym("olen"), sym("pos")]]],
                                        [sym("if"), [sym(">"), sym("take"), sym("hlen")], [sym("set!"), sym("take"), sym("hlen")]],
                                        [sym("memcpy"), [sym("ptr+"), sym("okm"), sym("pos")], sym("tprev"), sym("take")],
                                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("take")]]
                                    ],
                                    [sym("set!"), sym("ctr"), [sym("+"), sym("ctr"), 1]]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("nh"),
                                        sym("i64"),
                                        [sym("call"), "rt_w1d_sslot_alloc_copy", [sym("ptr->i64"), sym("okm")], sym("olen")]
                                    ]
                                ],
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tprev"), 64],
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("mbuf"), 512],
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("okm"), 128],
                                [
                                    sym("if"),
                                    [sym("=="), sym("nh"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("nh"), 3]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_hkdf_iv12",
            [[sym("algv"), sym("val")], [sym("hv"), sym("val")], [sym("info"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wa0"), sym("i64"), [sym("val->i64"), sym("algv")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("info")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wa0"), 7], 0], [sym("!="), [sym("and"), sym("wh"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wi"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("alg"), sym("i64"), [sym("sar"), sym("wa0"), 3]],
                        [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3]],
                        [sym("ilen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wi"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("alg"), 1], [sym(">"), sym("alg"), 3], [sym(">"), sym("ilen"), 400]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", 8]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 12]],
                            [sym("kbuf"), sym("ptr"), [sym("alloca"), 96]],
                            [sym("mbuf"), sym("ptr"), [sym("alloca"), 448]],
                            [sym("obuf"), sym("ptr"), [sym("alloca"), 64]],
                            [sym("klen"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("kbuf")]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("klen"), 1],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("ilen"), 0],
                            [
                                sym("memcpy"),
                                sym("mbuf"),
                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("info")], 2], 16]],
                                sym("ilen")
                            ]
                        ],
                        [sym("store"), sym("i8"), sym("mbuf"), sym("ilen"), [sym("trunc"), sym("i8"), 1]],
                        [
                            sym("call"),
                            "rt_w1d_sslot_hmac_raw",
                            sym("alg"),
                            [sym("ptr->i64"), sym("kbuf")],
                            sym("klen"),
                            [sym("ptr->i64"), sym("mbuf")],
                            [sym("+"), sym("ilen"), 1],
                            [sym("ptr->i64"), sym("obuf")]
                        ],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                            sym("obuf"),
                            12
                        ],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("mbuf"), 448],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("obuf"), 64],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_aes128_ecb",
            [[sym("hv"), sym("val")], [sym("blk"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("blk")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wh"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wb"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2]], 8], 16],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("call-void"), "rt_w1d_sb_charge", 4]
                ],
                [
                    sym("let*"),
                    [
                        [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3]],
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 16]],
                        [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                        [sym("bp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("blk")], 2], 16]],
                        [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]],
                        [sym("kbuf"), sym("ptr"), [sym("alloca"), 96]],
                        [sym("info"), sym("ptr"), [sym("alloca"), 16]],
                        [sym("c5"), sym("i64"), 0]
                    ],
                    [
                        sym("impl"),
                        [sym("x86-64"), [sym("set!"), sym("c5"), 1]],
                        [sym("portable"), [sym("set!"), sym("c5"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), [sym("and"), sym("fl"), 2], 0], [sym("!="), sym("c5"), 0]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("klen"),
                                    sym("i64"),
                                    [sym("call"), "rt_w1d_sslot_gcm_acquire", sym("h"), 5, sym("fl"), sym("kbuf"), sym("info")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("klen"), 16],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("cep"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0]],
                                    [sym("cmode"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 8]],
                                    [sym("ctx"), sym("ptr"), [sym("alloca"), 40]],
                                    [sym("mc"), sym("i64"), 0]
                                ],
                                [sym("store"), sym("i64"), sym("ctx"), 0, [sym("ptr->i64"), sym("kbuf")]],
                                [sym("store"), sym("i64"), sym("ctx"), 8, sym("bp")],
                                [sym("store"), sym("i64"), sym("ctx"), 16, sym("op")],
                                [sym("store"), sym("i64"), sym("ctx"), 24, sym("cep")],
                                [sym("store"), sym("i64"), sym("ctx"), 32, sym("cmode")],
                                [sym("call"), "rt_aead_aes128_ecb_hw", [sym("ptr->i64"), sym("ctx")]],
                                [
                                    sym("impl"),
                                    [sym("wasm32"), [sym("progn")]],
                                    [
                                        sym("portable"),
                                        [
                                            sym("set!"),
                                            sym("mc"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("cep"), 0],
                                        [sym("or"), [sym("!="), sym("cmode"), 2], [sym("!="), sym("mc"), 0]]
                                    ],
                                    [sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("cmode"), 2],
                                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 16]
                                ],
                                [sym("ret"), sym("out")]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("kp"), sym("i64"), [sym("call"), "rt_w1d_sslot_borrow", sym("h"), 16, sym("kbuf")]]],
                        [
                            sym("if"),
                            [sym("=="), sym("kp"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("fl"), 2], 0],
                            [
                                sym("let"),
                                [[sym("ctx"), sym("ptr"), [sym("alloca"), 40]]],
                                [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                                [sym("store"), sym("i64"), sym("ctx"), 8, sym("bp")],
                                [sym("store"), sym("i64"), sym("ctx"), 16, sym("op")],
                                [sym("store"), sym("i64"), sym("ctx"), 24, 0],
                                [sym("store"), sym("i64"), sym("ctx"), 32, 0],
                                [sym("call"), "rt_aead_aes128_ecb_hw", [sym("ptr->i64"), sym("ctx")]]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1d_aes_ecb_enc_sw_run", sym("kp"), 10, sym("bp"), sym("op")],
                                [sym("call-void"), "rt_w1d_aes_scrub_stack"]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("kp"), [sym("ptr->i64"), sym("kbuf")]],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 16]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_ct_eq",
            [[sym("h1v"), sym("val")], [sym("h2v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("w1"), sym("i64"), [sym("val->i64"), sym("h1v")]],
                    [sym("w2"), sym("i64"), [sym("val->i64"), sym("h2v")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("w1"), 7], 0], [sym("!="), [sym("and"), sym("w2"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("b1"), sym("ptr"), [sym("alloca"), 96]],
                        [sym("b2"), sym("ptr"), [sym("alloca"), 96]],
                        [sym("n1"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("w1"), 3], sym("b1")]],
                        [sym("n2"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("w2"), 3], sym("b2")]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("n1"), 0], [sym("<"), sym("n2"), 0]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b1"), 96],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b2"), 96],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("diff"), sym("i64"), [sym("xor"), sym("n1"), sym("n2")]], [sym("i"), sym("i64"), 0]],
                        [
                            sym("if"),
                            [sym("=="), sym("n1"), sym("n2")],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("n1")],
                                [
                                    sym("set!"),
                                    sym("diff"),
                                    [
                                        sym("or"),
                                        sym("diff"),
                                        [
                                            sym("xor"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("b1"), sym("i")]],
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("b2"), sym("i")]]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b1"), 96],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b2"), 96],
                        [sym("if"), [sym("=="), sym("diff"), 0], [sym("ret"), [sym("true")]], [sym("ret"), [None]]]
                    ]
                ]
            ]
        ]
    ]

# AVX-512VL Keccak-f[1600] dispatch helpers (kept here to preserve the file-size cap on `xa_air_rt_w1_data_aead.aln`).
# local
def xa_air_rt_w1d_keccak_avx512():
    return [
        [
            sym("routine"),
            "rt_w1d_keccak_p_hw",
            [[sym("stp"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_pqc_hw_flags"]],
                    [sym("rcp"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_keccak_rc"]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("fl"), 8], 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_keccak1x_avx512", sym("stp"), sym("rcp")], 1],
                        [sym("ret"), 1]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("fl"), 4], 0],
                    [sym("ret"), [sym("call"), "rt_keccak1x_hw", sym("stp"), sym("rcp")]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_keccak_absorb_hw",
            [
                [sym("stp"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("rate"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("<"), sym("n"), sym("rate")],
                    [sym("=="), [sym("and"), [sym("call"), "rt_w1d_pqc_hw_flags"], 8], 0]
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [[sym("nblk"), sym("i64"), [sym("udiv"), sym("n"), sym("rate")]]],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("call"),
                            "rt_keccak1x_absorb_avx512",
                            sym("stp"),
                            sym("mp"),
                            sym("nblk"),
                            sym("rate"),
                            [sym("val->i64"), [sym("data"), "rt_d_keccak_rc"]]
                        ],
                        1
                    ],
                    [sym("ret"), [sym("*"), sym("nblk"), sym("rate")]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p256_comb",
            [[sym("sb"), sym("i64")], [sym("tp"), sym("i64")], [sym("kp"), sym("i64")], [sym("hw"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("k"), sym("ptr"), [sym("i64->ptr"), sym("kp")]],
                    [sym("k0"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 0]],
                    [sym("k1"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 8]],
                    [sym("k2"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 16]],
                    [sym("k3"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 24]],
                    [sym("k4"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 32]],
                    [sym("w0"), sym("i64"), [sym("or"), sym("k0"), [sym("shl"), sym("k1"), 52]]],
                    [sym("w1"), sym("i64"), [sym("or"), [sym("shr"), sym("k1"), 12], [sym("shl"), sym("k2"), 40]]],
                    [sym("w2"), sym("i64"), [sym("or"), [sym("shr"), sym("k2"), 24], [sym("shl"), sym("k3"), 28]]],
                    [sym("w3"), sym("i64"), [sym("or"), [sym("shr"), sym("k3"), 36], [sym("shl"), sym("k4"), 16]]],
                    [sym("u"), sym("ptr"), [sym("alloca"), 32]],
                    [sym("z0"), sym("ptr"), [sym("alloca"), 32]],
                    [sym("ny"), sym("ptr"), [sym("alloca"), 32]],
                    [sym("z0i"), sym("i64"), [sym("ptr->i64"), sym("z0")]],
                    [sym("nyi"), sym("i64"), [sym("ptr->i64"), sym("ny")]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("u"),
                    0,
                    [sym("or"), [sym("shr"), sym("w0"), 1], [sym("shl"), sym("w1"), 63]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("u"),
                    8,
                    [sym("or"), [sym("shr"), sym("w1"), 1], [sym("shl"), sym("w2"), 63]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("u"),
                    16,
                    [sym("or"), [sym("shr"), sym("w2"), 1], [sym("shl"), sym("w3"), 63]]
                ],
                [sym("store"), sym("i64"), sym("u"), 24, [sym("shr"), sym("w3"), 1]],
                [sym("memset"), sym("z0"), 0, 32],
                [
                    sym("let*"),
                    [
                        [sym("v0"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("u"), 0], 15]],
                        [sym("neg0"), sym("i64"), [sym("xor"), [sym("shr"), sym("v0"), 3], 1]],
                        [sym("idx0"), sym("i64"), [sym("and"), [sym("xor"), sym("v0"), [sym("-"), 0, sym("neg0")]], 7]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("hw"), 0],
                        [sym("call-void"), "rt_ecc_lookup_hw", sym("sb"), sym("tp"), 2, 8, sym("idx0")],
                        [sym("call-void"), "rt_w1d_ecc_lookup", sym("sb"), sym("tp"), 8, 8, sym("idx0")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("hw"), 0],
                        [sym("call-void"), "rt_p256_sub_hw", sym("nyi"), sym("z0i"), [sym("+"), sym("sb"), 32]],
                        [sym("call-void"), "rt_w1d_ecc_sub", sym("nyi"), sym("z0i"), [sym("+"), sym("sb"), 32], 1]
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_ecc_cmov",
                        [sym("+"), sym("sb"), 32],
                        sym("nyi"),
                        4,
                        [sym("-"), 0, sym("neg0")]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("sb"), 64]],
                        [sym("i64->ptr"), [sym("+"), sym("sb"), 672]],
                        32
                    ]
                ],
                [
                    sym("let"),
                    [[sym("j"), sym("i64"), 1]],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), 63],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("wj"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), sym("u"), [sym("shl"), [sym("shr"), sym("j"), 4], 3]]
                                ],
                                [
                                    sym("vj"),
                                    sym("i64"),
                                    [sym("and"), [sym("shr"), sym("wj"), [sym("shl"), [sym("and"), sym("j"), 15], 2]], 15]
                                ],
                                [sym("neg"), sym("i64"), [sym("xor"), [sym("shr"), sym("vj"), 3], 1]],
                                [sym("idx"), sym("i64"), [sym("and"), [sym("xor"), sym("vj"), [sym("-"), 0, sym("neg")]], 7]],
                                [sym("tj"), sym("i64"), [sym("+"), sym("tp"), [sym("shl"), sym("j"), 9]]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("hw"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_ecc_lookup_hw", [sym("+"), sym("sb"), 96], sym("tj"), 2, 8, sym("idx")],
                                    [
                                        sym("call-void"),
                                        "rt_p256_madd_hw",
                                        sym("sb"),
                                        [sym("+"), sym("sb"), 96],
                                        sym("neg"),
                                        [sym("+"), sym("sb"), 320]
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w1d_ecc_lookup", [sym("+"), sym("sb"), 96], sym("tj"), 8, 8, sym("idx")],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_ecc_p256_madd_sw",
                                        sym("sb"),
                                        [sym("+"), sym("sb"), 96],
                                        sym("neg"),
                                        [sym("+"), sym("sb"), 320]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("idx63"),
                            sym("i64"),
                            [sym("and"), [sym("shr"), [sym("load"), sym("i64"), sym("u"), 24], 60], 7]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("hw"), 0],
                        [
                            sym("call-void"),
                            "rt_ecc_lookup_hw",
                            [sym("+"), sym("sb"), 192],
                            [sym("+"), sym("tp"), 32256],
                            2,
                            8,
                            sym("idx63")
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_ecc_lookup",
                            [sym("+"), sym("sb"), 192],
                            [sym("+"), sym("tp"), 32256],
                            8,
                            8,
                            sym("idx63")
                        ]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("sb"), 256]],
                        [sym("i64->ptr"), [sym("+"), sym("sb"), 672]],
                        32
                    ]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("u"), 32],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ny"), 32]
            ]
        ]
    ]

# Portable fallback stubs for the seven x86-64 SIMD leaves (return -1 / 0 -> callers take AVX2/A64/SW paths).
def xa_air_rt_w1d_simd_x64_stubs():
    return [
        [
            sym("routine"),
            "rt_aead_chacha20_avx512",
            [[sym("ctx"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), -1]
        ],
        [
            sym("routine"),
            "rt_sha512_blocks_avx512",
            [[sym("st"), sym("i64")], [sym("blk"), sym("i64")], [sym("n"), sym("i64")], [sym("kp"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_aead_aes256_gcm_siv_hw",
            [[sym("ctx"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), -1]
        ],
        [
            sym("routine"),
            "rt_keccak1x_avx512",
            [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_keccak1x_absorb_avx512",
            [
                [sym("stp"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("nblk"), sym("i64")],
                [sym("rate"), sym("i64")],
                [sym("rcp"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_argon2_fill_block_avx512",
            [
                [sym("dstp"), sym("i64")],
                [sym("prevp"), sym("i64")],
                [sym("refp"), sym("i64")],
                [sym("xorp"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_argon2_fill_block_avx2",
            [
                [sym("dstp"), sym("i64")],
                [sym("prevp"), sym("i64")],
                [sym("refp"), sym("i64")],
                [sym("xorp"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), 0]
        ]
    ]

# R2 ext-bytes core resolver, predicate, constructors, and scalar/word accessors.
# local
def xa_air_rt_w1d_ext_bytes_core():
    return [
        [
            sym("routine"),
            "rt_ext_bytes_resolve",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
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
                        [sym("!="), sym("sub"), 64],
                        [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), 0, 0]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("bk"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]],
                            [sym("bo"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16]],
                            [sym("blen"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 24]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("bk"), 7],
                            [sym("ret"), [sym("+"), [sym("+"), [sym("-"), sym("bk"), 2], 16], sym("bo")], sym("blen")]
                        ],
                        [
                            sym("impl"),
                            [
                                sym("wasm32"),
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                                    [sym("ret"), 0, 0]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("let"),
                                    [
                                        [sym("oid"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 40]],
                                        [sym("tc_oid"), sym("i64"), [sym("tc-load"), sym("ext-bytes-owner-id")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("oid"), sym("tc_oid")],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_wrong_thr"]],
                                            [sym("ret"), 0, 0]
                                        ]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("sg"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 32]],
                                            [sym("sidx"), sym("i64"), [sym("and"), sym("sg"), 4095]],
                                            [sym("egen"), sym("i64"), [sym("shr"), sym("sg"), 12]],
                                            [sym("tptr"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-ptr")]],
                                            [sym("tcap"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-cap")]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("=="), sym("tptr"), 0], [sym("u>="), sym("sidx"), sym("tcap")]],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                                                [sym("ret"), 0, 0]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [
                                                    sym("load"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6]]],
                                                    0
                                                ],
                                                [sym("or"), [sym("shl"), sym("egen"), 8], 1]
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                                                [sym("ret"), 0, 0]
                                            ]
                                        ],
                                        [sym("ret"), sym("bo"), sym("blen")]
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
            "rt_ext_bytes_p",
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
                            64
                        ]
                    ],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0]],
                    [sym("ret"), [None]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_from_str",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("sw"), sym("i64"), [sym("val->i64"), sym("s")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2]], 8]]],
                    [
                        sym("if"),
                        [sym("u>"), sym("slen"), 1073741824],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_len_max"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 48]],
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                        ],
                        [sym("store"), sym("i64"), sym("pp"), 0, 12352],
                        [sym("store"), sym("i64"), sym("pp"), 8, 7],
                        [sym("store"), sym("i64"), sym("pp"), 16, 0],
                        [sym("store"), sym("i64"), sym("pp"), 24, sym("slen")],
                        [sym("store"), sym("i64"), sym("pp"), 32, 0],
                        [sym("store"), sym("i64"), sym("pp"), 40, 0],
                        [sym("call-void"), "rt_rem_slot", [sym("+"), sym("p"), 8], [sym("val->i64"), sym("s")]],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_len",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                [sym("call"), "rt_ext_bytes_resolve", sym("v")],
                [sym("ret"), [sym("i64->val"), [sym("shl"), sym("blen"), 3]]]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_u8_at",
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
                    [sym("call"), "rt_ext_bytes_resolve", sym("v")],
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
            "rt_ext_bytes_u16_at",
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
                    [sym("call"), "rt_ext_bytes_resolve", sym("v")],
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
            "rt_ext_bytes_u32_at",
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
                    [sym("call"), "rt_ext_bytes_resolve", sym("v")],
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
            "rt_ext_bytes_i64_at",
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
                    [sym("call"), "rt_ext_bytes_resolve", sym("v")],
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
                            sym("let"),
                            [
                                [
                                    sym("raw"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0]
                                ]
                            ],
                            [sym("tailcall"), "rt_w1d_i64_to_val", sym("raw")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_u64_at",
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
                    [sym("call"), "rt_ext_bytes_resolve", sym("v")],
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
                            sym("let"),
                            [
                                [
                                    sym("raw"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("u<"), sym("raw"), 1152921504606846976],
                                [sym("ret"), [sym("i64->val"), [sym("shl"), sym("raw"), 3]]]
                            ],
                            [sym("tailcall"), "rt_w1d_u64_to_val", sym("raw")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# R2 ext-bytes slice, materialize, crc32c, comparison, and !ffi wrap leaves.
# local
def xa_air_rt_w1d_ext_bytes_ops():
    return [
        [
            sym("routine"),
            "rt_ext_bytes_slice",
            [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("n_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("nw"), sym("i64"), [sym("val->i64"), sym("n_v")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("ow"), 7], 0], [sym("!="), [sym("and"), sym("nw"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [
                            [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]],
                            [sym("n"), sym("i64"), [sym("sar"), sym("nw"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("n"), 0],
                                [sym("u>"), sym("n"), sym("blen")],
                                [sym("u>"), sym("off"), [sym("-"), sym("blen"), sym("n")]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 48]],
                                [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                                [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]]],
                                [sym("bk"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 8]],
                                [sym("bo"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 16]],
                                [sym("sg"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 32]],
                                [sym("oid"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 40]]
                            ],
                            [sym("store"), sym("i64"), sym("pp"), 0, 12352],
                            [sym("store"), sym("i64"), sym("pp"), 8, 7],
                            [sym("store"), sym("i64"), sym("pp"), 16, [sym("+"), sym("bo"), sym("off")]],
                            [sym("store"), sym("i64"), sym("pp"), 24, sym("n")],
                            [sym("store"), sym("i64"), sym("pp"), 32, sym("sg")],
                            [sym("store"), sym("i64"), sym("pp"), 40, sym("oid")],
                            [
                                sym("if"),
                                [sym("!="), sym("bk"), 7],
                                [sym("call-void"), "rt_rem_slot", [sym("+"), sym("p"), 8], sym("bk")]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_to_str",
            [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("n_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("nw"), sym("i64"), [sym("val->i64"), sym("n_v")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("ow"), 7], 0], [sym("!="), [sym("and"), sym("nw"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [
                            [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]],
                            [sym("n"), sym("i64"), [sym("sar"), sym("nw"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("n"), 0],
                                [sym("u>"), sym("n"), sym("blen")],
                                [sym("u>"), sym("off"), [sym("-"), sym("blen"), sym("n")]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 12], 1]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("n"), 0],
                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]], 0]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("n")]],
                                [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]]],
                                [sym("bk"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 8]],
                                [sym("bo"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 16]],
                                [
                                    sym("src"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("bk"), 7],
                                        [sym("+"), sym("bo"), sym("off")],
                                        [sym("+"), [sym("+"), [sym("-"), sym("bk"), 2], 16], [sym("+"), sym("bo"), sym("off")]]
                                    ]
                                ]
                            ],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                                [sym("i64->ptr"), sym("src")],
                                sym("n")
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_crc32c",
            [
                [sym("seed_v"), sym("val")],
                [sym("v"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("n_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("sw"), sym("i64"), [sym("val->i64"), sym("seed_v")]],
                    [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("nw"), sym("i64"), [sym("val->i64"), sym("n_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("sw"), 7], 0],
                        [sym("!="), [sym("and"), sym("ow"), 7], 0],
                        [sym("!="), [sym("and"), sym("nw"), 7], 0]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [
                            [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]],
                            [sym("n"), sym("i64"), [sym("sar"), sym("nw"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("n"), 0],
                                [sym("u>"), sym("n"), sym("blen")],
                                [sym("u>"), sym("off"), [sym("-"), sym("blen"), sym("n")]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 12], 1]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("c"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_crc32c_raw",
                                        [sym("and"), [sym("sar"), sym("sw"), 3], 4294967295],
                                        [sym("+"), sym("base"), sym("off")],
                                        sym("n")
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("shl"), [sym("and"), sym("c"), 4294967295], 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# R2 ext-bytes comparison and !ffi wrap leaves.
# local
def xa_air_rt_w1d_ext_bytes_ops_b():
    return [
        [
            sym("routine"),
            "rt_ext_bytes_eq",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("aw"), sym("i64"), [sym("val->i64"), sym("a")]],
                    [sym("bw"), sym("i64"), [sym("val->i64"), sym("b")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("aw"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("aw"), 5]], 0], 248],
                            64
                        ],
                        [sym("!="), [sym("and"), sym("bw"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("bw"), 5]], 0], 248],
                            64
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("ba"), sym("i64")], [sym("la"), sym("i64")]],
                    [sym("call"), "rt_ext_bytes_resolve", sym("a")],
                    [
                        sym("let-mv"),
                        [[sym("bb"), sym("i64")], [sym("lb"), sym("i64")]],
                        [sym("call"), "rt_ext_bytes_resolve", sym("b")],
                        [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), [None]]],
                        [
                            sym("if"),
                            [sym("=="), sym("la"), 0],
                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("la"), 12], 1]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w1d_eq_bytes_raw", sym("ba"), sym("la"), sym("bb"), sym("lb")], 0],
                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0]],
                            [sym("ret"), [None]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_eq_str_at",
            [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("sw"), sym("i64"), [sym("val->i64"), sym("s")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ow"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [
                            [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2]], 8]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("off"), 0],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("u>"), sym("off"), sym("blen")],
                                [sym("u>"), sym("slen"), [sym("-"), sym("blen"), sym("off")]]
                            ],
                            [sym("ret"), [None]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("slen"), 0],
                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("slen"), 12], 1]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [
                                    sym("call"),
                                    "rt_w1d_eq_bytes_raw",
                                    [sym("+"), sym("base"), sym("off")],
                                    sym("slen"),
                                    [sym("+"), [sym("-"), sym("sw"), 2], 16],
                                    sym("slen")
                                ],
                                0
                            ],
                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0]],
                            [sym("ret"), [None]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_cmp_str_range",
            [
                [sym("v"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("n_v"), sym("val")],
                [sym("key"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("nw"), sym("i64"), [sym("val->i64"), sym("n_v")]],
                    [sym("kw"), sym("i64"), [sym("val->i64"), sym("key")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("ow"), 7], 0], [sym("!="), [sym("and"), sym("nw"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("kw"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    [
                        sym("let"),
                        [
                            [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]],
                            [sym("n"), sym("i64"), [sym("sar"), sym("nw"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("n"), 0],
                                [sym("u>"), sym("n"), sym("blen")],
                                [sym("u>"), sym("off"), [sym("-"), sym("blen"), sym("n")]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("klen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("kw"), 2]], 8]],
                                [sym("mlen"), sym("i64"), [sym("if"), [sym("<"), sym("n"), sym("klen")], sym("n"), sym("klen")]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("mlen"), 12], 1]]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("p1"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]]],
                                    [
                                        sym("p2"),
                                        sym("ptr"),
                                        [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2], 16]]
                                    ],
                                    [sym("i"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("mlen")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("b1"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("p1"), sym("i"), 1, 0]]
                                            ],
                                            [
                                                sym("b2"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("p2"), sym("i"), 1, 0]]
                                            ]
                                        ],
                                        [sym("if"), [sym("<"), sym("b1"), sym("b2")], [sym("ret"), [sym("i64->val"), -8]]],
                                        [sym("if"), [sym(">"), sym("b1"), sym("b2")], [sym("ret"), [sym("i64->val"), 8]]]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [sym("if"), [sym("<"), sym("n"), sym("klen")], [sym("ret"), [sym("i64->val"), -8]]],
                                [sym("if"), [sym(">"), sym("n"), sym("klen")], [sym("ret"), [sym("i64->val"), 8]]],
                                [sym("ret"), [sym("i64->val"), 0]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_ext_bytes_wrap",
            [[sym("tok_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("impl"),
                [
                    sym("wasm32"),
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_bad_thr"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                            [sym("tw"), sym("i64"), [sym("val->i64"), sym("tok_v")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("=="), [sym("tc-load"), sym("non-main")], 2],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072]], 0], 0]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_bad_thr"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("tw"), 7], 0],
                            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("tok"), sym("i64"), [sym("sar"), sym("tw"), 3]],
                                [sym("sidx"), sym("i64"), [sym("and"), sym("tok"), 4095]],
                                [sym("gen"), sym("i64"), [sym("shr"), sym("tok"), 12]],
                                [sym("oid"), sym("i64"), [sym("tc-load"), sym("ext-bytes-owner-id")]],
                                [sym("tptr"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-ptr")]],
                                [sym("tcap"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-cap")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<="), sym("tok"), 0],
                                    [sym("=="), sym("gen"), 0],
                                    [sym("u>="), sym("gen"), 281474976710656],
                                    [sym("=="), sym("oid"), 0],
                                    [sym("=="), sym("tptr"), 0],
                                    [sym("u>="), sym("sidx"), sym("tcap")]
                                ],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6]]]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0], [sym("or"), [sym("shl"), sym("gen"), 8], 1]],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("bptr"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]],
                                        [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]],
                                        [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 48]],
                                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                                    ],
                                    [sym("store"), sym("i64"), sym("pp"), 0, 12352],
                                    [sym("store"), sym("i64"), sym("pp"), 8, 7],
                                    [sym("store"), sym("i64"), sym("pp"), 16, sym("bptr")],
                                    [sym("store"), sym("i64"), sym("pp"), 24, sym("mlen")],
                                    [sym("store"), sym("i64"), sym("pp"), 32, sym("tok")],
                                    [sym("store"), sym("i64"), sym("pp"), 40, sym("oid")],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# R2 sticky-gated deep transitive pre-scan (off-heap worklist + off-heap visited hash set, zero header writes).
# local
def xa_air_rt_w1d_ext_bytes_prescan():
    return [
        [
            sym("routine"),
            "rt_w1d_eb_vis_add",
            [
                [sym("obj"), sym("i64")],
                [sym("vp_slot"), sym("i64")],
                [sym("vc_slot"), sym("i64")],
                [sym("vn_slot"), sym("i64")],
                [sym("vm_slot"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("wasm32"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("let*"),
                        [
                            [sym("vptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vp_slot")], 0]],
                            [sym("vcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vc_slot")], 0]],
                            [sym("vcnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vn_slot")], 0]],
                            [sym("mask"), sym("i64"), [sym("-"), sym("vcap"), 1]],
                            [
                                sym("j"),
                                sym("i64"),
                                [
                                    sym("and"),
                                    [sym("shr"), [sym("*"), [sym("shr"), sym("obj"), 3], -7046029254386353131], 32],
                                    sym("mask")
                                ]
                            ],
                            [sym("k"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("vptr")], sym("j"), 8, 0]]
                        ],
                        [
                            sym("while"),
                            [sym("and"), [sym("!="), sym("k"), 0], [sym("!="), sym("k"), sym("obj")]],
                            [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1], sym("mask")]],
                            [sym("set!"), sym("k"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("vptr")], sym("j"), 8, 0]]
                        ],
                        [sym("if"), [sym("=="), sym("k"), sym("obj")], [sym("ret"), 1]],
                        [
                            sym("if"),
                            [sym("u>="), [sym("shl"), [sym("+"), sym("vcnt"), 1], 1], sym("vcap")],
                            [
                                sym("let*"),
                                [
                                    [sym("ncap"), sym("i64"), [sym("shl"), sym("vcap"), 1]],
                                    [sym("nbuf"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", [sym("shl"), sym("ncap"), 3]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("<="), sym("nbuf"), 0], [sym("u>"), sym("nbuf"), -4096]],
                                    [sym("ret"), -1]
                                ],
                                [
                                    sym("let"),
                                    [[sym("nmask"), sym("i64"), [sym("-"), sym("ncap"), 1]], [sym("i"), sym("i64"), 0]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("i"), sym("vcap")],
                                        [
                                            sym("let"),
                                            [[sym("ok"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("vptr")], sym("i"), 8, 0]]],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("ok"), 0],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("nj"),
                                                            sym("i64"),
                                                            [
                                                                sym("and"),
                                                                [sym("shr"), [sym("*"), [sym("shr"), sym("ok"), 3], -7046029254386353131], 32],
                                                                sym("nmask")
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("while"),
                                                        [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("nbuf")], sym("nj"), 8, 0], 0],
                                                        [sym("set!"), sym("nj"), [sym("and"), [sym("+"), sym("nj"), 1], sym("nmask")]]
                                                    ],
                                                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("nbuf")], sym("nj"), 8, 0, sym("ok")]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vm_slot")], 0], 0],
                                    [
                                        sym("let"),
                                        [[sym("_u"), sym("i64"), [sym("call"), "rt_pal_munmap", sym("vptr"), [sym("shl"), sym("vcap"), 3]]]],
                                        [sym("progn")]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vp_slot")], 0, sym("nbuf")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vc_slot")], 0, sym("ncap")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vm_slot")], 0, 1],
                                [sym("set!"), sym("vptr"), sym("nbuf")],
                                [sym("set!"), sym("mask"), [sym("-"), sym("ncap"), 1]],
                                [
                                    sym("set!"),
                                    sym("j"),
                                    [
                                        sym("and"),
                                        [sym("shr"), [sym("*"), [sym("shr"), sym("obj"), 3], -7046029254386353131], 32],
                                        sym("mask")
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("vptr")], sym("j"), 8, 0], 0],
                                    [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1], sym("mask")]]
                                ]
                            ]
                        ],
                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("vptr")], sym("j"), 8, 0, sym("obj")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vn_slot")], 0, [sym("+"), sym("vcnt"), 1]],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_prescan_no_host_chk",
            [[sym("root_i"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("wasm32"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("and"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0],
                                2
                            ],
                            0
                        ],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("rtg"), sym("i64"), [sym("and"), sym("root_i"), 7]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("rtg"), 0], [sym("=="), sym("root_i"), 7], [sym("=="), sym("rtg"), 3]],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("wl_stk"), sym("ptr"), [sym("alloca"), 512]],
                            [sym("vis_stk"), sym("ptr"), [sym("alloca"), 1024]],
                            [sym("vp_slot"), sym("ptr"), [sym("alloca"), 8]],
                            [sym("vc_slot"), sym("ptr"), [sym("alloca"), 8]],
                            [sym("vn_slot"), sym("ptr"), [sym("alloca"), 8]],
                            [sym("vm_slot"), sym("ptr"), [sym("alloca"), 8]],
                            [sym("wl_ptr"), sym("i64"), [sym("ptr->i64"), sym("wl_stk")]],
                            [sym("wl_cap"), sym("i64"), 64],
                            [sym("wl_len"), sym("i64"), 1],
                            [sym("wl_mmap"), sym("i64"), 0],
                            [sym("found"), sym("i64"), 0]
                        ],
                        [sym("memset"), sym("vis_stk"), [sym("trunc"), sym("i8"), 0], 1024],
                        [sym("store"), sym("i64"), sym("vp_slot"), 0, [sym("ptr->i64"), sym("vis_stk")]],
                        [sym("store"), sym("i64"), sym("vc_slot"), 0, 128],
                        [sym("store"), sym("i64"), sym("vn_slot"), 0, 0],
                        [sym("store"), sym("i64"), sym("vm_slot"), 0, 0],
                        [sym("store"), sym("i64"), sym("wl_stk"), 0, sym("root_i")],
                        [
                            sym("while"),
                            [sym("and"), [sym("=="), sym("found"), 0], [sym(">"), sym("wl_len"), 0]],
                            [sym("set!"), sym("wl_len"), [sym("-"), sym("wl_len"), 1]],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("w"),
                                        sym("i64"),
                                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("wl_ptr")], sym("wl_len"), 8, 0]
                                    ],
                                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("tg"), 0], [sym("=="), sym("w"), 7], [sym("=="), sym("tg"), 3]],
                                    [sym("continue")]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("obj"), sym("i64"), [sym("-"), sym("w"), sym("tg")]],
                                        [
                                            sym("seen"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_w1d_eb_vis_add",
                                                sym("obj"),
                                                [sym("ptr->i64"), sym("vp_slot")],
                                                [sym("ptr->i64"), sym("vc_slot")],
                                                [sym("ptr->i64"), sym("vn_slot")],
                                                [sym("ptr->i64"), sym("vm_slot")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("seen"), 0],
                                        [sym("progn"), [sym("set!"), sym("found"), 1], [sym("break")]]
                                    ],
                                    [sym("if"), [sym("!="), sym("seen"), 0], [sym("continue")]],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]],
                                            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]],
                                            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]],
                                            [sym("sb"), sym("i64"), 0],
                                            [sym("se"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("=="), sym("sub"), 96],
                                                [
                                                    sym("and"),
                                                    [sym("=="), sym("sub"), 64],
                                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8], 7]
                                                ]
                                            ],
                                            [sym("progn"), [sym("set!"), sym("found"), 1], [sym("break")]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("sub"), 8],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("sb"), [sym("+"), sym("obj"), 8]],
                                                [sym("set!"), sym("se"), [sym("+"), sym("obj"), 24]]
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
                                                    [sym("set!"), sym("sb"), [sym("+"), sym("obj"), 8]],
                                                    [sym("set!"), sym("se"), [sym("+"), sym("obj"), 16]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("sub"), 168],
                                                    [
                                                        sym("progn"),
                                                        [sym("set!"), sym("sb"), [sym("+"), sym("obj"), 16]],
                                                        [sym("set!"), sym("se"), [sym("+"), sym("obj"), 24]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("sub"), 32],
                                                        [
                                                            sym("progn"),
                                                            [sym("set!"), sym("sb"), [sym("+"), sym("obj"), 32]],
                                                            [sym("set!"), sym("se"), [sym("+"), sym("obj"), sym("totb")]]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("sub"), 104],
                                                            [
                                                                sym("progn"),
                                                                [sym("set!"), sym("sb"), [sym("+"), sym("obj"), 16]],
                                                                [
                                                                    sym("set!"),
                                                                    sym("se"),
                                                                    [
                                                                        sym("+"),
                                                                        [sym("+"), sym("obj"), 16],
                                                                        [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8], 3]
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("=="), sym("sub"), 232],
                                                                [
                                                                    sym("progn"),
                                                                    [sym("set!"), sym("sb"), [sym("+"), sym("obj"), 16]],
                                                                    [sym("set!"), sym("se"), [sym("+"), sym("obj"), sym("totb")]]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("u<"), sym("sb"), sym("se")],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("cw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0]],
                                                    [sym("ctg"), sym("i64"), [sym("and"), sym("cw"), 7]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym("!="), sym("ctg"), 0], [sym("!="), sym("cw"), 7], [sym("!="), sym("ctg"), 3]],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("if"),
                                                            [sym(">="), sym("wl_len"), sym("wl_cap")],
                                                            [
                                                                sym("let*"),
                                                                [
                                                                    [sym("ncap"), sym("i64"), [sym("shl"), sym("wl_cap"), 1]],
                                                                    [sym("nbuf"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", [sym("shl"), sym("ncap"), 3]]]
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("or"), [sym("<="), sym("nbuf"), 0], [sym("u>"), sym("nbuf"), -4096]],
                                                                    [sym("progn"), [sym("set!"), sym("found"), 1], [sym("break")]]
                                                                ],
                                                                [
                                                                    sym("memcpy"),
                                                                    [sym("i64->ptr"), sym("nbuf")],
                                                                    [sym("i64->ptr"), sym("wl_ptr")],
                                                                    [sym("shl"), sym("wl_len"), 3]
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("!="), sym("wl_mmap"), 0],
                                                                    [
                                                                        sym("let"),
                                                                        [
                                                                            [
                                                                                sym("_u1"),
                                                                                sym("i64"),
                                                                                [sym("call"), "rt_pal_munmap", sym("wl_ptr"), [sym("shl"), sym("wl_cap"), 3]]
                                                                            ]
                                                                        ],
                                                                        [sym("progn")]
                                                                    ]
                                                                ],
                                                                [sym("set!"), sym("wl_ptr"), sym("nbuf")],
                                                                [sym("set!"), sym("wl_cap"), sym("ncap")],
                                                                [sym("set!"), sym("wl_mmap"), 1]
                                                            ]
                                                        ],
                                                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("wl_ptr")], sym("wl_len"), 8, 0, sym("cw")],
                                                        [sym("set!"), sym("wl_len"), [sym("+"), sym("wl_len"), 1]]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("sb"), [sym("+"), sym("sb"), 8]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("wl_mmap"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("_u2"),
                                        sym("i64"),
                                        [sym("call"), "rt_pal_munmap", sym("wl_ptr"), [sym("shl"), sym("wl_cap"), 3]]
                                    ]
                                ],
                                [sym("progn")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), sym("vm_slot"), 0], 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("_u3"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_pal_munmap",
                                            [sym("load"), sym("i64"), sym("vp_slot"), 0],
                                            [sym("shl"), [sym("load"), sym("i64"), sym("vc_slot"), 0], 3]
                                        ]
                                    ]
                                ],
                                [sym("progn")]
                            ]
                        ],
                        [sym("ret"), sym("found")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_prescan_no_host",
            [[sym("root_i"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("wasm32"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("and"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0],
                                2
                            ],
                            0
                        ],
                        [sym("ret")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_ext_bytes_prescan_no_host_chk", sym("root_i")], 0],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_escape"]]
                    ],
                    [sym("ret")]
                ]
            ]
        ]
    ]

# Windows x64 2-accumulator AVX2+FMA arm of `rt_w1x_f32_dot_ext_simd` (stays within Win64's 6 volatile xmm0..xmm5).
# local
def xa_air_rt_w1d_ext_bytes_f32_dot_win():
    return [
        sym("windows"),
        [
            sym("let"),
            [
                [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
                [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
                [sym("k"), sym("i64"), 0],
                [sym("acc"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [
                        sym("!="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                        0
                    ],
                    [sym(">="), sym("dim"), 8]
                ],
                [
                    sym("let"),
                    [
                        [sym("y0"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("y1"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("lim16")],
                        [
                            sym("set!"),
                            sym("y0"),
                            [
                                sym("vfma"),
                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                sym("y0")
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("y1"),
                            [
                                sym("vfma"),
                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                sym("y1")
                            ]
                        ],
                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64]],
                        [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                    ],
                    [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("k"), 8], sym("dim")],
                        [
                            sym("progn"),
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                    sym("y0")
                                ]
                            ],
                            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32]],
                            [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("sv"), [sym("vec"), sym("f32"), 8], [sym("vadd"), sym("y0"), sym("y1")]],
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
                            [
                                sym("hv"),
                                [sym("vec"), sym("f64"), 2],
                                [
                                    sym("vadd"),
                                    [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 0],
                                    [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 1]
                                ]
                            ]
                        ],
                        [sym("vzeroupper")],
                        [
                            sym("set!"),
                            sym("acc"),
                            [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0], [sym("vget"), sym("f64"), sym("hv"), 1]]
                        ]
                    ]
                ]
            ],
            [
                sym("while"),
                [sym("<"), sym("k"), sym("dim")],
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
            [sym("ret"), sym("acc")]
        ]
    ]

# Wave P2-1b SIMD f32 dot kernel over unaligned raw byte pointer `pa` (`ext-bytes`) and `pb` (`f32-vec`).
# local
def xa_air_rt_w1d_ext_bytes_f32_dot_simd():
    return [
        [
            sym("routine"),
            "rt_w1x_f32_dot_ext_simd",
            [[sym("pa_i"), sym("i64")], [sym("pb_i"), sym("i64")], [sym("dim"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                xa_air_rt_w1d_ext_bytes_f32_dot_win(),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
                            [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
                            [sym("k"), sym("i64"), 0],
                            [sym("acc"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [
                                    sym("!="),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                    0
                                ],
                                [sym(">="), sym("dim"), 8]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("y0"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                                    [sym("y1"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                                    [sym("y2"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                                    [sym("y3"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]]
                                ],
                                [
                                    sym("let"),
                                    [[sym("lim64"), sym("i64"), [sym("and"), sym("dim"), -64]]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("k"), sym("lim64")],
                                        [
                                            sym("set!"),
                                            sym("y0"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                sym("y0")
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("y1"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                                sym("y1")
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("y2"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 64],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 64],
                                                sym("y2")
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("y3"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 96],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 96],
                                                sym("y3")
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("y0"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 128],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 128],
                                                sym("y0")
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("y1"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 160],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 160],
                                                sym("y1")
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("y2"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 192],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 192],
                                                sym("y2")
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("y3"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 224],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 224],
                                                sym("y3")
                                            ]
                                        ],
                                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 256]],
                                        [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 256]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 64]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("k"), 32], sym("dim")],
                                    [
                                        sym("progn"),
                                        [
                                            sym("set!"),
                                            sym("y0"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                sym("y0")
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("y1"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                                sym("y1")
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("y2"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 64],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 64],
                                                sym("y2")
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("y3"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 96],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 96],
                                                sym("y3")
                                            ]
                                        ],
                                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 128]],
                                        [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 128]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 32]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("k"), 16], sym("dim")],
                                    [
                                        sym("progn"),
                                        [
                                            sym("set!"),
                                            sym("y0"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                sym("y0")
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("y1"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                                sym("y1")
                                            ]
                                        ],
                                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64]],
                                        [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("k"), 8], sym("dim")],
                                    [
                                        sym("progn"),
                                        [
                                            sym("set!"),
                                            sym("y0"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                sym("y0")
                                            ]
                                        ],
                                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32]],
                                        [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("sv"),
                                            [sym("vec"), sym("f32"), 8],
                                            [sym("vadd"), [sym("vadd"), sym("y0"), sym("y2")], [sym("vadd"), sym("y1"), sym("y3")]]
                                        ],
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
                                        [
                                            sym("hv"),
                                            [sym("vec"), sym("f64"), 2],
                                            [
                                                sym("vadd"),
                                                [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 0],
                                                [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 1]
                                            ]
                                        ]
                                    ],
                                    [sym("vzeroupper")],
                                    [
                                        sym("set!"),
                                        sym("acc"),
                                        [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0], [sym("vget"), sym("f64"), sym("hv"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("dim")],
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
                        [sym("ret"), sym("acc")]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
                            [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
                            [sym("n0"), [sym("vec"), sym("f32"), 4], [sym("vzero"), [sym("vec"), sym("f32"), 4]]],
                            [sym("n1"), [sym("vec"), sym("f32"), 4], [sym("vzero"), [sym("vec"), sym("f32"), 4]]],
                            [sym("n2"), [sym("vec"), sym("f32"), 4], [sym("vzero"), [sym("vec"), sym("f32"), 4]]],
                            [sym("n3"), [sym("vec"), sym("f32"), 4], [sym("vzero"), [sym("vec"), sym("f32"), 4]]],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16]],
                            [sym("k"), sym("i64"), 0],
                            [sym("acc"), sym("f64"), [sym("f"), 0.0]]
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
                                    [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 0],
                                    sym("n0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("n1"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 16],
                                    [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 16],
                                    sym("n1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("n2"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 32],
                                    [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 32],
                                    sym("n2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("n3"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 48],
                                    [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 48],
                                    sym("n3")
                                ]
                            ],
                            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64]],
                            [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64]],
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
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 0],
                                        sym("n0")
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("n1"),
                                    [
                                        sym("vfma"),
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 16],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 16],
                                        sym("n1")
                                    ]
                                ],
                                [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32]],
                                [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("dim")],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("n0"),
                                    [
                                        sym("vfma"),
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 0],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 0],
                                        sym("n0")
                                    ]
                                ],
                                [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 16]],
                                [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 16]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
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
                                sym("acc"),
                                [sym("fadd"), [sym("vget"), sym("f64"), sym("h"), 0], [sym("vget"), sym("f64"), sym("h"), 1]]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("dim")],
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
                        [sym("ret"), sym("acc")]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
                            [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
                            [sym("k"), sym("i64"), 0],
                            [sym("acc"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("dim")],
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
                        [sym("ret"), sym("acc")]
                    ]
                ]
            ]
        ]
    ]

# Windows x64 2-accumulator AVX2+FMA arm of `rt_w1x_f32_l2_ext_simd` (peak 5 YMMs, fits Win64 xmm0..xmm5).
# local
def xa_air_rt_w1d_ext_bytes_f32_l2_win():
    return [
        sym("windows"),
        [
            sym("let"),
            [
                [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
                [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
                [sym("k"), sym("i64"), 0],
                [sym("acc"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [
                        sym("!="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                        0
                    ],
                    [sym(">="), sym("dim"), 8]
                ],
                [
                    sym("let"),
                    [
                        [sym("y0"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("y1"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [
                            sym("neg1"),
                            [sym("vec"), sym("f32"), 8],
                            [sym("vbcast"), [sym("vec"), sym("f32"), 8], [sym("f64->f32"), [sym("f"), -1.0]]]
                        ],
                        [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("lim16")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("d0"),
                                    [sym("vec"), sym("f32"), 8],
                                    [
                                        sym("vfma"),
                                        sym("neg1"),
                                        [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                        [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("y0"), [sym("vfma"), sym("d0"), sym("d0"), sym("y0")]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("d1"),
                                    [sym("vec"), sym("f32"), 8],
                                    [
                                        sym("vfma"),
                                        sym("neg1"),
                                        [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                        [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 32]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("y1"), [sym("vfma"), sym("d1"), sym("d1"), sym("y1")]]
                        ],
                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64]],
                        [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                    ],
                    [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("k"), 8], sym("dim")],
                        [
                            sym("progn"),
                            [
                                sym("let"),
                                [
                                    [
                                        sym("d0"),
                                        [sym("vec"), sym("f32"), 8],
                                        [
                                            sym("vfma"),
                                            sym("neg1"),
                                            [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                            [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("y0"), [sym("vfma"), sym("d0"), sym("d0"), sym("y0")]]
                            ],
                            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32]],
                            [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("sv"), [sym("vec"), sym("f32"), 8], [sym("vadd"), sym("y0"), sym("y1")]],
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
                            [
                                sym("hv"),
                                [sym("vec"), sym("f64"), 2],
                                [
                                    sym("vadd"),
                                    [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 0],
                                    [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 1]
                                ]
                            ]
                        ],
                        [sym("vzeroupper")],
                        [
                            sym("set!"),
                            sym("acc"),
                            [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0], [sym("vget"), sym("f64"), sym("hv"), 1]]
                        ]
                    ]
                ]
            ],
            [
                sym("while"),
                [sym("<"), sym("k"), sym("dim")],
                [
                    sym("let"),
                    [
                        [
                            sym("df"),
                            sym("f64"),
                            [
                                sym("fsub"),
                                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0]],
                                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("acc"), [sym("fadd"), sym("acc"), [sym("fmul"), sym("df"), sym("df")]]]
                ],
                [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4]],
                [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4]],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
            ],
            [sym("ret"), sym("acc")]
        ]
    ]

# Wave P2-1b SIMD f32 squared L2 kernel over unaligned raw byte pointer `pa` (`ext-bytes`) and `pb` (`f32-vec`).
# local
def xa_air_rt_w1d_ext_bytes_f32_l2_simd():
    return [
        [
            sym("routine"),
            "rt_w1x_f32_l2_ext_simd",
            [[sym("pa_i"), sym("i64")], [sym("pb_i"), sym("i64")], [sym("dim"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                xa_air_rt_w1d_ext_bytes_f32_l2_win(),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
                            [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
                            [sym("k"), sym("i64"), 0],
                            [sym("acc"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [
                                    sym("!="),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                    0
                                ],
                                [sym(">="), sym("dim"), 8]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("y0"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                                    [sym("y1"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                                    [sym("y2"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                                    [sym("y3"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                                    [
                                        sym("neg1"),
                                        [sym("vec"), sym("f32"), 8],
                                        [sym("vbcast"), [sym("vec"), sym("f32"), 8], [sym("f64->f32"), [sym("f"), -1.0]]]
                                    ],
                                    [sym("lim32"), sym("i64"), [sym("and"), sym("dim"), -32]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("lim32")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("d0"),
                                                [sym("vec"), sym("f32"), 8],
                                                [
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0]
                                                ]
                                            ],
                                            [
                                                sym("d1"),
                                                [sym("vec"), sym("f32"), 8],
                                                [
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 32]
                                                ]
                                            ],
                                            [
                                                sym("d2"),
                                                [sym("vec"), sym("f32"), 8],
                                                [
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 64],
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 64]
                                                ]
                                            ],
                                            [
                                                sym("d3"),
                                                [sym("vec"), sym("f32"), 8],
                                                [
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 96],
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 96]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("y0"), [sym("vfma"), sym("d0"), sym("d0"), sym("y0")]],
                                        [sym("set!"), sym("y1"), [sym("vfma"), sym("d1"), sym("d1"), sym("y1")]],
                                        [sym("set!"), sym("y2"), [sym("vfma"), sym("d2"), sym("d2"), sym("y2")]],
                                        [sym("set!"), sym("y3"), [sym("vfma"), sym("d3"), sym("d3"), sym("y3")]]
                                    ],
                                    [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 128]],
                                    [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 128]],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 32]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("k"), 16], sym("dim")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("d0"),
                                                [sym("vec"), sym("f32"), 8],
                                                [
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0]
                                                ]
                                            ],
                                            [
                                                sym("d1"),
                                                [sym("vec"), sym("f32"), 8],
                                                [
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 32]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("y0"), [sym("vfma"), sym("d0"), sym("d0"), sym("y0")]],
                                        [sym("set!"), sym("y1"), [sym("vfma"), sym("d1"), sym("d1"), sym("y1")]],
                                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64]],
                                        [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("k"), 8], sym("dim")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("d0"),
                                                [sym("vec"), sym("f32"), 8],
                                                [
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("y0"), [sym("vfma"), sym("d0"), sym("d0"), sym("y0")]],
                                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32]],
                                        [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("sv"),
                                            [sym("vec"), sym("f32"), 8],
                                            [sym("vadd"), [sym("vadd"), sym("y0"), sym("y2")], [sym("vadd"), sym("y1"), sym("y3")]]
                                        ],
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
                                        [
                                            sym("hv"),
                                            [sym("vec"), sym("f64"), 2],
                                            [
                                                sym("vadd"),
                                                [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 0],
                                                [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 1]
                                            ]
                                        ]
                                    ],
                                    [sym("vzeroupper")],
                                    [
                                        sym("set!"),
                                        sym("acc"),
                                        [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0], [sym("vget"), sym("f64"), sym("hv"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("dim")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("df"),
                                        sym("f64"),
                                        [
                                            sym("fsub"),
                                            [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0]],
                                            [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0]]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("acc"), [sym("fadd"), sym("acc"), [sym("fmul"), sym("df"), sym("df")]]]
                            ],
                            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4]],
                            [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("acc")]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
                            [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
                            [sym("n0"), [sym("vec"), sym("f32"), 4], [sym("vzero"), [sym("vec"), sym("f32"), 4]]],
                            [sym("n1"), [sym("vec"), sym("f32"), 4], [sym("vzero"), [sym("vec"), sym("f32"), 4]]],
                            [sym("n2"), [sym("vec"), sym("f32"), 4], [sym("vzero"), [sym("vec"), sym("f32"), 4]]],
                            [sym("n3"), [sym("vec"), sym("f32"), 4], [sym("vzero"), [sym("vec"), sym("f32"), 4]]],
                            [
                                sym("neg1"),
                                [sym("vec"), sym("f32"), 4],
                                [sym("vbcast"), [sym("vec"), sym("f32"), 4], [sym("f64->f32"), [sym("f"), -1.0]]]
                            ],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16]],
                            [sym("k"), sym("i64"), 0],
                            [sym("acc"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("d0"),
                                        [sym("vec"), sym("f32"), 4],
                                        [
                                            sym("vfma"),
                                            sym("neg1"),
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 0],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 0]
                                        ]
                                    ],
                                    [
                                        sym("d1"),
                                        [sym("vec"), sym("f32"), 4],
                                        [
                                            sym("vfma"),
                                            sym("neg1"),
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 16],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 16]
                                        ]
                                    ],
                                    [
                                        sym("d2"),
                                        [sym("vec"), sym("f32"), 4],
                                        [
                                            sym("vfma"),
                                            sym("neg1"),
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 32],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 32]
                                        ]
                                    ],
                                    [
                                        sym("d3"),
                                        [sym("vec"), sym("f32"), 4],
                                        [
                                            sym("vfma"),
                                            sym("neg1"),
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 48],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 48]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("n0"), [sym("vfma"), sym("d0"), sym("d0"), sym("n0")]],
                                [sym("set!"), sym("n1"), [sym("vfma"), sym("d1"), sym("d1"), sym("n1")]],
                                [sym("set!"), sym("n2"), [sym("vfma"), sym("d2"), sym("d2"), sym("n2")]],
                                [sym("set!"), sym("n3"), [sym("vfma"), sym("d3"), sym("d3"), sym("n3")]]
                            ],
                            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64]],
                            [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                        ],
                        [
                            sym("if"),
                            [sym("<="), [sym("+"), sym("k"), 8], sym("dim")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("d0"),
                                        [sym("vec"), sym("f32"), 4],
                                        [
                                            sym("vfma"),
                                            sym("neg1"),
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 0],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 0]
                                        ]
                                    ],
                                    [
                                        sym("d1"),
                                        [sym("vec"), sym("f32"), 4],
                                        [
                                            sym("vfma"),
                                            sym("neg1"),
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 16],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 16]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("n0"), [sym("vfma"), sym("d0"), sym("d0"), sym("n0")]],
                                [sym("set!"), sym("n1"), [sym("vfma"), sym("d1"), sym("d1"), sym("n1")]],
                                [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32]],
                                [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("dim")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("d0"),
                                        [sym("vec"), sym("f32"), 4],
                                        [
                                            sym("vfma"),
                                            sym("neg1"),
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pb"), 0],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("pa"), 0]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("n0"), [sym("vfma"), sym("d0"), sym("d0"), sym("n0")]],
                                [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 16]],
                                [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 16]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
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
                                sym("acc"),
                                [sym("fadd"), [sym("vget"), sym("f64"), sym("h"), 0], [sym("vget"), sym("f64"), sym("h"), 1]]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("dim")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("df"),
                                        sym("f64"),
                                        [
                                            sym("fsub"),
                                            [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0]],
                                            [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0]]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("acc"), [sym("fadd"), sym("acc"), [sym("fmul"), sym("df"), sym("df")]]]
                            ],
                            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4]],
                            [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("acc")]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
                            [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
                            [sym("k"), sym("i64"), 0],
                            [sym("acc"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("dim")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("df"),
                                        sym("f64"),
                                        [
                                            sym("fsub"),
                                            [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0]],
                                            [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0]]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("acc"), [sym("fadd"), sym("acc"), [sym("fmul"), sym("df"), sym("df")]]]
                            ],
                            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4]],
                            [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("acc")]
                    ]
                ]
            ]
        ]
    ]

# Wave P2-1b `ext-bytes-f32-{dot,l2}-at` boxed and unboxed (`nogc`) entry points.
# local
def xa_air_rt_w1d_ext_bytes_f32_api():
    return [
        [
            sym("routine"),
            "rt_ext_bytes_f32_dot_at_u",
            [
                [sym("v"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("q"), sym("val")],
                [sym("dim_v"), sym("val")]
            ],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("qw"), sym("i64"), [sym("val->i64"), sym("q")]],
                    [sym("dw"), sym("i64"), [sym("val->i64"), sym("dim_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("vw"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5]], 0], 248],
                            64
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [sym("f"), 0.0]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ow"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [sym("f"), 0.0]]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("qw"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("qw"), 5]], 0], 248],
                            88
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [sym("f"), 0.0]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [sym("f"), 0.0]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5]]],
                        [sym("bk"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]],
                        [sym("bo"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16]],
                        [sym("blen"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 24]],
                        [sym("base"), sym("i64"), [sym("+"), [sym("+"), [sym("-"), sym("bk"), 2], 16], sym("bo")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("bk"), 7],
                        [
                            sym("impl"),
                            [
                                sym("wasm32"),
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                                    [sym("ret"), [sym("f"), 0.0]]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("let*"),
                                    [
                                        [sym("oid"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 40]],
                                        [sym("sg"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 32]],
                                        [sym("sidx"), sym("i64"), [sym("and"), sym("sg"), 4095]],
                                        [sym("egen"), sym("i64"), [sym("shr"), sym("sg"), 12]],
                                        [sym("tptr"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-ptr")]],
                                        [sym("tcap"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-cap")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("oid"), [sym("tc-load"), sym("ext-bytes-owner-id")]],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_wrong_thr"]],
                                            [sym("ret"), [sym("f"), 0.0]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("=="), sym("tptr"), 0],
                                            [sym("u>="), sym("sidx"), sym("tcap")],
                                            [
                                                sym("!="),
                                                [
                                                    sym("load"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6]]],
                                                    0
                                                ],
                                                [sym("or"), [sym("shl"), sym("egen"), 8], 1]
                                            ]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                                            [sym("ret"), [sym("f"), 0.0]]
                                        ]
                                    ],
                                    [sym("set!"), sym("base"), sym("bo")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]],
                            [sym("dim"), sym("i64"), [sym("sar"), sym("dw"), 3]],
                            [sym("qlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("qw"), 5]], 8]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("dim"), 0],
                                [sym(">"), sym("dim"), sym("qlen")],
                                [sym(">"), sym("dim"), 268435456]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [sym("f"), 0.0]]]
                        ],
                        [
                            sym("let"),
                            [[sym("nbytes"), sym("i64"), [sym("shl"), sym("dim"), 2]]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("u>"), sym("nbytes"), sym("blen")],
                                    [sym("u>"), sym("off"), [sym("-"), sym("blen"), sym("nbytes")]]
                                ],
                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [sym("f"), 0.0]]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("dim"), 8], 1]]
                        ],
                        [sym("if"), [sym("=="), sym("dim"), 0], [sym("ret"), [sym("f"), 0.0]]],
                        [
                            sym("tailcall"),
                            "rt_w1x_f32_dot_ext_simd",
                            [sym("+"), sym("base"), sym("off")],
                            [sym("+"), sym("qw"), 11],
                            sym("dim")
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_f32_l2_at_u",
            [
                [sym("v"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("q"), sym("val")],
                [sym("dim_v"), sym("val")]
            ],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("qw"), sym("i64"), [sym("val->i64"), sym("q")]],
                    [sym("dw"), sym("i64"), [sym("val->i64"), sym("dim_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("vw"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5]], 0], 248],
                            64
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [sym("f"), 0.0]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ow"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [sym("f"), 0.0]]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("qw"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("qw"), 5]], 0], 248],
                            88
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [sym("f"), 0.0]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [sym("f"), 0.0]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5]]],
                        [sym("bk"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]],
                        [sym("bo"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16]],
                        [sym("blen"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 24]],
                        [sym("base"), sym("i64"), [sym("+"), [sym("+"), [sym("-"), sym("bk"), 2], 16], sym("bo")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("bk"), 7],
                        [
                            sym("impl"),
                            [
                                sym("wasm32"),
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                                    [sym("ret"), [sym("f"), 0.0]]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("let*"),
                                    [
                                        [sym("oid"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 40]],
                                        [sym("sg"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 32]],
                                        [sym("sidx"), sym("i64"), [sym("and"), sym("sg"), 4095]],
                                        [sym("egen"), sym("i64"), [sym("shr"), sym("sg"), 12]],
                                        [sym("tptr"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-ptr")]],
                                        [sym("tcap"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-cap")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("oid"), [sym("tc-load"), sym("ext-bytes-owner-id")]],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_wrong_thr"]],
                                            [sym("ret"), [sym("f"), 0.0]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("=="), sym("tptr"), 0],
                                            [sym("u>="), sym("sidx"), sym("tcap")],
                                            [
                                                sym("!="),
                                                [
                                                    sym("load"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6]]],
                                                    0
                                                ],
                                                [sym("or"), [sym("shl"), sym("egen"), 8], 1]
                                            ]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                                            [sym("ret"), [sym("f"), 0.0]]
                                        ]
                                    ],
                                    [sym("set!"), sym("base"), sym("bo")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3]],
                            [sym("dim"), sym("i64"), [sym("sar"), sym("dw"), 3]],
                            [sym("qlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("qw"), 5]], 8]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("dim"), 0],
                                [sym(">"), sym("dim"), sym("qlen")],
                                [sym(">"), sym("dim"), 268435456]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [sym("f"), 0.0]]]
                        ],
                        [
                            sym("let"),
                            [[sym("nbytes"), sym("i64"), [sym("shl"), sym("dim"), 2]]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("u>"), sym("nbytes"), sym("blen")],
                                    [sym("u>"), sym("off"), [sym("-"), sym("blen"), sym("nbytes")]]
                                ],
                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [sym("f"), 0.0]]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("dim"), 8], 1]]
                        ],
                        [sym("if"), [sym("=="), sym("dim"), 0], [sym("ret"), [sym("f"), 0.0]]],
                        [
                            sym("tailcall"),
                            "rt_w1x_f32_l2_ext_simd",
                            [sym("+"), sym("base"), sym("off")],
                            [sym("+"), sym("qw"), 11],
                            sym("dim")
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_f32_dot_at",
            [
                [sym("v"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("q"), sym("val")],
                [sym("dim_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("s"),
                        sym("f64"),
                        [sym("call"), "rt_ext_bytes_f32_dot_at_u", sym("v"), sym("off_v"), sym("q"), sym("dim_v")]
                    ]
                ],
                [sym("tailcall"), "rt_f64_box", sym("s")]
            ]
        ],
        [
            sym("routine"),
            "rt_ext_bytes_f32_l2_at",
            [
                [sym("v"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("q"), sym("val")],
                [sym("dim_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("s"),
                        sym("f64"),
                        [sym("call"), "rt_ext_bytes_f32_l2_at_u", sym("v"), sym("off_v"), sym("q"), sym("dim_v")]
                    ]
                ],
                [sym("tailcall"), "rt_f64_box", sym("s")]
            ]
        ]
    ]

# Wave P2-1b batched gather-dot API (`ext-bytes-f32-dot-batch`) reusing 4-row AVX2+FMA / NEON `rt_w1d_f32_dots`.
# local
def xa_air_rt_w1d_ext_bytes_f32_batch_api():
    return [
        [
            sym("routine"),
            "rt_w1d_eb_f32_dots_chk",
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
            [sym("i64")],
            [
                sym("let"),
                [
                    [sym("wq"), sym("i64"), [sym("val->i64"), sym("q")]],
                    [sym("we"), sym("i64"), [sym("val->i64"), sym("eb")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("bo_v")]],
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("dim_v")]],
                    [sym("wr"), sym("i64"), [sym("val->i64"), sym("rs_v")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("ids")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("cnt_v")]],
                    [sym("wt"), sym("i64"), [sym("val->i64"), sym("out")]]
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
                        [sym("!="), [sym("and"), sym("we"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], -5], 248], 64]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), 0]]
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
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wt"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wt")], -5], 248], 56]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f64v", sym("wt")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                sym("wb"),
                                [sym("or"), sym("wd"), [sym("or"), sym("wr"), [sym("or"), sym("wo"), sym("wc")]]]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let-mv"),
                    [[sym("_base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    [
                        sym("let"),
                        [
                            [sym("bo"), sym("i64"), [sym("sar"), sym("wb"), 3]],
                            [sym("dim"), sym("i64"), [sym("sar"), sym("wd"), 3]],
                            [sym("rs"), sym("i64"), [sym("sar"), sym("wr"), 3]],
                            [sym("off"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                            [sym("cnt"), sym("i64"), [sym("sar"), sym("wc"), 3]],
                            [sym("qlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], 3]],
                            [sym("ilen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], 3]],
                            [sym("olen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wt")], 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("bo"), 0],
                                [sym(">"), sym("bo"), sym("blen")],
                                [sym("<"), sym("dim"), 0],
                                [sym(">"), sym("dim"), sym("qlen")],
                                [sym(">"), sym("dim"), 268435456],
                                [sym("<"), sym("rs"), 0],
                                [sym(">"), sym("rs"), 268435456],
                                [sym("<"), sym("cnt"), 0],
                                [sym(">"), sym("cnt"), sym("olen")],
                                [sym("<"), sym("off"), 0],
                                [sym(">"), sym("off"), sym("ilen")],
                                [sym(">"), sym("cnt"), [sym("-"), sym("ilen"), sym("off")]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("cnt"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("avail"), sym("i64"), [sym("-"), sym("blen"), sym("bo")]],
                                    [sym("dbytes"), sym("i64"), [sym("shl"), sym("dim"), 2]]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("dbytes"), sym("avail")],
                                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("max_off"), sym("i64"), [sym("-"), sym("avail"), sym("dbytes")]],
                                        [sym("sbytes"), sym("i64"), [sym("shl"), sym("rs"), 2]],
                                        [
                                            sym("max_id"),
                                            sym("i64"),
                                            [sym("if"), [sym("=="), sym("sbytes"), 0], 2147483647, [sym("udiv"), sym("max_off"), sym("sbytes")]]
                                        ],
                                        [sym("ip"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wi"), 11]]],
                                        [sym("i"), sym("i64"), 0]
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
                                                [sym("or"), [sym("<"), sym("id"), 0], [sym(">"), sym("id"), sym("max_id")]],
                                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                                            ]
                                        ],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                [sym("+"), 1, [sym("*"), sym("cnt"), [sym("+"), [sym("shr"), sym("dim"), 4], 1]]]
                            ]
                        ],
                        [sym("ret"), 1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_ext_bytes_f32_dot_batch",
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
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0], -5]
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
                        [sym("+"), sym("p"), 16]
                    ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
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
                [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0],
                [
                    sym("tailcall"),
                    "rt_b_ext_bytes_f32_dot_batch",
                    sym("q"),
                    sym("eb"),
                    sym("bo_v"),
                    sym("dim_v"),
                    sym("rs_v"),
                    sym("ids"),
                    sym("off_v"),
                    sym("cnt_v"),
                    sym("out")
                ]
            ],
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
                    [sym("+"), [sym("val->i64"), sym("out")], 11]
                ]
            ],
            [sym("ret"), sym("out")]
        ]
    ]

# Contiguous 1-row sequential AVX2+FMA driver for `rt_w1d_f32_dots` (`idp == 0`): processes rows strictly one-by-one
# to saturate L3/DRAM hardware stream prefetchers while batching 4 sequential rows per `vzeroupper` (zero AVX-SSE
# transitions, 4x fewer `vzeroupper`s, incremental pointer stride, and 100% canonical 16-lane reduction order).
# local
def xa_air_rt_w1d_f32_dots_seq_x64():
    return [
        [
            sym("routine"),
            "rt_w1d_f32_dots_seq_x64",
            [
                [sym("qp"), sym("i64")],
                [sym("fp"), sym("i64")],
                [sym("dim"), sym("i64")],
                [sym("rb4"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("op"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("windows"), [sym("ret")]],
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16]],
                            [sym("lim8"), sym("i64"), [sym("and"), sym("dim"), -8]],
                            [sym("rem"), sym("i64"), [sym("-"), sym("dim"), [sym("and"), sym("dim"), -8]]],
                            [sym("i"), sym("i64"), 0],
                            [sym("rowp"), sym("i64"), sym("fp")]
                        ],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("i"), 4], sym("cnt")],
                            [
                                sym("let"),
                                [
                                    [sym("pa0"), sym("ptr"), [sym("i64->ptr"), sym("rowp")]],
                                    [sym("pa1"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rowp"), sym("rb4")]]],
                                    [sym("pa2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rowp"), [sym("shl"), sym("rb4"), 1]]]],
                                    [sym("pa3"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rowp"), [sym("*"), 3, sym("rb4")]]]],
                                    [sym("l0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                                    [sym("h0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                                    [sym("l1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                                    [sym("h1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                                    [sym("l2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                                    [sym("h2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                                    [sym("l3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                                    [sym("h3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]]
                                ],
                                [
                                    sym("let"),
                                    [[sym("r"), sym("i64"), 0]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("r"), 4],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("pa"),
                                                    sym("ptr"),
                                                    [sym("i64->ptr"), [sym("+"), sym("rowp"), [sym("*"), sym("r"), sym("rb4")]]]
                                                ],
                                                [sym("pq"), sym("ptr"), [sym("i64->ptr"), sym("qp")]],
                                                [sym("a0"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                                                [sym("a1"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                                                [sym("k"), sym("i64"), 0]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("k"), sym("lim16")],
                                                [
                                                    sym("set!"),
                                                    sym("a0"),
                                                    [
                                                        sym("vfma"),
                                                        [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                        [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pq"), 0],
                                                        sym("a0")
                                                    ]
                                                ],
                                                [
                                                    sym("set!"),
                                                    sym("a1"),
                                                    [
                                                        sym("vfma"),
                                                        [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                                        [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pq"), 32],
                                                        sym("a1")
                                                    ]
                                                ],
                                                [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 64]],
                                                [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64]],
                                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("<"), sym("k"), sym("lim8")],
                                                [
                                                    sym("set!"),
                                                    sym("a0"),
                                                    [
                                                        sym("vfma"),
                                                        [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                        [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pq"), 0],
                                                        sym("a0")
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("sv"), [sym("vec"), sym("f32"), 8], [sym("vadd"), sym("a0"), sym("a1")]],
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
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("r"), 0],
                                                    [
                                                        sym("progn"),
                                                        [sym("set!"), sym("l0"), [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 0]],
                                                        [sym("set!"), sym("h0"), [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 1]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("r"), 1],
                                                        [
                                                            sym("progn"),
                                                            [sym("set!"), sym("l1"), [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 0]],
                                                            [sym("set!"), sym("h1"), [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 1]]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("r"), 2],
                                                            [
                                                                sym("progn"),
                                                                [sym("set!"), sym("l2"), [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 0]],
                                                                [sym("set!"), sym("h2"), [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 1]]
                                                            ],
                                                            [
                                                                sym("progn"),
                                                                [sym("set!"), sym("l3"), [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 0]],
                                                                [sym("set!"), sym("h3"), [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 1]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                                    ]
                                ],
                                [sym("vzeroupper")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("s0"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("l0"), sym("h0")]],
                                        [
                                            sym("d0"),
                                            sym("f64"),
                                            [sym("fadd"), [sym("vget"), sym("f64"), sym("s0"), 0], [sym("vget"), sym("f64"), sym("s0"), 1]]
                                        ],
                                        [sym("s1"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("l1"), sym("h1")]],
                                        [
                                            sym("d1"),
                                            sym("f64"),
                                            [sym("fadd"), [sym("vget"), sym("f64"), sym("s1"), 0], [sym("vget"), sym("f64"), sym("s1"), 1]]
                                        ],
                                        [sym("s2"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("l2"), sym("h2")]],
                                        [
                                            sym("d2"),
                                            sym("f64"),
                                            [sym("fadd"), [sym("vget"), sym("f64"), sym("s2"), 0], [sym("vget"), sym("f64"), sym("s2"), 1]]
                                        ],
                                        [sym("s3"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("l3"), sym("h3")]],
                                        [
                                            sym("d3"),
                                            sym("f64"),
                                            [sym("fadd"), [sym("vget"), sym("f64"), sym("s3"), 0], [sym("vget"), sym("f64"), sym("s3"), 1]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("rem"), 0],
                                        [
                                            sym("let"),
                                            [
                                                [sym("k"), sym("i64"), sym("lim8")],
                                                [sym("pq"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("qp"), [sym("shl"), sym("lim8"), 2]]]],
                                                [sym("t0"), sym("ptr"), [sym("ptr+"), sym("pa0"), [sym("shl"), sym("lim8"), 2]]],
                                                [sym("t1"), sym("ptr"), [sym("ptr+"), sym("pa1"), [sym("shl"), sym("lim8"), 2]]],
                                                [sym("t2"), sym("ptr"), [sym("ptr+"), sym("pa2"), [sym("shl"), sym("lim8"), 2]]],
                                                [sym("t3"), sym("ptr"), [sym("ptr+"), sym("pa3"), [sym("shl"), sym("lim8"), 2]]]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("k"), sym("dim")],
                                                [
                                                    sym("let"),
                                                    [[sym("qv"), sym("f64"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pq"), 0]]]],
                                                    [
                                                        sym("set!"),
                                                        sym("d0"),
                                                        [
                                                            sym("fadd"),
                                                            sym("d0"),
                                                            [sym("fmul"), sym("qv"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("t0"), 0]]]
                                                        ]
                                                    ],
                                                    [
                                                        sym("set!"),
                                                        sym("d1"),
                                                        [
                                                            sym("fadd"),
                                                            sym("d1"),
                                                            [sym("fmul"), sym("qv"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("t1"), 0]]]
                                                        ]
                                                    ],
                                                    [
                                                        sym("set!"),
                                                        sym("d2"),
                                                        [
                                                            sym("fadd"),
                                                            sym("d2"),
                                                            [sym("fmul"), sym("qv"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("t2"), 0]]]
                                                        ]
                                                    ],
                                                    [
                                                        sym("set!"),
                                                        sym("d3"),
                                                        [
                                                            sym("fadd"),
                                                            sym("d3"),
                                                            [sym("fmul"), sym("qv"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("t3"), 0]]]
                                                        ]
                                                    ]
                                                ],
                                                [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 4]],
                                                [sym("set!"), sym("t0"), [sym("ptr+"), sym("t0"), 4]],
                                                [sym("set!"), sym("t1"), [sym("ptr+"), sym("t1"), 4]],
                                                [sym("set!"), sym("t2"), [sym("ptr+"), sym("t2"), 4]],
                                                [sym("set!"), sym("t3"), [sym("ptr+"), sym("t3"), 4]],
                                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                            ]
                                        ]
                                    ],
                                    [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], sym("i"), 8, 0, sym("d0")],
                                    [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], [sym("+"), sym("i"), 1], 8, 0, sym("d1")],
                                    [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], [sym("+"), sym("i"), 2], 8, 0, sym("d2")],
                                    [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], [sym("+"), sym("i"), 3], 8, 0, sym("d3")]
                                ]
                            ],
                            [sym("set!"), sym("rowp"), [sym("+"), sym("rowp"), [sym("shl"), sym("rb4"), 2]]],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 4]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("cnt")],
                            [
                                sym("let"),
                                [
                                    [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("rowp")]],
                                    [sym("pq"), sym("ptr"), [sym("i64->ptr"), sym("qp")]],
                                    [sym("a0"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                                    [sym("a1"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                                    [sym("k"), sym("i64"), 0],
                                    [sym("da"), sym("f64"), [sym("f"), 0.0]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("lim16")],
                                    [
                                        sym("set!"),
                                        sym("a0"),
                                        [
                                            sym("vfma"),
                                            [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                            [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pq"), 0],
                                            sym("a0")
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("a1"),
                                        [
                                            sym("vfma"),
                                            [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                            [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pq"), 32],
                                            sym("a1")
                                        ]
                                    ],
                                    [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 64]],
                                    [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64]],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("k"), sym("lim8")],
                                    [
                                        sym("progn"),
                                        [
                                            sym("set!"),
                                            sym("a0"),
                                            [
                                                sym("vfma"),
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pq"), 0],
                                                sym("a0")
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
                                        [sym("sv"), [sym("vec"), sym("f32"), 8], [sym("vadd"), sym("a0"), sym("a1")]],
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
                                            sym("da"),
                                            [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0], [sym("vget"), sym("f64"), sym("hv"), 1]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("dim")],
                                    [
                                        sym("set!"),
                                        sym("da"),
                                        [
                                            sym("fadd"),
                                            sym("da"),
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
                                [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], sym("i"), 8, 0, sym("da")]
                            ],
                            [sym("set!"), sym("rowp"), [sym("+"), sym("rowp"), sym("rb4")]],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("ret")]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ]
    ]

# Portable scalar + exact norm2 helpers for `ext-bytes-f32-certify-slab`.
# local
def xa_air_rt_w1d_ext_bytes_f32_certify_sc():
    return [
        [
            sym("routine"),
            "rt_w1d_f32_row_norm2_exact",
            [[sym("pr"), sym("i64")], [sym("dim"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("pr")]],
                    [sym("k"), sym("i64"), 0],
                    [sym("acc"), sym("f64"), [sym("f"), 0.0]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("k"), sym("dim")],
                    [
                        sym("let"),
                        [[sym("x"), sym("f64"), [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("p"), sym("k"), 4, 0]]]],
                        [sym("set!"), sym("acc"), [sym("fadd"), sym("acc"), [sym("fmul"), sym("x"), sym("x")]]]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ],
                [sym("ret"), sym("acc")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_f32_certify_slab_sc",
            [
                [sym("fp"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("dim"), sym("i64")],
                [sym("chk_cos"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("rbytes"), sym("i64"), [sym("shl"), sym("dim"), 2]], [sym("u"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("u"), sym("n")],
                    [
                        sym("let"),
                        [
                            [
                                sym("p"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("u"), sym("rbytes")]]]
                            ],
                            [sym("k"), sym("i64"), 0],
                            [sym("n2"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("dim")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("p"), sym("k"), 4, 0]]
                                    ],
                                    [sym("ab"), sym("i64"), [sym("and"), sym("b"), 2147483647]]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym(">"), sym("ab"), 1317011456], [sym("=="), sym("b"), 2147483648]],
                                    [sym("ret"), 0]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("chk_cos"), 0],
                                    [
                                        sym("let"),
                                        [[sym("x"), sym("f64"), [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("p"), sym("k"), 4, 0]]]],
                                        [sym("set!"), sym("n2"), [sym("fadd"), sym("n2"), [sym("fmul"), sym("x"), sym("x")]]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("chk_cos"), 0],
                            [
                                sym("if"),
                                [sym("=="), sym("dim"), 1],
                                [sym("if"), [sym("f!="), sym("n2"), [sym("f"), 1.0]], [sym("ret"), 0]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("f!="), sym("n2"), sym("n2")],
                                        [sym("f<"), sym("n2"), [sym("f"), 0.999999]],
                                        [sym("f>"), sym("n2"), [sym("f"), 1.000001]]
                                    ],
                                    [sym("ret"), 0]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("u"), [sym("+"), sym("u"), 1]]
                ],
                [sym("ret"), 1]
            ]
        ]
    ]

# Target-dispatched SIMD f32 vector-slab certifier (`rt_w1d_f32_certify_slab`, AVX2+FMA / NEON / scalar).
# local
def xa_air_rt_w1d_ext_bytes_f32_certify_simd():
    return [
        [
            sym("routine"),
            "rt_w1d_f32_certify_slab",
            [
                [sym("fp"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("dim"), sym("i64")],
                [sym("chk_cos"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("windows"),
                    [sym("tailcall"), "rt_w1d_f32_certify_slab_sc", sym("fp"), sym("n"), sym("dim"), sym("chk_cos")]
                ],
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [
                                sym("has"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("has"), 0], [sym("<"), sym("dim"), 8]],
                            [sym("tailcall"), "rt_w1d_f32_certify_slab_sc", sym("fp"), sym("n"), sym("dim"), sym("chk_cos")]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("rbytes"), sym("i64"), [sym("shl"), sym("dim"), 2]],
                                [sym("lim8"), sym("i64"), [sym("and"), sym("dim"), -8]],
                                [sym("u"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("u"), sym("n")],
                                [
                                    sym("let"),
                                    [
                                        [sym("row_addr"), sym("i64"), [sym("+"), sym("fp"), [sym("*"), sym("u"), sym("rbytes")]]],
                                        [
                                            sym("p"),
                                            sym("ptr"),
                                            [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("u"), sym("rbytes")]]]
                                        ],
                                        [
                                            sym("pos_lim"),
                                            [sym("vec"), sym("i32"), 8],
                                            [sym("vbcast"), [sym("vec"), sym("i32"), 8], 1317011456]
                                        ],
                                        [
                                            sym("sign_bit"),
                                            [sym("vec"), sym("i32"), 8],
                                            [sym("vbcast"), [sym("vec"), sym("i32"), 8], -2147483648]
                                        ],
                                        [
                                            sym("min_p1"),
                                            [sym("vec"), sym("i32"), 8],
                                            [sym("vbcast"), [sym("vec"), sym("i32"), 8], -2147483647]
                                        ],
                                        [sym("bad"), [sym("vec"), sym("i32"), 8], [sym("vzero"), [sym("vec"), sym("i32"), 8]]],
                                        [sym("a0"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                                        [sym("a1"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                                        [sym("k"), sym("i64"), 0],
                                        [sym("n2"), sym("f64"), [sym("f"), 0.0]]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("k"), sym("lim8")],
                                        [
                                            sym("let"),
                                            [[sym("vi"), [sym("vec"), sym("i32"), 8], [sym("vload"), [sym("vec"), sym("i32"), 8], sym("p"), 0]]],
                                            [
                                                sym("set!"),
                                                sym("bad"),
                                                [
                                                    sym("vor"),
                                                    sym("bad"),
                                                    [
                                                        sym("vor"),
                                                        [
                                                            sym("vor"),
                                                            [sym("vgt"), sym("vi"), sym("pos_lim")],
                                                            [sym("vgt"), [sym("vxor"), sym("vi"), sym("sign_bit")], sym("pos_lim")]
                                                        ],
                                                        [sym("vgt"), sym("min_p1"), sym("vi")]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("chk_cos"), 0],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("vf0"),
                                                            [sym("vec"), sym("f64"), 4],
                                                            [
                                                                sym("vwiden"),
                                                                [sym("vec"), sym("f64"), 4],
                                                                [sym("vload"), [sym("vec"), sym("f32"), 4], sym("p"), 0]
                                                            ]
                                                        ],
                                                        [
                                                            sym("vf1"),
                                                            [sym("vec"), sym("f64"), 4],
                                                            [
                                                                sym("vwiden"),
                                                                [sym("vec"), sym("f64"), 4],
                                                                [sym("vload"), [sym("vec"), sym("f32"), 4], sym("p"), 16]
                                                            ]
                                                        ]
                                                    ],
                                                    [sym("set!"), sym("a0"), [sym("vfma"), sym("vf0"), sym("vf0"), sym("a0")]],
                                                    [sym("set!"), sym("a1"), [sym("vfma"), sym("vf1"), sym("vf1"), sym("a1")]]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 32]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("vmask"), sym("bad")], 0],
                                        [sym("progn"), [sym("vzeroupper")], [sym("ret"), 0]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("chk_cos"), 0],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("wv"), [sym("vec"), sym("f64"), 4], [sym("vadd"), sym("a0"), sym("a1")]],
                                                [sym("lo2"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 0]],
                                                [sym("hi2"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("wv"), 1]]
                                            ],
                                            [sym("vzeroupper")],
                                            [
                                                sym("let"),
                                                [[sym("hv"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("lo2"), sym("hi2")]]],
                                                [
                                                    sym("set!"),
                                                    sym("n2"),
                                                    [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0], [sym("vget"), sym("f64"), sym("hv"), 1]]
                                                ]
                                            ]
                                        ],
                                        [sym("vzeroupper")]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("k"), sym("dim")],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 0]]],
                                                [sym("ab"), sym("i64"), [sym("and"), sym("b"), 2147483647]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("or"), [sym(">"), sym("ab"), 1317011456], [sym("=="), sym("b"), 2147483648]],
                                                [sym("ret"), 0]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("chk_cos"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("x"), sym("f64"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("p"), 0]]]],
                                                    [sym("set!"), sym("n2"), [sym("fadd"), sym("n2"), [sym("fmul"), sym("x"), sym("x")]]]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 4]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("chk_cos"), 0],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("eps"),
                                                    sym("f64"),
                                                    [sym("fadd"), [sym("f"), 1.0e-9], [sym("fmul"), [sym("i64->f64"), sym("dim")], [sym("f"), 1.0e-13]]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("f!="), sym("n2"), sym("n2")],
                                                    [sym("f<"), sym("n2"), [sym("fsub"), [sym("f"), 0.999999], sym("eps")]],
                                                    [sym("f>"), sym("n2"), [sym("fadd"), [sym("f"), 1.000001], sym("eps")]]
                                                ],
                                                [sym("ret"), 0]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("f<"), sym("n2"), [sym("fadd"), [sym("f"), 0.999999], sym("eps")]],
                                                    [sym("f>"), sym("n2"), [sym("fsub"), [sym("f"), 1.000001], sym("eps")]]
                                                ],
                                                [
                                                    sym("let"),
                                                    [[sym("en2"), sym("f64"), [sym("call"), "rt_w1d_f32_row_norm2_exact", sym("row_addr"), sym("dim")]]],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("or"),
                                                            [sym("f!="), sym("en2"), sym("en2")],
                                                            [sym("f<"), sym("en2"), [sym("f"), 0.999999]],
                                                            [sym("f>"), sym("en2"), [sym("f"), 1.000001]]
                                                        ],
                                                        [sym("ret"), 0]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("u"), [sym("+"), sym("u"), 1]]
                            ],
                            [sym("ret"), 1]
                        ]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("if"),
                        [sym("<"), sym("dim"), 4],
                        [sym("tailcall"), "rt_w1d_f32_certify_slab_sc", sym("fp"), sym("n"), sym("dim"), sym("chk_cos")]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("rbytes"), sym("i64"), [sym("shl"), sym("dim"), 2]],
                            [sym("lim4"), sym("i64"), [sym("and"), sym("dim"), -4]],
                            [sym("u"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("u"), sym("n")],
                            [
                                sym("let"),
                                [
                                    [sym("row_addr"), sym("i64"), [sym("+"), sym("fp"), [sym("*"), sym("u"), sym("rbytes")]]],
                                    [
                                        sym("p"),
                                        sym("ptr"),
                                        [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("u"), sym("rbytes")]]]
                                    ],
                                    [
                                        sym("pos_lim"),
                                        [sym("vec"), sym("i32"), 4],
                                        [sym("vbcast"), [sym("vec"), sym("i32"), 4], 1317011456]
                                    ],
                                    [
                                        sym("sign_bit"),
                                        [sym("vec"), sym("i32"), 4],
                                        [sym("vbcast"), [sym("vec"), sym("i32"), 4], -2147483648]
                                    ],
                                    [
                                        sym("min_p1"),
                                        [sym("vec"), sym("i32"), 4],
                                        [sym("vbcast"), [sym("vec"), sym("i32"), 4], -2147483647]
                                    ],
                                    [sym("bad"), [sym("vec"), sym("i32"), 4], [sym("vzero"), [sym("vec"), sym("i32"), 4]]],
                                    [sym("a0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                                    [sym("a1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                                    [sym("k"), sym("i64"), 0],
                                    [sym("n2"), sym("f64"), [sym("f"), 0.0]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("lim4")],
                                    [
                                        sym("let"),
                                        [[sym("vi"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("p"), 0]]],
                                        [
                                            sym("set!"),
                                            sym("bad"),
                                            [
                                                sym("vor"),
                                                sym("bad"),
                                                [
                                                    sym("vor"),
                                                    [
                                                        sym("vor"),
                                                        [sym("vgt"), sym("vi"), sym("pos_lim")],
                                                        [sym("vgt"), [sym("vxor"), sym("vi"), sym("sign_bit")], sym("pos_lim")]
                                                    ],
                                                    [sym("vgt"), sym("min_p1"), sym("vi")]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("chk_cos"), 0],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("vf0"),
                                                        [sym("vec"), sym("f64"), 2],
                                                        [
                                                            sym("vwiden"),
                                                            [sym("vec"), sym("f64"), 2],
                                                            [sym("vload"), [sym("vec"), sym("f32"), 2], sym("p"), 0]
                                                        ]
                                                    ],
                                                    [
                                                        sym("vf1"),
                                                        [sym("vec"), sym("f64"), 2],
                                                        [
                                                            sym("vwiden"),
                                                            [sym("vec"), sym("f64"), 2],
                                                            [sym("vload"), [sym("vec"), sym("f32"), 2], sym("p"), 8]
                                                        ]
                                                    ]
                                                ],
                                                [sym("set!"), sym("a0"), [sym("vfma"), sym("vf0"), sym("vf0"), sym("a0")]],
                                                [sym("set!"), sym("a1"), [sym("vfma"), sym("vf1"), sym("vf1"), sym("a1")]]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 16]],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("zext"), sym("i64"), [sym("vred"), sym("or"), sym("bad")]], 0],
                                    [sym("ret"), 0]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("chk_cos"), 0],
                                    [
                                        sym("let"),
                                        [[sym("hv"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("a0"), sym("a1")]]],
                                        [
                                            sym("set!"),
                                            sym("n2"),
                                            [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0], [sym("vget"), sym("f64"), sym("hv"), 1]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("dim")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 0]]],
                                            [sym("ab"), sym("i64"), [sym("and"), sym("b"), 2147483647]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym(">"), sym("ab"), 1317011456], [sym("=="), sym("b"), 2147483648]],
                                            [sym("ret"), 0]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("chk_cos"), 0],
                                            [
                                                sym("let"),
                                                [[sym("x"), sym("f64"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("p"), 0]]]],
                                                [sym("set!"), sym("n2"), [sym("fadd"), sym("n2"), [sym("fmul"), sym("x"), sym("x")]]]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 4]],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("chk_cos"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("eps"),
                                                sym("f64"),
                                                [sym("fadd"), [sym("f"), 1.0e-9], [sym("fmul"), [sym("i64->f64"), sym("dim")], [sym("f"), 1.0e-13]]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("f!="), sym("n2"), sym("n2")],
                                                [sym("f<"), sym("n2"), [sym("fsub"), [sym("f"), 0.999999], sym("eps")]],
                                                [sym("f>"), sym("n2"), [sym("fadd"), [sym("f"), 1.000001], sym("eps")]]
                                            ],
                                            [sym("ret"), 0]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("f<"), sym("n2"), [sym("fadd"), [sym("f"), 0.999999], sym("eps")]],
                                                [sym("f>"), sym("n2"), [sym("fsub"), [sym("f"), 1.000001], sym("eps")]]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("en2"), sym("f64"), [sym("call"), "rt_w1d_f32_row_norm2_exact", sym("row_addr"), sym("dim")]]],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("f!="), sym("en2"), sym("en2")],
                                                        [sym("f<"), sym("en2"), [sym("f"), 0.999999]],
                                                        [sym("f>"), sym("en2"), [sym("f"), 1.000001]]
                                                    ],
                                                    [sym("ret"), 0]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("u"), [sym("+"), sym("u"), 1]]
                        ],
                        [sym("ret"), 1]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("tailcall"), "rt_w1d_f32_certify_slab_sc", sym("fp"), sym("n"), sym("dim"), sym("chk_cos")]
                ]
            ]
        ]
    ]

# Pure 5-arg builtin entrypoint `(ext-bytes-f32-certify-slab eb byte-off n-nodes dim check-cosine) -> bool`.
# local
def xa_air_rt_w1d_ext_bytes_f32_certify_api():
    return [
        [
            sym("routine"),
            "rt_b_ext_bytes_f32_certify_slab",
            [
                [sym("eb"), sym("val")],
                [sym("bo_v"), sym("val")],
                [sym("n_v"), sym("val")],
                [sym("dim_v"), sym("val")],
                [sym("cos_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("we"), sym("i64"), [sym("val->i64"), sym("eb")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("bo_v")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("n_v")]],
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("dim_v")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("cos_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("we"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], -5], 248], 64]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), sym("wb"), [sym("or"), sym("wn"), [sym("or"), sym("wd"), sym("wc")]]], 7],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    [
                        sym("let"),
                        [
                            [sym("bo"), sym("i64"), [sym("sar"), sym("wb"), 3]],
                            [sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3]],
                            [sym("dim"), sym("i64"), [sym("sar"), sym("wd"), 3]],
                            [sym("chk_cos"), sym("i64"), [sym("sar"), sym("wc"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("bo"), 0],
                                [sym(">"), sym("bo"), sym("blen")],
                                [sym("<"), sym("n"), 0],
                                [sym("<"), sym("dim"), 0],
                                [sym(">"), sym("dim"), 268435456]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym(">"), sym("n"), 0], [sym(">"), sym("dim"), 0]],
                            [
                                sym("let"),
                                [
                                    [sym("avail"), sym("i64"), [sym("-"), sym("blen"), sym("bo")]],
                                    [sym("rbytes"), sym("i64"), [sym("shl"), sym("dim"), 2]]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("n"), [sym("udiv"), sym("avail"), sym("rbytes")]],
                                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                [sym("+"), 1, [sym("*"), sym("n"), [sym("+"), [sym("shr"), sym("dim"), 3], 1]]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("n"), 0],
                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("dim"), 0],
                            [
                                sym("ret"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("chk_cos"), 0],
                                    [None],
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [
                                    sym("call"),
                                    "rt_w1d_f32_certify_slab",
                                    [sym("+"), sym("base"), sym("bo")],
                                    sym("n"),
                                    sym("dim"),
                                    sym("chk_cos")
                                ],
                                0
                            ],
                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0]],
                            [sym("ret"), [None]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Heap sift helpers for native zero-alloc `ext-bytes-f32-beam-search` (deterministic `(dist ASC, pk ASC)` order).
# local
def xa_air_rt_w1d_ext_bytes_f32_beam_heaps():
    return [
        [
            sym("routine"),
            "rt_w1d_eb_res_up",
            [
                [sym("rp"), sym("i64")],
                [sym("pkb"), sym("i64")],
                [sym("j0"), sym("i64")],
                [sym("d"), sym("f64")],
                [sym("u"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("rp")]],
                    [sym("pkp"), sym("ptr"), [sym("i64->ptr"), sym("pkb")]],
                    [sym("upk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("u"), 24]]],
                    [sym("j"), sym("i64"), sym("j0")],
                    [sym("go"), sym("i64"), 1]
                ],
                [
                    sym("while"),
                    [sym("and"), [sym("!="), sym("go"), 0], [sym(">"), sym("j"), 0]],
                    [
                        sym("let*"),
                        [
                            [sym("par"), sym("i64"), [sym("shr"), [sym("-"), sym("j"), 1], 1]],
                            [sym("pd"), sym("f64"), [sym("loadx"), sym("f64"), sym("p"), sym("par"), 16, 0]],
                            [sym("pu"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("p"), sym("par"), 16, 8]]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("f>"), sym("d"), sym("pd")],
                                [
                                    sym("and"),
                                    [sym("f=="), sym("d"), sym("pd")],
                                    [sym(">"), sym("upk"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("pu"), 24]]]
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("pd")],
                                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, [sym("i64->f64"), sym("pu")]],
                                [sym("set!"), sym("j"), sym("par")]
                            ],
                            [sym("set!"), sym("go"), 0]
                        ]
                    ]
                ],
                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("d")],
                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, [sym("i64->f64"), sym("u")]],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_eb_res_down",
            [
                [sym("rp"), sym("i64")],
                [sym("pkb"), sym("i64")],
                [sym("rn"), sym("i64")],
                [sym("j0"), sym("i64")],
                [sym("d"), sym("f64")],
                [sym("u"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("rp")]],
                    [sym("pkp"), sym("ptr"), [sym("i64->ptr"), sym("pkb")]],
                    [sym("upk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("u"), 24]]],
                    [sym("j"), sym("i64"), sym("j0")],
                    [sym("go"), sym("i64"), 1]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("go"), 0],
                    [
                        sym("let"),
                        [[sym("l"), sym("i64"), [sym("+"), [sym("shl"), sym("j"), 1], 1]]],
                        [
                            sym("if"),
                            [sym(">="), sym("l"), sym("rn")],
                            [sym("set!"), sym("go"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("r"), sym("i64"), [sym("+"), sym("l"), 1]],
                                    [sym("bd"), sym("f64"), [sym("loadx"), sym("f64"), sym("p"), sym("l"), 16, 0]],
                                    [sym("bu"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("p"), sym("l"), 16, 8]]],
                                    [sym("bpk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("bu"), 24]]],
                                    [sym("bi"), sym("i64"), sym("l")]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("r"), sym("rn")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("rd"), sym("f64"), [sym("loadx"), sym("f64"), sym("p"), sym("r"), 16, 0]],
                                            [sym("ru"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("p"), sym("r"), 16, 8]]],
                                            [sym("rpk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("ru"), 24]]]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("f>"), sym("rd"), sym("bd")],
                                                [sym("and"), [sym("f=="), sym("rd"), sym("bd")], [sym(">"), sym("rpk"), sym("bpk")]]
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("bd"), sym("rd")],
                                                [sym("set!"), sym("bu"), sym("ru")],
                                                [sym("set!"), sym("bpk"), sym("rpk")],
                                                [sym("set!"), sym("bi"), sym("r")]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("f>"), sym("bd"), sym("d")],
                                        [sym("and"), [sym("f=="), sym("bd"), sym("d")], [sym(">"), sym("bpk"), sym("upk")]]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("bd")],
                                        [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, [sym("i64->f64"), sym("bu")]],
                                        [sym("set!"), sym("j"), sym("bi")]
                                    ],
                                    [sym("set!"), sym("go"), 0]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("d")],
                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, [sym("i64->f64"), sym("u")]],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_eb_cand_up",
            [
                [sym("cp"), sym("i64")],
                [sym("pkb"), sym("i64")],
                [sym("j0"), sym("i64")],
                [sym("d"), sym("f64")],
                [sym("u"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("cp")]],
                    [sym("pkp"), sym("ptr"), [sym("i64->ptr"), sym("pkb")]],
                    [sym("upk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("u"), 24]]],
                    [sym("j"), sym("i64"), sym("j0")],
                    [sym("go"), sym("i64"), 1]
                ],
                [
                    sym("while"),
                    [sym("and"), [sym("!="), sym("go"), 0], [sym(">"), sym("j"), 0]],
                    [
                        sym("let*"),
                        [
                            [sym("par"), sym("i64"), [sym("shr"), [sym("-"), sym("j"), 1], 1]],
                            [sym("pd"), sym("f64"), [sym("loadx"), sym("f64"), sym("p"), sym("par"), 16, 0]],
                            [sym("pu"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("p"), sym("par"), 16, 8]]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("f<"), sym("d"), sym("pd")],
                                [
                                    sym("and"),
                                    [sym("f=="), sym("d"), sym("pd")],
                                    [sym("<"), sym("upk"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("pu"), 24]]]
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("pd")],
                                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, [sym("i64->f64"), sym("pu")]],
                                [sym("set!"), sym("j"), sym("par")]
                            ],
                            [sym("set!"), sym("go"), 0]
                        ]
                    ]
                ],
                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("d")],
                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, [sym("i64->f64"), sym("u")]],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_eb_cand_down",
            [
                [sym("cp"), sym("i64")],
                [sym("pkb"), sym("i64")],
                [sym("cn"), sym("i64")],
                [sym("j0"), sym("i64")],
                [sym("d"), sym("f64")],
                [sym("u"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("cp")]],
                    [sym("pkp"), sym("ptr"), [sym("i64->ptr"), sym("pkb")]],
                    [sym("upk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("u"), 24]]],
                    [sym("j"), sym("i64"), sym("j0")],
                    [sym("go"), sym("i64"), 1]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("go"), 0],
                    [
                        sym("let"),
                        [[sym("l"), sym("i64"), [sym("+"), [sym("shl"), sym("j"), 1], 1]]],
                        [
                            sym("if"),
                            [sym(">="), sym("l"), sym("cn")],
                            [sym("set!"), sym("go"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("r"), sym("i64"), [sym("+"), sym("l"), 1]],
                                    [sym("bd"), sym("f64"), [sym("loadx"), sym("f64"), sym("p"), sym("l"), 16, 0]],
                                    [sym("bu"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("p"), sym("l"), 16, 8]]],
                                    [sym("bpk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("bu"), 24]]],
                                    [sym("bi"), sym("i64"), sym("l")]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("r"), sym("cn")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("rd"), sym("f64"), [sym("loadx"), sym("f64"), sym("p"), sym("r"), 16, 0]],
                                            [sym("ru"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("p"), sym("r"), 16, 8]]],
                                            [sym("rpk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("ru"), 24]]]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("f<"), sym("rd"), sym("bd")],
                                                [sym("and"), [sym("f=="), sym("rd"), sym("bd")], [sym("<"), sym("rpk"), sym("bpk")]]
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("bd"), sym("rd")],
                                                [sym("set!"), sym("bu"), sym("ru")],
                                                [sym("set!"), sym("bpk"), sym("rpk")],
                                                [sym("set!"), sym("bi"), sym("r")]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("f<"), sym("bd"), sym("d")],
                                        [sym("and"), [sym("f=="), sym("bd"), sym("d")], [sym("<"), sym("bpk"), sym("upk")]]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("bd")],
                                        [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, [sym("i64->f64"), sym("bu")]],
                                        [sym("set!"), sym("j"), sym("bi")]
                                    ],
                                    [sym("set!"), sym("go"), 0]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("d")],
                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, [sym("i64->f64"), sym("u")]],
                [sym("ret")]
            ]
        ]
    ]

# Native zero-alloc layer-0 CSR beam driver for `ext-bytes-f32-beam-search` (reusing `rt_w1d_f32_dots`).
# local
def xa_air_rt_w1d_ext_bytes_f32_beam_run():
    return [
        [
            sym("routine"),
            "rt_w1d_eb_beam_stamp",
            [
                [sym("nbrp"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("visp"), sym("i64")],
                [sym("idp"), sym("i64")],
                [sym("n"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("np"), sym("ptr"), [sym("i64->ptr"), sym("nbrp")]],
                    [sym("vp"), sym("ptr"), [sym("i64->ptr"), sym("visp")]],
                    [sym("ip"), sym("ptr"), [sym("i64->ptr"), sym("idp")]],
                    [sym("w"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [
                        sym("let"),
                        [
                            [
                                sym("v"),
                                sym("i64"),
                                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("np"), sym("i"), 4, 0]]
                            ]
                        ],
                        [sym("if"), [sym("or"), [sym("<"), sym("v"), 0], [sym(">="), sym("v"), sym("n")]], [sym("ret"), -1]],
                        [
                            sym("let*"),
                            [
                                [sym("wi"), sym("i64"), [sym("shr"), sym("v"), 6]],
                                [sym("bit"), sym("i64"), [sym("shl"), 1, [sym("and"), sym("v"), 63]]],
                                [sym("old"), sym("i64"), [sym("loadx"), sym("i64"), sym("vp"), sym("wi"), 8, 0]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("old"), sym("bit")], 0],
                                [
                                    sym("progn"),
                                    [sym("storex"), sym("i64"), sym("vp"), sym("wi"), 8, 0, [sym("or"), sym("old"), sym("bit")]],
                                    [sym("storex"), sym("i32"), sym("ip"), sym("w"), 4, 0, [sym("trunc"), sym("i32"), sym("v")]],
                                    [sym("set!"), sym("w"), [sym("+"), sym("w"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("w")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_eb_beam_merge",
            [
                [sym("rp"), sym("i64")],
                [sym("cp"), sym("i64")],
                [sym("pkb"), sym("i64")],
                [sym("ef"), sym("i64")],
                [sym("ccap"), sym("i64")],
                [sym("rn0"), sym("i64")],
                [sym("cn0"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("idp"), sym("i64")],
                [sym("w"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("rn"), sym("i64"), sym("rn0")],
                    [sym("cn"), sym("i64"), sym("cn0")],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("w")],
                    [
                        sym("let*"),
                        [
                            [sym("dv"), sym("f64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("bp")], sym("i"), 8, 0]],
                            [
                                sym("v"),
                                sym("i64"),
                                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]]
                            ],
                            [
                                sym("wd"),
                                sym("f64"),
                                [
                                    sym("if"),
                                    [sym(">"), sym("rn"), 0],
                                    [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rp")], 0],
                                    [sym("f"), 1.0e+300]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("f=="), sym("dv"), sym("dv")],
                                [sym("or"), [sym("<"), sym("rn"), sym("ef")], [sym("f<="), sym("dv"), sym("wd")]]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("<"), sym("cn"), sym("ccap")],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_w1d_eb_cand_up", sym("cp"), sym("pkb"), sym("cn"), sym("dv"), sym("v")],
                                        [sym("set!"), sym("cn"), [sym("+"), sym("cn"), 1]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("rn"), sym("ef")],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_w1d_eb_res_up", sym("rp"), sym("pkb"), sym("rn"), sym("dv"), sym("v")],
                                        [sym("set!"), sym("rn"), [sym("+"), sym("rn"), 1]]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("wu"),
                                                sym("i64"),
                                                [sym("f64->i64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rp")], 8]]
                                            ],
                                            [
                                                sym("wpk"),
                                                sym("i64"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkb")], [sym("*"), sym("wu"), 24]]
                                            ],
                                            [
                                                sym("vpk"),
                                                sym("i64"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkb")], [sym("*"), sym("v"), 24]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("f<"), sym("dv"), sym("wd")],
                                                [sym("and"), [sym("f=="), sym("dv"), sym("wd")], [sym("<"), sym("vpk"), sym("wpk")]]
                                            ],
                                            [sym("call-void"), "rt_w1d_eb_res_down", sym("rp"), sym("pkb"), sym("rn"), 0, sym("dv"), sym("v")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), [sym("or"), [sym("shl"), sym("rn"), 32], sym("cn")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_eb_beam_run",
            [
                [sym("wq"), sym("i64")],
                [sym("base"), sym("i64")],
                [sym("wm"), sym("i64")],
                [sym("ws"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let*"),
                [
                    [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("ids"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2048]]],
                    [sym("ma"), sym("i64"), [sym("+"), sym("wm"), 11]],
                    [sym("sa"), sym("i64"), [sym("+"), sym("ws"), 11]],
                    [
                        sym("vecb"),
                        sym("i64"),
                        [sym("+"), sym("base"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 0]]
                    ],
                    [sym("dim"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 8]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 16]],
                    [
                        sym("opos"),
                        sym("i64"),
                        [sym("+"), sym("base"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 24]]
                    ],
                    [
                        sym("npos"),
                        sym("i64"),
                        [sym("+"), sym("base"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 32]]
                    ],
                    [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 40]],
                    [
                        sym("pkb"),
                        sym("i64"),
                        [sym("+"), sym("base"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 48]]
                    ],
                    [sym("su"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 56]],
                    [sym("ef"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 64]],
                    [
                        sym("ccap"),
                        sym("i64"),
                        [sym("f64->i64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("sa")], 16]]
                    ],
                    [sym("rp"), sym("i64"), [sym("+"), sym("sa"), 32]],
                    [sym("cp"), sym("i64"), [sym("+"), sym("rp"), [sym("shl"), sym("ef"), 4]]],
                    [sym("vp"), sym("i64"), [sym("+"), sym("cp"), [sym("shl"), sym("ccap"), 4]]],
                    [sym("vw"), sym("i64"), [sym("shr"), [sym("+"), sym("n"), 63], 6]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("z"), sym("i64"), 0],
                    [sym("rn"), sym("i64"), 1],
                    [sym("cn"), sym("i64"), 1],
                    [sym("go"), sym("i64"), 1]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        [sym("+"), 1, [sym("+"), sym("vw"), [sym("+"), [sym("shr"), sym("dim"), 4], 1]]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("z"), sym("vw")],
                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("vp")], sym("z"), 8, 0, 0],
                    [sym("set!"), sym("z"), [sym("+"), sym("z"), 1]]
                ],
                [
                    sym("storex"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("vp")],
                    [sym("shr"), sym("su"), 6],
                    8,
                    0,
                    [sym("shl"), 1, [sym("and"), sym("su"), 63]]
                ],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("ids")], 0, [sym("trunc"), sym("i32"), sym("su")]],
                [
                    sym("call-void"),
                    "rt_w1d_f32_dots",
                    [sym("+"), sym("wq"), 11],
                    sym("vecb"),
                    sym("dim"),
                    sym("dim"),
                    sym("ids"),
                    0,
                    1,
                    sym("buf")
                ],
                [
                    sym("let"),
                    [[sym("sd"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("buf")], 0]]],
                    [sym("store"), sym("f64"), [sym("i64->ptr"), sym("rp")], 0, sym("sd")],
                    [sym("store"), sym("f64"), [sym("i64->ptr"), sym("rp")], 8, [sym("i64->f64"), sym("su")]],
                    [sym("store"), sym("f64"), [sym("i64->ptr"), sym("cp")], 0, sym("sd")],
                    [sym("store"), sym("f64"), [sym("i64->ptr"), sym("cp")], 8, [sym("i64->f64"), sym("su")]]
                ],
                [
                    sym("while"),
                    [sym("and"), [sym("!="), sym("go"), 0], [sym(">"), sym("cn"), 0]],
                    [
                        sym("let"),
                        [
                            [sym("cd"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("cp")], 0]],
                            [
                                sym("cu"),
                                sym("i64"),
                                [sym("f64->i64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("cp")], 8]]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">="), sym("rn"), sym("ef")],
                                [sym("f>"), sym("cd"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rp")], 0]]
                            ],
                            [sym("set!"), sym("go"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("cn"), [sym("-"), sym("cn"), 1]],
                                [
                                    sym("if"),
                                    [sym(">"), sym("cn"), 0],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_eb_cand_down",
                                        sym("cp"),
                                        sym("pkb"),
                                        sym("cn"),
                                        0,
                                        [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("cp")], sym("cn"), 16, 0],
                                        [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("cp")], sym("cn"), 16, 8]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("o0"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("opos")], sym("cu"), 4, 0]
                                            ]
                                        ],
                                        [
                                            sym("o1"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("opos")], [sym("+"), sym("cu"), 1], 4, 0]
                                            ]
                                        ],
                                        [sym("pos"), sym("i64"), sym("o0")]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym(">"), sym("o0"), sym("o1")], [sym(">"), sym("o1"), sym("e0")]],
                                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("pos"), sym("o1")],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("rem"), sym("i64"), [sym("-"), sym("o1"), sym("pos")]],
                                                [sym("ck"), sym("i64"), [sym("select"), [sym(">"), sym("rem"), 512], 512, sym("rem")]],
                                                [
                                                    sym("w"),
                                                    sym("i64"),
                                                    [
                                                        sym("call"),
                                                        "rt_w1d_eb_beam_stamp",
                                                        [sym("+"), sym("npos"), [sym("shl"), sym("pos"), 2]],
                                                        sym("ck"),
                                                        sym("vp"),
                                                        sym("ids"),
                                                        sym("n")
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("<"), sym("w"), 0],
                                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("sb"), 2],
                                                [
                                                    sym("call-void"),
                                                    "rt_w1d_sb_charge",
                                                    [sym("+"), 1, [sym("*"), sym("ck"), [sym("+"), [sym("shr"), sym("dim"), 4], 1]]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("w"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("rc"), sym("i64"), 0]],
                                                    [
                                                        sym("call-void"),
                                                        "rt_w1d_f32_dots",
                                                        [sym("+"), sym("wq"), 11],
                                                        sym("vecb"),
                                                        sym("dim"),
                                                        sym("dim"),
                                                        sym("ids"),
                                                        0,
                                                        sym("w"),
                                                        sym("buf")
                                                    ],
                                                    [
                                                        sym("set!"),
                                                        sym("rc"),
                                                        [
                                                            sym("call"),
                                                            "rt_w1d_eb_beam_merge",
                                                            sym("rp"),
                                                            sym("cp"),
                                                            sym("pkb"),
                                                            sym("ef"),
                                                            sym("ccap"),
                                                            sym("rn"),
                                                            sym("cn"),
                                                            sym("buf"),
                                                            sym("ids"),
                                                            sym("w")
                                                        ]
                                                    ],
                                                    [sym("set!"), sym("rn"), [sym("shr"), sym("rc"), 32]],
                                                    [sym("set!"), sym("cn"), [sym("and"), sym("rc"), 4294967295]]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 512]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("m"), sym("i64"), [sym("-"), sym("rn"), 1]]],
                    [
                        sym("while"),
                        [sym(">"), sym("m"), 0],
                        [
                            sym("let"),
                            [
                                [sym("td"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rp")], 0]],
                                [sym("tu"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rp")], 8]],
                                [sym("md"), sym("f64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("rp")], sym("m"), 16, 0]],
                                [
                                    sym("mu"),
                                    sym("i64"),
                                    [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("rp")], sym("m"), 16, 8]]
                                ]
                            ],
                            [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("rp")], sym("m"), 16, 0, sym("td")],
                            [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("rp")], sym("m"), 16, 8, sym("tu")],
                            [sym("call-void"), "rt_w1d_eb_res_down", sym("rp"), sym("pkb"), sym("m"), 0, sym("md"), sym("mu")]
                        ],
                        [sym("set!"), sym("m"), [sym("-"), sym("m"), 1]]
                    ]
                ],
                [sym("store"), sym("f64"), [sym("i64->ptr"), sym("sa")], 0, [sym("i64->f64"), sym("rn")]],
                [sym("store"), sym("f64"), [sym("i64->ptr"), sym("sa")], 8, [sym("f"), 0.0]],
                [sym("ret"), 1]
            ]
        ]
    ]

# Complete routine list merged into `xa-air-rt-w1d-routines`.
def xa_air_rt_w1d_siv_routines():
    return xa_air_rt_flatten_data(
        [
            xa_air_rt_w1d_siv_core(),
            xa_air_rt_w1d_siv_drivers(),
            xa_air_rt_w1d_sslot_core(),
            xa_air_rt_w1d_sslot_read(),
            xa_air_rt_w1d_sslot_hmac_core(),
            xa_air_rt_w1d_sslot_builtins(),
            xa_air_rt_w1d_sslot_gcm_sync(),
            xa_air_rt_w1d_sslot_gcm_cache(),
            xa_air_rt_w1d_sslot_gcm_acq(),
            xa_air_rt_w1d_sslot_aead(),
            xa_air_rt_w1d_sslot_aead_into(),
            xa_air_rt_w1d_sslot_tls13_core(),
            xa_air_rt_w1d_sslot_tls13_ops(),
            xa_air_rt_w1d_sslot_kdf(),
            xa_air_rt_w1d_keccak_avx512(),
            xa_air_rt_w1d_ext_bytes_core(),
            xa_air_rt_w1d_ext_bytes_ops(),
            xa_air_rt_w1d_ext_bytes_ops_b(),
            xa_air_rt_w1d_ext_bytes_f32_dot_simd(),
            xa_air_rt_w1d_ext_bytes_f32_l2_simd(),
            xa_air_rt_w1d_ext_bytes_f32_api(),
            xa_air_rt_w1d_ext_bytes_f32_batch_api(),
            xa_air_rt_w1d_f32_dots_seq_x64(),
            xa_air_rt_w1d_ext_bytes_f32_certify_sc(),
            xa_air_rt_w1d_ext_bytes_f32_certify_simd(),
            xa_air_rt_w1d_ext_bytes_f32_certify_api(),
            xa_air_rt_w1d_ext_bytes_f32_beam_heaps(),
            xa_air_rt_w1d_ext_bytes_f32_beam_run(),
            xa_air_rt_w1d_ext_bytes_f32_beam_api(),
            xa_air_rt_w1d_ext_bytes_prescan()
        ],
        None
    )

