# [Alien pure view (python) | 2 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Leaf-verifier negative AIR fixtures, each `(name . air-module-form)`.
# local
def xav_air_neg_leaf_cases() -> list[Any]:
    return [
        cons(
            "air-neg-leaf-noguard-only",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("ret"), sym("x")]]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-no-tc-only",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("no-tc")],
                    [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("ret"), sym("x")]]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-bail-str",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("trap"), "leaf_bail"]]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-bail-sym",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("leaf_bail"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("block"), sym("entry"), [[sym("leaf_bail"), sym("val")]], [sym("trap"), sym("leaf_bail")]]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-bail-imm-sym",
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
                        [sym("trap"), [sym("sym"), sym("leaf_bail")]]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-bail-imm-kind",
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
                        [sym("trap"), [sym("kind"), sym("leaf_bail")]]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-bail-imm-str",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("trap"), [sym("str"), "leaf_bail"]]]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-bail-cold-branch",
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
                        [sym("="), [sym("w"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                        [sym("="), [sym("c"), sym("b1")], [sym("l.eq"), sym("w"), [sym("i"), 7]]],
                        [sym("br"), sym("c"), sym("bail"), sym("ok")]
                    ],
                    [sym("block"), sym("ok"), None, [sym("ret"), sym("x")]],
                    [sym("block"), sym("bail"), None, [sym("attrs"), sym("cold")], [sym("trap"), "leaf_bail"]]
                ]
            ]
        )
    ]

# Expected rejection reasons for `xav-air-neg-leaf-cases`.
def xav_air_neg_expected_leaf() -> XaiStrPairList:
    return [
        cons("air-neg-leaf-noguard-only", "f: function attr noguard requires a privileged module"),
        cons("air-neg-leaf-no-tc-only", "f: function attr no-tc requires a privileged module"),
        cons("air-neg-leaf-bail-str", "trap kind leaf_bail is reserved for compiler leaf clones"),
        cons("air-neg-leaf-bail-sym", "trap kind leaf_bail is reserved for compiler leaf clones"),
        cons("air-neg-leaf-bail-imm-sym", "trap kind leaf_bail is reserved for compiler leaf clones"),
        cons("air-neg-leaf-bail-imm-kind", "trap kind leaf_bail is reserved for compiler leaf clones"),
        cons("air-neg-leaf-bail-imm-str", "trap kind leaf_bail is reserved for compiler leaf clones"),
        cons("air-neg-leaf-bail-cold-branch", "trap kind leaf_bail is reserved for compiler leaf clones")
    ]

