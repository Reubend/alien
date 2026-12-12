// [Alien pure view (rust) | 2 fns, 0 structs | 0 effectful]

/// Leaf-verifier negative AIR fixtures, each `(name . air-module-form)`.
// local
fn xav_air_neg_leaf_cases() -> Vec<Val> {
    vec![
        cons(
            "air-neg-leaf-noguard-only",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![sym("block"), sym("entry"), vec![vec![sym("x"), sym("val")]], vec![sym("ret"), sym("x")]]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-no-tc-only",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("no-tc")],
                    vec![sym("block"), sym("entry"), vec![vec![sym("x"), sym("val")]], vec![sym("ret"), sym("x")]]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-bail-str",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("block"), sym("entry"), vec![vec![sym("x"), sym("val")]], vec![sym("trap"), "leaf_bail"]]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-bail-sym",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("leaf_bail"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("leaf_bail"), sym("val")]],
                        vec![sym("trap"), sym("leaf_bail")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-bail-imm-sym",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("x"), sym("val")]],
                        vec![sym("trap"), vec![sym("sym"), sym("leaf_bail")]]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-bail-imm-kind",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("x"), sym("val")]],
                        vec![sym("trap"), vec![sym("kind"), sym("leaf_bail")]]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-bail-imm-str",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("x"), sym("val")]],
                        vec![sym("trap"), vec![sym("str"), "leaf_bail"]]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-leaf-bail-cold-branch",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("x"), sym("val")]],
                        vec![sym("="), vec![sym("w"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![sym("="), vec![sym("c"), sym("b1")], vec![sym("l.eq"), sym("w"), vec![sym("i"), 7]]],
                        vec![sym("br"), sym("c"), sym("bail"), sym("ok")]
                    ],
                    vec![sym("block"), sym("ok"), None, vec![sym("ret"), sym("x")]],
                    vec![
                        sym("block"),
                        sym("bail"),
                        None,
                        vec![sym("attrs"), sym("cold")],
                        vec![sym("trap"), "leaf_bail"]
                    ]
                ]
            ]
        )
    ]
}

/// Expected rejection reasons for `xav-air-neg-leaf-cases`.
pub fn xav_air_neg_expected_leaf() -> XaiStrPairList {
    vec![
        cons("air-neg-leaf-noguard-only", "f: function attr noguard requires a privileged module"),
        cons("air-neg-leaf-no-tc-only", "f: function attr no-tc requires a privileged module"),
        cons("air-neg-leaf-bail-str", "trap kind leaf_bail is reserved for compiler leaf clones"),
        cons("air-neg-leaf-bail-sym", "trap kind leaf_bail is reserved for compiler leaf clones"),
        cons("air-neg-leaf-bail-imm-sym", "trap kind leaf_bail is reserved for compiler leaf clones"),
        cons("air-neg-leaf-bail-imm-kind", "trap kind leaf_bail is reserved for compiler leaf clones"),
        cons("air-neg-leaf-bail-imm-str", "trap kind leaf_bail is reserved for compiler leaf clones"),
        cons("air-neg-leaf-bail-cold-branch", "trap kind leaf_bail is reserved for compiler leaf clones")
    ]
}

