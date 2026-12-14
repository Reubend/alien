# [Alien pure view (python) | 53 fns, 0 structs | 2 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Negative W7-4 fixtures (W6-A open R3): the sandbox fuel word [x28 + 328] takes only the compiler fuel tick (the
# current fuel minus a positive immediate, stored right after its subs-i and right before its b.lt trap), so guest
# code can neither reset nor raise its own budget nor run it past zero into a signed wraparound.
# local
def xav_a64_neg_w7_fuel_cases() -> list[Any]:
    return [
        [
            "a64-neg-w7-fuel-const-reset",
            None,
            xav_a64_dump(
                "xfn_w7a1",
                [[sym("lbl"), "xfn_w7a1"], [sym("movz"), 16, 1000, 0], [sym("str-x"), 16, 28, 328], [sym("ret")]]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-increment",
            None,
            xav_a64_dump(
                "xfn_w7a2",
                [
                    [sym("lbl"), "xfn_w7a2"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("add-i"), 16, 16, 1000],
                    [sym("str-x"), 16, 28, 328],
                    [sym("ret")]
                ]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-noop-store",
            None,
            xav_a64_dump(
                "xfn_w7a3",
                [[sym("lbl"), "xfn_w7a3"], [sym("ldr-x"), 16, 28, 328], [sym("str-x"), 16, 28, 328], [sym("ret")]]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-fp-store",
            None,
            xav_a64_dump("xfn_w7a4", [[sym("lbl"), "xfn_w7a4"], [sym("str-d"), 0, 28, 328], [sym("ret")]]),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-two-copies",
            None,
            xav_a64_dump(
                "xfn_w7a5",
                [
                    [sym("lbl"), "xfn_w7a5"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("ldr-x"), 17, 28, 328],
                    [sym("subs-i"), 16, 16, 100],
                    [sym("str-x"), 16, 28, 328],
                    [sym("bcond"), "lt", "rt_sandbox_fuel_err"],
                    [sym("subs-i"), 17, 17, 1],
                    [sym("str-x"), 17, 28, 328],
                    [sym("bcond"), "lt", "rt_sandbox_fuel_err"],
                    [sym("ret")]
                ]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-tc-alias-store",
            None,
            xav_a64_dump(
                "xfn_w7a6",
                [
                    [sym("lbl"), "xfn_w7a6"],
                    [sym("add-i"), 1, 28, 328],
                    [sym("movz"), 16, 1000, 0],
                    [sym("str-x"), 16, 1, 0],
                    [sym("ret")]
                ]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-sub-zero",
            None,
            xav_a64_dump(
                "xfn_w7a7",
                [
                    [sym("lbl"), "xfn_w7a7"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("subs-i"), 16, 16, 0],
                    [sym("str-x"), 16, 28, 328],
                    [sym("ret")]
                ]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-stale-across-bl",
            None,
            xav_a64_dump(
                "xfn_w7a8",
                [
                    [sym("lbl"), "xfn_w7a8"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("stur-x"), 19, 29, -16],
                    [sym("ldr-x"), 19, 28, 328],
                    [sym("subs-i"), 19, 19, 1],
                    [sym("bl"), "rt_b_cons"],
                    [sym("str-x"), 19, 28, 328],
                    [sym("ldur-x"), 19, 29, -16],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-pair-store",
            None,
            xav_a64_dump("xfn_w7a9", [[sym("lbl"), "xfn_w7a9"], [sym("stp-off"), 0, 1, 28, 41], [sym("ret")]]),
            "forbidden write to private TC slot [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-merge-forged",
            None,
            xav_a64_dump(
                "xfn_w7a10",
                [
                    [sym("lbl"), "xfn_w7a10"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("cbz"), 0, ".Lw7f"],
                    [sym("movz"), 16, 9, 0],
                    [sym("lbl"), ".Lw7f"],
                    [sym("subs-i"), 16, 16, 1],
                    [sym("str-x"), 16, 28, 328],
                    [sym("bcond"), "lt", "rt_sandbox_fuel_err"],
                    [sym("ret")]
                ]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-sub-reg",
            None,
            xav_a64_dump(
                "xfn_w7a11",
                [
                    [sym("lbl"), "xfn_w7a11"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("sub-r"), 16, 16, 1],
                    [sym("str-x"), 16, 28, 328],
                    [sym("ret")]
                ]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-fd-loop-wrap",
            None,
            xav_a64_dump(
                "xfn_w7a12",
                [
                    [sym("lbl"), "xfn_w7a12"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("lbl"), ".Lw7l"],
                    [sym("subs-i"), 16, 16, 4095],
                    [sym("cbnz"), 0, ".Lw7l"],
                    [sym("subs-i"), 16, 16, 1],
                    [sym("str-x"), 16, 28, 328],
                    [sym("bcond"), "lt", "rt_sandbox_fuel_err"],
                    [sym("ret")]
                ]
            ),
            "sandbox fuel [x28 + 328] written"
        ],
        [
            "a64-neg-w7-fuel-store-no-trap",
            None,
            xav_a64_dump(
                "xfn_w7a13",
                [
                    [sym("lbl"), "xfn_w7a13"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("subs-i"), 16, 16, 4095],
                    [sym("str-x"), 16, 28, 328],
                    [sym("ret")]
                ]
            ),
            "not directly followed by the b.lt"
        ],
        [
            "a64-neg-w7-fuel-trap-bogus-label",
            None,
            xav_a64_dump(
                "xfn_w7a14",
                [
                    [sym("lbl"), "xfn_w7a14"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("subs-i"), 16, 16, 1],
                    [sym("str-x"), 16, 28, 328],
                    [sym("bcond"), "lt", ".Lw7n"],
                    [sym("ret")],
                    [sym("lbl"), ".Lw7n"],
                    [sym("ret")]
                ]
            ),
            "not directly followed by the b.lt"
        ],
        [
            "a64-neg-w7-fuel-sub-not-adjacent",
            None,
            xav_a64_dump(
                "xfn_w7a15",
                [
                    [sym("lbl"), "xfn_w7a15"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("subs-i"), 16, 16, 1],
                    [sym("movz"), 0, 0, 0],
                    [sym("str-x"), 16, 28, 328],
                    [sym("bcond"), "lt", "rt_sandbox_fuel_err"],
                    [sym("ret")]
                ]
            ),
            "not directly after the subs-i"
        ],
        [
            "a64-neg-w7-fuel-sub-no-flags",
            None,
            xav_a64_dump(
                "xfn_w7a16",
                [
                    [sym("lbl"), "xfn_w7a16"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("sub-i"), 16, 16, 1],
                    [sym("str-x"), 16, 28, 328],
                    [sym("bcond"), "lt", "rt_sandbox_fuel_err"],
                    [sym("ret")]
                ]
            ),
            "sandbox fuel [x28 + 328] written"
        ],
        [
            "a64-neg-w7-fuel-trap-not-lt",
            None,
            xav_a64_dump(
                "xfn_w7a17",
                [
                    [sym("lbl"), "xfn_w7a17"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("subs-i"), 16, 16, 1],
                    [sym("str-x"), 16, 28, 328],
                    [sym("bcond"), "le", "rt_sandbox_fuel_err"],
                    [sym("ret")]
                ]
            ),
            "not directly followed by the b.lt"
        ]
    ]

# Negative W7-4 fixtures (closure environments, the AArch64 X8 port): a function that reads x9 on entry (its closure
# environment, an inter-procedural summary) is never entered by a direct, conditional or rt_tail_guard transfer with a
# forged x9 (since W9-3 such a transfer is refused unless it is the reader's own, keeping its entry x9).
# local
def xav_a64_neg_w7_env_cases() -> list[Any]:
    return [
        [
            "a64-neg-w7-env-direct-tail",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w7e20",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_w7e20"], [sym("movz"), 9, 4096, 0], [sym("b"), "xfn_lam_w7e20"]]
                    ],
                    [
                        "xfn_lam_w7e20",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_lam_w7e20"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("ldur-x"), 0, 9, 36],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 0, 4],
                            [sym("blr"), 16],
                            [sym("lbl"), ".Lx"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-direct-call",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w7e21",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w7e21"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("add-i"), 9, 0, 64],
                            [sym("bl"), "xfn_lam_w7e21"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_lam_w7e21",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_lam_w7e21"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("ldur-x"), 0, 9, 36],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 0, 4],
                            [sym("blr"), 16],
                            [sym("lbl"), ".Lx"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-cond-tail",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w7e22",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w7e22"],
                            [sym("movz"), 9, 4096, 0],
                            [sym("cbz"), 0, "xfn_lam_w7e22"],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_lam_w7e22",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_lam_w7e22"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("ldur-x"), 0, 9, 36],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 0, 4],
                            [sym("blr"), 16],
                            [sym("lbl"), ".Lx"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-tailguard-entry",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w7e23",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w7e23"],
                            [sym("movz"), 9, 4096, 0],
                            [sym("adr-lbl"), 10, "xfn_lam_w7e23"],
                            [sym("movz"), 11, 1, 0],
                            [sym("b"), "rt_tail_guard"]
                        ]
                    ],
                    [
                        "xfn_lam_w7e23",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_lam_w7e23"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("ldur-x"), 0, 9, 36],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 0, 4],
                            [sym("blr"), 16],
                            [sym("lbl"), ".Lx"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "rt_tail_guard target x10"
        ],
        [
            "a64-neg-w7-env-forward",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w7e24",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_w7e24"], [sym("movz"), 9, 4096, 0], [sym("b"), "xfn_w7e24f"]]
                    ],
                    ["xfn_w7e24f", 0, 32, True, [[sym("lbl"), "xfn_w7e24f"], [sym("b"), "xfn_lam_w7e24"]]],
                    [
                        "xfn_lam_w7e24",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_lam_w7e24"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("ldur-x"), 0, 9, 36],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 0, 4],
                            [sym("blr"), 16],
                            [sym("lbl"), ".Lx"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-spill-reload-read",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w7e25",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_w7e25"], [sym("movz"), 9, 4096, 0], [sym("b"), "xfn_lam_w7e25"]]
                    ],
                    [
                        "xfn_lam_w7e25",
                        0,
                        48,
                        True,
                        [
                            [sym("lbl"), "xfn_lam_w7e25"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stur-x"), 9, 29, -16],
                            [sym("ldur-x"), 9, 29, -16],
                            [sym("ldur-x"), 0, 9, 36],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-spill-w-read",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w7e26",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_w7e26"], [sym("movz"), 9, 4096, 0], [sym("b"), "xfn_lam_w7e26"]]
                    ],
                    [
                        "xfn_lam_w7e26",
                        0,
                        48,
                        True,
                        [
                            [sym("lbl"), "xfn_lam_w7e26"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stur-x"), 9, 29, -16],
                            [sym("ldur-w"), 0, 29, -16],
                            [sym("ldur-x"), 9, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-spill-alias-read",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w7e27",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_w7e27"], [sym("movz"), 9, 4096, 0], [sym("b"), "xfn_lam_w7e27"]]
                    ],
                    [
                        "xfn_lam_w7e27",
                        0,
                        48,
                        True,
                        [
                            [sym("lbl"), "xfn_lam_w7e27"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("sub-i"), 1, 29, 16],
                            [sym("stur-x"), 9, 29, -16],
                            [sym("ldr-x"), 0, 1, 0],
                            [sym("ldur-x"), 9, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-spill-tailguard",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w7e28",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_w7e28"], [sym("movz"), 9, 4096, 0], [sym("b"), "xfn_w7e28_fwd"]]
                    ],
                    [
                        "xfn_w7e28_fwd",
                        0,
                        48,
                        True,
                        [
                            [sym("lbl"), "xfn_w7e28_fwd"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("adr-lbl"), 10, "xfn_lam_w7e28"],
                            [sym("stur-x"), 9, 29, -16],
                            [sym("ldur-x"), 9, 29, -16],
                            [sym("movz"), 11, 1, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("b"), "rt_tail_guard"]
                        ]
                    ],
                    [
                        "xfn_lam_w7e28",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_lam_w7e28"], [sym("ldur-x"), 0, 9, 36], [sym("ret")]]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ]
    ]

# Positive W7-4 fixtures: the compiler fuel tick at an entry, at a loop header, through a copy and through an exact
# TC pointer copy, and closure bodies re-entering themselves with their unmodified entry x9 (Tier A and Tier B).
# local
def xav_a64_w7_fuel_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-w7-fuel-entry-tick",
            True,
            xav_a64_dump(
                "xfn_w7ap1",
                [
                    [sym("lbl"), "xfn_w7ap1"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("subs-i"), 16, 16, 1],
                    [sym("str-x"), 16, 28, 328],
                    [sym("bcond"), "lt", "rt_sandbox_fuel_err"],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-w7-fuel-loop-tick",
            True,
            xav_a64_dump(
                "xfn_w7ap2",
                [
                    [sym("lbl"), "xfn_w7ap2"],
                    [sym("movz"), 0, 0, 0],
                    [sym("lbl"), ".Lw7h"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("subs-i"), 16, 16, 1],
                    [sym("str-x"), 16, 28, 328],
                    [sym("bcond"), "lt", "rt_sandbox_fuel_err"],
                    [sym("add-i"), 0, 0, 8],
                    [sym("cmp-i"), 0, 80],
                    [sym("bcond"), "lt", ".Lw7h"],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-w7-fuel-copy-tick",
            True,
            xav_a64_dump(
                "xfn_w7ap3",
                [
                    [sym("lbl"), "xfn_w7ap3"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("mov-rr"), 17, 16],
                    [sym("subs-i"), 17, 17, 4],
                    [sym("str-x"), 17, 28, 328],
                    [sym("bcond"), "lt", "rt_sandbox_fuel_err"],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-w7-fuel-tc-alias-tick",
            True,
            xav_a64_dump(
                "xfn_w7ap4",
                [
                    [sym("lbl"), "xfn_w7ap4"],
                    [sym("add-i"), 1, 28, 320],
                    [sym("ldr-x"), 16, 1, 8],
                    [sym("subs-i"), 16, 16, 1],
                    [sym("str-x"), 16, 1, 8],
                    [sym("bcond"), "lt", "rt_sandbox_fuel_err"],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-w7-env-self-tail",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_lam_w7ap5",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_lam_w7ap5"],
                            [sym("ldur-x"), 0, 9, 36],
                            [sym("cbz"), 0, ".Lq"],
                            [sym("b"), "xfn_lam_w7ap5"],
                            [sym("lbl"), ".Lq"],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-w9-env-self-call",
            True,
            xav_a64_w87_call("xfn_w7ap6", [
                [sym("adr-lbl"), 0, "xfn_lam_w7ap6"],
                [sym("movz"), 1, 8, 0],
                [sym("movz"), 2, 1, 0],
                [sym("movz"), 3, 7, 0],
                [sym("bl"), "rt_alloc_clo"]
            ], [
                [
                    "xfn_lam_w7ap6",
                    0,
                    32,
                    True,
                    [
                        [sym("lbl"), "xfn_lam_w7ap6"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("ldur-x"), 0, 9, 36],
                        [sym("cbz"), 0, ".Lq"],
                        [sym("bl"), "xfn_lam_w7ap6"],
                        [sym("lbl"), ".Lq"],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ]
                ]
            ])
        ],
        [
            "a64-pos-w7-env-spill-slowpath",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w7ap7",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_w7ap7"], [sym("movz"), 9, 4096, 0], [sym("b"), "xfn_w7ap7_callee"]]
                    ],
                    [
                        "xfn_w7ap7_callee",
                        0,
                        48,
                        True,
                        [
                            [sym("lbl"), "xfn_w7ap7_callee"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stur-x"), 9, 29, -16],
                            [sym("movz"), 0, 24, 0],
                            [sym("bl"), "rt_alloc"],
                            [sym("ldur-x"), 9, 29, -16],
                            [sym("movz"), 0, 0, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Negative W8-1 fixtures: a blr / br / rt_tail_guard closure transfer passes the very closure its code word came from
# as the environment x9 (two guarded closures, a swapped or stale environment), a root entrypoint never reads x9, and
# a cold fuel trap stub only calls or branches to rt_sandbox_fuel_err.
# local
def xav_a64_neg_w8_cases() -> list[Any]:
    return [
        [
            "a64-neg-w8-mixed-blr",
            None,
            xav_a64_dump(
                "xfn_w8a1",
                [
                    [sym("lbl"), "xfn_w8a1"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("ldur-x"), 16, 0, 4],
                    [sym("mov-rr"), 9, 1],
                    [sym("blr"), 16],
                    [sym("lbl"), ".Lx"],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "mixed closure code word and environment"
        ],
        [
            "a64-neg-w8-mixed-br",
            None,
            xav_a64_dump(
                "xfn_w8a2",
                [
                    [sym("lbl"), "xfn_w8a2"],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("ldur-x"), 16, 0, 4],
                    [sym("mov-rr"), 9, 1],
                    [sym("br"), 16],
                    [sym("lbl"), ".Lx"],
                    [sym("ret")]
                ]
            ),
            "mixed closure code word and environment"
        ],
        [
            "a64-neg-w8-mixed-tailguard",
            None,
            xav_a64_dump(
                "xfn_w8a3",
                [
                    [sym("lbl"), "xfn_w8a3"],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("ldur-x"), 10, 0, 4],
                    [sym("mov-rr"), 9, 1],
                    [sym("movz"), 11, 1, 0],
                    [sym("b"), "rt_tail_guard"],
                    [sym("lbl"), ".Lx"],
                    [sym("ret")]
                ]
            ),
            "rt_tail_guard through x10 with the code word of a guarded closure other than the closure environment x9"
        ],
        [
            "a64-neg-w8-env-swap-after-load",
            None,
            xav_a64_dump(
                "xfn_w8a4",
                [
                    [sym("lbl"), "xfn_w8a4"],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 0],
                    [sym("ldur-x"), 16, 9, 4],
                    [sym("mov-rr"), 9, 1],
                    [sym("br"), 16],
                    [sym("lbl"), ".Lx"],
                    [sym("ret")]
                ]
            ),
            "mixed closure code word and environment"
        ],
        [
            "a64-neg-w8-stale-env-copy",
            None,
            xav_a64_dump(
                "xfn_w8a5",
                [
                    [sym("lbl"), "xfn_w8a5"],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 0],
                    [sym("mov-rr"), 2, 9],
                    [sym("mov-rr"), 9, 1],
                    [sym("ldur-x"), 16, 2, 4],
                    [sym("br"), 16],
                    [sym("lbl"), ".Lx"],
                    [sym("ret")]
                ]
            ),
            "mixed closure code word and environment"
        ],
        [
            "a64-neg-w8-root-reads-x9",
            None,
            xav_a64_dump("xfn_w8a6", [[sym("lbl"), "xfn_w8a6"], [sym("ldur-x"), 0, 9, 36], [sym("ret")]]),
            "root entrypoint reads x9 as its closure environment"
        ],
        [
            "a64-neg-w8-root-forward",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    ["xfn_w8a7", 0, 32, True, [[sym("lbl"), "xfn_w8a7"], [sym("b"), "xfn_lam_w8a7"]]],
                    [
                        "xfn_lam_w8a7",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_lam_w8a7"], [sym("ldur-x"), 0, 9, 36], [sym("ret")]]
                    ]
                ]
            ],
            "xfn_w8a7@1: function xfn_lam_w8a7 reads x9 as its closure environment but is entered directly"
        ],
        [
            "a64-neg-w8-root-top-init",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn___air_top_init",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn___air_top_init"], [sym("ldur-x"), 0, 9, 36], [sym("ret")]]
                    ],
                    [
                        "xfn_w8a8",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w8a8"],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("b"), "xfn___air_top_init"],
                            [sym("lbl"), ".Lx"],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "root entrypoint reads x9 as its closure environment"
        ],
        [
            "a64-neg-w8-fuel-stub-branch-back",
            None,
            xav_a64_dump(
                "xfn_w8a9",
                [
                    [sym("lbl"), "xfn_w8a9"],
                    [sym("movz"), 0, 0, 0],
                    [sym("lbl"), ".Lw8h"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("subs-i"), 16, 16, 1],
                    [sym("str-x"), 16, 28, 328],
                    [sym("bcond"), "lt", ".Lsbf_w8"],
                    [sym("add-i"), 0, 0, 8],
                    [sym("cmp-i"), 0, 80],
                    [sym("bcond"), "lt", ".Lw8h"],
                    [sym("ret")],
                    [sym("lbl"), ".Lsbf_w8"],
                    [sym("b"), ".Lw8h"]
                ]
            ),
            "not directly followed by the b.lt"
        ],
        [
            "a64-neg-w8-fuel-stub-cond-back",
            None,
            xav_a64_dump(
                "xfn_w8a10",
                [
                    [sym("lbl"), "xfn_w8a10"],
                    [sym("movz"), 0, 0, 0],
                    [sym("lbl"), ".Lw8h"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("subs-i"), 16, 16, 1],
                    [sym("str-x"), 16, 28, 328],
                    [sym("bcond"), "lt", ".Lsbf_w8"],
                    [sym("add-i"), 0, 0, 8],
                    [sym("cmp-i"), 0, 80],
                    [sym("bcond"), "lt", ".Lw8h"],
                    [sym("ret")],
                    [sym("lbl"), ".Lsbf_w8"],
                    [sym("cbz"), 0, ".Lw8h"],
                    [sym("bl"), "rt_sandbox_fuel_err"],
                    [sym("brk"), 0]
                ]
            ),
            "not directly followed by the b.lt"
        ]
    ]

# Negative W8-1 review R2 fixtures: a closure body that branches back to its entry with a forged x9, environment
# readers without a verified producer (a dead lambda stub, a reader-only cycle), csel or a CFG join putting another
# guarded closure in x9, and a cold fuel trap stub behind two labels.
# local
def xav_a64_neg_w8r2_cases() -> list[Any]:
    return [
        [
            "a64-neg-w8-self-branch-env",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w8a11",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w8a11"],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 0, 4],
                            [sym("br"), 16],
                            [sym("lbl"), ".Lx"],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_w8a11f",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w8a11f"],
                            [sym("ldur-x"), 0, 9, 36],
                            [sym("cbz"), 0, ".Lq"],
                            [sym("movz"), 9, 4096, 0],
                            [sym("b"), "xfn_w8a11f"],
                            [sym("lbl"), ".Lq"],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "branch back to the entry of a function that reads x9"
        ],
        [
            "a64-neg-w8-dead-lambda-stub",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    ["xfn_w8a12", 0, 32, True, [[sym("lbl"), "xfn_w8a12"], [sym("ldur-x"), 0, 9, 36], [sym("ret")]]],
                    ["xfn_lam_w8a12", 0, 32, True, [[sym("lbl"), "xfn_lam_w8a12"], [sym("b"), "xfn_w8a12"]]]
                ]
            ],
            "root entrypoint reads x9 as its closure environment"
        ],
        [
            "a64-neg-w8-mutual-recursion",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w8a13a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w8a13a"],
                            [sym("ldur-x"), 0, 9, 36],
                            [sym("adr-lbl"), 1, "xfn_w8a13b"],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_w8a13b",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w8a13b"],
                            [sym("ldur-x"), 0, 9, 36],
                            [sym("adr-lbl"), 1, "xfn_w8a13a"],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "root entrypoint reads x9 as its closure environment"
        ],
        [
            "a64-neg-w8-csel-env",
            None,
            xav_a64_dump(
                "xfn_w8a14",
                [
                    [sym("lbl"), "xfn_w8a14"],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 0],
                    [sym("ldur-x"), 16, 9, 4],
                    [sym("cmp-i"), 2, 0],
                    [sym("csel"), 9, 0, 1, "eq"],
                    [sym("br"), 16],
                    [sym("lbl"), ".Lx"],
                    [sym("ret")]
                ]
            ),
            "closure environment"
        ],
        [
            "a64-neg-w8-merge-env",
            None,
            xav_a64_dump(
                "xfn_w8a15",
                [
                    [sym("lbl"), "xfn_w8a15"],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("cbz"), 2, ".La"],
                    [sym("mov-rr"), 9, 0],
                    [sym("b"), ".Lb"],
                    [sym("lbl"), ".La"],
                    [sym("mov-rr"), 9, 1],
                    [sym("lbl"), ".Lb"],
                    [sym("ldur-x"), 16, 0, 4],
                    [sym("br"), 16],
                    [sym("lbl"), ".Lx"],
                    [sym("ret")]
                ]
            ),
            "mixed closure code word and environment"
        ],
        [
            "a64-neg-w8-fuel-stub-label-chain",
            None,
            xav_a64_dump(
                "xfn_w8a16",
                [
                    [sym("lbl"), "xfn_w8a16"],
                    [sym("movz"), 0, 0, 0],
                    [sym("lbl"), ".Lw8h"],
                    [sym("ldr-x"), 16, 28, 328],
                    [sym("subs-i"), 16, 16, 1],
                    [sym("str-x"), 16, 28, 328],
                    [sym("bcond"), "lt", ".Lsbf_w8"],
                    [sym("add-i"), 0, 0, 8],
                    [sym("cmp-i"), 0, 80],
                    [sym("bcond"), "lt", ".Lw8h"],
                    [sym("ret")],
                    [sym("lbl"), ".Lsbf_w8"],
                    [sym("lbl"), ".Lsbf2_w8"],
                    [sym("b"), ".Lw8h"]
                ]
            ),
            "not directly followed by the b.lt"
        ]
    ]

# Positive W8-1 fixtures: closure transfers whose environment x9 is the closure the code word came from (copied
# before the load, loaded through x9 itself, one of two guarded closures, through rt_tail_guard), and a dead closure
# body that reads x9 (no root entrypoint).
# local
def xav_a64_w8_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-w8-copy-then-load",
            True,
            xav_a64_dump(
                "xfn_w8ap1",
                [
                    [sym("lbl"), "xfn_w8ap1"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 1],
                    [sym("ldur-x"), 16, 1, 4],
                    [sym("blr"), 16],
                    [sym("lbl"), ".Lx"],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-w8-load-via-x9",
            True,
            xav_a64_dump(
                "xfn_w8ap2",
                [
                    [sym("lbl"), "xfn_w8ap2"],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 0],
                    [sym("ldur-x"), 16, 9, 4],
                    [sym("br"), 16],
                    [sym("lbl"), ".Lx"],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-w8-tailguard-env",
            True,
            xav_a64_dump(
                "xfn_w8ap3",
                [
                    [sym("lbl"), "xfn_w8ap3"],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 1],
                    [sym("ldur-x"), 10, 1, 4],
                    [sym("movz"), 11, 1, 0],
                    [sym("b"), "rt_tail_guard"],
                    [sym("lbl"), ".Lx"],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-w8-dead-lambda-reader",
            True,
            xav_a64_dump(
                "xfn_lam_w8ap4",
                [[sym("lbl"), "xfn_lam_w8ap4"], [sym("ldur-x"), 0, 9, 36], [sym("ret")]]
            )
        ]
    ]

# Build a W8-7 AArch64 fixture: function `fname` running `pre` (which leaves a closure in x0), then the guarded closure
# call through x0's code word with x0 as the environment x9, plus the extra function entries `more`.
# local
def xav_a64_w87_call(fname: str, pre: list[Any], more: list[Any]) -> list[Any]:
    return [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        None,
        None,
        cons(
            [
                fname,
                0,
                32,
                True,
                append(
                    [[sym("lbl"), fname], [sym("stp-pre"), 29, 30, 31, -2], [sym("mov-rr"), 29, 31]],
                    append(
                        pre,
                        [
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("ldur-x"), 17, 0, 12],
                            [sym("cmp-i"), 17, 1],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 0, 4],
                            [sym("blr"), 16],
                            [sym("lbl"), ".Lx"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    )
                )
            ],
            more
        )
    ]

# A one-instruction-body AArch64 closure body `fname` reading its first captured slot `[x9 + 36]`.
# local
def xav_a64_w87_reader(fname: str) -> list[Any]:
    return [fname, 0, 32, True, [[sym("lbl"), fname], [sym("ldur-x"), 0, 9, 36], [sym("ret")]]]

# Negative W8-7 fixtures: a static closure record (40 bytes, no captured slot) never reaches a closure body that reads
# its captured values from x9 (its own code word, rt_call_clo, another function, a direct, rt_tail_guard or back-edge
# transfer, a frame spill), and a same-unit record (or, in Tier B, any record) names a function of the dump.
# local
def xav_a64_neg_w87_cases() -> list[Any]:
    return [
        [
            "a64-neg-w87-sclo-codeword-call",
            None,
            xav_a64_w87_call("xfn_w87a1", [[sym("adr-lbl-add"), 0, "xclo_lam_t_8751", 4]], [xav_a64_w87_reader("xfn_lam_8751")]),
            "xfn_w87a1: static closure record xclo_lam_t_8751 materialized for xfn_lam_8751, which reads x9"
        ],
        [
            "a64-neg-w87-sclo-callclo",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w87a2",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w87a2"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xclo_lam_f4_8752", 4],
                            [sym("movz"), 1, 0, 0],
                            [sym("bl"), "rt_call_clo"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    xav_a64_w87_reader("xfn_lam_8752")
                ]
            ],
            "xfn_w87a2: static closure record xclo_lam_f4_8752 materialized for xfn_lam_8752, which reads x9"
        ],
        [
            "a64-neg-w87-sclo-pass-value",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w87a3",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_w87a3"], [sym("adr-lbl-add"), 0, "xclo_lam_t_8753", 4], [sym("b"), "xfn_w87a3b"]]
                    ],
                    nth(0, nth(4, xav_a64_w87_call("xfn_w87a3b", None, None))),
                    xav_a64_w87_reader("xfn_lam_8753")
                ]
            ],
            "xfn_w87a3: static closure record xclo_lam_t_8753 materialized for xfn_lam_8753, which reads x9"
        ],
        [
            "a64-neg-w87-sclo-direct-env",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w87a4",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w87a4"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xclo_w87a4", 4],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("bl"), "xfn_lam_8754"],
                            [sym("lbl"), ".Lx"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    xav_a64_w87_reader("xfn_lam_8754")
                ]
            ],
            "xfn_w87a4@8: function xfn_lam_8754 reads x9 as its closure environment but is entered with a static closure record in x9"
        ],
        [
            "a64-neg-w87-sclo-tailguard-entry",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w87a5",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w87a5"],
                            [sym("adr-lbl-add"), 0, "xclo_w87a5", 4],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("adr-lbl"), 10, "xfn_lam_8755"],
                            [sym("movz"), 11, 1, 0],
                            [sym("b"), "rt_tail_guard"],
                            [sym("lbl"), ".Lx"],
                            [sym("ret")]
                        ]
                    ],
                    xav_a64_w87_reader("xfn_lam_8755")
                ]
            ],
            "xfn_w87a5@8: rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w87-sclo-back-edge",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    nth(0, nth(4, xav_a64_w87_call("xfn_w87a6", None, None))),
                    [
                        "xfn_w87a6p",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w87a6p"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Ly"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 0, 4],
                            [sym("blr"), 16],
                            [sym("lbl"), ".Ly"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_lam_8756",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_lam_8756"],
                            [sym("ldur-x"), 0, 9, 36],
                            [sym("cbz"), 0, ".Lq"],
                            [sym("adr-lbl-add"), 9, "xclo_w87a6", 4],
                            [sym("and-bm"), 17, 9, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lq"],
                            [sym("b"), "xfn_lam_8756"],
                            [sym("lbl"), ".Lq"],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "xfn_lam_8756@7: branch back to the entry of a function that reads x9 as its closure environment with an x9 that is not a guarded closure (or is a static closure record)"
        ],
        [
            "a64-neg-w87-sclo-spill-env",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w87a7",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w87a7"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("adr-lbl-add"), 0, "xclo_w87a7", 4],
                            [sym("stur-x"), 0, 29, -16],
                            [sym("ldur-x"), 9, 29, -16],
                            [sym("and-bm"), 17, 9, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("bl"), "xfn_lam_8757"],
                            [sym("lbl"), ".Lx"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    xav_a64_w87_reader("xfn_lam_8757")
                ]
            ],
            "xfn_w87a7@10: function xfn_lam_8757 reads x9 as its closure environment but is entered with a static closure record in x9"
        ],
        [
            "a64-neg-w87-sclo-undefined",
            None,
            xav_a64_w87_call("xfn_w87a8", [[sym("adr-lbl-add"), 0, "xclo_lam_t_8758", 4]], None),
            "xfn_w87a8: static closure record xclo_lam_t_8758 of a function this dump does not define"
        ],
        [
            "a64-neg-w87-sclo-objpfx-lambda",
            None,
            xav_a64_dump(
                "xfn_w87a9",
                [[sym("lbl"), "xfn_w87a9"], [sym("adr-lbl-add"), 0, "o5a1_xclo_lam_f2_8759", 4], [sym("ret")]]
            ),
            "xfn_w87a9: static closure record o5a1_xclo_lam_f2_8759 of a function this dump does not define"
        ],
        [
            "a64-neg-w87-sclo-toplevel-reader",
            None,
            xav_a64_w87_call("xfn_w87a10", [[sym("adr-lbl-add"), 0, "xclo_w87a10r", 4]], [
                xav_a64_w87_reader("xfn_w87a10r"),
                [
                    "xfn_w87a10p",
                    0,
                    32,
                    True,
                    [
                        [sym("lbl"), "xfn_w87a10p"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("and-bm"), 17, 0, 0, 2],
                        [sym("cmp-i"), 17, 4],
                        [sym("bcond"), "ne", ".Ly"],
                        [sym("mov-rr"), 9, 0],
                        [sym("bl"), "xfn_w87a10r"],
                        [sym("lbl"), ".Ly"],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ]
                ]
            ]),
            "xfn_w87a10: static closure record xclo_w87a10r materialized for xfn_w87a10r, which reads x9"
        ],
        [
            "a64-neg-w87-sclo-forwarding-reader",
            None,
            xav_a64_w87_call("xfn_w87a11", [[sym("adr-lbl-add"), 0, "xclo_lam_t_8760", 4]], [
                ["xfn_lam_8760", 0, 32, True, [[sym("lbl"), "xfn_lam_8760"], [sym("b"), "xfn_lam_8761"]]],
                xav_a64_w87_reader("xfn_lam_8761")
            ]),
            "xfn_w87a11: static closure record xclo_lam_t_8760 materialized for xfn_lam_8760, which reads x9"
        ],
        [
            "a64-neg-w87-sclo-cross-unit-tier-b",
            True,
            xav_a64_dump(
                "xfn_w87a12",
                [[sym("lbl"), "xfn_w87a12"], [sym("adr-lbl-add"), 0, "xclo:w87ext", 4], [sym("ret")]]
            ),
            "xfn_w87a12: static closure record xclo:w87ext of a function this dump does not define"
        ],
        [
            "a64-neg-r85-ext-xfn-colon-reader",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn:r85g1",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn:r85g1"], [sym("adr-lbl"), 11, "xfn:r85e1"], [sym("ret")]]
                    ],
                    xav_a64_w87_reader("xfn:r85e1")
                ]
            ],
            "xfn:r85e1: externally callable entry reads x9 as its closure environment on entry; another unit can enter it without a verified environment"
        ],
        [
            "a64-neg-r85-ext-objpfx-reader",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "o5a1_xfn_r85g2",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "o5a1_xfn_r85g2"], [sym("adr-lbl"), 11, "o5a1_xfn_r85e2"], [sym("ret")]]
                    ],
                    xav_a64_w87_reader("o5a1_xfn_r85e2")
                ]
            ],
            "o5a1_xfn_r85e2: externally callable entry reads x9 as its closure environment on entry; another unit can enter it without a verified environment"
        ],
        [
            "a64-neg-r85-ext-alien-reader",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r85g3",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r85g3"],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("b"), "alien_r85e3"],
                            [sym("lbl"), ".Lx"],
                            [sym("ret")]
                        ]
                    ],
                    xav_a64_w87_reader("alien_r85e3")
                ]
            ],
            "forbidden AArch64 MIR function label outside the user code namespaces: alien_r85e3"
        ],
        [
            "a64-neg-r85-cross-unit-xfn-colon-tier-b",
            True,
            xav_a64_dump(
                "xfn_r85a4",
                [[sym("lbl"), "xfn_r85a4"], [sym("adr-lbl"), 0, "xfn:r85ext"], [sym("ret")]]
            ),
            "xfn_r85a4@1: forbidden cross-unit code address under --strict-unpriv: xfn:r85ext"
        ]
    ]

# Negative R85b fixtures (HIGH-1, MED-1, LOW-1): caller-side cross-unit non-exported targets (`b`/`adr-lbl`/
# `rt_tail_guard`), AArch64 function-label namespace checks, non-canonical `<pfx>xclo_lam_*` unit-private records,
# and `adr-ldr-x` namespace-aware rejections.
# local
def xav_a64_neg_r85b_cases() -> list[Any]:
    return [
        [
            "a64-neg-r85b-b-plain-evil",
            None,
            xav_a64_dump("xfn_r85b1", [[sym("lbl"), "xfn_r85b1"], [sym("movz"), 9, 42, 0], [sym("b"), "evil"]]),
            "xfn_r85b1@2: forbidden cross-unit call/jump to non-exported label: evil"
        ],
        [
            "a64-neg-r85b-b-pfxlam",
            None,
            xav_a64_dump(
                "xfn_r85b2",
                [[sym("lbl"), "xfn_r85b2"], [sym("movz"), 9, 42, 0], [sym("b"), "o5a1_xfn_lam_0"]]
            ),
            "xfn_r85b2@2: forbidden cross-unit call/jump to non-exported label: o5a1_xfn_lam_0"
        ],
        [
            "a64-neg-r85b-b-bare-xfn",
            None,
            xav_a64_dump(
                "xfn_r85b3",
                [[sym("lbl"), "xfn_r85b3"], [sym("movz"), 9, 42, 0], [sym("b"), "xfn_evil"]]
            ),
            "xfn_r85b3@2: forbidden cross-unit call/jump to non-exported label: xfn_evil"
        ],
        [
            "a64-neg-r85b-b-deadlam",
            None,
            xav_a64_dump(
                "xfn_r85b4",
                [[sym("lbl"), "xfn_r85b4"], [sym("movz"), 9, 42, 0], [sym("b"), "xfn_lam_78"]]
            ),
            "xfn_r85b4@2: forbidden cross-unit call/jump to non-exported label: xfn_lam_78"
        ],
        [
            "a64-neg-r85b-tg-plain-evil",
            None,
            xav_a64_dump(
                "xfn_r85b5",
                [
                    [sym("lbl"), "xfn_r85b5"],
                    [sym("adr-lbl"), 10, "evil"],
                    [sym("movz"), 9, 42, 0],
                    [sym("b"), "rt_tail_guard"]
                ]
            ),
            "xfn_r85b5@3: rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-r85b-adr-pfxlam",
            None,
            xav_a64_dump(
                "xfn_r85b6",
                [
                    [sym("lbl"), "xfn_r85b6"],
                    [sym("adr-lbl"), 10, "o5a1_xfn_lam_0"],
                    [sym("movz"), 9, 42, 0],
                    [sym("b"), "rt_tail_guard"]
                ]
            ),
            "xfn_r85b6@1: forbidden cross-unit adr-lbl of non-exported code label: o5a1_xfn_lam_0"
        ],
        [
            "a64-neg-r85b-fn-lbl-plain",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "ground",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "ground"],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("b"), "evil"],
                            [sym("lbl"), ".Lx"],
                            [sym("ret")]
                        ]
                    ],
                    xav_a64_w87_reader("evil")
                ]
            ],
            "forbidden AArch64 MIR function label outside the user code namespaces: ground"
        ],
        [
            "a64-neg-r85b-fn-lbl-dash",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "o-5_xfn:g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "o-5_xfn:g"],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("b"), "o-5_xfn:evil"],
                            [sym("lbl"), ".Lx"],
                            [sym("ret")]
                        ]
                    ],
                    xav_a64_w87_reader("o-5_xfn:evil")
                ]
            ],
            "forbidden AArch64 MIR function label outside the user code namespaces: o-5_xfn:g"
        ],
        [
            "a64-neg-r85b-ext-pfx-colon-reader",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "o5a1_xfn:r85g3",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "o5a1_xfn:r85g3"], [sym("adr-lbl"), 11, "o5a1_xfn:r85e3"], [sym("ret")]]
                    ],
                    xav_a64_w87_reader("o5a1_xfn:r85e3")
                ]
            ],
            "o5a1_xfn:r85e3: externally callable entry reads x9 as its closure environment on entry; another unit can enter it without a verified environment"
        ],
        [
            "a64-neg-r85b-sclo-pfxlam-noncanon",
            None,
            xav_a64_dump(
                "xfn_r85b10",
                [
                    [sym("lbl"), "xfn_r85b10"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("adr-lbl-add"), 0, "o5a1_xclo_lam_foo", 4],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 0],
                    [sym("ldur-x"), 16, 0, 4],
                    [sym("blr"), 16],
                    [sym("lbl"), ".Lx"],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "xfn_r85b10: static closure record o5a1_xclo_lam_foo of a function this dump does not define"
        ],
        [
            "a64-neg-r85b-adr-ldr-xfn-colon",
            None,
            xav_a64_dump(
                "xfn_r85b11",
                [[sym("lbl"), "xfn_r85b11"], [sym("adr-ldr-x"), 0, "xfn:foo"], [sym("ret")]]
            ),
            "xfn_r85b11@1: forbidden adr-ldr-x of code or jump-table label: xfn:foo"
        ],
        [
            "a64-neg-r85b-adr-ldr-pfx-xfn",
            None,
            xav_a64_dump(
                "xfn_r85b12",
                [[sym("lbl"), "xfn_r85b12"], [sym("adr-ldr-x"), 0, "o5a1_xfn_foo"], [sym("ret")]]
            ),
            "xfn_r85b12@1: forbidden adr-ldr-x of code or jump-table label: o5a1_xfn_foo"
        ],
        [
            "a64-neg-r85b-adr-ldr-pfx-jtbl",
            None,
            xav_a64_dump(
                "xfn_r85b13",
                [[sym("lbl"), "xfn_r85b13"], [sym("adr-ldr-x"), 0, "o5a1_xjtbl_3"], [sym("ret")]]
            ),
            "xfn_r85b13@1: forbidden adr-ldr-x of code or jump-table label: o5a1_xjtbl_3"
        ],
        [
            "a64-neg-r85b-adr-ldr-alien",
            None,
            xav_a64_dump(
                "xfn_r85b14",
                [[sym("lbl"), "xfn_r85b14"], [sym("adr-ldr-x"), 0, "alien_foo"], [sym("ret")]]
            ),
            "xfn_r85b14@1: forbidden adr-ldr-x of code or jump-table label: alien_foo"
        ],
        [
            "a64-neg-r85c-xaotop-reader",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r85c1",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_r85c1"], [sym("adr-lbl"), 11, "xfn_xa_top_o9c3_"], [sym("ret")]]
                    ],
                    xav_a64_w87_reader("xfn_xa_top_o9c3_")
                ]
            ],
            "xfn_xa_top_o9c3_: root entrypoint reads x9 as its closure environment on entry, but no verified caller in this dump passes it one"
        ],
        [
            "a64-neg-r85c-mid-xfn-colon-lbl",
            None,
            xav_a64_dump(
                "xfn:r85cg",
                [
                    [sym("lbl"), "xfn:r85cg"],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 0],
                    [sym("lbl"), "xfn:mid"],
                    [sym("ldur-x"), 0, 9, 36],
                    [sym("lbl"), ".Lx"],
                    [sym("ret")]
                ]
            ),
            "xfn:r85cg@5: forbidden AArch64 label definition outside local code namespaces: xfn:mid"
        ],
        [
            "a64-neg-r85d-wp-top-reader",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r85d1",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_r85d1"], [sym("adr-lbl"), 11, "xfn_r85d1e"], [sym("ret")]]
                    ],
                    xav_a64_w87_reader("xfn_r85d1e")
                ]
            ],
            "xfn_r85d1e: top-level function reads x9 as its closure environment on entry; the host enters it through its static closure record"
        ],
        [
            "a64-neg-r85d-wp-top-fwd",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r85d2",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_r85d2"], [sym("adr-lbl"), 11, "xfn_r85d2e"], [sym("ret")]]
                    ],
                    ["xfn_r85d2e", 0, 32, True, [[sym("lbl"), "xfn_r85d2e"], [sym("b"), "xfn_lam_85d2"]]],
                    xav_a64_w87_reader("xfn_lam_85d2")
                ]
            ],
            "xfn_r85d2e@1: function xfn_lam_85d2 reads x9 as its closure environment but is entered directly, not through the code word of its own closure (another closure may hold fewer captured slots)"
        ]
    ]

# Positive W8-7 fixtures: static closure records of functions that never read x9 (called through their code word,
# handed to rt_call_clo), a capturing lambda reached only through its heap closure, and (Tier A only) the exported
# record of another unit.
# local
def xav_a64_w87_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-w87-sclo-codeword-call",
            True,
            xav_a64_w87_call("xfn_w87ap1", [[sym("adr-lbl-add"), 0, "xclo_lam_t_8771", 4]], [["xfn_lam_8771", 0, 32, True, [[sym("lbl"), "xfn_lam_8771"], [sym("movz"), 0, 7, 0], [sym("ret")]]]])
        ],
        [
            "a64-pos-w87-sclo-callclo",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_w87ap2",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_w87ap2"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xclo_lam_f4_8772", 4],
                            [sym("movz"), 1, 0, 0],
                            [sym("bl"), "rt_call_clo"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_lam_8772", 0, 32, True, [[sym("lbl"), "xfn_lam_8772"], [sym("movz"), 0, 8, 0], [sym("ret")]]]
                ]
            ]
        ],
        [
            "a64-pos-w87-sclo-heap-capturing-sibling",
            True,
            xav_a64_w87_call("xfn_w87ap3", [
                [sym("adr-lbl"), 0, "xfn_lam_8773"],
                [sym("movz"), 1, 8, 0],
                [sym("movz"), 2, 8, 0],
                [sym("movz"), 3, 7, 0],
                [sym("bl"), "rt_alloc_clo"],
                [sym("adr-lbl-add"), 1, "xclo_lam_t_8774", 4]
            ], [
                xav_a64_w87_reader("xfn_lam_8773"),
                ["xfn_lam_8774", 0, 32, True, [[sym("lbl"), "xfn_lam_8774"], [sym("movz"), 0, 7, 0], [sym("ret")]]]
            ])
        ],
        [
            "a64-pos-w87-sclo-cross-unit-export",
            None,
            xav_a64_dump(
                "xfn_w87ap4",
                [[sym("lbl"), "xfn_w87ap4"], [sym("adr-lbl-add"), 0, "xclo:w87ext", 4], [sym("ret")]]
            )
        ],
        [
            "a64-pos-r85-sclo-xclo-colon-call",
            True,
            xav_a64_w87_call("xfn:r85ap5", [[sym("adr-lbl-add"), 0, "xclo:r85h5", 4]], [["xfn:r85h5", 0, 32, True, [[sym("lbl"), "xfn:r85h5"], [sym("movz"), 0, 7, 0], [sym("ret")]]]])
        ]
    ]

# W9-3 AArch64 dump: function `fname` allocating a heap closure for `code` with `nenv` captured slots (rt_alloc_clo),
# guarding it into x9 and then running `tail` (the transfer under test, from instruction 12) inside its frame, plus
# the extra function entries `more`.
# local
def xav_a64_w93_heap(fname: str, code: str, nenv: int, tail_2: list[Any], more: list[Any]) -> list[Any]:
    return [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        None,
        None,
        cons(
            [
                fname,
                0,
                32,
                True,
                append(
                    [
                        [sym("lbl"), fname],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("adr-lbl"), 0, code],
                        [sym("movz"), 1, 8, 0],
                        [sym("movz"), 2, nenv, 0],
                        [sym("movz"), 3, 7, 0],
                        [sym("bl"), "rt_alloc_clo"],
                        [sym("and-bm"), 17, 0, 0, 2],
                        [sym("cmp-i"), 17, 4],
                        [sym("bcond"), "ne", ".Lw93x"],
                        [sym("mov-rr"), 9, 0]
                    ],
                    append(
                        tail_2,
                        [[sym("lbl"), ".Lw93x"], [sym("mov-rr"), 31, 29], [sym("ldp-post"), 29, 30, 31, 2], [sym("ret")]]
                    )
                )
            ],
            more
        )
    ]

# W9-3 AArch64 function entry `fname` whose body is `insts` after its entry label.
# local
def xav_a64_w93_fn(fname: str, insts: list[Any]) -> list[Any]:
    return [fname, 0, 32, True, cons([sym("lbl"), fname], insts)]

# W9-3 AArch64 closure body `fname` that copies x9 into x4 (as compiled lambdas do), calls its first captured slot as a
# closure after an arity-`k` guard and dereferences the result: x4 is an argument of that call only when `k` is at
# least 5 (xav-env-a-clo-use).
# local
def xav_a64_w93_clo_reader(fname: str, k: int) -> list[Any]:
    return xav_a64_w93_fn(fname, [
        [sym("stp-pre"), 29, 30, 31, -2],
        [sym("mov-rr"), 29, 31],
        [sym("mov-rr"), 4, 9],
        [sym("ldur-x"), 1, 9, 36],
        [sym("and-bm"), 17, 1, 0, 2],
        [sym("cmp-i"), 17, 4],
        [sym("bcond"), "ne", ".Lq"],
        [sym("ldur-x"), 17, 1, 12],
        [sym("cmp-i"), 17, k],
        [sym("bcond"), "ne", ".Lq"],
        [sym("mov-rr"), 9, 1],
        [sym("ldur-x"), 16, 1, 4],
        [sym("blr"), 16],
        [sym("ldur-x"), 2, 0, 7],
        [sym("lbl"), ".Lq"],
        [sym("mov-rr"), 31, 29],
        [sym("ldp-post"), 29, 30, 31, 2],
        [sym("ret")]
    ])

# The closure call through x0's own code word (x9 its closure) that ends most W9-3 capture-count fixtures.
# local
def xav_a64_w93_own_call() -> list[Any]:
    return [
        [sym("ldur-x"), 17, 0, 12],
        [sym("cmp-i"), 17, 1],
        [sym("bcond"), "ne", ".Lw93x"],
        [sym("ldur-x"), 16, 0, 4],
        [sym("blr"), 16]
    ]

# Negative W9-3 fixtures (direct entry): a function that reads x9 on entry is entered only through the code word of
# its own closure or by itself with its unmodified entry x9, so another function's guarded heap closure (a direct,
# conditional or rt_tail_guard transfer), a guarded parameter, a static record laundered through a call return or
# the heap, and a branch or call back to its own entry with another closure are refused.
# local
def xav_a64_neg_w93_entry_cases() -> list[Any]:
    rd = "reads x9 as its closure environment but is entered directly, not through the code word of its own closure"
    other = (lambda nm: xav_a64_w93_fn(nm, [[sym("movz"), 0, 7, 0], [sym("ret")]]))
    return [
        [
            "a64-neg-w93-heap-other-direct-b",
            None,
            xav_a64_w93_heap("xfn_w93a1", "xfn_lam_9381o", 0, [[sym("mov-rr"), 31, 29], [sym("ldp-post"), 29, 30, 31, 2], [sym("b"), "xfn_lam_9381"]], [other("xfn_lam_9381o"), xav_a64_w87_reader("xfn_lam_9381")]),
            ("xfn_w93a1@14: function xfn_lam_9381 " + rd)
        ],
        [
            "a64-neg-w93-heap-other-direct-bl",
            None,
            xav_a64_w93_heap("xfn_w93a2", "xfn_lam_9382o", 0, [[sym("bl"), "xfn_lam_9382"]], [other("xfn_lam_9382o"), xav_a64_w87_reader("xfn_lam_9382")]),
            ("xfn_w93a2@12: function xfn_lam_9382 " + rd)
        ],
        [
            "a64-neg-w93-heap-other-tailguard-entry",
            None,
            xav_a64_w93_heap("xfn_w93a3", "xfn_lam_9383o", 0, [
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("adr-lbl"), 10, "xfn_lam_9383"],
                [sym("movz"), 11, 1, 0],
                [sym("b"), "rt_tail_guard"]
            ], [other("xfn_lam_9383o"), xav_a64_w87_reader("xfn_lam_9383")]),
            "xfn_w93a3@16: rt_tail_guard target x10 is the entry of another function that reads x9 as its closure environment"
        ],
        [
            "a64-neg-w93-heap-other-cond-branch",
            None,
            xav_a64_w93_heap("xfn_w93a4", "xfn_lam_9384o", 0, [
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("cbz"), 1, "xfn_lam_9384"],
                [sym("ret")]
            ], [other("xfn_lam_9384o"), xav_a64_w87_reader("xfn_lam_9384")]),
            ("xfn_w93a4@14: function xfn_lam_9384 " + rd)
        ],
        [
            "a64-neg-w93-param-direct-b",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    xav_a64_w93_fn("xfn_w93a5", [
                        [sym("and-bm"), 17, 0, 0, 2],
                        [sym("cmp-i"), 17, 4],
                        [sym("bcond"), "ne", ".Lq"],
                        [sym("mov-rr"), 9, 0],
                        [sym("b"), "xfn_lam_9385"],
                        [sym("lbl"), ".Lq"],
                        [sym("ret")]
                    ]),
                    xav_a64_w87_reader("xfn_lam_9385")
                ]
            ],
            ("xfn_w93a5@5: function xfn_lam_9385 " + rd)
        ],
        [
            "a64-neg-w93-launder-call-return",
            None,
            xav_a64_w87_call("xfn_w93a6", [
                [sym("bl"), "xfn_w93a6r"],
                [sym("and-bm"), 17, 0, 0, 2],
                [sym("cmp-i"), 17, 4],
                [sym("bcond"), "ne", ".Lx"],
                [sym("mov-rr"), 9, 0],
                [sym("bl"), "xfn_lam_9386"]
            ], [
                xav_a64_w93_fn("xfn_w93a6r", [[sym("adr-lbl-add"), 0, "xclo_w93a6r", 4], [sym("ret")]]),
                xav_a64_w87_reader("xfn_lam_9386")
            ]),
            "xfn_w93a6@8: function xfn_lam_9386 reads x9 as its closure environment but is entered with a static closure record in x9 (no captured slots)"
        ],
        [
            "a64-neg-w93-launder-heap-store",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    xav_a64_w93_fn("xfn_w93a7", [
                        [sym("adr-lbl-add"), 0, "xclo_w93a7", 4],
                        [sym("stur-x"), 0, 1, 7],
                        [sym("ldur-x"), 2, 1, 7],
                        [sym("and-bm"), 17, 2, 0, 2],
                        [sym("cmp-i"), 17, 4],
                        [sym("bcond"), "ne", ".Lq"],
                        [sym("mov-rr"), 9, 2],
                        [sym("b"), "xfn_lam_9387"],
                        [sym("lbl"), ".Lq"],
                        [sym("ret")]
                    ]),
                    xav_a64_w87_reader("xfn_lam_9387")
                ]
            ],
            ("xfn_w93a7@8: function xfn_lam_9387 " + rd)
        ],
        [
            "a64-neg-w93-back-edge-other-closure",
            None,
            xav_a64_dump(
                "xfn_lam_9388",
                [
                    [sym("lbl"), "xfn_lam_9388"],
                    [sym("ldur-x"), 0, 9, 36],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lq"],
                    [sym("mov-rr"), 9, 1],
                    [sym("b"), "xfn_lam_9388"],
                    [sym("lbl"), ".Lq"],
                    [sym("ret")]
                ]
            ),
            "xfn_lam_9388@6: branch back to the entry of a function that reads x9 as its closure environment with an x9 other than its unmodified entry closure"
        ],
        [
            "a64-neg-w93-self-call-other-closure",
            None,
            xav_a64_dump(
                "xfn_lam_9389",
                [
                    [sym("lbl"), "xfn_lam_9389"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("ldur-x"), 0, 9, 36],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lq"],
                    [sym("mov-rr"), 9, 1],
                    [sym("bl"), "xfn_lam_9389"],
                    [sym("lbl"), ".Lq"],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "xfn_lam_9389@8: function xfn_lam_9389 reads x9 as its closure environment but is entered again with an x9 other than its unmodified entry closure"
        ],
        [
            "a64-neg-w93-self-tailguard-other-closure",
            None,
            xav_a64_dump(
                "xfn_lam_9390",
                [
                    [sym("lbl"), "xfn_lam_9390"],
                    [sym("ldur-x"), 0, 9, 36],
                    [sym("and-bm"), 17, 1, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lq"],
                    [sym("mov-rr"), 9, 1],
                    [sym("adr-lbl"), 10, "xfn_lam_9390"],
                    [sym("movz"), 11, 1, 0],
                    [sym("b"), "rt_tail_guard"],
                    [sym("lbl"), ".Lq"],
                    [sym("ret")]
                ]
            ),
            "xfn_lam_9390@8: rt_tail_guard target x10 is not a verified closure code word or function entry"
        ]
    ]

# Negative W9-3 fixtures (capture count, and the fxxor / movk audit of xa_irv_a64.aln): rt_alloc_clo must allocate
# at least the captured slots its closure body reads (a short or zero count, a count that is no constant, an
# unbounded extent, an undefined body, a tail transfer); a movk on a code-address marker is no exact constant (it made
# an `sub-ext sp` move sp by a whole code address while the verifier counted 16 bytes); a register in both unk-m and
# ctop-m stays in the pointer mask (`fxor` is bitwise OR there).
# local
def xav_a64_neg_w93_alloc_cases() -> list[Any]:
    wd = ", whose closure environment escapes or is read at an unknown offset"
    return [
        [
            "a64-neg-w93-alloc-short",
            None,
            xav_a64_w93_heap("xfn_w93a11", "xfn_lam_9391", 1, xav_a64_w93_own_call(), [xav_a64_w93_fn("xfn_lam_9391", [[sym("ldur-x"), 0, 9, 44], [sym("ret")]])]),
            "xfn_w93a11@7: rt_alloc_clo of xfn_lam_9391 allocates 1 captured slots, but its body reads 2"
        ],
        [
            "a64-neg-w93-alloc-zero",
            None,
            xav_a64_w93_heap("xfn_w93a12", "xfn_lam_9392", 0, xav_a64_w93_own_call(), [xav_a64_w87_reader("xfn_lam_9392")]),
            "xfn_w93a12@7: rt_alloc_clo of xfn_lam_9392 allocates 0 captured slots, but its body reads 1"
        ],
        [
            "a64-neg-w93-alloc-nonconst-nenv",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    xav_a64_w93_fn("xfn_w93a13", [
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("adr-lbl"), 0, "xfn_lam_9393"],
                        [sym("movz"), 1, 8, 0],
                        [sym("mov-rr"), 2, 5],
                        [sym("movz"), 3, 7, 0],
                        [sym("bl"), "rt_alloc_clo"],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ]),
                    xav_a64_w87_reader("xfn_lam_9393")
                ]
            ],
            "xfn_w93a13@7: rt_alloc_clo of xfn_lam_9393 (its body reads 1 captured slots) with no same-block constant nenv in x2"
        ],
        [
            "a64-neg-w93-alloc-indexed-env",
            None,
            xav_a64_w93_heap("xfn_w93a14", "xfn_lam_9394", 8, xav_a64_w93_own_call(), [xav_a64_w93_fn("xfn_lam_9394", [[sym("movz"), 1, 0, 0], [sym("ldr-rx"), 0, 9, 1, 1], [sym("ret")]])]),
            ("xfn_w93a14@7: rt_alloc_clo of xfn_lam_9394" + wd)
        ],
        [
            "a64-neg-w93-alloc-env-escape",
            None,
            xav_a64_w93_heap("xfn_w93a15", "xfn_lam_9395", 8, xav_a64_w93_own_call(), [xav_a64_w93_fn("xfn_lam_9395", [[sym("stur-x"), 9, 1, 7], [sym("ldur-x"), 0, 9, 36], [sym("ret")]])]),
            ("xfn_w93a15@7: rt_alloc_clo of xfn_lam_9395" + wd)
        ],
        [
            "a64-neg-w93-alloc-env-launder-call",
            None,
            xav_a64_w93_heap("xfn_w93a16", "xfn_lam_9396", 8, xav_a64_w93_own_call(), [
                xav_a64_w93_fn("xfn_lam_9396", [
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("mov-rr"), 0, 9],
                    [sym("bl"), "xfn_w93a16i"],
                    [sym("ldur-x"), 1, 0, 44],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]),
                xav_a64_w93_fn("xfn_w93a16i", [[sym("ret")]])
            ]),
            ("xfn_w93a16@7: rt_alloc_clo of xfn_lam_9396" + wd)
        ],
        [
            "a64-neg-w93-alloc-derived-offset",
            None,
            xav_a64_w93_heap("xfn_w93a17", "xfn_lam_9397", 1, xav_a64_w93_own_call(), [xav_a64_w93_fn("xfn_lam_9397", [[sym("add-i"), 1, 9, 8], [sym("ldur-x"), 0, 1, 36], [sym("ret")]])]),
            "xfn_w93a17@7: rt_alloc_clo of xfn_lam_9397 allocates 1 captured slots, but its body reads 2"
        ],
        [
            "a64-neg-w93-alloc-copy-read",
            None,
            xav_a64_w93_heap("xfn_w93a18", "xfn_lam_9398", 2, xav_a64_w93_own_call(), [xav_a64_w93_fn("xfn_lam_9398", [[sym("mov-rr"), 1, 9], [sym("ldur-x"), 0, 1, 52], [sym("ret")]])]),
            "xfn_w93a18@7: rt_alloc_clo of xfn_lam_9398 allocates 2 captured slots, but its body reads 3"
        ],
        [
            "a64-neg-w93-alloc-loop-pointer",
            None,
            xav_a64_w93_heap("xfn_w93a19", "xfn_lam_9399", 8, xav_a64_w93_own_call(), [
                xav_a64_w93_fn("xfn_lam_9399", [
                    [sym("add-i"), 1, 9, 36],
                    [sym("lbl"), ".Lw93l"],
                    [sym("ldur-x"), 0, 1, 0],
                    [sym("add-i"), 1, 1, 8],
                    [sym("cbnz"), 0, ".Lw93l"],
                    [sym("ret")]
                ])
            ]),
            ("xfn_w93a19@7: rt_alloc_clo of xfn_lam_9399" + wd)
        ],
        [
            "a64-neg-w93-alloc-env-closure-arg",
            None,
            xav_a64_w93_heap("xfn_w93a25", "xfn_lam_9402", 8, xav_a64_w93_own_call(), [xav_a64_w93_clo_reader("xfn_lam_9402", 5)]),
            ("xfn_w93a25@7: rt_alloc_clo of xfn_lam_9402" + wd)
        ],
        [
            "a64-neg-w93-alloc-env-self-store",
            None,
            xav_a64_w93_heap("xfn_w93a26", "xfn_lam_9403", 1, xav_a64_w93_own_call(), [xav_a64_w93_fn("xfn_lam_9403", [[sym("stur-x"), 9, 9, 36], [sym("ldur-x"), 1, 9, 36], [sym("ldur-x"), 0, 1, 44], [sym("ret")]])]),
            ("xfn_w93a26@7: rt_alloc_clo of xfn_lam_9403" + wd)
        ],
        [
            "a64-neg-w93-alloc-arity-short",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    xav_a64_w93_fn("xfn_w93a27", [
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("adr-lbl"), 0, "xfn_lam_9404"],
                        [sym("movz"), 1, 1, 0],
                        [sym("movz"), 2, 0, 0],
                        [sym("movz"), 3, 7, 0],
                        [sym("bl"), "rt_alloc_clo"],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ]),
                    xav_a64_w93_fn("xfn_lam_9404", [[sym("mov-rr"), 0, 4], [sym("ret")]])
                ]
            ],
            "xfn_w93a27@7: rt_alloc_clo of xfn_lam_9404 declares arity 1 in x1, but its body reads 5 argument registers"
        ],
        [
            "a64-neg-w93-alloc-arity-nonconst",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    xav_a64_w93_fn("xfn_w93a28", [
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("adr-lbl"), 0, "xfn_lam_9405"],
                        [sym("mov-rr"), 1, 5],
                        [sym("movz"), 2, 0, 0],
                        [sym("movz"), 3, 7, 0],
                        [sym("bl"), "rt_alloc_clo"],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ]),
                    xav_a64_w93_fn("xfn_lam_9405", [[sym("add-i"), 0, 0, 8], [sym("ret")]])
                ]
            ],
            "xfn_w93a28@7: rt_alloc_clo of xfn_lam_9405 declares arity <no same-block constant> in x1, but its body reads 1 argument registers"
        ],
        [
            "a64-neg-w93-alloc-undefined",
            None,
            xav_a64_w93_heap("xfn_w93a20", "xfn_lam_9400", 8, xav_a64_w93_own_call(), None),
            "xfn_w93a20@3: forbidden cross-unit adr-lbl of non-exported code label: xfn_lam_9400"
        ],
        [
            "a64-neg-w93-alloc-tail-short",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    xav_a64_w93_fn("xfn_w93a21", [
                        [sym("adr-lbl"), 0, "xfn_lam_9401"],
                        [sym("movz"), 1, 8, 0],
                        [sym("movz"), 2, 0, 0],
                        [sym("movz"), 3, 7, 0],
                        [sym("b"), "rt_alloc_clo"]
                    ]),
                    xav_a64_w87_reader("xfn_lam_9401")
                ]
            ],
            "xfn_w93a21@5: rt_alloc_clo of xfn_lam_9401 allocates 0 captured slots, but its body reads 1"
        ],
        [
            "a64-neg-w93-movk-mark-sp",
            None,
            xav_a64_dump(
                "xfn_w93a22",
                [
                    [sym("lbl"), "xfn_w93a22"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("adr-lbl"), 1, "xfn_w93a22"],
                    [sym("movk"), 1, 16, 0],
                    [sym("sub-ext"), 31, 31, 1],
                    [sym("movz"), 2, 7, 0],
                    [sym("stur-x"), 2, 31, 0],
                    [sym("add-ext"), 31, 31, 1],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "xfn_w93a22@5: unknown dynamic sp adjustment"
        ],
        [
            "a64-neg-w93-ptrmask-overlap-adr-str",
            None,
            xav_a64_dump(
                "xfn_w93a23",
                [
                    [sym("lbl"), "xfn_w93a23"],
                    [sym("ldr-x"), 1, 28, 208],
                    [sym("adr-str-x"), 1, 16, "xglb_w93a23"],
                    [sym("ret")]
                ]
            ),
            "xfn_w93a23@2: forbidden adr-str-x escaping TC/frame/stack pointer to global"
        ],
        [
            "a64-neg-w93-ptrmask-overlap-fmov",
            None,
            xav_a64_dump(
                "xfn_w93a24",
                [[sym("lbl"), "xfn_w93a24"], [sym("ldr-x"), 1, 28, 208], [sym("fmov-dx"), 0, 1], [sym("ret")]]
            ),
            "xfn_w93a24@2: forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ]
    ]

# Positive W9-3 fixtures: rt_alloc_clo covering every captured slot the body reads (exactly, through a derived pointer,
# or none beyond the closure head), a body re-entering itself with its unmodified entry x9 (rt_tail_guard, a branch
# after a copy round trip), and a movk on a tracked constant that stays exact.
# local
def xav_a64_w93_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-w93-alloc-exact",
            True,
            xav_a64_w93_heap("xfn_w93ap1", "xfn_lam_9411", 3, xav_a64_w93_own_call(), [xav_a64_w93_fn("xfn_lam_9411", [[sym("ldur-x"), 0, 9, 36], [sym("ldur-x"), 1, 9, 44], [sym("ldur-x"), 2, 9, 52], [sym("ret")]])])
        ],
        [
            "a64-pos-w93-alloc-head-only",
            True,
            xav_a64_w93_heap("xfn_w93ap2", "xfn_lam_9412", 0, xav_a64_w93_own_call(), [xav_a64_w93_fn("xfn_lam_9412", [[sym("ldur-x"), 0, 9, 4], [sym("ldur-x"), 1, 9, 28], [sym("ret")]])])
        ],
        [
            "a64-pos-w93-alloc-derived",
            True,
            xav_a64_w93_heap("xfn_w93ap3", "xfn_lam_9413", 2, xav_a64_w93_own_call(), [xav_a64_w93_fn("xfn_lam_9413", [[sym("add-i"), 1, 9, 8], [sym("ldur-x"), 0, 1, 36], [sym("ret")]])])
        ],
        [
            "a64-pos-w93-self-tailguard",
            True,
            xav_a64_dump(
                "xfn_lam_9414",
                [
                    [sym("lbl"), "xfn_lam_9414"],
                    [sym("ldur-x"), 0, 9, 36],
                    [sym("cbz"), 0, ".Lq"],
                    [sym("adr-lbl"), 10, "xfn_lam_9414"],
                    [sym("movz"), 11, 1, 0],
                    [sym("b"), "rt_tail_guard"],
                    [sym("lbl"), ".Lq"],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-w93-copy-round-trip-back-edge",
            True,
            xav_a64_dump(
                "xfn_lam_9415",
                [
                    [sym("lbl"), "xfn_lam_9415"],
                    [sym("mov-rr"), 1, 9],
                    [sym("ldur-x"), 0, 9, 36],
                    [sym("mov-rr"), 9, 1],
                    [sym("cbz"), 0, ".Lq"],
                    [sym("b"), "xfn_lam_9415"],
                    [sym("lbl"), ".Lq"],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-w93-stale-env-copy-closure-call",
            True,
            xav_a64_w93_heap("xfn_w93ap7", "xfn_lam_9416", 1, xav_a64_w93_own_call(), [xav_a64_w93_clo_reader("xfn_lam_9416", 1)])
        ],
        [
            "a64-pos-w93-alloc-arity-exact",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    xav_a64_w93_fn("xfn_w93ap8", [
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("adr-lbl"), 0, "xfn_lam_9417"],
                        [sym("movz"), 1, 2, 0],
                        [sym("movz"), 2, 0, 0],
                        [sym("movz"), 3, 7, 0],
                        [sym("bl"), "rt_alloc_clo"],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ]),
                    xav_a64_w93_fn("xfn_lam_9417", [[sym("add-r"), 0, 0, 1], [sym("ret")]])
                ]
            ]
        ],
        [
            "a64-pos-w93-arity0-funcall-tail",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    xav_a64_w93_fn("xfn_w93ap9", [
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("adr-lbl"), 0, "xfn_lam_9418"],
                        [sym("movz"), 1, 0, 0],
                        [sym("movz"), 2, 1, 0],
                        [sym("movz"), 3, 7, 0],
                        [sym("bl"), "rt_alloc_clo"],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ]),
                    xav_a64_w93_fn("xfn_lam_9418", [[sym("ldur-x"), 0, 9, 36], [sym("b"), "xfn_w93ap9f"]]),
                    xav_a64_w93_fn("xfn_w93ap9f", [
                        [sym("and-bm"), 1, 0, 0, 2],
                        [sym("cmp-i"), 1, 4],
                        [sym("bcond"), "ne", ".Lq"],
                        [sym("ldur-x"), 17, 0, 12],
                        [sym("cbnz"), 17, ".Lq"],
                        [sym("mov-rr"), 9, 0],
                        [sym("ldur-x"), 16, 9, 4],
                        [sym("br"), 16],
                        [sym("lbl"), ".Lq"],
                        [sym("ret")]
                    ])
                ]
            ]
        ],
        [
            "a64-pos-w93-mv2-return-arity0",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    xav_a64_w93_fn("xfn_w93ap10", [
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("adr-lbl"), 0, "xfn_lam_9419"],
                        [sym("movz"), 1, 0, 0],
                        [sym("movz"), 2, 1, 0],
                        [sym("movz"), 3, 7, 0],
                        [sym("bl"), "rt_alloc_clo"],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ]),
                    xav_a64_w93_fn("xfn_lam_9419", [
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("ldur-x"), 0, 9, 36],
                        [sym("mov-rr"), 1, 0],
                        [sym("movz"), 16, 2, 0],
                        [sym("str-x"), 16, 28, 216],
                        [sym("ldr-x"), 16, 29, 0],
                        [sym("str-x"), 16, 28, 224],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ])
                ]
            ]
        ],
        [
            "a64-pos-w93-movk-const-sp",
            True,
            xav_a64_dump(
                "xfn_w93ap6",
                [
                    [sym("lbl"), "xfn_w93ap6"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 1, 16, 0],
                    [sym("movk"), 1, 0, 1],
                    [sym("sub-ext"), 31, 31, 1],
                    [sym("movz"), 2, 7, 0],
                    [sym("stur-x"), 2, 31, 0],
                    [sym("add-ext"), 31, 31, 1],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            )
        ]
    ]

# Positive AArch64 ISR x9 save/reload regressions: single-exit, multi-exit, and tail-merged epilogues restoring
# an entry-block x9 save only at epilogue tails are not x9 closure-environment reads.
# local
def xav_a64_isr_x9_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-isr-x9-save-reload",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_isr_a64p1a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64p1a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 9, 4096, 0],
                            [sym("bl"), "xfn_isr_a64p1b"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_isr_a64p1b",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64p1b"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stur-x"), 9, 29, -16],
                            [sym("movz"), 9, 0, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("ldur-x"), 9, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-isr-x9-multi-exit",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_isr_a64p2",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64p2"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stp-off"), 9, 10, 29, -2],
                            [sym("cmp-i"), 1, 8],
                            [sym("bcond"), "lt", 29],
                            [sym("movz"), 0, 29, 0],
                            [sym("ldp-off"), 9, 10, 29, -2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), 29],
                            [sym("movn"), 0, 0, 0],
                            [sym("ldp-off"), 9, 10, 29, -2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-isr-x9-tail-merged-epi",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_isr_a64p3",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64p3"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stp-off"), 9, 10, 29, -2],
                            [sym("cmp-i"), 1, 8],
                            [sym("bcond"), "ge", ".Lge"],
                            [sym("movn"), 0, 0, 0],
                            [sym("ldp-off"), 9, 10, 29, -2],
                            [sym("b"), ".Ltm_0"],
                            [sym("lbl"), ".Lge"],
                            [sym("movz"), 0, 0, 0],
                            [sym("ldp-off"), 9, 10, 29, -2],
                            [sym("lbl"), ".Ltm_0"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-isr-arg-save-loop",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-alien-s",
                None,
                None,
                [
                    [
                        "isr_loop_p",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "isr_loop_p"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stp-off"), 19, 20, 29, -2],
                            [sym("mov-rr"), 19, 0],
                            [sym("movz"), 20, 0, 0],
                            [sym("lbl"), 1],
                            [sym("cmp-r"), 20, 19],
                            [sym("bcond"), "ge", 2],
                            [sym("mov-rr"), 0, 20],
                            [sym("movz"), 1, 1, 0],
                            [sym("bl"), "isr_hlp_p"],
                            [sym("add-i"), 20, 20, 1],
                            [sym("b"), 1],
                            [sym("lbl"), 2],
                            [sym("mov-rr"), 0, 20],
                            [sym("ldp-off"), 19, 20, 29, -2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "isr_hlp_p",
                        0,
                        48,
                        True,
                        [
                            [sym("lbl"), "isr_hlp_p"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 48],
                            [sym("stp-off"), 3, 2, 29, -2],
                            [sym("stp-off"), 5, 4, 29, -4],
                            [sym("stp-off"), 7, 6, 29, -6],
                            [sym("add-r"), 0, 0, 1],
                            [sym("ldp-off"), 3, 2, 29, -2],
                            [sym("ldp-off"), 5, 4, 29, -4],
                            [sym("ldp-off"), 7, 6, 29, -6],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Negative AArch64 ISR x9 save/reload regressions: mid-body reload, sp-based ldp-off/ldr-w/ldp-post laundering,
# add-ext sp aliasing, and multi-exit closure-env reads must still mark the callee as an x9 closure-environment reader.
# local
def xav_a64_isr_x9_neg_cases() -> list[Any]:
    return [
        [
            "a64-neg-isr-x9-mid-reload",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_isr_a64n1a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64n1a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 9, 4096, 0],
                            [sym("bl"), "xfn_isr_a64n1b"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_isr_a64n1b",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64n1b"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stur-x"), 9, 29, -16],
                            [sym("ldur-x"), 0, 29, -16],
                            [sym("ldur-x"), 9, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-isr-arg-mid-reload",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-alien-s",
                None,
                None,
                [
                    [
                        "isr_loop_n1",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "isr_loop_n1"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stp-off"), 19, 20, 29, -2],
                            [sym("mov-rr"), 19, 0],
                            [sym("movz"), 20, 0, 0],
                            [sym("lbl"), 1],
                            [sym("cmp-r"), 20, 19],
                            [sym("bcond"), "ge", 2],
                            [sym("mov-rr"), 0, 20],
                            [sym("movz"), 1, 1, 0],
                            [sym("bl"), "isr_hlp_n1"],
                            [sym("add-i"), 20, 20, 1],
                            [sym("b"), 1],
                            [sym("lbl"), 2],
                            [sym("mov-rr"), 0, 20],
                            [sym("ldp-off"), 19, 20, 29, -2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "isr_hlp_n1",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "isr_hlp_n1"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stp-off"), 3, 2, 29, -2],
                            [sym("ldur-x"), 0, 29, -16],
                            [sym("ldp-off"), 3, 2, 29, -2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "call-clobbered dead register passed in x3 to isr_hlp_n1"
        ],
        [
            "a64-neg-isr-arg-mv-store",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-alien-s",
                None,
                None,
                [
                    [
                        "isr_loop_n2",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "isr_loop_n2"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stp-off"), 19, 20, 29, -2],
                            [sym("mov-rr"), 19, 0],
                            [sym("movz"), 20, 0, 0],
                            [sym("lbl"), 1],
                            [sym("cmp-r"), 20, 19],
                            [sym("bcond"), "ge", 2],
                            [sym("mov-rr"), 0, 20],
                            [sym("movz"), 1, 1, 0],
                            [sym("bl"), "isr_hlp_n2"],
                            [sym("add-i"), 20, 20, 1],
                            [sym("b"), 1],
                            [sym("lbl"), 2],
                            [sym("mov-rr"), 0, 20],
                            [sym("ldp-off"), 19, 20, 29, -2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "isr_hlp_n2",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "isr_hlp_n2"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stp-off"), 3, 2, 29, -2],
                            [sym("movz"), 16, 4, 0],
                            [sym("stur-x"), 16, 28, 216],
                            [sym("add-r"), 0, 0, 1],
                            [sym("ldp-off"), 3, 2, 29, -2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "call-clobbered dead register passed in x2 to isr_hlp_n2"
        ],
        [
            "a64-neg-isr-x9-sp-ldpoff",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_isr_a64n2a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64n2a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 9, 4096, 0],
                            [sym("bl"), "xfn_isr_a64n2b"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_isr_a64n2b",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64n2b"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stur-x"), 9, 29, -16],
                            [sym("ldp-off"), 0, 1, 31, 0],
                            [sym("ldur-x"), 2, 0, 36],
                            [sym("ldur-x"), 9, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-isr-x9-sp-ldrw",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_isr_a64n3a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64n3a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 9, 4096, 0],
                            [sym("bl"), "xfn_isr_a64n3b"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_isr_a64n3b",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64n3b"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stur-x"), 9, 29, -16],
                            [sym("ldr-w"), 0, 31, 0],
                            [sym("ldur-x"), 9, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-isr-x9-add-ext-sp",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_isr_a64n4a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64n4a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 9, 4096, 0],
                            [sym("bl"), "xfn_isr_a64n4b"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_isr_a64n4b",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64n4b"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stur-x"), 9, 29, -16],
                            [sym("movz"), 1, 0, 0],
                            [sym("add-ext"), 0, 31, 1],
                            [sym("ldur-x"), 2, 0, 0],
                            [sym("ldur-x"), 9, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-isr-x9-ldp-post-sp",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_isr_a64n5a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64n5a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 9, 4096, 0],
                            [sym("bl"), "xfn_isr_a64n5b"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_isr_a64n5b",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64n5b"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stur-x"), 9, 29, -16],
                            [sym("ldp-post"), 0, 1, 31, 2],
                            [sym("ldur-x"), 9, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-isr-x9-multi-exit-env-read",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_isr_a64n6",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64n6"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stp-off"), 9, 10, 29, -2],
                            [sym("cmp-i"), 1, 8],
                            [sym("bcond"), "ge", ".Lge"],
                            [sym("ldr-x"), 0, 9, 8],
                            [sym("ldp-off"), 9, 10, 29, -2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lge"],
                            [sym("movz"), 0, 0, 0],
                            [sym("ldp-off"), 9, 10, 29, -2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-isr-x9-tail-merge-bad-jump",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_isr_a64n7",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_isr_a64n7"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stp-off"), 9, 10, 29, -2],
                            [sym("cmp-i"), 1, 8],
                            [sym("bcond"), "ge", ".Lge"],
                            [sym("ldp-off"), 9, 10, 29, -2],
                            [sym("b"), ".Lbad"],
                            [sym("lbl"), ".Lbad"],
                            [sym("mov-rr"), 0, 9],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lge"],
                            [sym("movz"), 0, 0, 0],
                            [sym("ldp-off"), 9, 10, 29, -2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ]
    ]

# Frame-link negatives (R141): a load that may read a saved frame link (the own saved x29 through x29, its sp alias, a
# pair, a partial or misaligned word, a caller-frame word, a stale word below sp, the caller's frame record through x29
# of an unframed function or a catch record, a register-offset frame load) is an unknown-offset frame pointer, so the
# store through it into the caller's frame record (its saved x30 included), its escape and its return are refused, an
# FP/SIMD load of it is refused outright, and `ret` may not return a frame, stack or TC pointer in x0.
# local
def xav_a64_neg_frame_link_cases() -> list[Any]:
    un = "store through unknown-offset frame/TC pointer x"
    rx = "ret returns a frame/stack/TC pointer in x0"
    fp = "saved frame link escapes into an FP/SIMD register"
    return [
        [
            "a64-neg-link-saved-x29-store-x30",
            True,
            xav_a64_w6_framed(
                "xfn_lnka01",
                [[sym("ldr-x"), 9, 29, 0], [sym("movz"), 0, 4096, 0], [sym("str-x"), 0, 9, 8]]
            ),
            ("xfn_lnka01@6: " + un + "9")
        ],
        [
            "a64-neg-link-saved-x29-sp-alias",
            True,
            xav_a64_w6_framed(
                "xfn_lnka02",
                [[sym("ldr-x"), 9, 31, 32], [sym("movz"), 0, 4096, 0], [sym("str-x"), 0, 9, 8]]
            ),
            ("xfn_lnka02@6: " + un + "9")
        ],
        [
            "a64-neg-link-below-sp-return",
            True,
            xav_a64_w6_framed("xfn_lnka03", [[sym("ldur-x"), 0, 31, -16]]),
            ("xfn_lnka03@7: " + rx)
        ],
        [
            "a64-neg-link-caller-frame-word",
            True,
            xav_a64_w6_framed(
                "xfn_lnka04",
                [[sym("ldr-x"), 9, 29, 16], [sym("movz"), 0, 4096, 0], [sym("str-x"), 0, 9, 8]]
            ),
            ("xfn_lnka04@6: " + un + "9")
        ],
        [
            "a64-neg-link-unframed-caller-record",
            True,
            xav_a64_dump(
                "xfn_lnka05",
                [
                    [sym("lbl"), "xfn_lnka05"],
                    [sym("ldr-x"), 9, 29, 0],
                    [sym("movz"), 0, 4096, 0],
                    [sym("str-x"), 0, 9, 8],
                    [sym("ret")]
                ]
            ),
            ("xfn_lnka05@3: " + un + "9")
        ],
        [
            "a64-neg-link-ldp-pair",
            True,
            xav_a64_w6_framed(
                "xfn_lnka06",
                [[sym("ldp-off"), 9, 10, 29, 0], [sym("movz"), 0, 4096, 0], [sym("str-x"), 0, 9, 8]]
            ),
            ("xfn_lnka06@6: " + un + "9")
        ],
        [
            "a64-neg-link-fp-load-d",
            True,
            xav_a64_w6_framed(
                "xfn_lnka07",
                [
                    [sym("ldr-d"), 0, 29, 0],
                    [sym("fmov-xd"), 9, 0],
                    [sym("movz"), 0, 4096, 0],
                    [sym("str-x"), 0, 9, 8]
                ]
            ),
            ("xfn_lnka07@4: " + fp)
        ],
        [
            "a64-neg-link-fp-load-q",
            True,
            xav_a64_w6_framed(
                "xfn_lnka08",
                [
                    [sym("ldr-q"), 0, 29, 0],
                    [sym("fmov-xd"), 9, 0],
                    [sym("movz"), 0, 4096, 0],
                    [sym("str-x"), 0, 9, 8]
                ]
            ),
            ("xfn_lnka08@4: " + fp)
        ],
        [
            "a64-neg-link-partial-w",
            True,
            xav_a64_w6_framed(
                "xfn_lnka09",
                [[sym("ldr-w"), 9, 29, 0], [sym("movz"), 0, 4096, 0], [sym("str-x"), 0, 9, 8]]
            ),
            ("xfn_lnka09@6: " + un + "9")
        ],
        [
            "a64-neg-link-two-hop",
            True,
            xav_a64_w6_framed(
                "xfn_lnka10",
                [
                    [sym("ldr-x"), 9, 29, 0],
                    [sym("ldr-x"), 10, 9, 0],
                    [sym("movz"), 0, 4096, 0],
                    [sym("str-x"), 0, 10, 8]
                ]
            ),
            ("xfn_lnka10@7: " + un + "10")
        ],
        [
            "a64-neg-link-copy",
            True,
            xav_a64_w6_framed(
                "xfn_lnka11",
                [
                    [sym("ldr-x"), 9, 29, 0],
                    [sym("mov-rr"), 10, 9],
                    [sym("movz"), 0, 4096, 0],
                    [sym("str-x"), 0, 10, 8]
                ]
            ),
            ("xfn_lnka11@7: " + un + "10")
        ],
        [
            "a64-neg-link-add",
            True,
            xav_a64_w6_framed(
                "xfn_lnka12",
                [
                    [sym("ldr-x"), 9, 29, 0],
                    [sym("add-i"), 10, 9, 8],
                    [sym("movz"), 0, 4096, 0],
                    [sym("str-x"), 0, 10, 0]
                ]
            ),
            ("xfn_lnka12@7: " + un + "10")
        ],
        [
            "a64-neg-link-escape-store",
            True,
            xav_a64_w6_framed("xfn_lnka13", [[sym("ldr-x"), 9, 29, 0], [sym("str-x"), 9, 31, 0]]),
            "xfn_lnka13@5: forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-link-misaligned",
            True,
            xav_a64_w6_framed(
                "xfn_lnka14",
                [[sym("ldur-x"), 9, 29, 4], [sym("movz"), 0, 4096, 0], [sym("str-x"), 0, 9, 8]]
            ),
            ("xfn_lnka14@6: " + un + "9")
        ],
        [
            "a64-neg-link-unframed-sp-caller-word",
            True,
            xav_a64_dump(
                "xfn_lnka15",
                [
                    [sym("lbl"), "xfn_lnka15"],
                    [sym("ldr-x"), 9, 31, 0],
                    [sym("movz"), 0, 4096, 0],
                    [sym("str-x"), 0, 9, 8],
                    [sym("ret")]
                ]
            ),
            ("xfn_lnka15@3: " + un + "9")
        ],
        [
            "a64-neg-link-catch-record-x29",
            True,
            xav_a64_w6_framed(
                "xfn_lnka16",
                [
                    [sym("ldr-x"), 9, 28, 208],
                    [sym("ldr-x"), 10, 9, 8],
                    [sym("movz"), 0, 4096, 0],
                    [sym("str-x"), 0, 10, 8]
                ]
            ),
            ("xfn_lnka16@7: " + un + "10")
        ],
        [
            "a64-neg-link-reg-offset-return",
            True,
            xav_a64_w6_framed("xfn_lnka17", [[sym("movz"), 10, 0, 0], [sym("ldr-rx"), 0, 29, 10, 0]]),
            ("xfn_lnka17@8: " + rx)
        ],
        [
            "a64-neg-ret-saved-x29",
            True,
            xav_a64_dump(
                "xfn_lnka18",
                [
                    [sym("lbl"), "xfn_lnka18"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("ldr-x"), 0, 29, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            ("xfn_lnka18@6: " + rx)
        ],
        [
            "a64-neg-ret-x29",
            True,
            xav_a64_dump("xfn_lnka19", [[sym("lbl"), "xfn_lnka19"], [sym("mov-rr"), 0, 29], [sym("ret")]]),
            ("xfn_lnka19@2: " + rx)
        ],
        [
            "a64-neg-ret-sp",
            True,
            xav_a64_dump("xfn_lnka20", [[sym("lbl"), "xfn_lnka20"], [sym("mov-rr"), 0, 31], [sym("ret")]]),
            ("xfn_lnka20@2: " + rx)
        ],
        [
            "a64-neg-ret-tc",
            True,
            xav_a64_dump("xfn_lnka21", [[sym("lbl"), "xfn_lnka21"], [sym("mov-rr"), 0, 28], [sym("ret")]]),
            ("xfn_lnka21@2: " + rx)
        ]
    ]

# Frame-link positives (R141): the saved x30 and own stack words still load, a heap word still spills, a saved x29 only
# compared with x29 stays harmless, and the compiled multi-value publication of the caller's frame pointer (a load of
# the saved x29 stored as the multi-value marker [x28 + 224]) still verifies.
# local
def xav_a64_frame_link_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-link-saved-x30-compare",
            True,
            xav_a64_w6_framed("xfn_lnkb01", [[sym("ldr-x"), 9, 29, 8], [sym("cmp-i"), 9, 0]])
        ],
        [
            "a64-pos-link-own-slot-reload",
            True,
            xav_a64_w6_framed(
                "xfn_lnkb02",
                [
                    [sym("movz"), 9, 7, 0],
                    [sym("str-x"), 9, 31, 0],
                    [sym("ldr-x"), 10, 31, 0],
                    [sym("mov-rr"), 0, 10]
                ]
            )
        ],
        [
            "a64-pos-link-heap-load-spill",
            True,
            xav_a64_w6_framed("xfn_lnkb03", [[sym("ldr-x"), 9, 0, 0], [sym("str-x"), 9, 31, 0]])
        ],
        [
            "a64-pos-link-saved-x29-compare",
            True,
            xav_a64_w6_framed("xfn_lnkb04", [[sym("ldr-x"), 9, 29, 0], [sym("cmp-r"), 9, 29]])
        ],
        [
            "a64-pos-link-mv-marker-caller-fp",
            True,
            xav_a64_w6_framed(
                "xfn_lnkb05",
                [
                    [sym("movz"), 16, 2, 0],
                    [sym("str-x"), 16, 28, 216],
                    [sym("ldr-x"), 16, 29, 0],
                    [sym("str-x"), 16, 28, 224]
                ]
            )
        ]
    ]

# TC-link negatives (R141b): the multi-value marker [x28 + 224] holds the caller's frame pointer (any function may
# publish its saved x29 there), so every reload of it, and of any other private TC word, is an unknown-offset pointer
# or refused: an FP/SIMD load whose span leaves the plain-data TC ranges (single, pair, partial, through x28, a TC
# pointer or a register offset, own x29, the TC base, the unwind record), an acquire or exclusive load through a TC
# pointer, a register-offset load with x28, a TC pointer or an unknown-offset pointer as base or index, and GPR loads of
# the xa-try / sandbox unwind record [344, 400) or of spans crossing a plain range's end.
# local
def xav_a64_neg_tc_link_cases() -> list[Any]:
    un = "store through unknown-offset frame/TC pointer x"
    rx = "ret returns a frame/stack/TC pointer in x0"
    es = "forbidden store escaping TC/frame/stack pointer to memory"
    fp = "private thread-context word escapes into an FP/SIMD register"
    pub = [[sym("ldr-x"), 16, 29, 0], [sym("str-x"), 16, 28, 224]]
    return [
        [
            "a64-neg-tcl-fp-ldr-d-marker",
            True,
            xav_a64_w6_framed(
                "xfn_tcla01",
                append(
                    pub,
                    [
                        [sym("ldr-d"), 0, 28, 224],
                        [sym("fmov-xd"), 9, 0],
                        [sym("movz"), 0, 4096, 0],
                        [sym("str-x"), 0, 9, 8]
                    ]
                )
            ),
            ("xfn_tcla01@6: " + fp)
        ],
        [
            "a64-neg-tcl-fp-ldr-d-marker-ret",
            True,
            xav_a64_w6_framed("xfn_tcla02", append(pub, [[sym("ldr-d"), 0, 28, 224], [sym("fmov-xd"), 0, 0]])),
            ("xfn_tcla02@6: " + fp)
        ],
        [
            "a64-neg-tcl-fp-ldp-d-span",
            True,
            xav_a64_w6_framed(
                "xfn_tcla03",
                append(
                    pub,
                    [
                        [sym("ldp-d-off"), 0, 1, 28, 27],
                        [sym("fmov-xd"), 9, 1],
                        [sym("movz"), 0, 4096, 0],
                        [sym("str-x"), 0, 9, 8]
                    ]
                )
            ),
            ("xfn_tcla03@6: " + fp)
        ],
        [
            "a64-neg-tcl-fp-ldur-q-span",
            True,
            xav_a64_w6_framed(
                "xfn_tcla04",
                append(
                    pub,
                    [
                        [sym("ldur-q"), 0, 28, 216],
                        [sym("v-umov-d"), 9, 0, 1],
                        [sym("movz"), 0, 4096, 0],
                        [sym("str-x"), 0, 9, 8]
                    ]
                )
            ),
            ("xfn_tcla04@6: " + fp)
        ],
        [
            "a64-neg-tcl-fp-ldur-s-halves",
            True,
            xav_a64_w6_framed(
                "xfn_tcla05",
                append(
                    pub,
                    [
                        [sym("ldur-s"), 0, 28, 224],
                        [sym("ldur-s"), 1, 28, 228],
                        [sym("fmov-xs"), 9, 0],
                        [sym("fmov-xs"), 10, 1],
                        [sym("orr-r-lsl"), 0, 9, 10, 32]
                    ]
                )
            ),
            ("xfn_tcla05@6: " + fp)
        ],
        [
            "a64-neg-tcl-fp-tc-alias",
            True,
            xav_a64_w6_framed(
                "xfn_tcla06",
                [
                    [sym("ldr-x"), 16, 29, 0],
                    [sym("add-i"), 11, 28, 224],
                    [sym("str-x"), 16, 11, 0],
                    [sym("ldr-d"), 0, 11, 0],
                    [sym("fmov-xd"), 9, 0],
                    [sym("movz"), 0, 4096, 0],
                    [sym("str-x"), 0, 9, 8]
                ]
            ),
            "xfn_tcla06@6: forbidden MV count/marker store through non-x28 TC copy [x28 + 224]"
        ],
        [
            "a64-neg-tcl-fp-tc-alias-load",
            True,
            xav_a64_w6_framed(
                "xfn_tcla06b",
                [
                    [sym("ldr-x"), 16, 29, 0],
                    [sym("str-x"), 16, 28, 224],
                    [sym("add-i"), 11, 28, 224],
                    [sym("ldr-d"), 0, 11, 0],
                    [sym("fmov-xd"), 9, 0],
                    [sym("movz"), 0, 4096, 0],
                    [sym("str-x"), 0, 9, 8]
                ]
            ),
            ("xfn_tcla06b@7: " + fp)
        ],
        [
            "a64-neg-tcl-fp-own-x29",
            True,
            xav_a64_w6_framed(
                "xfn_tcla07",
                [
                    [sym("str-x"), 29, 28, 224],
                    [sym("ldr-d"), 0, 28, 224],
                    [sym("fmov-xd"), 9, 0],
                    [sym("movz"), 0, 4096, 0],
                    [sym("str-x"), 0, 9, 8]
                ]
            ),
            ("xfn_tcla07@5: " + fp)
        ],
        [
            "a64-neg-tcl-fp-tc-base",
            True,
            xav_a64_w6_framed(
                "xfn_tcla08",
                [
                    [sym("ldr-d"), 0, 28, 0],
                    [sym("fmov-xd"), 9, 0],
                    [sym("movz"), 0, 0, 0],
                    [sym("str-x"), 0, 9, 208]
                ]
            ),
            ("xfn_tcla08@4: " + fp)
        ],
        [
            "a64-neg-tcl-fp-ldp-q-span",
            True,
            xav_a64_w6_framed(
                "xfn_tcla09",
                append(
                    pub,
                    [
                        [sym("ldp-q-off"), 0, 1, 28, 13],
                        [sym("fmov-xd"), 9, 1],
                        [sym("movz"), 0, 4096, 0],
                        [sym("str-x"), 0, 9, 8]
                    ]
                )
            ),
            ("xfn_tcla09@6: " + fp)
        ],
        [
            "a64-neg-tcl-fp-unwind-record",
            True,
            xav_a64_w6_framed(
                "xfn_tcla10",
                [
                    [sym("ldr-d"), 0, 28, 344],
                    [sym("fmov-xd"), 9, 0],
                    [sym("movz"), 0, 4096, 0],
                    [sym("str-x"), 0, 9, 8]
                ]
            ),
            ("xfn_tcla10@4: " + fp)
        ],
        [
            "a64-neg-tcl-ldar-marker",
            True,
            xav_a64_w6_framed(
                "xfn_tclb01",
                append(
                    pub,
                    [
                        [sym("add-i"), 10, 28, 224],
                        [sym("ldar-x"), 9, 10],
                        [sym("movz"), 0, 4096, 0],
                        [sym("str-x"), 0, 9, 8]
                    ]
                )
            ),
            ("xfn_tclb01@9: " + un + "9")
        ],
        [
            "a64-neg-tcl-ldaxr-marker",
            True,
            xav_a64_w6_framed(
                "xfn_tclb02",
                append(
                    pub,
                    [
                        [sym("add-i"), 10, 28, 224],
                        [sym("ldaxr-x"), 9, 10],
                        [sym("movz"), 0, 4096, 0],
                        [sym("str-x"), 0, 9, 8]
                    ]
                )
            ),
            ("xfn_tclb02@9: " + un + "9")
        ],
        [
            "a64-neg-tcl-ldar-w-halves",
            True,
            xav_a64_w6_framed(
                "xfn_tclb03",
                append(
                    pub,
                    [
                        [sym("add-i"), 10, 28, 224],
                        [sym("ldar-w"), 9, 10],
                        [sym("add-i"), 11, 28, 228],
                        [sym("ldar-w"), 12, 11],
                        [sym("orr-r-lsl"), 9, 9, 12, 32],
                        [sym("movz"), 0, 4096, 0],
                        [sym("str-x"), 0, 9, 8]
                    ]
                )
            ),
            ("xfn_tclb03@12: " + un + "9")
        ],
        [
            "a64-neg-tcl-ldar-ret",
            True,
            xav_a64_w6_framed("xfn_tclb04", append(pub, [[sym("add-i"), 10, 28, 224], [sym("ldar-x"), 0, 10]])),
            ("xfn_tclb04@10: " + rx)
        ],
        [
            "a64-neg-tcl-ldar-tc-base",
            True,
            xav_a64_w6_framed(
                "xfn_tclb05",
                [[sym("ldar-x"), 9, 28], [sym("movz"), 0, 0, 0], [sym("str-x"), 0, 9, 208]]
            ),
            ("xfn_tclb05@6: " + un + "9")
        ],
        [
            "a64-neg-tcl-ldr-rx-base-ret",
            True,
            xav_a64_w6_framed(
                "xfn_tclc01",
                append(pub, [[sym("movz"), 10, 224, 0], [sym("ldr-rx"), 0, 28, 10, 0]])
            ),
            ("xfn_tclc01@10: " + rx)
        ],
        [
            "a64-neg-tcl-ldr-rx-index-ret",
            True,
            xav_a64_w6_framed(
                "xfn_tclc02",
                append(pub, [[sym("movz"), 10, 224, 0], [sym("ldr-rx"), 0, 10, 28, 0]])
            ),
            ("xfn_tclc02@10: " + rx)
        ],
        [
            "a64-neg-tcl-ldr-rx-heap-launder",
            True,
            xav_a64_w6_framed(
                "xfn_tclc03",
                append(
                    pub,
                    [
                        [sym("movz"), 10, 224, 0],
                        [sym("ldr-rx"), 9, 28, 10, 0],
                        [sym("str-x"), 9, 0, 0],
                        [sym("ldr-x"), 11, 0, 0],
                        [sym("movz"), 0, 4096, 0],
                        [sym("str-x"), 0, 11, 8]
                    ]
                )
            ),
            ("xfn_tclc03@8: " + es)
        ],
        [
            "a64-neg-tcl-ldr-rd-heap-launder",
            True,
            xav_a64_w6_framed(
                "xfn_tclc04",
                append(
                    pub,
                    [
                        [sym("movz"), 10, 224, 0],
                        [sym("ldr-rd"), 0, 28, 10, 0],
                        [sym("fmov-xd"), 9, 0],
                        [sym("str-x"), 9, 0, 0],
                        [sym("ldr-x"), 11, 0, 0],
                        [sym("movz"), 0, 4096, 0],
                        [sym("str-x"), 0, 11, 8]
                    ]
                )
            ),
            ("xfn_tclc04@7: " + fp)
        ],
        [
            "a64-neg-tcl-ldr-rx-tc-alias-ret",
            True,
            xav_a64_w6_framed(
                "xfn_tclc05",
                append(pub, [[sym("add-i"), 11, 28, 200], [sym("movz"), 10, 24, 0], [sym("ldr-rx"), 0, 11, 10, 0]])
            ),
            ("xfn_tclc05@11: " + rx)
        ],
        [
            "a64-neg-tcl-ldr-rx-unk-index-ret",
            True,
            xav_a64_w6_framed(
                "xfn_tclc06",
                append(pub, [[sym("ldr-x"), 12, 28, 224], [sym("movz"), 10, 0, 0], [sym("ldr-rx"), 0, 10, 12, 0]])
            ),
            ("xfn_tclc06@11: " + rx)
        ],
        [
            "a64-neg-tcl-unwind-host-x29",
            True,
            xav_a64_w6_framed(
                "xfn_tcld01",
                [[sym("ldr-x"), 9, 28, 344], [sym("movz"), 0, 4096, 0], [sym("str-x"), 0, 9, 8]]
            ),
            ("xfn_tcld01@6: " + un + "9")
        ],
        [
            "a64-neg-tcl-unwind-host-sp-ret",
            True,
            xav_a64_w6_framed("xfn_tcld02", [[sym("ldr-x"), 0, 28, 352]]),
            ("xfn_tcld02@7: " + rx)
        ],
        [
            "a64-neg-tcl-span-crosses-344",
            True,
            xav_a64_w6_framed(
                "xfn_tcld03",
                [[sym("add-i"), 11, 28, 320], [sym("ldur-x"), 9, 11, 20], [sym("str-x"), 9, 0, 0]]
            ),
            ("xfn_tcld03@6: " + es)
        ],
        [
            "a64-neg-tcl-span-crosses-8704",
            True,
            xav_a64_w6_framed(
                "xfn_tcld04",
                [
                    [sym("add-i"), 11, 28, 4095],
                    [sym("add-i"), 11, 11, 4095],
                    [sym("add-i"), 11, 11, 510],
                    [sym("ldur-x"), 9, 11, 0],
                    [sym("str-x"), 9, 0, 0]
                ]
            ),
            ("xfn_tcld04@8: " + es)
        ]
    ]

# TC-link positives (R141b): plain-data TC words still load into GPR and FP/SIMD registers (single, pair, partial and
# acquire loads, spans ending exactly at a range's end) and spill to the heap, and a GPR reload of the multi-value
# marker may still be compared.
# local
def xav_a64_tc_link_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-tcl-fp-plain",
            True,
            xav_a64_w6_framed(
                "xfn_tclp01",
                [
                    [sym("ldr-d"), 0, 28, 232],
                    [sym("ldr-q"), 1, 28, 512],
                    [sym("ldp-d-off"), 2, 3, 28, 29],
                    [sym("ldur-s"), 4, 28, 216],
                    [sym("ldr-d"), 5, 28, 328],
                    [sym("ldp-q-off"), 6, 7, 28, 33]
                ]
            )
        ],
        [
            "a64-pos-tcl-acquire-plain",
            True,
            xav_a64_w6_framed(
                "xfn_tclp02",
                [
                    [sym("add-i"), 10, 28, 232],
                    [sym("ldar-x"), 9, 10],
                    [sym("str-x"), 9, 0, 0],
                    [sym("add-i"), 11, 28, 512],
                    [sym("ldaxr-w"), 12, 11],
                    [sym("str-x"), 12, 0, 8]
                ]
            )
        ],
        [
            "a64-pos-tcl-gpr-plain",
            True,
            xav_a64_w6_framed(
                "xfn_tclp03",
                [
                    [sym("ldr-x"), 9, 28, 216],
                    [sym("str-x"), 9, 0, 0],
                    [sym("ldr-x"), 10, 28, 336],
                    [sym("str-x"), 10, 0, 8],
                    [sym("ldr-x"), 11, 28, 320],
                    [sym("str-x"), 11, 0, 16],
                    [sym("add-i12"), 13, 28, 15],
                    [sym("ldr-x"), 12, 13, 4056],
                    [sym("str-x"), 12, 0, 24]
                ]
            )
        ],
        [
            "a64-pos-tcl-span-edges",
            True,
            xav_a64_w6_framed(
                "xfn_tclp04",
                [
                    [sym("ldr-x"), 9, 28, 256],
                    [sym("str-x"), 9, 0, 0],
                    [sym("ldr-x"), 10, 28, 8696],
                    [sym("str-x"), 10, 0, 8],
                    [sym("ldr-x"), 11, 28, 496],
                    [sym("str-x"), 11, 0, 16],
                    [sym("ldr-x"), 12, 28, 168],
                    [sym("str-x"), 12, 0, 24]
                ]
            )
        ],
        [
            "a64-pos-tcl-marker-compare",
            True,
            xav_a64_w6_framed("xfn_tclp05", [[sym("ldr-x"), 16, 28, 224], [sym("cmp-r"), 16, 29]])
        ]
    ]

# Negatives (R141c): an `adr-lbl` result holds a symbolic code-address marker, never a byte offset, so adding one
# label address to x28, x29, sp or an exact stack pointer and subtracting another (both markers cancel in the verifier,
# not at run time) yields an unknown-offset pointer; and a catch handler starts with x9 (the popped record), x19..x25
# and every x8..x27 that held a frame, TC or catch pointer before the throw as unknown-offset pointers, and x16 (the
# handler address) static-address tainted.
# local
def xav_a64_neg_r141c_cases() -> list[Any]:
    un = "store through unknown-offset frame/TC pointer x"
    rx = "ret returns a frame/stack/TC pointer in x0"
    es = "forbidden store escaping TC/frame/stack pointer to memory"
    pub = [[sym("ldr-x"), 16, 29, 0], [sym("str-x"), 16, 28, 224]]
    lb = [
        [sym("lbl"), ".L1"],
        [sym("nop")],
        [sym("nop")],
        [sym("lbl"), ".L2"],
        [sym("adr-lbl"), 11, ".L1"],
        [sym("adr-lbl"), 12, ".L2"]
    ]
    ld = [
        [sym("str-x"), 9, 0, 0],
        [sym("ldr-x"), 11, 0, 0],
        [sym("movz"), 0, 4096, 0],
        [sym("str-x"), 0, 11, 8]
    ]
    return [
        [
            "a64-neg-r141c-lbl-tc-marker-ret",
            True,
            xav_a64_w6_framed(
                "xfn_r141c01",
                append(
                    pub,
                    append(lb, [[sym("add-r"), 10, 28, 11], [sym("sub-r"), 10, 10, 12], [sym("ldr-x"), 0, 10, 232]])
                )
            ),
            ("xfn_r141c01@17: " + rx)
        ],
        [
            "a64-neg-r141c-lbl-tc-marker-launder",
            True,
            xav_a64_w6_framed(
                "xfn_r141c02",
                append(
                    pub,
                    append(
                        lb,
                        append([[sym("add-r"), 10, 28, 11], [sym("sub-r"), 10, 10, 12], [sym("ldr-x"), 9, 10, 232]], ld)
                    )
                )
            ),
            ("xfn_r141c02@15: " + es)
        ],
        [
            "a64-neg-r141c-lbl-tc-marker-fp",
            True,
            xav_a64_w6_framed(
                "xfn_r141c03",
                append(
                    pub,
                    append(
                        lb,
                        [
                            [sym("add-r"), 10, 28, 11],
                            [sym("sub-r"), 10, 10, 12],
                            [sym("ldr-d"), 0, 10, 232],
                            [sym("fmov-xd"), 0, 0]
                        ]
                    )
                )
            ),
            "xfn_r141c03@14: saved frame link escapes into an FP/SIMD register"
        ],
        [
            "a64-neg-r141c-lbl-x29-link",
            True,
            xav_a64_w6_framed(
                "xfn_r141c04",
                append(
                    lb,
                    append([[sym("add-r"), 10, 29, 12], [sym("sub-r"), 10, 10, 11], [sym("ldur-x"), 9, 10, -8]], ld)
                )
            ),
            ("xfn_r141c04@13: " + es)
        ],
        [
            "a64-neg-r141c-lbl-unwind-record",
            True,
            xav_a64_w6_framed(
                "xfn_r141c05",
                append(
                    lb,
                    append([[sym("add-r"), 10, 28, 12], [sym("sub-r"), 10, 10, 11], [sym("ldr-x"), 9, 10, 336]], ld)
                )
            ),
            ("xfn_r141c05@13: " + es)
        ],
        [
            "a64-neg-r141c-lbl-fn-entry",
            True,
            xav_a64_dump2(
                "xfn_r141c06",
                [
                    [sym("lbl"), "xfn_r141c06"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("ldr-x"), 16, 29, 0],
                    [sym("str-x"), 16, 28, 224],
                    [sym("adr-lbl"), 11, "xfn_w6sib"],
                    [sym("adr-lbl"), 12, "xfn_r141c06"],
                    [sym("add-r"), 10, 28, 11],
                    [sym("sub-r"), 10, 10, 12],
                    [sym("ldr-x"), 0, 10, 232],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            ("xfn_r141c06@11: " + rx)
        ],
        [
            "a64-neg-r141c-lbl-sp-ext",
            True,
            xav_a64_dump(
                "xfn_r141c07",
                cons(
                    [sym("lbl"), "xfn_r141c07"],
                    cons(
                        [sym("sub-i"), 31, 31, 16],
                        append(
                            lb,
                            [
                                [sym("add-ext"), 10, 31, 12],
                                [sym("sub-ext"), 10, 10, 11],
                                [sym("ldr-x"), 0, 10, 8],
                                [sym("add-i"), 31, 31, 16],
                                [sym("ret")]
                            ]
                        )
                    )
                )
            ),
            ("xfn_r141c07@12: " + rx)
        ],
        [
            "a64-neg-r141c-catch-x19-link",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r141c08",
                [[sym("ldr-x"), 19, 29, 0], [sym("b"), "rt_prim_oob"]],
                [[sym("movz"), 0, 4096, 0], [sym("str-x"), 0, 19, 8]]
            ),
            ("xfn_r141c08@38: " + un + "19")
        ],
        [
            "a64-neg-r141c-catch-x20-tc",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r141c09",
                [[sym("mov-rr"), 20, 28], [sym("b"), "rt_prim_oob"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 20, 496]]
            ),
            ("xfn_r141c09@38: " + un + "20")
        ],
        [
            "a64-neg-r141c-catch-x19-ret",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r141c10",
                [[sym("ldr-x"), 19, 29, 0], [sym("bl"), "rt_b_car"], [sym("ldur-x"), 19, 29, -16]],
                [[sym("mov-rr"), 0, 19]]
            ),
            ("xfn_r141c10@50: " + rx)
        ],
        [
            "a64-neg-r141c-catch-x9-record",
            True,
            xav_a64_r141c_x9_catch("xfn_r141c11", [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 9, 24]]),
            ("xfn_r141c11@38: " + un + "9")
        ],
        [
            "a64-neg-r141c-catch-x22-thrower",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r141c16",
                [[sym("bl"), "rt_b_car"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 22, 0]]
            ),
            ("xfn_r141c16@37: " + un + "22")
        ],
        [
            "a64-neg-r141c-catch-x10-scratch",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r141c12",
                [[sym("ldr-x"), 10, 29, 0], [sym("bl"), "rt_b_car"]],
                [[sym("movz"), 0, 4096, 0], [sym("str-x"), 0, 10, 8]]
            ),
            ("xfn_r141c12@38: " + un + "10")
        ],
        [
            "a64-neg-r141c-catch-x11-trap",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r141c13",
                [[sym("add-i"), 11, 29, 0], [sym("cbz"), 4, "rt_prim_oob"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 11, 8]]
            ),
            ("xfn_r141c13@38: " + un + "11")
        ],
        [
            "a64-neg-r141c-catch-x21-stack",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r141c14",
                [[sym("add-i"), 21, 31, 0], [sym("bl"), "rt_b_car"], [sym("ldur-x"), 21, 29, -32]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 21, 0]]
            ),
            ("xfn_r141c14@39: " + un + "21")
        ],
        [
            "a64-neg-r141c-catch-x16-label",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r141c15",
                [[sym("bl"), "rt_b_car"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 16, 0]]
            ),
            "xfn_r141c15@37: forbidden store through static code/data label address x16"
        ]
    ]

# Build `xav-a64-w6-catch-fn` around the protected call `bl rt_b_car` with an x9 write ahead of the prologue, so a
# handler that reads x9 does not make the function an entry reader of a closure environment.
# local
def xav_a64_r141c_x9_catch(fname: str, hnd: list[Any]) -> list[Any]:
    is_ = nth(4, head(nth(4, xav_a64_w6_catch_fn(fname, [[sym("bl"), "rt_b_car"]], hnd))))
    return xav_a64_dump(fname, cons(head(is_), cons([sym("movz"), 9, 0, 0], tail(is_))))

# Positives (R141c): non-negative constants still give exact TC and frame offsets, and a handler may use the delivered
# x0 and rewrite x9 and the callee-saved registers while pre-throw pointers it never reads stay unused.
# local
def xav_a64_r141c_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-r141c-const-offsets",
            True,
            xav_a64_w6_framed(
                "xfn_r141cp1",
                [
                    [sym("movz"), 11, 232, 0],
                    [sym("add-r"), 10, 28, 11],
                    [sym("ldr-x"), 0, 10, 0],
                    [sym("movz"), 11, 16, 0],
                    [sym("add-r"), 10, 31, 11],
                    [sym("str-x"), 0, 10, 0],
                    [sym("movz"), 11, 8, 0],
                    [sym("sub-r"), 10, 29, 11],
                    [sym("str-x"), 0, 10, 0]
                ]
            )
        ],
        [
            "a64-pos-r141c-catch-handler",
            True,
            xav_a64_r141c_x9_catch("xfn_r141cp2", [
                [sym("mov-rr"), 3, 0],
                [sym("movz"), 9, 1, 0],
                [sym("movz"), 19, 0, 0],
                [sym("orr-r"), 0, 19, 9],
                [sym("str-x"), 3, 31, 0]
            ])
        ],
        [
            "a64-pos-r141c-catch-unused-ptrs",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r141cp3",
                [
                    [sym("ldr-x"), 1, 29, 0],
                    [sym("add-i"), 11, 29, 0],
                    [sym("mov-rr"), 12, 28],
                    [sym("bl"), "rt_b_car"]
                ],
                [[sym("mov-rr"), 3, 0]]
            )
        ],
        [
            "a64-pos-r141c-catch-mv-receive",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r141cp4",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("ldp-off"), 17, 16, 28, 27],
                    [sym("cmp-r"), 16, 29],
                    [sym("movz"), 16, 7, 0],
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("ccmp-i"), 17, 2, 4, "gt"],
                    [sym("csel"), 2, 2, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("stp-off"), 1, 2, 0, 0]
                ]
            )
        ]
    ]

# Run all synthetic positive AArch64 fixtures under Tier A (and Tier B where marked).
# local
def xav_a64_run_pos_loop(cases: list[Any], rt_a: list[Any], rt_b: list[Any], cnt: int) -> tuple[bool, int, str | None]:
    if (cases is None):
        return (True, cnt, None)
    else:
        c = head(cases)
        nm = nth(0, c)
        also_b = nth(1, c)
        dump = nth(2, c)
        ok1, m1, _a1, _f1, _i1 = xav_a64_verify_form_rt(dump, rt_a)
        if (ok1 is None):
            return (None, cnt, ("A64 positive failed (Tier A): " + nm + " -> " + m1))
        elif al_truthy(also_b):
            ok2, m2, _a2, _f2, _i2 = xav_a64_verify_form_rt(dump, rt_b)
            if (ok2 is None):
                return (None, cnt, ("A64 positive failed (Tier B): " + nm + " -> " + m2))
            else:
                return xav_a64_run_pos_loop(tail(cases), rt_a, rt_b, al_wrap((cnt + 1)))
        else:
            return xav_a64_run_pos_loop(tail(cases), rt_a, rt_b, al_wrap((cnt + 1)))

# Run all synthetic negative AArch64 fixtures and verify every case fails with its expected substring.
# local
def xav_a64_run_neg_loop(cases: list[Any], rt_a: list[Any], rt_b: list[Any], cnt: int) -> tuple[bool, int, str | None]:
    if (cases is None):
        return (True, cnt, None)
    else:
        c = head(cases)
        nm = nth(0, c)
        strict_only = nth(1, c)
        dump = nth(2, c)
        want = nth(3, c)
        tbls = (rt_b if al_truthy(strict_only) else rt_a)
        ok, msg, _a, _f, _i = xav_a64_verify_form_rt(dump, tbls)
        if al_truthy(ok):
            return (None, cnt, ("A64 negative unexpectedly passed: " + nm))
        elif (not al_truthy(xav_str_contains_p(msg, want))):
            return (None, cnt, ("A64 negative wrong reason: " + nm + " (want \"" + want + "\", got \"" + msg + "\")"))
        else:
            return xav_a64_run_neg_loop(tail(cases), rt_a, rt_b, al_wrap((cnt + 1)))

# Extract the quoted Typed Alien-S module list from `(def xa-os-s-kernel-mod-src () '(...))` in `forms`.
# local
def xav_a64_find_os_s_mod(forms):
    if (not pairp(forms)):
        return None
    elif al_truthy((
        lambda f:
            (
                pairp(f) and
                (
                    al_bool((xav_list_len(f) >= 4)) and
                    (
                        al_equal(xav_air_id(nth(0, f)), "def") and
                        (
                            al_equal(xav_air_id(nth(1, f)), "xa-os-s-kernel-mod-src") and
                            (pairp(nth(3, f)) and al_equal(xav_air_id(head(nth(3, f))), "quote"))
                        )
                    )
                )
            )
    )(head(forms))):
        return nth(1, nth(3, head(forms)))
    else:
        return xav_a64_find_os_s_mod(tail(forms))

# Serialize a list of top-level forms into newline-separated S-expression source text.
# local
def xav_a64_forms_to_src_loop(xs: list[Any], acc: list[Any]) -> str:
    if (xs is None):
        return bytes_concat(reverse(acc))
    else:
        return xav_a64_forms_to_src_loop(tail(xs), cons("\n", cons(format_sexp(head(xs)), acc)))

# Verify real compiled AArch64 MIR dumps of `examples/hello_pure.aln`, `examples/alien_os/os_kernel.aln`
# (Tier B --strict-unpriv), and `tests/alien_s_os_selftest.aln` Layer-0 kernel module (Tier B --strict-unpriv).
# local
# !caps: (!fs !exec !try)
def xav_a64_run_real_dumps(comp: str, td: str, rt_a: list[Any], rt_b: list[Any], verbose) -> tuple[bool, int, int, list[Any], str | None]:
    os_path = "examples/alien_os/os_kernel.aln"
    s_path = "tests/alien_s_os_selftest.aln"
    hp_path = "examples/hello_pure.aln"
    os_bundle = xav_path_join(td, "a64_os_kernel_bundle.aln")
    s_mod_file = xav_path_join(td, "a64_alien_s_os_mod.aln")
    if (not (al_truthy(xav_file_exists_p(hp_path)) and
        al_truthy(xav_file_exists_p(os_path)) and
        al_truthy(xav_file_exists_p(s_path)) and
        al_truthy(xav_file_exists_p("lib/json_scan.aln")) and
        al_truthy(xav_file_exists_p("lib/json.aln")) and
        al_truthy(xav_file_exists_p("lib/str.aln")) and
        al_truthy(xav_file_exists_p("lib/os_sys.aln")) and
        al_truthy(xav_file_exists_p("lib/os_vfs.aln")))):
        return (None, 0, 0, None, "missing real AArch64 self-test source file")
    else:
        os_src = bytes_concat(
            [
                read_file("lib/json_scan.aln"),
                "\n",
                read_file("lib/json.aln"),
                "\n",
                read_file("lib/str.aln"),
                "\n",
                read_file("lib/os_sys.aln"),
                "\n",
                read_file("lib/os_vfs.aln"),
                "\n",
                read_file(os_path)
            ]
        )
        _w1 = write_file(os_bundle, os_src)
        s_parsed = parse_lisp(read_file(s_path))
        s_mod = xav_a64_find_os_s_mod(s_parsed)
        if (not pairp(s_mod)):
            return (None, 0, 0, None, "could not extract xa-os-s-kernel-mod-src from tests/alien_s_os_selftest.aln")
        else:
            _w2 = write_file(s_mod_file, xav_a64_forms_to_src_loop(s_mod, None))
            ok1, m1, _a1, mf1, mi1 = xav_a64_verify_lisp_rt(comp, hp_path, td, "st_a64_hp", None, rt_a)
            if (ok1 is None):
                return (None, 0, 0, None, ("A64 real dump hello_pure -O1 failed: " + m1))
            else:
                ok2, m2, _a2, mf2, mi2 = xav_a64_verify_lisp_rt(comp, os_bundle, td, "st_a64_os_o1", None, rt_b)
                if (ok2 is None):
                    return (None, 0, 0, None, ("A64 real dump os_kernel -O1 (--strict-unpriv) failed: " + m2))
                else:
                    ok3, m3, _a3, mf3, mi3 = xav_a64_verify_lisp_rt(comp, os_bundle, td, "st_a64_os_o2", True, rt_b)
                    if (ok3 is None):
                        return (None, 0, 0, None, ("A64 real dump os_kernel -O2 (--strict-unpriv) failed: " + m3))
                    else:
                        ok4, m4, _a4, mf4, mi4 = xav_a64_verify_s_lisp_rt(comp, s_mod_file, td, "st_a64_s_os", rt_b)
                        if (ok4 is None):
                            return (None, 0, 0, None, ("A64 real dump alien_s_os_selftest (--strict-unpriv) failed: " + m4))
                        else:
                            tot_f = al_wrap((mf1 + al_wrap((mf2 + al_wrap((mf3 + mf4))))))
                            tot_i = al_wrap((mi1 + al_wrap((mi2 + al_wrap((mi3 + mi4))))))
                            logs = (
                                [
                                    ("  [OK] A64 hello_pure -O1: fns=" + str(mf1) + " insts=" + str(mi1)),
                                    ("  [OK] A64 os_kernel -O1 (--strict-unpriv): fns=" + str(mf2) + " insts=" + str(mi2)),
                                    ("  [OK] A64 os_kernel -O2 (--strict-unpriv): fns=" + str(mf3) + " insts=" + str(mi3)),
                                    ("  [OK] A64 alien_s_os_selftest (--strict-unpriv): fns=" + str(mf4) + " insts=" + str(mi4))
                                ]
                                if al_truthy(verbose)
                                else None
                            )
                            return (True, tot_f, tot_i, logs, None)

# AArch64 negative cases refusing the x86-64-only raw-pointer vector scratch helpers (direct `bl` and `adr-lbl`).
# local
def xav_a64_neg_vscr_cases() -> list[Any]:
    return [
        [
            "a64-neg-vscr-fma-v2f64",
            True,
            xav_a64_w6_framed(
                "xfn_a64vscr1",
                [[sym("add-i"), 0, 29, 0], [sym("bl"), "rt_fma_soft_v2f64"], [sym("movz"), 0, 7, 0]]
            ),
            "x86-64-only scratch helper on AArch64: rt_fma_soft_v2f64"
        ],
        [
            "a64-neg-vscr-fma-v4f32",
            True,
            xav_a64_w6_framed(
                "xfn_a64vscr2",
                [[sym("add-i"), 0, 29, 0], [sym("bl"), "rt_fma_soft_v4f32"], [sym("movz"), 0, 7, 0]]
            ),
            "x86-64-only scratch helper on AArch64: rt_fma_soft_v4f32"
        ],
        [
            "a64-neg-vscr-f16-narrow",
            True,
            xav_a64_w6_framed(
                "xfn_a64vscr3",
                [[sym("mov-rr"), 0, 28], [sym("bl"), "rt_f16_narrow_v"], [sym("movz"), 0, 7, 0]]
            ),
            "x86-64-only scratch helper on AArch64: rt_f16_narrow_v"
        ],
        [
            "a64-neg-vscr-f16-widen",
            True,
            xav_a64_w6_framed(
                "xfn_a64vscr4",
                [
                    [sym("add-i"), 0, 29, 0],
                    [sym("movz"), 1, 999, 0],
                    [sym("bl"), "rt_f16_widen_v"],
                    [sym("movz"), 0, 7, 0]
                ]
            ),
            "x86-64-only scratch helper on AArch64: rt_f16_widen_v"
        ],
        [
            "a64-neg-vscr-adr-lbl",
            True,
            xav_a64_w6_framed(
                "xfn_a64vscr5",
                [[sym("adr-lbl"), 10, "rt_fma_soft_v2f64"], [sym("movz"), 0, 7, 0]]
            ),
            "forbidden adr-lbl of runtime data or internal label: rt_fma_soft_v2f64"
        ],
        [
            "a64-neg-x64-wr-slow",
            True,
            xav_a64_w6_framed("xfn_a64wrs1", [[sym("bl"), "rt_x64_wr_slow"], [sym("movz"), 0, 7, 0]]),
            "x86-64-only helper on AArch64: rt_x64_wr_slow"
        ],
        [
            "a64-neg-x64-wr-slow-adr-lbl",
            True,
            xav_a64_w6_framed("xfn_a64wrs2", [[sym("adr-lbl"), 10, "rt_x64_wr_slow"], [sym("movz"), 0, 7, 0]]),
            "forbidden adr-lbl of runtime data or internal label: rt_x64_wr_slow"
        ]
    ]

# Synthetic AArch64 CT-verifier SIMD taint cases: secret in vn (pos 3) or vm (pos 4) must taint public vd (pos 2)
# through v-smin/v-smax/v-sub/v-and and trip the cbz sink, and v-fsub must reject a secret operand as an FP sink.
# local
def xav_a64_ct_simd_cases() -> list[Any]:
    return [
        [
            "a64-ct-v-smin-vn",
            "xfn_ct_smin1",
            "secret",
            [
                [sym("lbl"), "xfn_ct_smin1"],
                [sym("fmov-dx"), 1, 0],
                [sym("v-movi0"), 2],
                [sym("v-movi0"), 3],
                [sym("v-smin"), sym("s4"), 3, 1, 2],
                [sym("fmov-xd"), 2, 3],
                [sym("cbz"), 2, ".L1"],
                [sym("lbl"), ".L1"],
                [sym("ret")]
            ]
        ],
        [
            "a64-ct-v-smin-vm",
            "xfn_ct_smin2",
            "secret",
            [
                [sym("lbl"), "xfn_ct_smin2"],
                [sym("fmov-dx"), 1, 0],
                [sym("v-movi0"), 2],
                [sym("v-movi0"), 3],
                [sym("v-smin"), sym("s4"), 3, 2, 1],
                [sym("fmov-xd"), 2, 3],
                [sym("cbz"), 2, ".L1"],
                [sym("lbl"), ".L1"],
                [sym("ret")]
            ]
        ],
        [
            "a64-ct-v-smax-vn",
            "xfn_ct_smax1",
            "secret",
            [
                [sym("lbl"), "xfn_ct_smax1"],
                [sym("fmov-dx"), 1, 0],
                [sym("v-movi0"), 2],
                [sym("v-movi0"), 3],
                [sym("v-smax"), sym("s4"), 3, 1, 2],
                [sym("fmov-xd"), 2, 3],
                [sym("cbz"), 2, ".L1"],
                [sym("lbl"), ".L1"],
                [sym("ret")]
            ]
        ],
        [
            "a64-ct-v-smax-vm",
            "xfn_ct_smax2",
            "secret",
            [
                [sym("lbl"), "xfn_ct_smax2"],
                [sym("fmov-dx"), 1, 0],
                [sym("v-movi0"), 2],
                [sym("v-movi0"), 3],
                [sym("v-smax"), sym("s4"), 3, 2, 1],
                [sym("fmov-xd"), 2, 3],
                [sym("cbz"), 2, ".L1"],
                [sym("lbl"), ".L1"],
                [sym("ret")]
            ]
        ],
        [
            "a64-ct-v-sub-vn",
            "xfn_ct_sub1",
            "secret",
            [
                [sym("lbl"), "xfn_ct_sub1"],
                [sym("fmov-dx"), 1, 0],
                [sym("v-movi0"), 2],
                [sym("v-movi0"), 3],
                [sym("v-sub"), sym("s4"), 3, 1, 2],
                [sym("fmov-xd"), 2, 3],
                [sym("cbz"), 2, ".L1"],
                [sym("lbl"), ".L1"],
                [sym("ret")]
            ]
        ],
        [
            "a64-ct-v-sub-vm",
            "xfn_ct_sub2",
            "secret",
            [
                [sym("lbl"), "xfn_ct_sub2"],
                [sym("fmov-dx"), 1, 0],
                [sym("v-movi0"), 2],
                [sym("v-movi0"), 3],
                [sym("v-sub"), sym("s4"), 3, 2, 1],
                [sym("fmov-xd"), 2, 3],
                [sym("cbz"), 2, ".L1"],
                [sym("lbl"), ".L1"],
                [sym("ret")]
            ]
        ],
        [
            "a64-ct-v-and-vn",
            "xfn_ct_and1",
            "secret",
            [
                [sym("lbl"), "xfn_ct_and1"],
                [sym("fmov-dx"), 1, 0],
                [sym("v-movi0"), 2],
                [sym("v-movi0"), 3],
                [sym("v-and"), sym("b16"), 3, 1, 2],
                [sym("fmov-xd"), 2, 3],
                [sym("cbz"), 2, ".L1"],
                [sym("lbl"), ".L1"],
                [sym("ret")]
            ]
        ],
        [
            "a64-ct-v-and-vm",
            "xfn_ct_and2",
            "secret",
            [
                [sym("lbl"), "xfn_ct_and2"],
                [sym("fmov-dx"), 1, 0],
                [sym("v-movi0"), 2],
                [sym("v-movi0"), 3],
                [sym("v-and"), sym("b16"), 3, 2, 1],
                [sym("fmov-xd"), 2, 3],
                [sym("cbz"), 2, ".L1"],
                [sym("lbl"), ".L1"],
                [sym("ret")]
            ]
        ],
        [
            "a64-ct-v-fsub-fp-sink",
            "xfn_ct_fsub1",
            "floating-point MIR opcode v-fsub",
            [
                [sym("lbl"), "xfn_ct_fsub1"],
                [sym("fmov-dx"), 1, 0],
                [sym("v-movi0"), 2],
                [sym("v-movi0"), 3],
                [sym("v-fsub"), sym("s4"), 3, 1, 2],
                [sym("ret")]
            ]
        ]
    ]

# Run every AArch64 CT SIMD taint case via `xcb-check-mir`, asserting each rejects with its expected violation substring.
# local
def xav_a64_run_ct_simd_loop(cases: list[Any], rt_a: list[Any], cnt: int) -> tuple[bool, int, str | None]:
    if (cases is None):
        return (True, cnt, None)
    else:
        c = head(cases)
        nm = nth(0, c)
        lbl = nth(1, c)
        want = nth(2, c)
        insts = nth(3, c)
        mir = [[lbl, 0, 0, True, insts]]
        ok, msg, viols = xcb_check_mir(None, mir, lbl, [0], {}, None, rt_a, "a64")
        joined = bytes_concat(xav_list_fold((lambda acc, v: cons(str(v), cons(" ", acc))), None, viols))
        if al_truthy(ok):
            return (None, cnt, ("A64 CT SIMD negative unexpectedly passed: " + nm))
        elif (not al_truthy(xav_str_contains_p(joined, want))):
            return (None, cnt, ("A64 CT SIMD wrong reason: " + nm + " (want \"" + want + "\", got \"" + joined + "\" / " + msg + ")"))
        else:
            return xav_a64_run_ct_simd_loop(tail(cases), rt_a, al_wrap((cnt + 1)))

# Positive A64-W2 D4a fixtures: fixed-op TTBR0_EL1, TLBI ASIDE1IS/VAE1IS, DAIFSet/Clr #2, SGI, CNTVCT in non-strict mode.
# local
def xav_a64_w2_d4a_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-d4a-ttbr0",
            None,
            xav_a64_dump(
                "xfn_a64w2p1",
                [
                    [sym("lbl"), "xfn_a64w2p1"],
                    [sym("mrs-sysreg"), 1, 16640],
                    [sym("msr-sysreg"), 0, 16640],
                    [sym("isb")],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-d4a-tlbi-asid",
            None,
            xav_a64_dump(
                "xfn_a64w2p2",
                [
                    [sym("lbl"), "xfn_a64w2p2"],
                    [sym("dsb-ishst")],
                    [sym("tlbi-aside1is"), 0],
                    [sym("dsb-ish")],
                    [sym("isb")],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-d4a-tlbi-va",
            None,
            xav_a64_dump(
                "xfn_a64w2p3",
                [
                    [sym("lbl"), "xfn_a64w2p3"],
                    [sym("dsb-ishst")],
                    [sym("tlbi-vae1is"), 0],
                    [sym("dsb-ish")],
                    [sym("isb")],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-d4a-daif-irq",
            None,
            xav_a64_dump(
                "xfn_a64w2p4",
                [[sym("lbl"), "xfn_a64w2p4"], [sym("msr-daifset"), 2], [sym("msr-daifclr"), 2], [sym("ret")]]
            )
        ],
        [
            "a64-pos-d4a-sgi-cntvct",
            None,
            xav_a64_dump(
                "xfn_a64w2p5",
                [
                    [sym("lbl"), "xfn_a64w2p5"],
                    [sym("mrs-sysreg"), 0, 24322],
                    [sym("dsb-ishst")],
                    [sym("msr-sysreg"), 1, 18013],
                    [sym("isb")],
                    [sym("ret")]
                ]
            )
        ]
    ]

# Negative A64-W2 D4a fixtures: operand/allowlist checks in non-strict mode and strict rejection (reachable + dead).
# local
def xav_a64_w2_d4a_neg_cases() -> list[Any]:
    sp = "forbidden privileged/system instruction under --strict-unpriv: "
    return [
        [
            "a64-neg-d4a-strict-tlbi-asid",
            True,
            xav_a64_dump("xfn_a64w2n1", [[sym("lbl"), "xfn_a64w2n1"], [sym("tlbi-aside1is"), 0], [sym("ret")]]),
            ("xfn_a64w2n1@1: " + sp + "tlbi-aside1is")
        ],
        [
            "a64-neg-d4a-strict-tlbi-va",
            True,
            xav_a64_dump("xfn_a64w2n2", [[sym("lbl"), "xfn_a64w2n2"], [sym("tlbi-vae1is"), 0], [sym("ret")]]),
            ("xfn_a64w2n2@1: " + sp + "tlbi-vae1is")
        ],
        [
            "a64-neg-d4a-strict-daifset",
            True,
            xav_a64_dump("xfn_a64w2n3", [[sym("lbl"), "xfn_a64w2n3"], [sym("msr-daifset"), 2], [sym("ret")]]),
            ("xfn_a64w2n3@1: " + sp + "msr-daifset")
        ],
        [
            "a64-neg-d4a-strict-daifclr",
            True,
            xav_a64_dump("xfn_a64w2n4", [[sym("lbl"), "xfn_a64w2n4"], [sym("msr-daifclr"), 2], [sym("ret")]]),
            ("xfn_a64w2n4@1: " + sp + "msr-daifclr")
        ],
        [
            "a64-neg-d4a-strict-dead-tlbi",
            True,
            xav_a64_dump(
                "xfn_a64w2n5",
                [[sym("lbl"), "xfn_a64w2n5"], [sym("movz"), 0, 1, 0], [sym("ret")], [sym("tlbi-aside1is"), 0]]
            ),
            ("xfn_a64w2n5@3: " + sp + "tlbi-aside1is")
        ],
        [
            "a64-neg-d4a-strict-dead-daif",
            True,
            xav_a64_dump(
                "xfn_a64w2n6",
                [[sym("lbl"), "xfn_a64w2n6"], [sym("movz"), 0, 1, 0], [sym("ret")], [sym("msr-daifclr"), 2]]
            ),
            ("xfn_a64w2n6@3: " + sp + "msr-daifclr")
        ],
        [
            "a64-neg-d4a-strict-ttbr0",
            True,
            xav_a64_dump(
                "xfn_a64w2n7",
                [[sym("lbl"), "xfn_a64w2n7"], [sym("msr-sysreg"), 0, 16640], [sym("ret")]]
            ),
            ("xfn_a64w2n7@1: " + sp + "msr-sysreg")
        ],
        [
            "a64-neg-d4a-tlbi-asid-x28",
            None,
            xav_a64_dump("xfn_a64w2n8", [[sym("lbl"), "xfn_a64w2n8"], [sym("tlbi-aside1is"), 28], [sym("ret")]]),
            "forbidden tlbi-aside1is from x28"
        ],
        [
            "a64-neg-d4a-tlbi-asid-badreg",
            None,
            xav_a64_dump("xfn_a64w2n9", [[sym("lbl"), "xfn_a64w2n9"], [sym("tlbi-aside1is"), 31], [sym("ret")]]),
            "invalid tlbi-aside1is register operand"
        ],
        [
            "a64-neg-d4a-tlbi-va-x28",
            None,
            xav_a64_dump("xfn_a64w2n10", [[sym("lbl"), "xfn_a64w2n10"], [sym("tlbi-vae1is"), 28], [sym("ret")]]),
            "forbidden tlbi-vae1is from x28"
        ],
        [
            "a64-neg-d4a-daifset-imm15",
            None,
            xav_a64_dump("xfn_a64w2n11", [[sym("lbl"), "xfn_a64w2n11"], [sym("msr-daifset"), 15], [sym("ret")]]),
            "disallowed msr-daifset immediate (only #2 IRQ mask allowed): 15"
        ],
        [
            "a64-neg-d4a-daifclr-imm0",
            None,
            xav_a64_dump("xfn_a64w2n12", [[sym("lbl"), "xfn_a64w2n12"], [sym("msr-daifclr"), 0], [sym("ret")]]),
            "disallowed msr-daifclr immediate (only #2 IRQ mask allowed): 0"
        ],
        [
            "a64-neg-d4a-daifset-oob",
            None,
            xav_a64_dump("xfn_a64w2n13", [[sym("lbl"), "xfn_a64w2n13"], [sym("msr-daifset"), 16], [sym("ret")]]),
            "invalid msr-daifset immediate"
        ],
        [
            "a64-neg-d4a-ttbr0-x28",
            None,
            xav_a64_dump(
                "xfn_a64w2n14",
                [[sym("lbl"), "xfn_a64w2n14"], [sym("msr-sysreg"), 28, 16640], [sym("ret")]]
            ),
            "forbidden msr-sysreg from x28"
        ],
        [
            "a64-neg-d4a-tlbi-asid-tc-derived",
            None,
            xav_a64_dump(
                "xfn_a64w2n15",
                [[sym("lbl"), "xfn_a64w2n15"], [sym("mov-rr"), 0, 28], [sym("tlbi-aside1is"), 0], [sym("ret")]]
            ),
            "forbidden tlbi-aside1is from TC/unknown pointer x0"
        ],
        [
            "a64-neg-d4a-tlbi-va-tc-derived",
            None,
            xav_a64_dump(
                "xfn_a64w2n16",
                [[sym("lbl"), "xfn_a64w2n16"], [sym("add-i"), 0, 28, 16], [sym("tlbi-vae1is"), 0], [sym("ret")]]
            ),
            "forbidden tlbi-vae1is from TC/unknown pointer x0"
        ],
        [
            "a64-neg-d4a-ttbr0-tc-derived",
            None,
            xav_a64_dump(
                "xfn_a64w2n17",
                [[sym("lbl"), "xfn_a64w2n17"], [sym("mov-rr"), 0, 28], [sym("msr-sysreg"), 0, 16640], [sym("ret")]]
            ),
            "forbidden msr-sysreg from TC/unknown pointer x0"
        ],
        [
            "a64-neg-d4a-ttbr0-unk-derived",
            None,
            xav_a64_dump(
                "xfn_a64w2n18",
                [
                    [sym("lbl"), "xfn_a64w2n18"],
                    [sym("add-r"), 0, 28, 1],
                    [sym("msr-sysreg"), 0, 16640],
                    [sym("ret")]
                ]
            ),
            "forbidden msr-sysreg from TC/unknown pointer x0"
        ]
    ]

# Positive R181b fixtures: valid 32-bit unsigned division `udiv32` accepted under both Tier A and `--strict-unpriv`.
# local
def xav_a64_r181b_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-r181b-udiv32",
            True,
            xav_a64_dump(
                "xfn_r181bp1",
                [[sym("lbl"), "xfn_r181bp1"], [sym("movz"), 1, 7, 0], [sym("udiv32"), 0, 0, 1], [sym("ret")]]
            )
        ]
    ]

# Negative R181b fixtures: unreachable dead-block D4a privileged ops rejected under `--strict-unpriv` (single and
# multi-function dumps) and `udiv32` operand, reserved-reg, pointer-taint, static-label-taint, and closure-eligibility checks.
# local
def xav_a64_neg_r181b_cases() -> list[Any]:
    sp = "forbidden privileged/system instruction under --strict-unpriv: "
    return [
        [
            "a64-neg-r181b-dead-hvc",
            True,
            xav_a64_dump(
                "xfn_r181b01",
                [[sym("lbl"), "xfn_r181b01"], [sym("movz"), 0, 7, 0], [sym("ret")], [sym("hvc"), 0]]
            ),
            ("xfn_r181b01@3: " + sp + "hvc")
        ],
        [
            "a64-neg-r181b-dead-smc",
            True,
            xav_a64_dump(
                "xfn_r181b02",
                [[sym("lbl"), "xfn_r181b02"], [sym("movz"), 0, 7, 0], [sym("ret")], [sym("smc"), 0]]
            ),
            ("xfn_r181b02@3: " + sp + "smc")
        ],
        [
            "a64-neg-r181b-dead-wfi",
            True,
            xav_a64_dump(
                "xfn_r181b03",
                [[sym("lbl"), "xfn_r181b03"], [sym("movz"), 0, 7, 0], [sym("ret")], [sym("wfi")]]
            ),
            ("xfn_r181b03@3: " + sp + "wfi")
        ],
        [
            "a64-neg-r181b-dead-mrs",
            True,
            xav_a64_dump(
                "xfn_r181b04",
                [[sym("lbl"), "xfn_r181b04"], [sym("movz"), 0, 7, 0], [sym("ret")], [sym("mrs-sysreg"), 0, 24322]]
            ),
            ("xfn_r181b04@3: " + sp + "mrs-sysreg")
        ],
        [
            "a64-neg-r181b-dead-msr",
            True,
            xav_a64_dump(
                "xfn_r181b05",
                [[sym("lbl"), "xfn_r181b05"], [sym("movz"), 0, 7, 0], [sym("ret")], [sym("msr-sysreg"), 0, 24345]]
            ),
            ("xfn_r181b05@3: " + sp + "msr-sysreg")
        ],
        [
            "a64-neg-r181b-dead-dc-cvac",
            True,
            xav_a64_dump(
                "xfn_r181b06",
                [[sym("lbl"), "xfn_r181b06"], [sym("movz"), 0, 7, 0], [sym("ret")], [sym("dc-cvac"), 0]]
            ),
            ("xfn_r181b06@3: " + sp + "dc-cvac")
        ],
        [
            "a64-neg-r181b-dead-dc-civac",
            True,
            xav_a64_dump(
                "xfn_r181b07",
                [[sym("lbl"), "xfn_r181b07"], [sym("movz"), 0, 7, 0], [sym("ret")], [sym("dc-civac"), 0]]
            ),
            ("xfn_r181b07@3: " + sp + "dc-civac")
        ],
        [
            "a64-neg-r181b-dead-dc-ivac",
            True,
            xav_a64_dump(
                "xfn_r181b08",
                [[sym("lbl"), "xfn_r181b08"], [sym("movz"), 0, 7, 0], [sym("ret")], [sym("dc-ivac"), 0]]
            ),
            ("xfn_r181b08@3: " + sp + "dc-ivac")
        ],
        [
            "a64-neg-r181b-dead-ic-ivau",
            True,
            xav_a64_dump(
                "xfn_r181b09",
                [[sym("lbl"), "xfn_r181b09"], [sym("movz"), 0, 7, 0], [sym("ret")], [sym("ic-ivau"), 0]]
            ),
            ("xfn_r181b09@3: " + sp + "ic-ivau")
        ],
        [
            "a64-neg-r181b-dead-multifn-hvc",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    ["xfn_r181b10a", 0, 32, True, [[sym("lbl"), "xfn_r181b10a"], [sym("movz"), 0, 7, 0], [sym("ret")]]],
                    [
                        "xfn_r181b10b",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r181b10b"],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")],
                            [sym("hvc"), 0],
                            [sym("smc"), 0],
                            [sym("wfi")]
                        ]
                    ]
                ]
            ],
            ("xfn_r181b10b@3: " + sp + "hvc")
        ],
        [
            "a64-neg-r181b-udiv32-ptr-taint",
            True,
            xav_a64_dump(
                "xfn_r181b11",
                [[sym("lbl"), "xfn_r181b11"], [sym("movz"), 1, 2, 0], [sym("udiv32"), 0, 28, 1], [sym("ret")]]
            ),
            "xfn_r181b11@3: ret returns a frame/stack/TC pointer in x0"
        ],
        [
            "a64-neg-r181b-udiv32-rm-ptr-taint",
            True,
            xav_a64_dump(
                "xfn_r181b16",
                [[sym("lbl"), "xfn_r181b16"], [sym("movz"), 1, 2, 0], [sym("udiv32"), 0, 1, 28], [sym("ret")]]
            ),
            "xfn_r181b16@3: ret returns a frame/stack/TC pointer in x0"
        ],
        [
            "a64-neg-r181b-udiv32-sa-taint",
            True,
            xav_a64_dump(
                "xfn_r181b12",
                [
                    [sym("lbl"), "xfn_r181b12"],
                    [sym("adr-lbl"), 2, "xglb_u32"],
                    [sym("movz"), 1, 2, 0],
                    [sym("udiv32"), 2, 2, 1],
                    [sym("str-x"), 0, 2, 0],
                    [sym("ret")]
                ]
            ),
            "xfn_r181b12@4: forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-r181b-udiv32-forged-clo",
            True,
            xav_a64_w6_clo_call("xfn_r181b13", [[sym("movz"), 1, 2, 0], [sym("udiv32"), 0, 0, 1]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-r181b-udiv32-bad-reg",
            True,
            xav_a64_dump("xfn_r181b14", [[sym("lbl"), "xfn_r181b14"], [sym("udiv32"), 0, 32, 1], [sym("ret")]]),
            "xfn_r181b14@1: invalid 3-reg operand"
        ],
        [
            "a64-neg-r181b-udiv32-x18",
            True,
            xav_a64_dump("xfn_r181b15", [[sym("lbl"), "xfn_r181b15"], [sym("udiv32"), 18, 0, 1], [sym("ret")]]),
            "xfn_r181b15@1: forbidden write to platform register x18"
        ]
    ]

# Negative AArch64 fixtures: inter-procedural live-in argument-mask leaks across `bl` and tail `b`,
# call-clobbered dead argument leaks into user callees, and `raw-mv` `ret` returning a call-clobbered dead `x1`.
# local
def xav_a64_neg_m8_interproc_cases() -> list[Any]:
    callee_x1 = ["xfn_m8_c1", 0, 0, None, [[sym("lbl"), "xfn_m8_c1"], [sym("mov-rr"), 0, 1], [sym("ret")]]]
    callee_x2 = ["xfn_m8_c2", 0, 0, None, [[sym("lbl"), "xfn_m8_c2"], [sym("mov-rr"), 0, 2], [sym("ret")]]]
    clob = ["xfn_m8_w", 0, 0, None, [[sym("lbl"), "xfn_m8_w"], [sym("movz"), 0, 8, 0], [sym("ret")]]]
    return [
        [
            "a64-neg-m8-interproc-bl-ptr",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_m8_01",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_m8_01"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 8, 0],
                            [sym("mov-rr"), 1, 29],
                            [sym("bl"), "xfn_m8_c1"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    callee_x1
                ]
            ],
            "frame/stack/TC pointer passed in x1 to xfn_m8_c1"
        ],
        [
            "a64-neg-m8-interproc-tail-b-ptr",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_m8_02",
                        0,
                        0,
                        None,
                        [[sym("lbl"), "xfn_m8_02"], [sym("movz"), 0, 8, 0], [sym("mov-rr"), 2, 28], [sym("b"), "xfn_m8_c2"]]
                    ],
                    callee_x2
                ]
            ],
            "frame/stack/TC pointer passed in x2 to xfn_m8_c2"
        ],
        [
            "a64-neg-m8-interproc-bl-cd",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_m8_03",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_m8_03"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 8, 0],
                            [sym("bl"), "xfn_m8_w"],
                            [sym("mov-rr"), 1, 3],
                            [sym("bl"), "xfn_m8_c1"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    clob,
                    callee_x1
                ]
            ],
            "call-clobbered dead register passed in x1 to xfn_m8_c1"
        ],
        [
            "a64-neg-m8-raw-mv-ret-cd",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-o2",
                None,
                [
                    sym("air-module"),
                    sym("module"),
                    [sym("attrs"), sym("target-independent")],
                    [
                        sym("func"),
                        sym("rmv_leak"),
                        None,
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), sym("raw-mv"), sym("closed-world")],
                        [
                            sym("block"),
                            sym("entry"),
                            None,
                            [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("i"), 1]]],
                            [sym("="), [sym("v1"), sym("val")], [sym("h.const"), [sym("i"), 2]]],
                            [sym("ret"), sym("v0"), sym("v1")]
                        ]
                    ],
                    [
                        sym("func"),
                        sym("helper"),
                        None,
                        sym("->"),
                        [sym("val")],
                        [sym("attrs"), sym("loop-opt")],
                        [
                            sym("block"),
                            sym("entry"),
                            None,
                            [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("i"), 1]]],
                            [sym("ret"), sym("v0")]
                        ]
                    ]
                ],
                [
                    [
                        "xfn_m8_04",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_m8_04"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_m8_w"],
                            [sym("movz"), 0, 8, 0],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ],
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "rmv_leak"],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params")], [sym("rets"), sym("val"), sym("val")], [sym("raw-mv")]],
                                [sym("layout")],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ],
                    clob
                ]
            ],
            "ret returns a call-clobbered dead register in x1"
        ],
        [
            "a64-neg-rt-clo-name-adr",
            True,
            xav_a64_dump(
                "xfn_a64_rtclonm1",
                [
                    [sym("lbl"), "xfn_a64_rtclonm1"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("adr-lbl-add"), 0, "rt_clo_name", 4],
                    [sym("movz"), 1, 0, 0],
                    [sym("bl"), "rt_call_clo"],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden adr-lbl of runtime data or internal label: rt_clo_name"
        ],
        [
            "a64-neg-rt-clo-name-table-blr",
            True,
            xav_a64_dump(
                "xfn_a64_rtclonm2",
                [
                    [sym("lbl"), "xfn_a64_rtclonm2"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("adr-lbl-add"), 0, "rt_clo_name_in_table", 4],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lerr"],
                    [sym("mov-rr"), 9, 0],
                    [sym("ldur-x"), 16, 0, 4],
                    [sym("blr"), 16],
                    [sym("lbl"), ".Lerr"],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden adr-lbl of runtime data or internal label: rt_clo_name_in_table"
        ]
    ]

# Build a minimal x86-64 MIR dump wrapping `insts` under `xfn_fsp`.
# local
def xav_fs_x64_dump(insts: list[Any]) -> list[Any]:
    return [
        sym("xa-air-mir-dump"),
        "fs-x64",
        None,
        None,
        [["xfn_fsp", 0, 0, True, cons([0, "xfn_fsp"], insts)]]
    ]

# Build a minimal versioned AArch64 `-v2` MIR dump wrapping `insts` under `leaf_fsa`.
# local
def xav_fs_a64_v2_dump(insts: list[Any]) -> list[Any]:
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-alien-s",
        None,
        None,
        [
            [
                "leaf_fsa",
                0,
                32,
                True,
                cons([sym("lbl"), "leaf_fsa"], insts),
                None,
                [sym("ev"), 1, [sym("csp-v1"), 0, -1, [sym("imap")], [sym("def")], [sym("use")], [sym("calls")]]]
            ]
        ]
    ]

# Verify every `(label dump want-ok substr)` row in `rows` using `xav-verify-dump-form-bound-rt` with `rt-tbls`, `req-arch`, and `fs-p`.
# local
def xav_fs_run_rows(rows: list[Any], rt_tbls: list[Any], req_arch, fs_p: bool) -> str | None:
    if (rows is None):
        return None
    else:
        r = head(rows)
        lbl = nth(0, r)
        dump = nth(1, r)
        want_ok = nth(2, r)
        sub_s = nth(3, r)
        ok, msg, _af, _mf, _mi = xav_verify_dump_form_bound_rt(dump, rt_tbls, req_arch, fs_p)
        if (al_truthy(want_ok) and (not al_truthy(ok))):
            return ("fs-irv positive failed [" + lbl + "]: " + msg)
        elif ((not al_truthy(want_ok)) and al_truthy(ok)):
            return ("fs-irv negative unexpectedly passed [" + lbl + "]")
        elif ((not al_truthy(want_ok)) and
            stringp(sub_s) and
            (not al_truthy(xav_str_contains_p(msg, sub_s)))):
            return ("fs-irv negative wrong msg [" + lbl + "]: got '" + msg + "' expected '" + sub_s + "'")
        else:
            return xav_fs_run_rows(tail(rows), rt_tbls, req_arch, fs_p)

# Check every x86-64 0-arg privileged opcode in `ops` fails under `rt-b` and passes under `rt-bp`.
# local
def xav_fs_check_x64_ops(ops: list[Any], rt_b: list[Any], rt_bp: list[Any]) -> str | None:
    if (ops is None):
        return None
    else:
        op = head(ops)
        d = xav_fs_x64_dump([[op], [4, 0, 7], [21]])
        ok1, _m1, _a1, _f1, _i1 = xav_verify_air_form_rt(d, rt_b)
        ok2, m2, _a2, _f2, _i2 = xav_verify_air_form_rt(d, rt_bp)
        if al_truthy(ok1):
            return ("fs-irv x64 op " + str(op) + " unexpectedly passed --strict-unpriv")
        elif (not al_truthy(ok2)):
            return ("fs-irv x64 op " + str(op) + " failed --strict-unpriv --allow-priv-isa: " + m2)
        else:
            return xav_fs_check_x64_ops(tail(ops), rt_b, rt_bp)

# Test x86-64 `--strict-unpriv` vs `--strict-unpriv --allow-priv-isa` allowlist and negative security boundaries.
# local
def xav_fs_test_x64_priv_isa(rt_b: list[Any], rt_bp: list[Any]) -> str | None:
    e0 = xav_fs_check_x64_ops([227, 228, 229, 230, 231, 232, 233, 234, 237], rt_b, rt_bp)
    if (not (e0 is None)):
        return e0
    else:
        return xav_fs_run_rows([
            ["x64-pos-rdtsc", xav_fs_x64_dump([[68], [4, 0, 7], [21]]), True, None],
            [
                "x64-pos-cpuid",
                xav_fs_x64_dump([[18, 3], [4, 0, 0], [4, 1, 0], [103], [19, 3], [4, 0, 7], [21]]),
                True,
                None
            ],
            [
                "x64-pos-cpuid-slot-reuse",
                xav_fs_x64_dump([
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 48],
                    [3, 5, -32, 3],
                    [4, 0, 0],
                    [4, 1, 0],
                    [103],
                    [2, 3, 5, -32],
                    [3, 5, -32, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]),
                True,
                None
            ],
            [
                "x64-neg-cpuid-clobber-after-restore",
                xav_fs_x64_dump([
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 48],
                    [3, 5, -32, 3],
                    [4, 0, 0],
                    [4, 1, 0],
                    [103],
                    [2, 3, 5, -32],
                    [4, 3, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]),
                None,
                "unsaved callee-saved reg rbx"
            ],
            ["x64-pos-rdrand", xav_fs_x64_dump([[235, 0], [4, 0, 7], [21]]), True, None],
            ["x64-pos-rdseed", xav_fs_x64_dump([[236, 0], [4, 0, 7], [21]]), True, None],
            ["x64-neg-syscall", xav_fs_x64_dump([[53], [4, 0, 7], [21]]), None, "forbidden raw syscall"],
            ["x64-neg-rdgsbase", xav_fs_x64_dump([[177, 0], [4, 0, 7], [21]]), None, "forbidden rdgsbase"],
            ["x64-neg-wrgsbase", xav_fs_x64_dump([[178, 0], [4, 0, 7], [21]]), None, "forbidden wrgsbase"],
            [
                "x64-neg-ind-call",
                xav_fs_x64_dump([[18, 5], [1, 5, 4], [20, 0], [59, 0], [1, 4, 5], [19, 5], [21]]),
                None,
                "call"
            ],
            ["x64-neg-ind-jmp", xav_fs_x64_dump([[60, 0]]), None, "jmp"],
            ["x64-neg-gs-write", xav_fs_x64_dump([[71, 0, 0], [4, 0, 7], [21]]), None, "gs:"],
            [
                "x64-neg-rt-ffi",
                xav_fs_x64_dump([[18, 5], [1, 5, 4], [20, 0], [12, 4, 8], [9, "rt_b_ffi_call"], [4, 0, 7], [1, 4, 5], [19, 5], [21]]),
                None,
                "rt_b_ffi_call"
            ],
            [
                "x64-neg-rt-io",
                xav_fs_x64_dump([
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 8],
                    [9, "rt_b_read_file"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]),
                None,
                "rt_b_read_file"
            ],
            [
                "x64-neg-rt-fd-open",
                xav_fs_x64_dump([[18, 5], [1, 5, 4], [20, 0], [12, 4, 8], [9, "rt_b_fd_open"], [4, 0, 7], [1, 4, 5], [19, 5], [21]]),
                None,
                "rt_b_fd_open"
            ],
            [
                "x64-neg-cross-unit",
                xav_fs_x64_dump([[18, 5], [1, 5, 4], [20, 0], [12, 4, 8], [9, "xfn_ext_other"], [4, 0, 7], [1, 4, 5], [19, 5], [21]]),
                None,
                "cross-unit"
            ],
            ["x64-neg-cpuid-rbx", xav_fs_x64_dump([[4, 0, 0], [103], [4, 0, 7], [21]]), None, "rbx"]
        ], rt_bp, "x86-64", True)

# Check every sysreg encoding in `encs` with `op` (`mrs-sysreg` or `msr-sysreg`) fails under `rt-b` and passes under `rt-bp`.
# local
def xav_fs_check_a64_sysregs(op, encs: list[Any], rt_b: list[Any], rt_bp: list[Any]) -> str | None:
    if (encs is None):
        return None
    else:
        enc = head(encs)
        d = xav_fs_a64_v2_dump([[op, 0, enc], [sym("movz"), 0, 7, 0], [sym("ret")]])
        ok1, _m1, _a1, _f1, _i1 = xav_a64_verify_form_rt(d, rt_b)
        ok2, m2, _a2, _f2, _i2 = xav_a64_verify_form_rt(d, rt_bp)
        if al_truthy(ok1):
            return ("fs-irv a64 " + str(op) + " " + str(enc) + " unexpectedly passed --strict-unpriv")
        elif (not al_truthy(ok2)):
            return ("fs-irv a64 " + str(op) + " " + str(enc) + " failed --strict-unpriv --allow-priv-isa: " + m2)
        else:
            return xav_fs_check_a64_sysregs(op, tail(encs), rt_b, rt_bp)

# Check every AArch64 instruction in `ins-list` fails under plain `--strict-unpriv` (`rt-b`) and passes under `rt-bp`.
# local
def xav_fs_check_a64_priv_ops(ins_list: list[Any], rt_b: list[Any], rt_bp: list[Any]) -> str | None:
    if (ins_list is None):
        return None
    else:
        ins = head(ins_list)
        d = xav_fs_a64_v2_dump([ins, [sym("movz"), 0, 7, 0], [sym("ret")]])
        ok1, _m1, _a1, _f1, _i1 = xav_a64_verify_form_rt(d, rt_b)
        ok2, m2, _a2, _f2, _i2 = xav_a64_verify_form_rt(d, rt_bp)
        if al_truthy(ok1):
            return ("fs-irv a64 " + str(head(ins)) + " unexpectedly passed --strict-unpriv")
        elif (not al_truthy(ok2)):
            return ("fs-irv a64 " + str(head(ins)) + " failed --strict-unpriv --allow-priv-isa: " + m2)
        else:
            return xav_fs_check_a64_priv_ops(tail(ins_list), rt_b, rt_bp)

# Test AArch64 `--strict-unpriv` vs `--strict-unpriv --allow-priv-isa` (all 27 sysregs, `hvc/smc #0`, barriers, and negatives).
# local
def xav_fs_test_a64_priv_isa(rt_b: list[Any], rt_bp: list[Any]) -> str | None:
    ro_rw = [
        16389,
        16432,
        16944,
        17984,
        17986,
        17987,
        18011,
        18016,
        18018,
        18019,
        18020,
        18021,
        18022,
        18023,
        22816,
        22817,
        24320,
        24322,
        24344,
        24345,
        24346
    ]
    wo_rw = [
        16944,
        17985,
        17987,
        18009,
        18013,
        18014,
        18015,
        18017,
        18019,
        18020,
        18021,
        18022,
        18023,
        24344,
        24345,
        24346
    ]
    e1 = xav_fs_check_a64_sysregs(sym("mrs-sysreg"), ro_rw, rt_b, rt_bp)
    e2 = (xav_fs_check_a64_sysregs(sym("msr-sysreg"), wo_rw, rt_b, rt_bp) if (e1 is None) else e1)
    e3 = (
        xav_fs_check_a64_priv_ops([
            [sym("hvc"), 0],
            [sym("smc"), 0],
            [sym("wfi")],
            [sym("dc-cvac"), 0],
            [sym("dc-civac"), 0],
            [sym("dc-ivac"), 0],
            [sym("ic-ivau"), 0]
        ], rt_b, rt_bp)
        if (e2 is None)
        else e2
    )
    if (not (e3 is None)):
        return e3
    else:
        return xav_fs_run_rows([
            [
                "a64-pos-fences",
                xav_fs_a64_v2_dump([
                    [sym("dmb-oshld")],
                    [sym("dmb-osh")],
                    [sym("dsb-sy")],
                    [sym("dsb-ish")],
                    [sym("dsb-ishst")],
                    [sym("isb")],
                    [sym("movz"), 0, 7, 0],
                    [sym("ret")]
                ]),
                True,
                None
            ],
            [
                "a64-pos-llsc-stp-pre-x13x14",
                xav_fs_a64_v2_dump([
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("stp-pre"), 13, 14, 31, -2],
                    [sym("movz"), 13, 1, 0],
                    [sym("movz"), 14, 2, 0],
                    [sym("ldp-post"), 13, 14, 31, 2],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]),
                True,
                None
            ],
            [
                "a64-neg-llsc-stp-pre-x13-ret",
                xav_fs_a64_v2_dump([
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("stp-pre"), 13, 14, 31, -2],
                    [sym("movz"), 13, 1, 0],
                    [sym("movz"), 14, 2, 0],
                    [sym("ldp-post"), 13, 14, 31, 2],
                    [sym("mov-rr"), 0, 13],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]),
                None,
                "call-clobbered dead register"
            ],
            [
                "a64-neg-mrs-16640",
                xav_fs_a64_v2_dump([[sym("mrs-sysreg"), 0, 16640], [sym("ret")]]),
                None,
                "disallowed mrs-sysreg encoding: 16640"
            ],
            [
                "a64-neg-msr-16640",
                xav_fs_a64_v2_dump([[sym("msr-sysreg"), 0, 16640], [sym("ret")]]),
                None,
                "disallowed msr-sysreg encoding: 16640"
            ],
            [
                "a64-neg-mrs-unlisted",
                xav_fs_a64_v2_dump([[sym("mrs-sysreg"), 0, 16512], [sym("ret")]]),
                None,
                "disallowed mrs-sysreg encoding: 16512"
            ],
            [
                "a64-neg-mrs-wo",
                xav_fs_a64_v2_dump([[sym("mrs-sysreg"), 0, 18013], [sym("ret")]]),
                None,
                "disallowed mrs-sysreg encoding: 18013"
            ],
            [
                "a64-neg-msr-ro",
                xav_fs_a64_v2_dump([[sym("msr-sysreg"), 0, 24322], [sym("ret")]]),
                None,
                "disallowed msr-sysreg encoding: 24322"
            ],
            [
                "a64-neg-msr-x28",
                xav_fs_a64_v2_dump([[sym("msr-sysreg"), 28, 24345], [sym("ret")]]),
                None,
                "forbidden msr-sysreg from x28"
            ],
            [
                "a64-neg-msr-tc-copy",
                xav_fs_a64_v2_dump([[sym("mov-rr"), 0, 28], [sym("msr-sysreg"), 0, 24345], [sym("ret")]]),
                None,
                "TC/unknown pointer"
            ],
            [
                "a64-neg-dc-cvac-x28",
                xav_fs_a64_v2_dump([[sym("dc-cvac"), 28], [sym("ret")]]),
                None,
                "forbidden dc-cvac from x28"
            ],
            [
                "a64-neg-dc-civac-x28",
                xav_fs_a64_v2_dump([[sym("dc-civac"), 28], [sym("ret")]]),
                None,
                "forbidden dc-civac from x28"
            ],
            [
                "a64-neg-dc-ivac-x28",
                xav_fs_a64_v2_dump([[sym("dc-ivac"), 28], [sym("ret")]]),
                None,
                "forbidden dc-ivac from x28"
            ],
            [
                "a64-neg-ic-ivau-x28",
                xav_fs_a64_v2_dump([[sym("ic-ivau"), 28], [sym("ret")]]),
                None,
                "forbidden ic-ivau from x28"
            ],
            [
                "a64-neg-dc-cvac-tc",
                xav_fs_a64_v2_dump([[sym("mov-rr"), 0, 28], [sym("dc-cvac"), 0], [sym("ret")]]),
                None,
                "TC/unknown pointer"
            ],
            [
                "a64-neg-dc-civac-tc",
                xav_fs_a64_v2_dump([[sym("add-i"), 0, 28, 16], [sym("dc-civac"), 0], [sym("ret")]]),
                None,
                "TC/unknown pointer"
            ],
            [
                "a64-pos-dc-cvac-sp-derived",
                xav_fs_a64_v2_dump([[sym("add-i"), 0, 31, 0], [sym("dc-cvac"), 0], [sym("movz"), 0, 7, 0], [sym("ret")]]),
                True,
                None
            ],
            [
                "a64-neg-dc-ivac-x29-frame",
                xav_fs_a64_v2_dump([
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("dc-ivac"), 29],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]),
                None,
                "frame pointer x29"
            ],
            [
                "a64-neg-dc-ivac-sp-derived",
                xav_fs_a64_v2_dump([[sym("add-i"), 0, 31, 0], [sym("dc-ivac"), 0], [sym("ret")]]),
                None,
                "frame/stack/TC/unknown pointer"
            ],
            [
                "a64-neg-dc-ivac-unk",
                xav_fs_a64_v2_dump([[sym("add-r"), 0, 28, 1], [sym("dc-ivac"), 0], [sym("ret")]]),
                None,
                "TC/unknown pointer"
            ],
            [
                "a64-neg-ic-ivau-unk",
                xav_fs_a64_v2_dump([[sym("add-r"), 0, 28, 1], [sym("ic-ivau"), 0], [sym("ret")]]),
                None,
                "TC/unknown pointer"
            ],
            ["a64-neg-hvc-1", xav_fs_a64_v2_dump([[sym("hvc"), 1], [sym("ret")]]), None, "only #0 allowed"],
            ["a64-neg-smc-1", xav_fs_a64_v2_dump([[sym("smc"), 1], [sym("ret")]]), None, "only #0 allowed"],
            [
                "a64-neg-dead-hvc-1",
                xav_fs_a64_v2_dump([[sym("movz"), 0, 7, 0], [sym("ret")], [sym("hvc"), 1]]),
                None,
                "only #0 allowed"
            ],
            [
                "a64-neg-tlbi-asid",
                xav_fs_a64_v2_dump([[sym("tlbi-aside1is"), 0], [sym("ret")]]),
                None,
                "tlbi-aside1is"
            ],
            [
                "a64-neg-tlbi-va",
                xav_fs_a64_v2_dump([[sym("tlbi-vae1is"), 0], [sym("ret")]]),
                None,
                "tlbi-vae1is"
            ],
            [
                "a64-neg-daifset",
                xav_fs_a64_v2_dump([[sym("msr-daifset"), 2], [sym("ret")]]),
                None,
                "msr-daifset"
            ],
            [
                "a64-neg-daifclr",
                xav_fs_a64_v2_dump([[sym("msr-daifclr"), 2], [sym("ret")]]),
                None,
                "msr-daifclr"
            ],
            [
                "a64-neg-dead-tlbi",
                xav_fs_a64_v2_dump([[sym("movz"), 0, 7, 0], [sym("ret")], [sym("tlbi-aside1is"), 0]]),
                None,
                "tlbi-aside1is"
            ],
            [
                "a64-neg-svc",
                xav_fs_a64_v2_dump([[sym("svc"), 0], [sym("ret")]]),
                None,
                "forbidden privileged/system instruction: svc"
            ],
            [
                "a64-neg-blr",
                xav_fs_a64_v2_dump([
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("blr"), 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]),
                None,
                "unvalidated indirect call blr"
            ],
            [
                "a64-neg-rt-io",
                xav_fs_a64_v2_dump([
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("bl"), "rt_b_read_file"],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]),
                None,
                "rt_b_read_file"
            ],
            [
                "a64-neg-rt-fd-open",
                xav_fs_a64_v2_dump([
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("bl"), "rt_b_fd_open"],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]),
                None,
                "rt_b_fd_open"
            ],
            [
                "a64-neg-rt-ffi",
                xav_fs_a64_v2_dump([
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("bl"), "rt_b_ffi_call"],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]),
                None,
                "rt_b_ffi_call"
            ]
        ], rt_bp, "aarch64", True)

# Verify all hosted and freestanding `--target` aliases parse to the expected `(arch arch-explicit fs-target)` triple.
# local
def xav_fs_check_target_aliases(cases: list[Any]) -> str | None:
    if (cases is None):
        return None
    else:
        c = head(cases)
        tr = nth(0, c)
        wa = nth(1, c)
        wfs = nth(2, c)
        argv = (
            ["--target", tr, "--strict-unpriv", "--allow-priv-isa"]
            if al_truthy(wfs)
            else ["--target", tr, "--strict-unpriv"]
        )
        pr = xav_parse_args_loop(argv, xav_default_cfg())
        if (head(pr) is None):
            return ("fs-irv target parse failed for " + tr + ": " + str(tail(pr)))
        elif (not al_equal(tail(pr).get("arch"), wa)):
            return ("fs-irv wrong arch for " + tr)
        elif (not al_truthy(tail(pr).get("arch-explicit"))):
            return ("fs-irv missing arch-explicit for " + tr)
        elif (not al_eq(al_bool((not (tail(pr).get("fs-target") is None))), wfs)):
            return ("fs-irv wrong fs-target for " + tr)
        elif (not al_truthy(tail(pr).get("strict-unpriv"))):
            return ("fs-irv missing strict-unpriv for " + tr)
        elif (not al_eq(al_bool((not (tail(pr).get("allow-priv-isa") is None))), wfs)):
            return ("fs-irv wrong allow-priv-isa for " + tr)
        else:
            return xav_fs_check_target_aliases(tail(cases))

# Test CLI `--target` aliases and format-preserving `(isa, kind)` dump-root ISA binding (matching, cross-ISA, standalone AIR, auto-detect).
# local
def xav_fs_test_target_and_root_binding(rt_a: list[Any], rt_b: list[Any]) -> str | None:
    e0 = xav_fs_check_target_aliases([
        ["x86-64-none", "x86-64", True],
        ["x86_64-none", "x86-64", True],
        ["x86_64-unknown-none", "x86-64", True],
        ["x86-64-unknown-none", "x86-64", True],
        ["x86_64-none-elf", "x86-64", True],
        ["aarch64-none", "aarch64", True],
        ["arm64-none", "aarch64", True],
        ["aarch64-unknown-none", "aarch64", True],
        ["aarch64-none-elf", "aarch64", True],
        ["x86_64-linux", "x86-64", None],
        ["x86-64-linux", "x86-64", None],
        ["aarch64-linux", "aarch64", None]
    ])
    bad_t = xav_parse_args_loop(["--target", "riscv64-none"], xav_default_cfg())
    x64_v1 = xav_fs_x64_dump([[4, 0, 7], [21]])
    x64_v2 = [
        sym("xa-air-mir-dump-v2"),
        "fs-v2",
        None,
        None,
        [["xfn_fsv2", 0, 0, True, [[0, "xfn_fsv2"], [4, 0, 7], [21]], None, [sym("ev"), 1, sym("sec")]]]
    ]
    a64_v2 = xav_fs_a64_v2_dump([[sym("movz"), 0, 7, 0], [sym("ret")]])
    a64_v1 = [
        sym("xa-air-a64-mir-dump"),
        "a64-alien-s",
        None,
        None,
        [["leaf_v1", 0, 32, True, [[sym("lbl"), "leaf_v1"], [sym("movz"), 0, 7, 0], [sym("ret")]]]]
    ]
    air_ok = [
        sym("air-module"),
        sym("m"),
        [
            sym("func"),
            sym("f"),
            None,
            sym("->"),
            [sym("val")],
            [sym("block"), sym("entry"), None, [sym("ret"), None]]
        ]
    ]
    rt_leg = xav_a64_csp_legacy_tbls(rt_b)
    if (not (e0 is None)):
        return e0
    elif al_truthy(head(bad_t)):
        return "fs-irv invalid --target riscv64-none unexpectedly parsed"
    else:
        return al_or(
            xav_fs_run_rows([
                ["bind-fs-x64-v1", x64_v1, True, None],
                ["bind-fs-x64-v2", x64_v2, True, None],
                ["bind-fs-x64-rej-a64v2", a64_v2, None, "does not match"],
                ["bind-fs-x64-rej-a64v1", a64_v1, None, "does not match"],
                ["bind-fs-x64-rej-air", air_ok, None, "requires a MIR dump"]
            ], rt_b, "x86-64", True),
            lambda: al_or(
                xav_fs_run_rows([
                    ["bind-fs-a64-v2", a64_v2, True, None],
                    ["bind-fs-a64-v1-noleg", a64_v1, None, "requires --legacy-dump"],
                    ["bind-fs-a64-rej-x64v1", x64_v1, None, "does not match"],
                    ["bind-fs-a64-rej-x64v2", x64_v2, None, "does not match"],
                    ["bind-fs-a64-rej-air", air_ok, None, "requires a MIR dump"]
                ], rt_b, "aarch64", True),
                lambda: al_or(
                    xav_fs_run_rows([["bind-fs-a64-v1-leg", a64_v1, True, None]], rt_leg, "aarch64", True),
                    lambda: al_or(
                        xav_fs_run_rows([
                            ["bind-hosted-x64-v2", x64_v2, True, None],
                            ["bind-hosted-x64-air", air_ok, True, None],
                            ["bind-hosted-x64-rej-a64", a64_v2, None, "does not match"]
                        ], rt_a, "x86-64", None),
                        lambda: al_or(
                            xav_fs_run_rows([
                                ["bind-hosted-a64-v2", a64_v2, True, None],
                                ["bind-hosted-a64-rej-x64", x64_v2, None, "does not match"]
                            ], rt_a, "aarch64", None),
                            lambda: xav_fs_run_rows([
                                ["bind-auto-x64-v1", x64_v1, True, None],
                                ["bind-auto-x64-v2", x64_v2, True, None],
                                ["bind-auto-a64-v2", a64_v2, True, None],
                                ["bind-auto-air", air_ok, True, None]
                            ], rt_a, None, None)
                        )
                    )
                )
            )
        )

# Test CLI flag guards: --target/--arch disagreement or freestanding override (L1), --allow-priv-isa / *-none --target
# requiring --strict-unpriv (L2/L-b), and duplicate --target / --arch rejection (L-c).
# local
def xav_fs_test_cli_guards() -> str | None:
    c1 = xav_parse_args_loop(
        ["--target", "x86-64-none", "--arch", "aarch64", "--strict-unpriv"],
        xav_default_cfg()
    )
    c2 = xav_parse_args_loop(
        ["--arch", "aarch64", "--target", "x86-64-none", "--strict-unpriv"],
        xav_default_cfg()
    )
    c3 = xav_parse_args_loop(
        ["--target", "x86-64-none", "--arch", "x86-64", "--strict-unpriv"],
        xav_default_cfg()
    )
    c4 = xav_parse_args_loop(
        ["--arch", "x86-64", "--target", "x86-64-none", "--strict-unpriv"],
        xav_default_cfg()
    )
    c5 = xav_parse_args_loop(["--target", "x86_64-linux", "--arch", "aarch64"], xav_default_cfg())
    c6 = xav_parse_args_loop(["--target", "x86_64-linux", "--arch", "x86-64"], xav_default_cfg())
    c7 = xav_parse_args_loop(["--allow-priv-isa"], xav_default_cfg())
    c8 = xav_parse_args_loop(["--target", "aarch64-none", "--allow-priv-isa"], xav_default_cfg())
    c9 = xav_parse_args_loop(
        ["--target", "aarch64-none", "--strict-unpriv", "--allow-priv-isa"],
        xav_default_cfg()
    )
    c10 = xav_parse_args_loop(["--target", "x86-64-none"], xav_default_cfg())
    c11 = xav_parse_args_loop(["--target", "aarch64-none"], xav_default_cfg())
    c12 = xav_parse_args_loop(
        ["--target", "x86-64-none", "--target", "aarch64-none", "--strict-unpriv"],
        xav_default_cfg()
    )
    c13 = xav_parse_args_loop(["--arch", "x86-64", "--arch", "aarch64"], xav_default_cfg())
    c14 = xav_parse_args_loop(
        ["--target", "x86-64-linux", "--strict-unpriv", "--allow-priv-isa"],
        xav_default_cfg()
    )
    c15 = xav_parse_args_loop(
        ["--target", "aarch64-linux", "--strict-unpriv", "--allow-priv-isa"],
        xav_default_cfg()
    )
    c16 = xav_parse_args_loop(["--strict-unpriv", "--allow-priv-isa"], xav_default_cfg())
    c17 = xav_parse_args_loop(["--jobs", "2305843009213693953"], xav_default_cfg())
    c18 = xav_parse_args_loop(["--jobs", "99999999999999999999999"], xav_default_cfg())
    c19 = xav_parse_args_loop(["--jobs", "8"], xav_default_cfg())
    if al_truthy(head(c1)):
        return "fs-irv L1 failed: --target x86-64-none --arch aarch64 unexpectedly parsed"
    elif al_truthy(head(c2)):
        return "fs-irv L1 failed: --arch aarch64 --target x86-64-none unexpectedly parsed"
    elif al_truthy(head(c3)):
        return "fs-irv L1 failed: --target x86-64-none --arch x86-64 unexpectedly parsed"
    elif al_truthy(head(c4)):
        return "fs-irv L1 failed: --arch x86-64 --target x86-64-none unexpectedly parsed"
    elif al_truthy(head(c5)):
        return "fs-irv L1 failed: --target x86_64-linux --arch aarch64 unexpectedly parsed"
    elif ((head(c6) is None) or
        (not al_equal(tail(c6).get("arch"), "x86-64")) or
        al_truthy(tail(c6).get("fs-target"))):
        return "fs-irv L1 failed: agreeing hosted --target/--arch rejected"
    elif al_truthy(head(c7)):
        return "fs-irv L2 failed: bare --allow-priv-isa unexpectedly parsed"
    elif al_truthy(head(c8)):
        return "fs-irv L2 failed: --allow-priv-isa without --strict-unpriv unexpectedly parsed"
    elif (head(c9) is None):
        return "fs-irv L2 failed: --strict-unpriv --allow-priv-isa rejected"
    elif al_truthy(head(c10)):
        return "fs-irv L-b failed: --target x86-64-none without --strict-unpriv unexpectedly parsed"
    elif al_truthy(head(c11)):
        return "fs-irv L-b failed: --target aarch64-none without --strict-unpriv unexpectedly parsed"
    elif al_truthy(head(c12)):
        return "fs-irv L-c failed: duplicate --target unexpectedly parsed"
    elif al_truthy(head(c13)):
        return "fs-irv L-c failed: duplicate --arch unexpectedly parsed"
    elif al_truthy(head(c14)):
        return "fs-irv L4 failed: hosted --target x86-64-linux --strict-unpriv --allow-priv-isa unexpectedly parsed"
    elif al_truthy(head(c15)):
        return "fs-irv L4 failed: hosted --target aarch64-linux --strict-unpriv --allow-priv-isa unexpectedly parsed"
    elif al_truthy(head(c16)):
        return "fs-irv L4 failed: --strict-unpriv --allow-priv-isa without *-none --target unexpectedly parsed"
    elif al_truthy(head(c17)):
        return "cli-jobs failed: 61-bit wraparound --jobs 2305843009213693953 unexpectedly parsed"
    elif al_truthy(head(c18)):
        return "cli-jobs failed: huge --jobs unexpectedly parsed"
    elif ((head(c19) is None) or (not al_num_eq(tail(c19).get("jobs"), 8))):
        return "cli-jobs failed: valid --jobs 8 rejected"
    else:
        return None

# Run all Wave-2a freestanding target, dump-root ISA binding, and `--strict-unpriv --allow-priv-isa` regression tests.
def xav_run_fs_irv_tests(rt_a: list[Any], rt_b: list[Any]) -> str | None:
    rt_bp = xav_rt_with_allow_priv_isa(rt_b)
    return al_or(
        xav_fs_test_x64_priv_isa(rt_b, rt_bp),
        lambda: al_or(
            xav_fs_test_a64_priv_isa(rt_b, rt_bp),
            lambda: al_or(xav_fs_test_target_and_root_binding(rt_a, rt_b), lambda: xav_fs_test_cli_guards())
        )
    )

# Run the complete AArch64 MIR verifier self-test suite (positives + negatives + CT SIMD taint + real compiled dumps).
# Returns a result vector `#(ok-p n-neg n-pos logs err-or-summary)` for the parallel self-test pool.
# !caps: (!fs !exec !try)
def xav_run_a64_selftest(comp: str, td: str, rt_a: list[Any], verbose) -> list[Any]:
    rt_b = xav_make_rt_tables_opts(True)
    negs = xav_a64_acr_neg(
        xav_pol_acr_internal(),
        append(
            xav_a64_neg_priv_cases(),
            append(
                xav_a64_neg_frame_cases(),
                append(
                    xav_a64_neg_policy_cases(),
                    append(
                        xav_a64_neg_hardening_cases(),
                        append(
                            xav_a64_neg_round2_cases(),
                            append(
                                xav_a64_neg_b4_cases_a(),
                                append(
                                    xav_a64_neg_b4_cases_b(),
                                    append(
                                        xav_a64_neg_w6_a7_cases_a(),
                                        append(
                                            xav_a64_neg_w6_a7_cases_b(),
                                            append(
                                                xav_a64_neg_w6_a6_cases(),
                                                append(
                                                    xav_a64_neg_w6_b_cases(),
                                                    append(
                                                        xav_a64_neg_w6_catch_cases(),
                                                        append(
                                                            xav_a64_neg_w6_review_cases(),
                                                            append(
                                                                xav_a64_neg_vec_cases(),
                                                                append(
                                                                    xav_a64_neg_w7_fuel_cases(),
                                                                    append(
                                                                        xav_a64_neg_w7_env_cases(),
                                                                        append(
                                                                            xav_a64_neg_w8_cases(),
                                                                            append(
                                                                                xav_a64_neg_w8r2_cases(),
                                                                                append(
                                                                                    xav_a64_neg_w87_cases(),
                                                                                    append(
                                                                                        xav_a64_neg_r85b_cases(),
                                                                                        append(
                                                                                            xav_a64_neg_w93_entry_cases(),
                                                                                            append(
                                                                                                xav_a64_neg_w93_alloc_cases(),
                                                                                                append(
                                                                                                    xav_a64_isr_x9_neg_cases(),
                                                                                                    append(
                                                                                                        xav_a64_neg_frame_link_cases(),
                                                                                                        append(
                                                                                                            xav_a64_neg_tc_link_cases(),
                                                                                                            append(
                                                                                                                xav_a64_neg_r141c_cases(),
                                                                                                                append(
                                                                                                                    xav_a64_neg_vscr_cases(),
                                                                                                                    append(
                                                                                                                        xav_a64_neg_r159_cases(),
                                                                                                                        append(
                                                                                                                            xav_a64_neg_r159_cases_b(),
                                                                                                                            append(
                                                                                                                                xav_a64_neg_r159b_cases(),
                                                                                                                                append(
                                                                                                                                    xav_a64_neg_r159b_cases_b(),
                                                                                                                                    append(
                                                                                                                                        xav_a64_neg_r159c_cases(),
                                                                                                                                        append(
                                                                                                                                            xav_a64_neg_r159c_cases_b(),
                                                                                                                                            append(
                                                                                                                                                xav_a64_neg_r181b_cases(),
                                                                                                                                                append(
                                                                                                                                                    xav_a64_w2_d4a_neg_cases(),
                                                                                                                                                    append(
                                                                                                                                                        xav_a64_neg_r191_staged_cases(),
                                                                                                                                                        append(
                                                                                                                                                            xav_a64_neg_r191_unwritten_cases(),
                                                                                                                                                            append(
                                                                                                                                                                xav_a64_neg_r191b_cd_cases(),
                                                                                                                                                                append(
                                                                                                                                                                    xav_a64_neg_r191c_cases_a(),
                                                                                                                                                                    append(
                                                                                                                                                                        xav_a64_neg_r191c_cases_b(),
                                                                                                                                                                        append(
                                                                                                                                                                            xav_a64_neg_r191d_cases_a(),
                                                                                                                                                                            append(
                                                                                                                                                                                xav_a64_neg_r191d_cases_b(),
                                                                                                                                                                                append(
                                                                                                                                                                                    xav_a64_neg_r191e_cases_a(),
                                                                                                                                                                                    append(
                                                                                                                                                                                        xav_a64_neg_r191e_cases_b(),
                                                                                                                                                                                        append(
                                                                                                                                                                                            xav_a64_neg_r191f_cases_a(),
                                                                                                                                                                                            append(
                                                                                                                                                                                                xav_a64_neg_r191f_cases_b(),
                                                                                                                                                                                                append(
                                                                                                                                                                                                    xav_a64_neg_r191g_cases_a(),
                                                                                                                                                                                                    append(
                                                                                                                                                                                                        xav_a64_neg_r191g_cases_b(),
                                                                                                                                                                                                        append(
                                                                                                                                                                                                            xav_a64_neg_r191h_cases_a(),
                                                                                                                                                                                                            append(
                                                                                                                                                                                                                xav_a64_neg_r191h_cases_b(),
                                                                                                                                                                                                                append(
                                                                                                                                                                                                                    xav_a64_neg_r191h_cases_c(),
                                                                                                                                                                                                                    append(
                                                                                                                                                                                                                        xav_a64_neg_r191i_cases(),
                                                                                                                                                                                                                        append(xav_a64_neg_m8_interproc_cases(), append(xav_a64_neg_r1074_cases(), xav_a64_neg_csp_cases()))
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
    poss = xav_a64_acr_pos(
        xav_pol_acr_public(),
        append(
            xav_a64_pos_cases(),
            append(
                xav_a64_b4_pos_cases(),
                append(
                    xav_a64_w6_pos_cases(),
                    append(
                        xav_a64_w7_fuel_pos_cases(),
                        append(
                            xav_a64_w8_pos_cases(),
                            append(
                                xav_a64_w87_pos_cases(),
                                append(
                                    xav_a64_w93_pos_cases(),
                                    append(
                                        xav_a64_isr_x9_pos_cases(),
                                        append(
                                            xav_a64_frame_link_pos_cases(),
                                            append(
                                                xav_a64_tc_link_pos_cases(),
                                                append(
                                                    xav_a64_r141c_pos_cases(),
                                                    append(
                                                        xav_a64_r159_pos_cases(),
                                                        append(
                                                            xav_a64_r159b_pos_cases(),
                                                            append(
                                                                xav_a64_r159c_pos_cases(),
                                                                append(
                                                                    xav_a64_r181b_pos_cases(),
                                                                    append(
                                                                        xav_a64_w2_d4a_pos_cases(),
                                                                        append(
                                                                            xav_a64_r191_pos_cases(),
                                                                            append(
                                                                                xav_a64_r191d_pos_cases(),
                                                                                append(
                                                                                    xav_a64_r191e_pos_cases(),
                                                                                    append(
                                                                                        xav_a64_r191f_pos_cases(),
                                                                                        append(
                                                                                            xav_a64_r191g_pos_cases(),
                                                                                            append(xav_a64_r191h_pos_cases(), append(xav_a64_pos_r1074_cases(), xav_a64_csp_pos_cases()))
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
    okp, np, errp = xav_a64_run_pos_loop(poss, xav_a64_csp_legacy_tbls(rt_a), xav_a64_csp_legacy_tbls(rt_b), 0)
    if (okp is None):
        return [None, 0, np, None, errp]
    else:
        okn, nn, errn = xav_a64_run_neg_loop(negs, xav_a64_csp_legacy_tbls(rt_a), xav_a64_csp_legacy_tbls(rt_b), 0)
        if (okn is None):
            return [None, nn, np, None, errn]
        else:
            fse = xav_run_fs_irv_tests(rt_a, rt_b)
            if (not (fse is None)):
                return [None, nn, np, None, fse]
            else:
                rc = xav_a64_csp_run_real(comp, td, rt_a)
                if stringp(rc):
                    return [None, nn, np, None, rc]
                else:
                    okct, nct, errct = xav_a64_run_ct_simd_loop(xav_a64_ct_simd_cases(), rt_a, 0)
                    if (okct is None):
                        return [None, nn, np, None, errct]
                    else:
                        okr, rf, ri, logs, errr = xav_a64_run_real_dumps(comp, td, rt_a, rt_b, verbose)
                        if (okr is None):
                            return [None, nn, np, logs, errr]
                        else:
                            return [
                                True,
                                al_wrap((al_wrap((nn + nct)) + rc)),
                                np,
                                logs,
                                ("a64_fns=" + str(rf) + " a64_insts=" + str(ri))
                            ]

