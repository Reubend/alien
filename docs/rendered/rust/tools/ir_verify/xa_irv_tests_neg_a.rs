// [Alien pure view (rust) | 43 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }

/// Helper for AIR negative MIR cases carrying explicit 6th-element jump-table target metadata.
// macro
pub fn xav_amir_neg_jtbl(name: Val, fn_lbl: Val, meta_ngc: Val, noguard: Val, jtbls: Val, insts: Val) -> Val {
    vec![sym("cons"), name, vec![sym("list"), vec![sym("quote"), sym("xa-air-mir-dump")], "neg", None, None, vec![sym("list"), vec![sym("list"), fn_lbl, meta_ngc, 80, noguard, vec![sym("list"), unquote_splicing(insts)], jtbls]]]]
}

/// Helper for AIR negative MIR cases assembled from instruction segments (lists of instructions, such as
/// xav-amir-catch-enter-seq), concatenated in order into one function like xav-amir-neg.
// macro
pub fn xav_amir_neg_segs(name: Val, fn_lbl: Val, meta_ngc: Val, noguard: Val, segs: Val) -> Val {
    vec![sym("cons"), name, vec![sym("list"), vec![sym("quote"), sym("xa-air-mir-dump")], "neg", None, None, vec![sym("list"), vec![sym("list"), fn_lbl, meta_ngc, 80, noguard, vec![sym("xav-amir-cat-segs"), vec![sym("list"), unquote_splicing(segs)], None]]]]]
}

/// Concatenate the instruction lists `segs` in order (onto the reversed prefix `acc`).
pub fn xav_amir_cat_segs(segs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if segs.is_none() {
        reverse(acc)
    } else {
        xav_amir_cat_segs(tail(segs), xav_rev_append(head(segs), acc))
    }
}

/// The compiled h.catch.enter sequence through rax/rcx/rdx: test gs:[208], take `ctop + 32` on a non-empty chain
/// (depth-checked against gs:[0] + 63392) or gs:[0] + 8704 on an empty one, fill the record with the handler local
/// label `h` and install it; `l1` and `l2` name its two internal local labels.
pub fn xav_amir_catch_enter_seq(h: Val, l1: Val, l2: Val) -> Vec<Val> {
    vec![
        vec![70, 1, 208],
        vec![10, 1, 0],
        vec![5, "e", l1],
        vec![14, 2, 1, 32],
        vec![70, 0, 0],
        vec![11, 0, 63392],
        vec![22, 2, 0],
        vec![5, "ae", "rt_err_catch_depth"],
        vec![7, l2],
        vec![0, l1],
        vec![70, 2, 0],
        vec![11, 2, 8704],
        vec![0, l2],
        vec![3, 2, 0, 1],
        vec![3, 2, 8, 5],
        vec![3, 2, 16, 4],
        vec![15, 0, h],
        vec![3, 2, 24, 0],
        vec![71, 208, 2]
    ]
}

/// The compiled h.catch.exit sequence: gs:[208] := the innermost record's prev link.
pub fn xav_amir_catch_exit_seq() -> Vec<Val> {
    vec![vec![70, 11, 208], vec![2, 11, 11, 0], vec![71, 208, 11]]
}

/// The compiled multi-value h.catch-ret unwind tail delivering `k` values (xav-amir-catch-ret-tail-p).
pub fn xav_amir_catch_ret_tail_seq(k: Val) -> Vec<Val> {
    vec![
        vec![4, 11, k],
        vec![71, 216, 11],
        vec![2, 10, 9, 16],
        vec![71, 224, 10],
        vec![2, 10, 9, 0],
        vec![71, 208, 10],
        vec![2, 5, 9, 8],
        vec![2, 4, 9, 16],
        vec![2, 11, 9, 24],
        vec![1, 0, 7],
        vec![60, 11]
    ]
}

/// The compiled multi-value h.catch-ret arena-unwind block (xav-amir-catch-arena-unwind-p).
pub fn xav_amir_catch_arena_seq() -> Vec<Val> {
    vec![
        vec![18, 7],
        vec![18, 2],
        vec![18, 1],
        vec![18, 8],
        vec![18, 9],
        vec![1, 10, 4],
        vec![31, 4, -16],
        vec![18, 10],
        vec![12, 4, 8],
        vec![2, 7, 9, 8],
        vec![1, 6, 9],
        vec![9, "rt_arena_unwind_to"],
        vec![11, 4, 8],
        vec![19, 10],
        vec![1, 4, 10],
        vec![19, 9],
        vec![19, 8],
        vec![19, 1],
        vec![19, 2],
        vec![19, 7]
    ]
}

/// Negative suite group 01, suite entries 1-13 (section A: AIR-H/AIR-L CFG, SSA dominance and Rule P1 fault injections), in original order.
// local
fn xav_air_neg_group_01() -> Vec<Val> {
    vec![
        cons(
            "air-neg-missing-term",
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
                        vec![sym("="), vec![sym("v0"), sym("i64")], vec![sym("l.val.bits"), sym("x")]]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-mid-block-term",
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
                        vec![sym("ret"), sym("x")],
                        vec![sym("="), vec![sym("v0"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-bad-jump-target",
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
                        vec![sym("jump"), sym("nonexistent_blk")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-bad-br-target",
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
                        vec![sym("="), vec![sym("c"), sym("b1")], vec![sym("l.eq"), vec![sym("i"), 1], vec![sym("i"), 1]]],
                        vec![sym("br"), sym("c"), sym("ok_blk"), sym("missing_else")]
                    ],
                    vec![sym("block"), sym("ok_blk"), None, vec![sym("ret"), sym("x")]]
                ]
            ]
        ),
        cons(
            "air-neg-bad-block-arity",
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
                        vec![sym("jump"), sym("join"), sym("x"), sym("x")]
                    ],
                    vec![sym("block"), sym("join"), vec![vec![sym("y"), sym("val")]], vec![sym("ret"), sym("y")]]
                ]
            ]
        ),
        cons(
            "air-neg-dup-ssa-def",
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
                        vec![sym("="), vec![sym("v0"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![sym("="), vec![sym("v0"), sym("i64")], vec![sym("l.add"), sym("v0"), vec![sym("i"), 1]]],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-undef-ssa-use",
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
                        vec![sym("="), vec![sym("v0"), sym("i64")], vec![sym("l.add"), sym("ghost_var"), vec![sym("i"), 1]]],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-non-dom-use",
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
                        vec![sym("="), vec![sym("c"), sym("b1")], vec![sym("l.eq"), vec![sym("i"), 1], vec![sym("i"), 1]]],
                        vec![sym("br"), sym("c"), sym("left"), sym("right")]
                    ],
                    vec![
                        sym("block"),
                        sym("left"),
                        None,
                        vec![sym("="), vec![sym("lv"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![sym("jump"), sym("merge")]
                    ],
                    vec![sym("block"), sym("right"), None, vec![sym("jump"), sym("merge")]],
                    vec![
                        sym("block"),
                        sym("merge"),
                        None,
                        vec![sym("="), vec![sym("bad"), sym("i64")], vec![sym("l.add"), sym("lv"), vec![sym("i"), 1]]],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-p1-ptr-across-safepoint",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-p1-untagged-alloc",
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
                        vec![
                            sym("="),
                            vec![sym("p"), sym("ptr")],
                            vec![sym("l.alloc"), vec![sym("i"), 24], vec![sym("i"), 0]]
                        ],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-p1-ptr-passed-to-call",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_print")], sym("p")]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-p1-ptr-tailcall",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("tailcall.rt"), vec![sym("sym"), sym("rt_b_print")], sym("p")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-p1-lying-callee-attrs",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("g"),
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("x"), sym("val")]],
                        vec![sym("="), vec![sym("c"), sym("val")], vec![sym("h.cons"), sym("x"), sym("x")]],
                        vec![sym("ret"), sym("c")]
                    ]
                ],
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("="), vec![sym("r"), sym("val")], vec![sym("call"), vec![sym("sym"), sym("g")], sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        )
    ]
}

/// Negative suite group 02, suite entries 14-34 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
fn xav_air_neg_group_02() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-fallthrough-eof",
            "xfn_aneg12",
            0,
            true,
            vec![0, "xfn_aneg12"],
            vec![4, 0, 8]
        ),
        xav_amir_neg(
            "air-mir-neg-bad-jmp-target",
            "xfn_aneg13",
            0,
            true,
            vec![0, "xfn_aneg13"],
            vec![7, 9999],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-missing-guard",
            "xfn_aneg14",
            0,
            None,
            vec![0, "xfn_aneg14"],
            vec![4, 0, 8],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-stack-merge",
            "xfn_aneg15",
            0,
            true,
            vec![0, "xfn_aneg15"],
            vec![10, 7, 0],
            vec![5, "e", 1],
            vec![18, 0],
            vec![0, 1],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r1-raw-gc-slot",
            "xfn_aneg16",
            2,
            true,
            vec![0, "xfn_aneg16"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![92, 0, 7],
            vec![93, 0, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r1-raw-root-reg",
            "xfn_aneg17",
            1,
            true,
            vec![0, "xfn_aneg17"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![18, 3],
            vec![12, 4, 64],
            vec![140, "e", 3],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r2-float-in-gc",
            "xfn_aneg18",
            2,
            true,
            vec![0, "xfn_aneg18"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![92, 0, 7],
            vec![96, 5, -24, 0],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r3-dirty-rbx",
            "xfn_aneg19",
            1,
            true,
            vec![0, "xfn_aneg19"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![18, 3],
            vec![12, 4, 64],
            vec![4, 3, 16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r3-write-retaddr",
            "xfn_aneg20",
            1,
            true,
            vec![0, "xfn_aneg20"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![18, 3],
            vec![12, 4, 64],
            vec![4, 0, 0],
            vec![3, 5, 8, 0],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r4-unframed-gc",
            "xfn_aneg21",
            0,
            true,
            vec![0, "xfn_aneg21"],
            vec![12, 4, 8],
            vec![9, "rt_b_cons"],
            vec![11, 4, 8],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r4-nslots-oob",
            "xfn_aneg22",
            40,
            true,
            vec![0, "xfn_aneg22"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 40],
            vec![18, 3],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-launder-shr8-sub8",
            "xfn_aneg23",
            2,
            true,
            vec![0, "xfn_aneg23"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 0, 7, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-launder-nil-imul",
            "xfn_aneg24",
            2,
            true,
            vec![0, "xfn_aneg24"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 7],
            vec![4, 11, 2],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-launder-or-fx-nil",
            "xfn_aneg24b",
            2,
            true,
            vec![0, "xfn_aneg24b"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 8],
            vec![4, 1, 7],
            vec![25, 0, 1],
            vec![4, 11, 1],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-launder-lea-fx-disp",
            "xfn_aneg24c",
            2,
            true,
            vec![0, "xfn_aneg24c"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 8],
            vec![14, 0, 0, 3],
            vec![4, 11, 1],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-clobber-spoof", "xfn_aneg25", 1, true, vec![vec!["xjtbl_0", "xjta_0"]], vec![0, "xfn_aneg25"], vec![18, 5], vec![1, 5, 4], vec![20, 1], vec![18, 3], vec![12, 4, 64], vec![4, 0, 0], vec![15, 11, "xjtbl_0"], vec![44, 11, 11, 0], vec![4, 11, 12345], vec![60, 11], vec![0, "xjta_0"], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg(
            "air-mir-neg-fx-guard-self-fallthrough",
            "xfn_aneg26",
            2,
            true,
            vec![0, "xfn_aneg26"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 7],
            vec![1, 11, 0],
            vec![31, 11, 7],
            vec![28, 11, 11],
            vec![5, "ne", 1],
            vec![0, 1],
            vec![4, 11, 2],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r1-atomic-gc-slot",
            "xfn_aneg27",
            2,
            true,
            vec![0, "xfn_aneg27"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 1],
            vec![72, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-hdr-mask-rbp-launder",
            "xfn_aneg28",
            2,
            true,
            vec![0, "xfn_aneg28"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 0, 5, -1],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-nongc-call-clobbers-r12b",
            "xfn_aneg29",
            2,
            true,
            vec![0, "xfn_aneg29"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![14, 10, 12, 16],
            vec![9, "rt_b_equal"],
            vec![1, 12, 10],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-nongc-call-clobbers-amask",
            "xfn_aneg30",
            2,
            true,
            vec![0, "xfn_aneg30"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 10, 12],
            vec![9, "rt_b_equal"],
            vec![11, 10, 1],
            vec![3, 5, -24, 10],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        )
    ]
}

/// Negative suite group 03, suite entries 35-53 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
fn xav_air_neg_group_03() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-call-clobbered-rcx-gc-slot",
            "xfn_aneg31",
            2,
            true,
            vec![0, "xfn_aneg31"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![9, "rt_b_cons"],
            vec![3, 5, -24, 1],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-lea-neg-r12-rewind",
            "xfn_aneg32",
            2,
            true,
            vec![0, "xfn_aneg32"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![14, 10, 12, -4096],
            vec![14, 12, 10, 8],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r5-8-add-rsp-smash",
            "xfn_aneg33",
            2,
            true,
            vec![0, "xfn_aneg33"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![11, 4, 88],
            vec![20, 999999],
            vec![12, 4, 80],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r5-9-corrupt-gc-ptr",
            "xfn_aneg34",
            2,
            true,
            vec![0, "xfn_aneg34"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 0],
            vec![11, 0, 1],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r5-9-codeptr-gc",
            "xfn_aneg35",
            2,
            true,
            vec![0, "xfn_aneg35"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![15, 0, "xfn_aneg35"],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-h1-epilogue-add-rsp-rbp",
            "xfn_aneg36",
            1,
            true,
            vec![0, "xfn_aneg36"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![18, 3],
            vec![12, 4, 64],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![11, 4, 8],
            vec![18, 0],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-h1-preframe-pop-rbp",
            "xfn_aneg37",
            0,
            true,
            vec![0, "xfn_aneg37"],
            vec![18, 5],
            vec![19, 0],
            vec![18, 0],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-h3-and-ri-tag-forge",
            "xfn_aneg38",
            2,
            true,
            vec![0, "xfn_aneg38"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 7],
            vec![31, 0, 1],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-h3-not-r-tag-forge",
            "xfn_aneg39",
            2,
            true,
            vec![0, "xfn_aneg39"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 8],
            vec![62, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-h3-neg-nil-tag-forge",
            "xfn_aneg40",
            2,
            true,
            vec![0, "xfn_aneg40"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 7],
            vec![61, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-h3-lea-sib-nil-forge",
            "xfn_aneg41",
            2,
            true,
            vec![0, "xfn_aneg41"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 7],
            vec![148, 0, 0, 0, 0, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-rev-m2-xstr-code-lbl",
            "xfn_aneg42",
            2,
            true,
            vec![0, "xfn_aneg42"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![0, "xstr_mir_code"],
            vec![15, 0, "xstr_mir_code"],
            vec![11, 0, 2],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-count-covers-uninit",
            "xfn_aneg43",
            4,
            true,
            vec![0, "xfn_aneg43"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![142, 5, -8, 4],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-count-covers-stale",
            "xfn_aneg44",
            4,
            true,
            vec![0, "xfn_aneg44"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![4, 0, 8],
            vec![3, 5, -40, 0],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![142, 5, -8, 4],
            vec![9, "rt_b_cons"],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-count-below-roots",
            "xfn_aneg45",
            4,
            true,
            vec![0, "xfn_aneg45"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![142, 5, -8, 2],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-live-slot-uncounted",
            "xfn_aneg46",
            4,
            true,
            vec![0, "xfn_aneg46"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![3, 5, -40, 0],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![2, 0, 5, -40],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-read-never-written",
            "xfn_aneg47",
            4,
            true,
            vec![0, "xfn_aneg47"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![2, 0, 5, -40],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-merge-raw-in-scanned-slot",
            "xfn_aneg48",
            4,
            true,
            vec![0, "xfn_aneg48"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![142, 5, -40, 7],
            vec![10, 7, 0],
            vec![5, "e", 1],
            vec![142, 5, -8, 4],
            vec![0, 1],
            vec![4, 0, 1],
            vec![3, 5, -40, 0],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-staged-outside-window",
            "xfn_aneg49",
            4,
            true,
            vec![0, "xfn_aneg49"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![142, 5, -40, 7],
            vec![14, 6, 5, -40],
            vec![4, 7, 1],
            vec![9, "rt_b_list"],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        )
    ]
}

/// Negative suite group 04, suite entries 54-68 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
fn xav_air_neg_group_04() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-gcd-count-above-limit",
            "xfn_aneg50",
            60,
            true,
            vec![0, "xfn_aneg50"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 512],
            vec![142, 5, -8, 55],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-stale-movss-launder",
            "xfn_aneg51",
            4,
            true,
            vec![0, "xfn_aneg51"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![3, 5, -40, 0],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![92, 0, 0],
            vec![115, 5, -40, 0],
            vec![2, 0, 5, -40],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-unaligned-movsd-stale",
            "xfn_aneg52",
            5,
            true,
            vec![0, "xfn_aneg52"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![3, 5, -48, 0],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![92, 0, 0],
            vec![96, 5, -44, 0],
            vec![2, 0, 5, -48],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-partial-gpr-below-window",
            "xfn_aneg53",
            5,
            true,
            vec![0, "xfn_aneg53"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![4, 0, 8],
            vec![3, 5, -40, 0],
            vec![3, 5, -48, 0],
            vec![142, 5, -8, 4],
            vec![4, 1, 12345],
            vec![136, 5, -48, 1],
            vec![142, 5, -8, 5],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![4, 0, 7],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        cons(
            "air-neg-catch-nonhandler",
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
                        vec![sym("h.catch.enter"), vec![sym("blk"), sym("hnd")]],
                        vec![sym("h.catch.exit")],
                        vec![sym("ret"), sym("x")]
                    ],
                    vec![sym("block"), sym("hnd"), vec![vec![sym("y"), sym("val")]], vec![sym("ret"), sym("y")]]
                ]
            ]
        ),
        cons(
            "air-neg-catch-ptr-param",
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
                        vec![sym("h.catch.enter"), vec![sym("blk"), sym("hnd")]],
                        vec![sym("h.catch.exit")],
                        vec![sym("ret"), sym("x")]
                    ],
                    vec![
                        sym("block"),
                        sym("hnd"),
                        vec![vec![sym("p"), sym("ptr")]],
                        vec![sym("attrs"), sym("handler")],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-untag-rbp-launder",
            "xfn_aneg55",
            2,
            true,
            vec![0, "xfn_aneg55"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![14, 11, 5, -1],
            vec![2, 0, 11, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-untag-raw-launder",
            "xfn_aneg56",
            2,
            true,
            vec![0, "xfn_aneg56"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 11, 12345],
            vec![11, 11, -5],
            vec![2, 0, 11, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-untag-fx-launder",
            "xfn_aneg57",
            2,
            true,
            vec![0, "xfn_aneg57"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 11, 16],
            vec![11, 11, -5],
            vec![2, 0, 11, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-untag-rbp-copy",
            "xfn_aneg58",
            2,
            true,
            vec![0, "xfn_aneg58"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 11, 5],
            vec![14, 11, 11, -1],
            vec![2, 0, 11, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-untag-r13-copy",
            "xfn_aneg59",
            2,
            true,
            vec![0, "xfn_aneg59"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 11, 13],
            vec![11, 11, -5],
            vec![2, 0, 11, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-rbp-write-fallthrough",
            "xfn_aneg60",
            3,
            true,
            vec![0, "xfn_aneg60"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![70, 9, 208],
            vec![10, 9, 0],
            vec![5, "e", "rt_unwind_return"],
            vec![2, 5, 9, 8],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-rbp-write-no-catch-prov",
            "xfn_aneg61",
            3,
            true,
            vec![0, "xfn_aneg61"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![4, 9, 0],
            vec![4, 11, 2],
            vec![71, 216, 11],
            vec![2, 10, 9, 16],
            vec![71, 224, 10],
            vec![2, 10, 9, 0],
            vec![71, 208, 10],
            vec![2, 5, 9, 8],
            vec![2, 4, 9, 16],
            vec![2, 11, 9, 24],
            vec![1, 0, 7],
            vec![60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-rbp-write-r9-clobbered",
            "xfn_aneg62",
            3,
            true,
            vec![0, "xfn_aneg62"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![70, 9, 208],
            vec![10, 9, 0],
            vec![5, "e", "rt_unwind_return"],
            vec![4, 9, 123],
            vec![4, 11, 2],
            vec![71, 216, 11],
            vec![2, 10, 9, 16],
            vec![71, 224, 10],
            vec![2, 10, 9, 0],
            vec![71, 208, 10],
            vec![2, 5, 9, 8],
            vec![2, 4, 9, 16],
            vec![2, 11, 9, 24],
            vec![1, 0, 7],
            vec![60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-rbp-write-bad-merge",
            "xfn_aneg63",
            3,
            true,
            vec![0, "xfn_aneg63"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![10, 7, 0],
            vec![5, "e", ".Ln22_bad"],
            vec![70, 9, 208],
            vec![10, 9, 0],
            vec![5, "e", "rt_unwind_return"],
            vec![7, ".Ln22_join"],
            vec![0, ".Ln22_bad"],
            vec![4, 9, 0],
            vec![0, ".Ln22_join"],
            vec![4, 11, 2],
            vec![71, 216, 11],
            vec![2, 10, 9, 16],
            vec![71, 224, 10],
            vec![2, 10, 9, 0],
            vec![71, 208, 10],
            vec![2, 5, 9, 8],
            vec![2, 4, 9, 16],
            vec![2, 11, 9, 24],
            vec![1, 0, 7],
            vec![60, 11]
        )
    ]
}

/// Negative suite group 05, suite entries 69-80 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
fn xav_air_neg_group_05() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-n22-tail-missing-jmp",
            "xfn_aneg64",
            3,
            true,
            vec![0, "xfn_aneg64"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![70, 9, 208],
            vec![10, 9, 0],
            vec![5, "e", "rt_unwind_return"],
            vec![4, 11, 2],
            vec![71, 216, 11],
            vec![2, 10, 9, 16],
            vec![71, 224, 10],
            vec![2, 10, 9, 0],
            vec![71, 208, 10],
            vec![2, 5, 9, 8],
            vec![2, 4, 9, 16],
            vec![2, 11, 9, 24],
            vec![1, 0, 7],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-arena-and-rsp-no-prov",
            "xfn_aneg65",
            3,
            true,
            vec![0, "xfn_aneg65"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![4, 9, 0],
            vec![18, 7],
            vec![18, 2],
            vec![18, 1],
            vec![18, 8],
            vec![18, 9],
            vec![1, 10, 4],
            vec![31, 4, -16],
            vec![18, 10],
            vec![12, 4, 8],
            vec![2, 7, 9, 8],
            vec![1, 6, 9],
            vec![9, "rt_arena_unwind_to"],
            vec![11, 4, 8],
            vec![19, 10],
            vec![1, 4, 10],
            vec![19, 9],
            vec![19, 8],
            vec![19, 1],
            vec![19, 2],
            vec![19, 7],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-arena-wrong-callee",
            "xfn_aneg66",
            3,
            true,
            vec![0, "xfn_aneg66"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![70, 9, 208],
            vec![10, 9, 0],
            vec![5, "e", "rt_unwind_return"],
            vec![18, 7],
            vec![18, 2],
            vec![18, 1],
            vec![18, 8],
            vec![18, 9],
            vec![1, 10, 4],
            vec![31, 4, -16],
            vec![18, 10],
            vec![12, 4, 8],
            vec![2, 7, 9, 8],
            vec![1, 6, 9],
            vec![9, "rt_b_cons"],
            vec![11, 4, 8],
            vec![19, 10],
            vec![1, 4, 10],
            vec![19, 9],
            vec![19, 8],
            vec![19, 1],
            vec![19, 2],
            vec![19, 7],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-mv-recv-unguarded-rdx",
            "xfn_aneg67",
            3,
            true,
            vec![0, "xfn_aneg67"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![70, 1, 208],
            vec![10, 1, 0],
            vec![5, "e", ".Lc58"],
            vec![14, 2, 1, 32],
            vec![70, 0, 0],
            vec![11, 0, 63392],
            vec![22, 2, 0],
            vec![5, "ae", "rt_err_catch_depth"],
            vec![7, ".Ld58"],
            vec![0, ".Lc58"],
            vec![70, 2, 0],
            vec![11, 2, 8704],
            vec![0, ".Ld58"],
            vec![3, 2, 0, 1],
            vec![3, 2, 8, 5],
            vec![3, 2, 16, 4],
            vec![15, 0, ".Lh58"],
            vec![3, 2, 24, 0],
            vec![71, 208, 2],
            vec![9, "rt_b_cons"],
            vec![70, 11, 208],
            vec![2, 11, 11, 0],
            vec![71, 208, 11],
            vec![7, ".Lend58"],
            vec![0, ".Lh58"],
            vec![1, 3, 2],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![0, ".Lend58"],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-n22-mv-cmov-raw-launder",
            "xfn_aneg68",
            3,
            true,
            vec![0, "xfn_aneg68"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![70, 1, 208],
            vec![10, 1, 0],
            vec![5, "e", ".Lc59"],
            vec![14, 2, 1, 32],
            vec![70, 0, 0],
            vec![11, 0, 63392],
            vec![22, 2, 0],
            vec![5, "ae", "rt_err_catch_depth"],
            vec![7, ".Ld59"],
            vec![0, ".Lc59"],
            vec![70, 2, 0],
            vec![11, 2, 8704],
            vec![0, ".Ld59"],
            vec![3, 2, 0, 1],
            vec![3, 2, 8, 5],
            vec![3, 2, 16, 4],
            vec![15, 0, ".Lh59"],
            vec![3, 2, 24, 0],
            vec![71, 208, 2],
            vec![9, "rt_b_cons"],
            vec![70, 11, 208],
            vec![2, 11, 11, 0],
            vec![71, 208, 11],
            vec![7, ".Lend59"],
            vec![0, ".Lh59"],
            vec![70, 11, 224],
            vec![22, 11, 4],
            vec![5, "ne", ".Lend59"],
            vec![70, 11, 216],
            vec![4, 2, 1],
            vec![4, 0, 7],
            vec![10, 11, 1],
            vec![76, "le", 2, 0],
            vec![1, 3, 2],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![0, ".Lend59"],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-own-arm-raw", "xfn_aneg69", 2, true, vec![vec!["xjtbl_3", "xjtd_1", "xjta_2"], vec!["xjtbl_6", "xjtd_4", "xjta_5"]], vec![0, "xfn_aneg69"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 0, 0], vec![15, 11, "xjtbl_3"], vec![44, 11, 11, 0], vec![60, 11], vec![0, "xjtd_1"], vec![7, ".Lj69"], vec![0, "xjta_2"], vec![7, ".Lj69"], vec![0, ".Lj69"], vec![4, 0, 13], vec![4, 1, 0], vec![15, 11, "xjtbl_6"], vec![44, 11, 11, 1], vec![60, 11], vec![0, "xjtd_4"], vec![7, ".Le69"], vec![0, "xjta_5"], vec![3, 5, -24, 0], vec![9, "rt_b_cons"], vec![7, ".Le69"], vec![0, ".Le69"], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-alias-raw", "xfn_aneg70", 2, true, vec![vec!["xjtbl_4", "xjtd_2", "xjta_3", "xjta_b_1"]], vec![0, "xfn_aneg70"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 0, 0], vec![15, 11, "xjtbl_4"], vec![44, 11, 11, 0], vec![4, 0, 13], vec![60, 11], vec![0, "xjtd_2"], vec![7, ".Le70"], vec![0, "xjta_3"], vec![7, ".Le70"], vec![0, "xjta_b_1"], vec![3, 5, -24, 0], vec![9, "rt_b_cons"], vec![7, ".Le70"], vec![0, ".Le70"], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        cons(
            "air-mir-neg-cond-tail-framed",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec!["xfn_actgt71", 0, 80, true, vec![vec![0, "xfn_actgt71"], vec![4, 0, 8], vec![21]]],
                    vec![
                        "xfn_aneg71",
                        3,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_aneg71"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 3],
                            vec![18, 3],
                            vec![18, 14],
                            vec![18, 15],
                            vec![13, 7, 7],
                            vec![5, "e", "xfn_actgt71"],
                            vec![2, 15, 5, -32],
                            vec![2, 14, 5, -24],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-neg-cond-tail-rbp-saved",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec!["xfn_actgt72", 0, 80, true, vec![vec![0, "xfn_actgt72"], vec![4, 0, 8], vec![21]]],
                    vec![
                        "xfn_aneg72",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_aneg72"],
                            vec![18, 5],
                            vec![13, 7, 7],
                            vec![5, "e", "xfn_actgt72"],
                            vec![19, 5],
                            vec![4, 0, 8],
                            vec![21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-neg-cond-tail-dirty-rbx",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec!["xfn_actgt73", 0, 80, true, vec![vec![0, "xfn_actgt73"], vec![4, 0, 8], vec![21]]],
                    vec![
                        "xfn_aneg73",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_aneg73"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![18, 3],
                            vec![12, 4, 64],
                            vec![4, 3, 16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![13, 7, 7],
                            vec![5, "e", "xfn_actgt73"],
                            vec![4, 0, 8],
                            vec![21]
                        ]
                    ]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-cond-tail-not-entry",
            "xfn_aneg74",
            0,
            true,
            vec![0, "xfn_aneg74"],
            vec![13, 7, 7],
            vec![5, "e", "xfn_nowhere74"],
            vec![4, 0, 8],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-funcall-mv-unclamped-rdx",
            "xfn_aneg75",
            4,
            true,
            vec![0, "xfn_aneg75"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 4],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![20, 7],
            vec![4, 7, 1],
            vec![14, 6, 5, -40],
            vec![9, "rt_b_funcall"],
            vec![3, 5, -40, 2],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        )
    ]
}

/// Negative suite group 06, suite entries 81-97 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
fn xav_air_neg_group_06() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-r203-rbp0-launder",
            "xfn_aneg76",
            2,
            true,
            vec![0, "xfn_aneg76"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 11, 5, 0],
            vec![14, 11, 11, -1],
            vec![2, 0, 11, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-tls16-launder",
            "xfn_aneg77",
            2,
            true,
            vec![0, "xfn_aneg77"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![70, 11, 16],
            vec![14, 11, 11, -1],
            vec![2, 0, 11, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-uninit-launder",
            "xfn_aneg78",
            2,
            true,
            vec![0, "xfn_aneg78"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 11, 5, -40],
            vec![14, 11, 11, -1],
            vec![2, 0, 11, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-hdr-word-launder",
            "xfn_aneg79",
            2,
            true,
            vec![0, "xfn_aneg79"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 0, 7, -5],
            vec![14, 11, 0, -1],
            vec![2, 0, 11, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-retaddr-gc-slot",
            "xfn_aneg80",
            2,
            true,
            vec![0, "xfn_aneg80"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 0, 5, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-sib-frame-retaddr",
            "xfn_aneg81",
            2,
            true,
            vec![0, "xfn_aneg81"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 1, 1],
            vec![44, 0, 5, 1],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-hdr-gc-slot",
            "xfn_aneg82",
            2,
            true,
            vec![0, "xfn_aneg82"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 0, 7, -5],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-pop-uninit",
            "xfn_aneg83",
            2,
            true,
            vec![0, "xfn_aneg83"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![19, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-shape-bigint-opcode",
            "xfn_aneg84",
            0,
            true,
            vec![0, "xfn_aneg84"],
            vec![99999999999999999999999999999999i128, 1],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-shape-bigint-meta-ngc",
            "xfn_aneg85",
            99999999999999999999999999999999i128,
            true,
            vec![0, "xfn_aneg85"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 7, 8],
            vec![4, 6, 7],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-jtbl-nometa-unnumbered-arm",
            "xfn_aneg86",
            2,
            true,
            vec![0, "xfn_aneg86"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 13],
            vec![15, 11, "xjtbl_3"],
            vec![44, 11, 11, 0],
            vec![60, 11],
            vec![0, "xjta_2"],
            vec![7, ".Le86"],
            vec![0, "xjta_5"],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![7, ".Le86"],
            vec![0, ".Le86"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-jtbl-nometa-cross-table",
            "xfn_aneg87",
            2,
            true,
            vec![0, "xfn_aneg87"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 13],
            vec![15, 11, "xjtbl_3"],
            vec![44, 11, 11, 0],
            vec![60, 11],
            vec![0, "xjta_2"],
            vec![7, ".Lj87"],
            vec![0, ".Lj87"],
            vec![4, 0, 8],
            vec![15, 11, "xjtbl_6"],
            vec![44, 11, 11, 0],
            vec![60, 11],
            vec![0, "xjta_5"],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![7, ".Le87"],
            vec![0, ".Le87"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-meta-unaccounted-arm", "xfn_aneg88", 2, true, vec![vec!["xjtbl_3", "xjta_2"]], vec![0, "xfn_aneg88"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 0, 13], vec![15, 11, "xjtbl_3"], vec![44, 11, 11, 0], vec![60, 11], vec![0, "xjta_2"], vec![7, ".Le88"], vec![0, "xjta_5"], vec![3, 5, -24, 0], vec![9, "rt_b_cons"], vec![7, ".Le88"], vec![0, ".Le88"], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-meta-missing-table", "xfn_aneg89", 2, true, None, vec![0, "xfn_aneg89"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 0, 8], vec![15, 11, "xjtbl_3"], vec![44, 11, 11, 0], vec![60, 11], vec![0, "xjta_2"], vec![7, ".Le89"], vec![0, ".Le89"], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-meta-unreached-table", "xfn_aneg90", 2, true, vec![vec!["xjtbl_3", "xjta_2"], vec!["xjtbl_99", "xjta_5"]], vec![0, "xfn_aneg90"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 0, 13], vec![15, 11, "xjtbl_3"], vec![44, 11, 11, 0], vec![60, 11], vec![0, "xjta_2"], vec![7, ".Le90"], vec![0, "xjta_5"], vec![3, 5, -24, 0], vec![9, "rt_b_cons"], vec![7, ".Le90"], vec![0, ".Le90"], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg_jtbl("air-mir-neg-jtbl-meta-unknown-target", "xfn_aneg91", 2, true, vec![vec!["xjtbl_3", "xjta_2", "xjta_999"]], vec![0, "xfn_aneg91"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 0, 8], vec![15, 11, "xjtbl_3"], vec![44, 11, 11, 0], vec![60, 11], vec![0, "xjta_2"], vec![7, ".Le91"], vec![0, ".Le91"], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg(
            "air-mir-neg-imul-mov-imm-param",
            "xfn_aneg92",
            2,
            true,
            vec![0, "xfn_aneg92"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 1, 3],
            vec![37, 7, 1],
            vec![3, 5, -24, 7],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        )
    ]
}

/// Negative suite group 07, suite entries 98-116 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
fn xav_air_neg_group_07() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-imul-mov-imm-any",
            "xfn_aneg93b",
            2,
            true,
            vec![0, "xfn_aneg93b"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 7, 6, 0],
            vec![4, 1, 3],
            vec![37, 7, 1],
            vec![3, 5, -24, 7],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-imul-mov-imm-bigint-odd",
            "xfn_aneg93",
            2,
            true,
            vec![0, "xfn_aneg93"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 1, 4611686018427387905],
            vec![37, 7, 1],
            vec![3, 5, -24, 7],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-tc-unaligned-233",
            "xfn_aneg94",
            2,
            true,
            vec![0, "xfn_aneg94"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![70, 0, 233],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-tc-unaligned-260-launder",
            "xfn_aneg95",
            2,
            true,
            vec![0, "xfn_aneg95"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![70, 11, 260],
            vec![14, 11, 11, -1],
            vec![2, 0, 11, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-unframed-rsp-overlap-launder",
            "xfn_aneg96",
            2,
            true,
            vec![0, "xfn_aneg96"],
            vec![18, 0],
            vec![2, 11, 4, 1],
            vec![14, 11, 11, -1],
            vec![2, 0, 11, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![19, 1],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-unframed-rsp-overlap-direct",
            "xfn_aneg97",
            2,
            true,
            vec![0, "xfn_aneg97"],
            vec![18, 0],
            vec![2, 0, 4, 1],
            vec![19, 1],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-copy-retaddr",
            "xfn_aneg98",
            2,
            true,
            vec![0, "xfn_aneg98"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 5],
            vec![2, 0, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-lea-retaddr",
            "xfn_aneg99",
            2,
            true,
            vec![0, "xfn_aneg99"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![14, 0, 5, 8],
            vec![2, 0, 0, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-add-retaddr",
            "xfn_aneg100",
            2,
            true,
            vec![0, "xfn_aneg100"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 5],
            vec![11, 0, 8],
            vec![2, 0, 0, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-sub-retaddr",
            "xfn_aneg101",
            2,
            true,
            vec![0, "xfn_aneg101"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 5],
            vec![12, 0, -8],
            vec![2, 0, 0, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-unframed-rsp-copy",
            "xfn_aneg102",
            2,
            true,
            vec![0, "xfn_aneg102"],
            vec![1, 0, 4],
            vec![2, 0, 0, 0],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-copy-launder",
            "xfn_aneg103",
            2,
            true,
            vec![0, "xfn_aneg103"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 11, 5],
            vec![2, 11, 11, 8],
            vec![14, 11, 11, -1],
            vec![2, 0, 11, 0],
            vec![35, 0, 8],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rsp-copy-across-frame",
            "xfn_aneg104",
            2,
            true,
            vec![0, "xfn_aneg104"],
            vec![1, 0, 4],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 0, 0, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-chain-saved-rbp",
            "xfn_aneg105",
            2,
            true,
            vec![0, "xfn_aneg105"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 5],
            vec![1, 1, 0],
            vec![2, 0, 1, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-cmov-copy",
            "xfn_aneg106",
            2,
            true,
            vec![0, "xfn_aneg106"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![13, 7, 7],
            vec![76, "e", 0, 5],
            vec![2, 0, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-add-rr",
            "xfn_aneg107",
            2,
            true,
            vec![0, "xfn_aneg107"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 5],
            vec![23, 0, 7],
            vec![2, 0, 0, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-and-raw",
            "xfn_aneg108",
            2,
            true,
            vec![0, "xfn_aneg108"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 5],
            vec![31, 0, -8],
            vec![2, 0, 0, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-rbp-lea-sib",
            "xfn_aneg109",
            2,
            true,
            vec![0, "xfn_aneg109"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![148, 0, 5, 7, 3, 0],
            vec![2, 0, 0, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r203-unframed-rsp-unaligned",
            "xfn_aneg110",
            2,
            true,
            vec![0, "xfn_aneg110"],
            vec![18, 0],
            vec![18, 0],
            vec![2, 0, 4, 1],
            vec![19, 1],
            vec![19, 1],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        )
    ]
}

/// Negative suite group 08, suite entries 117-134 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
fn xav_air_neg_group_08() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-deep-movsd-reload",
            "xfn_aneg112",
            2,
            true,
            vec![0, "xfn_aneg112"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 512],
            vec![4, 0, 8],
            vec![3, 5, -424, 0],
            vec![92, 0, 0],
            vec![96, 5, -424, 0],
            vec![2, 0, 5, -424],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-deep-partial-reload",
            "xfn_aneg113",
            2,
            true,
            vec![0, "xfn_aneg113"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 512],
            vec![4, 0, 8],
            vec![3, 5, -424, 0],
            vec![4, 1, 12345],
            vec![136, 5, -424, 1],
            vec![2, 0, 5, -424],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-misaligned-load-launder",
            "xfn_aneg114",
            2,
            true,
            vec![0, "xfn_aneg114"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 1, 12345],
            vec![3, 5, -56, 1],
            vec![3, 5, -64, 1],
            vec![2, 0, 5, -60],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-xchg-dest-launder",
            "xfn_aneg115",
            2,
            true,
            vec![0, "xfn_aneg115"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 1, 12345],
            vec![3, 5, -56, 1],
            vec![4, 2, 8],
            vec![73, 5, -56, 2],
            vec![3, 5, -24, 2],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-xadd-dest-launder",
            "xfn_aneg116",
            2,
            true,
            vec![0, "xfn_aneg116"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 1, 12345],
            vec![3, 5, -56, 1],
            vec![4, 2, 8],
            vec![72, 5, -56, 2],
            vec![3, 5, -24, 2],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-cmpxchg-dest-launder",
            "xfn_aneg117",
            2,
            true,
            vec![0, "xfn_aneg117"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 1, 12345],
            vec![3, 5, -56, 1],
            vec![4, 0, 8],
            vec![4, 2, 16],
            vec![74, 5, -56, 2],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-xchg-read-never-written",
            "xfn_aneg118",
            4,
            true,
            vec![0, "xfn_aneg118"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![4, 1, 8],
            vec![73, 5, -40, 1],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-xchg-read-partial-uninit",
            "xfn_aneg119",
            4,
            true,
            vec![0, "xfn_aneg119"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![4, 1, 12345],
            vec![136, 5, -40, 1],
            vec![4, 1, 8],
            vec![73, 5, -40, 1],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-count-word-launder",
            "xfn_aneg120",
            2,
            true,
            vec![0, "xfn_aneg120"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 2, 5, -8],
            vec![3, 5, -24, 2],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-uninit-gc-load-launder",
            "xfn_aneg121",
            3,
            true,
            vec![0, "xfn_aneg121"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 2, 5, -32],
            vec![4, 0, 7],
            vec![3, 5, -32, 0],
            vec![3, 5, -24, 2],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-uninit-gc-xchg-launder",
            "xfn_aneg122",
            3,
            true,
            vec![0, "xfn_aneg122"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 1, 8],
            vec![73, 5, -32, 1],
            vec![4, 0, 7],
            vec![3, 5, -32, 0],
            vec![3, 5, -24, 1],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-unframed-saved-rbp-launder",
            "xfn_aneg126",
            2,
            true,
            vec![0, "xfn_aneg126"],
            vec![18, 5],
            vec![2, 10, 4, 0],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![3, 5, -24, 10],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-unframed-stack-launder",
            "xfn_aneg127",
            2,
            true,
            vec![0, "xfn_aneg127"],
            vec![12, 4, 16],
            vec![4, 1, 12345],
            vec![3, 4, 0, 1],
            vec![2, 10, 4, 0],
            vec![11, 4, 16],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![3, 5, -24, 10],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-unframed-push-pop-raw",
            "xfn_aneg128",
            2,
            true,
            vec![0, "xfn_aneg128"],
            vec![4, 1, 12345],
            vec![18, 1],
            vec![19, 2],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![3, 5, -24, 2],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-pop-uninit",
            "xfn_aneg129",
            4,
            true,
            vec![0, "xfn_aneg129"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 8],
            vec![19, 2],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-gcd-lea-rsp-outside-window",
            "xfn_aneg130",
            4,
            true,
            vec![0, "xfn_aneg130"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 3],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 16],
            vec![4, 0, 7],
            vec![3, 5, -40, 0],
            vec![14, 7, 4, 8],
            vec![2, 15, 5, -32],
            vec![2, 14, 5, -24],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-xgetbv-launder",
            "xfn_aneg131",
            2,
            true,
            vec![0, "xfn_aneg131"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![104],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-cpuid-launder",
            "xfn_aneg132",
            2,
            true,
            vec![0, "xfn_aneg132"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 0],
            vec![103],
            vec![3, 5, -24, 2],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        )
    ]
}

/// Negative suite group 09, suite entries 135-152 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
fn xav_air_neg_group_09() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-rdtsc-launder",
            "xfn_aneg133",
            2,
            true,
            vec![0, "xfn_aneg133"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![68],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-pop-rbp-launder",
            "xfn_aneg134",
            2,
            true,
            vec![0, "xfn_aneg134"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![1, 4, 5],
            vec![19, 5],
            vec![1, 10, 5],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![3, 5, -24, 10],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-unframed-caller-arg-launder",
            "xfn_aneg135",
            2,
            true,
            vec![0, "xfn_aneg135"],
            vec![2, 10, 4, 8],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![3, 5, -24, 10],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-vk-other-reg",
            "xfn_aneg123",
            2,
            true,
            vec![0, "xfn_aneg123"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 7],
            vec![4, 11, 3],
            vec![37, 0, 11],
            vec![13, 1, 7],
            vec![5, "ne", 9],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-lea-rip-base-overwritten",
            "xfn_aneg124",
            2,
            true,
            vec![0, "xfn_aneg124"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![15, 1, "xstr_pos2"],
            vec![4, 1, 328],
            vec![14, 6, 1, 2],
            vec![3, 5, -24, 6],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-copy-eq-one-pred",
            "xfn_aneg125",
            2,
            true,
            vec![0, "xfn_aneg125"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 2, 7],
            vec![4, 11, 3],
            vec![37, 2, 11],
            vec![10, 6, 0],
            vec![5, "e", 1],
            vec![1, 0, 2],
            vec![7, 2],
            vec![0, 1],
            vec![1, 0, 1],
            vec![0, 2],
            vec![13, 2, 7],
            vec![5, "ne", 9],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-slot-overwritten-raw",
            "xfn_aneg136",
            2,
            true,
            vec![0, "xfn_aneg136"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 2, 7],
            vec![4, 11, 3],
            vec![37, 2, 11],
            vec![13, 2, 7],
            vec![5, "ne", 9],
            vec![3, 5, -56, 2],
            vec![1, 1, 7],
            vec![4, 11, 3],
            vec![37, 1, 11],
            vec![3, 5, -56, 1],
            vec![9, "rt_b_cons"],
            vec![2, 0, 5, -56],
            vec![4, 11, 4],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-slot-merge-tagged",
            "xfn_aneg137",
            2,
            true,
            vec![0, "xfn_aneg137"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 2, 7],
            vec![4, 11, 3],
            vec![37, 2, 11],
            vec![13, 2, 7],
            vec![5, "ne", 9],
            vec![10, 6, 0],
            vec![5, "e", 1],
            vec![3, 5, -56, 2],
            vec![7, 2],
            vec![0, 1],
            vec![3, 5, -56, 7],
            vec![0, 2],
            vec![2, 0, 5, -56],
            vec![4, 11, 4],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-slot-other-slot",
            "xfn_aneg138",
            2,
            true,
            vec![0, "xfn_aneg138"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![3, 5, -56, 7],
            vec![2, 1, 5, -64],
            vec![13, 1, 7],
            vec![5, "ne", 9],
            vec![2, 0, 5, -56],
            vec![4, 11, 4],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-flag-polarity",
            "xfn_aneg139",
            2,
            true,
            vec![0, "xfn_aneg139"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 7],
            vec![1, 1, 0],
            vec![31, 1, 7],
            vec![140, "e", 2],
            vec![141, 2],
            vec![10, 6, 0],
            vec![5, "e", 1],
            vec![4, 1, 5],
            vec![7, 2],
            vec![0, 1],
            vec![4, 8, 9],
            vec![0, 2],
            vec![28, 2, 2],
            vec![5, "ne", 9],
            vec![4, 11, 3],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-flag-witness-killed",
            "xfn_aneg140",
            2,
            true,
            vec![0, "xfn_aneg140"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 7],
            vec![1, 1, 0],
            vec![31, 1, 7],
            vec![140, "e", 2],
            vec![141, 2],
            vec![10, 6, 0],
            vec![5, "e", 1],
            vec![4, 1, 5],
            vec![7, 2],
            vec![0, 1],
            vec![1, 0, 6],
            vec![0, 2],
            vec![28, 2, 2],
            vec![5, "e", 9],
            vec![4, 11, 3],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-flag-sete-ne",
            "xfn_aneg141",
            2,
            true,
            vec![0, "xfn_aneg141"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 7],
            vec![1, 1, 0],
            vec![31, 1, 7],
            vec![140, "ne", 2],
            vec![141, 2],
            vec![10, 6, 0],
            vec![5, "e", 1],
            vec![4, 1, 5],
            vec![7, 2],
            vec![0, 1],
            vec![4, 8, 9],
            vec![0, 2],
            vec![28, 2, 2],
            vec![5, "e", 9],
            vec![4, 11, 3],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-flag-redefined",
            "xfn_aneg142",
            2,
            true,
            vec![0, "xfn_aneg142"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 7],
            vec![1, 1, 0],
            vec![31, 1, 7],
            vec![140, "e", 2],
            vec![141, 2],
            vec![10, 6, 0],
            vec![5, "e", 1],
            vec![4, 1, 5],
            vec![7, 2],
            vec![0, 1],
            vec![4, 2, 1],
            vec![0, 2],
            vec![28, 2, 2],
            vec![5, "e", 9],
            vec![4, 11, 3],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        cons(
            "air-mir-neg-empty-air-with-mir",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                vec![sym("air-module"), sym("m")],
                None,
                vec![
                    vec![
                        "xfn_aneg143",
                        2,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_aneg143"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 2],
                            vec![18, 3],
                            vec![20, 7],
                            vec![12, 4, 64],
                            vec![9, "rt_b_cons"],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-rbp-copy",
            "xfn_aneg144",
            2,
            true,
            vec![0, "xfn_aneg144"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 5],
            vec![13, 0, 7],
            vec![5, "ne", 9],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![4, 0, 7],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-alloc-copy",
            "xfn_aneg145",
            2,
            true,
            vec![0, "xfn_aneg145"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 12],
            vec![13, 0, 7],
            vec![5, "ne", 9],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-slot-rbp-copy",
            "xfn_aneg146",
            2,
            true,
            vec![0, "xfn_aneg146"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 5],
            vec![13, 0, 7],
            vec![5, "ne", 9],
            vec![3, 5, -56, 0],
            vec![2, 1, 5, -56],
            vec![3, 5, -24, 1],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![4, 0, 7],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-slot-raw-slot",
            "xfn_aneg147",
            2,
            true,
            vec![0, "xfn_aneg147"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 1, 7],
            vec![4, 11, 3],
            vec![37, 1, 11],
            vec![3, 5, -56, 1],
            vec![2, 1, 5, -56],
            vec![13, 1, 7],
            vec![5, "ne", 9],
            vec![2, 0, 5, -56],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        )
    ]
}

/// Negative suite group 10, suite entries 153-167 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
// local
fn xav_air_neg_group_10() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-copy-eq-handler-path",
            "xfn_aneg148",
            2,
            true,
            vec![0, "xfn_aneg148"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 4],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![20, 7],
            vec![12, 4, 48],
            vec![1, 2, 7],
            vec![4, 11, 3],
            vec![37, 2, 11],
            vec![70, 8, 208],
            vec![10, 8, 0],
            vec![5, "e", 9001],
            vec![14, 9, 8, 32],
            vec![70, 10, 0],
            vec![11, 10, 63392],
            vec![22, 9, 10],
            vec![5, "ae", "rt_err_catch_depth"],
            vec![7, 9002],
            vec![0, 9001],
            vec![70, 9, 0],
            vec![11, 9, 8704],
            vec![0, 9002],
            vec![3, 9, 0, 8],
            vec![3, 9, 8, 5],
            vec![3, 9, 16, 4],
            vec![15, 10, 77],
            vec![3, 9, 24, 10],
            vec![71, 208, 9],
            vec![5, "o", "rt_fx_ovf"],
            vec![70, 11, 208],
            vec![2, 11, 11, 0],
            vec![71, 208, 11],
            vec![1, 0, 2],
            vec![7, 2],
            vec![0, 77],
            vec![4, 11, 3],
            vec![37, 0, 11],
            vec![7, 2],
            vec![0, 2],
            vec![13, 2, 7],
            vec![5, "ne", 9],
            vec![3, 5, -40, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![2, 14, 5, -24],
            vec![2, 15, 5, -32],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-flag-handler-path",
            "xfn_aneg149",
            2,
            true,
            vec![0, "xfn_aneg149"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 4],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![20, 7],
            vec![12, 4, 48],
            vec![1, 0, 7],
            vec![1, 1, 0],
            vec![31, 1, 7],
            vec![140, "e", 2],
            vec![141, 2],
            vec![70, 8, 208],
            vec![10, 8, 0],
            vec![5, "e", 9001],
            vec![14, 9, 8, 32],
            vec![70, 10, 0],
            vec![11, 10, 63392],
            vec![22, 9, 10],
            vec![5, "ae", "rt_err_catch_depth"],
            vec![7, 9002],
            vec![0, 9001],
            vec![70, 9, 0],
            vec![11, 9, 8704],
            vec![0, 9002],
            vec![3, 9, 0, 8],
            vec![3, 9, 8, 5],
            vec![3, 9, 16, 4],
            vec![15, 10, 77],
            vec![3, 9, 24, 10],
            vec![71, 208, 9],
            vec![5, "o", "rt_fx_ovf"],
            vec![70, 11, 208],
            vec![2, 11, 11, 0],
            vec![71, 208, 11],
            vec![7, 2],
            vec![0, 77],
            vec![4, 11, 3],
            vec![37, 0, 11],
            vec![7, 2],
            vec![0, 2],
            vec![28, 2, 2],
            vec![5, "e", 9],
            vec![4, 11, 3],
            vec![37, 0, 11],
            vec![3, 5, -40, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![2, 14, 5, -24],
            vec![2, 15, 5, -32],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-slot-stale-at-handler",
            "xfn_aneg150",
            2,
            true,
            vec![0, "xfn_aneg150"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 4],
            vec![18, 3],
            vec![18, 14],
            vec![18, 15],
            vec![20, 7],
            vec![12, 4, 48],
            vec![1, 2, 7],
            vec![4, 11, 3],
            vec![37, 2, 11],
            vec![13, 2, 7],
            vec![5, "ne", 9],
            vec![3, 5, -56, 2],
            vec![70, 8, 208],
            vec![10, 8, 0],
            vec![5, "e", 9001],
            vec![14, 9, 8, 32],
            vec![70, 10, 0],
            vec![11, 10, 63392],
            vec![22, 9, 10],
            vec![5, "ae", "rt_err_catch_depth"],
            vec![7, 9002],
            vec![0, 9001],
            vec![70, 9, 0],
            vec![11, 9, 8704],
            vec![0, 9002],
            vec![3, 9, 0, 8],
            vec![3, 9, 8, 5],
            vec![3, 9, 16, 4],
            vec![15, 10, 77],
            vec![3, 9, 24, 10],
            vec![71, 208, 9],
            vec![3, 5, -56, 7],
            vec![9, "rt_b_cons"],
            vec![70, 11, 208],
            vec![2, 11, 11, 0],
            vec![71, 208, 11],
            vec![7, 9],
            vec![0, 77],
            vec![2, 0, 5, -56],
            vec![4, 11, 4],
            vec![37, 0, 11],
            vec![3, 5, -40, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![2, 14, 5, -24],
            vec![2, 15, 5, -32],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-rbp-imul-launder",
            "xfn_aneg151",
            2,
            true,
            vec![0, "xfn_aneg151"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 5],
            vec![13, 0, 7],
            vec![5, "ne", 9],
            vec![4, 11, 1],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![4, 0, 7],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-alloc-imul-launder",
            "xfn_aneg152",
            2,
            true,
            vec![0, "xfn_aneg152"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 12],
            vec![13, 0, 7],
            vec![5, "ne", 9],
            vec![4, 11, 1],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-slot-rbp-imul-launder",
            "xfn_aneg153",
            2,
            true,
            vec![0, "xfn_aneg153"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 5],
            vec![13, 0, 7],
            vec![5, "ne", 9],
            vec![4, 11, 1],
            vec![37, 0, 11],
            vec![3, 5, -56, 0],
            vec![2, 1, 5, -56],
            vec![3, 5, -24, 1],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![4, 0, 7],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-zero-guard-polarity",
            "xfn_aneg154",
            2,
            true,
            vec![0, "xfn_aneg154"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![10, 7, 7],
            vec![140, "e", 0],
            vec![141, 0],
            vec![28, 0, 0],
            vec![5, "e", 9],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-zero-guard-rbp-copy",
            "xfn_aneg155",
            2,
            true,
            vec![0, "xfn_aneg155"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 5],
            vec![28, 0, 0],
            vec![5, "ne", 9],
            vec![4, 11, 1],
            vec![37, 0, 11],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![4, 0, 7],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fixconst-guard-nontag0",
            "xfn_aneg146",
            2,
            true,
            vec![0, "xfn_aneg146"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 7],
            vec![10, 0, 7],
            vec![5, "ne", 9],
            vec![148, 1, 0, 0, 0, 0],
            vec![3, 5, -24, 1],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fixconst-guard-polarity",
            "xfn_aneg147",
            2,
            true,
            vec![0, "xfn_aneg147"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 7],
            vec![10, 0, 64],
            vec![5, "e", 9],
            vec![148, 1, 0, 0, 0, 0],
            vec![3, 5, -24, 1],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-zero-guard-copy-clobbered",
            "xfn_aneg148",
            2,
            true,
            vec![0, "xfn_aneg148"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 0, 7],
            vec![4, 0, 7],
            vec![28, 7, 7],
            vec![5, "ne", 9],
            vec![148, 1, 0, 7, 0, 0],
            vec![3, 5, -24, 1],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-untag-ptr",
            "xfn_aneg149",
            2,
            true,
            vec![0, "xfn_aneg149"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 0, 5, -24],
            vec![14, 1, 0, -1],
            vec![13, 1, 7],
            vec![5, "ne", 9],
            vec![3, 5, -24, 1],
            vec![9, "rt_b_cons"],
            vec![2, 1, 5, -24],
            vec![2, 2, 1, 8],
            vec![3, 5, -24, 2],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-untag-imul-launder",
            "xfn_aneg150",
            2,
            true,
            vec![0, "xfn_aneg150"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![2, 0, 5, -24],
            vec![14, 1, 0, -1],
            vec![13, 1, 7],
            vec![5, "ne", 9],
            vec![4, 11, 1],
            vec![37, 1, 11],
            vec![3, 5, -24, 1],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-rdgsbase-launder",
            "xfn_aneg151",
            2,
            true,
            vec![0, "xfn_aneg151"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 0, 0],
            vec![177, 0],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-wrgsbase-bad-reg",
            "xfn_aneg152",
            2,
            true,
            vec![0, "xfn_aneg152"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![178, 99],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        )
    ]
}

/// Negative suite group 11, suite entries 168-182 (section C: AIR type discipline behind Rule P1), in original order.
// local
fn xav_air_neg_group_11() -> Vec<Val> {
    vec![
        cons(
            "air-neg-r16-addr-dst-i64",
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
                        vec![sym("="), vec![sym("p"), sym("i64")], vec![sym("l.addr"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-addr-dst-val",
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
                        vec![sym("="), vec![sym("p"), sym("val")], vec![sym("l.addr"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-unknown-op",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("="), vec![sym("r"), sym("val")], vec![sym("h.bogus.alloc"), sym("x"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-priv-ptr-launder",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.ptr.to.i64"), sym("p")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("="), vec![sym("p2"), sym("ptr")], vec![sym("l.i64.to.ptr"), sym("q")]],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p2"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-priv-val-from-bits",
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
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("="), vec![sym("x2"), sym("val")], vec![sym("l.val.from.i64"), sym("q")]],
                        vec![sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-edge-ptr-to-i64",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("jump"), sym("nxt"), sym("p")]
                    ],
                    vec![
                        sym("block"),
                        sym("nxt"),
                        vec![vec![sym("p2"), sym("i64")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p2"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-ret-raw-bits",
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
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("ret"), sym("q")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-call-arg-type",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("g"),
                    vec![vec![sym("y"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("block"), sym("entry"), vec![vec![sym("y"), sym("val")]], vec![sym("ret"), sym("y")]]
                ],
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
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![sym("="), vec![sym("r"), sym("val")], vec![sym("call"), vec![sym("sym"), sym("g")], sym("q")]],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-br-val-cond",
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
                        vec![sym("br"), sym("x"), sym("yes"), sym("no")]
                    ],
                    vec![sym("block"), sym("yes"), None, vec![sym("ret"), sym("x")]],
                    vec![sym("block"), sym("no"), None, vec![sym("ret"), sym("x")]]
                ]
            ]
        ),
        cons(
            "air-neg-r16-entry-extra-param",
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
                        vec![vec![sym("x"), sym("val")], vec![sym("y"), sym("val")]],
                        vec![sym("ret"), sym("y")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-tag-non-ptr",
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
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![sym("="), vec![sym("v"), sym("val")], vec![sym("l.tag"), sym("q"), vec![sym("i"), 1]]],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-const-ptr-dst",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("h.const"), vec![sym("i"), 8]]],
                        vec![sym("="), vec![sym("v"), sym("val")], vec![sym("l.tag"), sym("p"), vec![sym("i"), 1]]],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r16-op-arity",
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
                        vec![sym("="), vec![sym("s"), sym("val")], vec![sym("h.add"), sym("x"), sym("x"), sym("x")]],
                        vec![sym("ret"), sym("s")]
                    ]
                ]
            ]
        ),
        cons("air-neg-r16-empty-dump", vec![sym("xa-air-mir-dump"), "neg", None, None, None]),
        cons(
            "air-neg-r16-unknown-item",
            vec![
                sym("air-module"),
                sym("m"),
                vec![sym("junk"), 1],
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("block"), sym("entry"), vec![vec![sym("x"), sym("val")]], vec![sym("ret"), sym("x")]]
                ]
            ]
        )
    ]
}

/// Negative suite group 12, suite entries 183-184 (section C: AIR type discipline behind Rule P1), in original order.
// local
fn xav_air_neg_group_12() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-r16-bigint-imm64",
            "xfn_aneg171",
            0,
            true,
            vec![0, "xfn_aneg171"],
            vec![4, 11, -9223372036854775808],
            vec![18, 3],
            vec![4, 0, 8],
            vec![4, 0, 8],
            vec![4, 0, 8],
            vec![4, 0, 8],
            vec![4, 0, 8],
            vec![4, 0, 8],
            vec![4, 0, 8],
            vec![4, 0, 8],
            vec![21]
        ),
        cons(
            "air-neg-r16-ptr-through-memory",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("l.store"), vec![sym("type"), sym("ptr")], sym("x"), vec![sym("i"), 8], sym("p")],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![
                            sym("="),
                            vec![sym("p2"), sym("ptr")],
                            vec![sym("l.load"), vec![sym("type"), sym("ptr")], sym("x"), vec![sym("i"), 8]]
                        ],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p2"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        )
    ]
}

/// Negative suite group 13, suite entries 185-197 (section D: rev-1 R26 and follow-up type-discipline holes), in original order.
// local
fn xav_air_neg_group_13() -> Vec<Val> {
    vec![
        cons(
            "air-neg-r26-h1-ptr-via-i64-memory",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("l.store"), vec![sym("type"), sym("i64")], sym("x"), vec![sym("i"), 8], sym("p")],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![
                            sym("="),
                            vec![sym("p2"), sym("ptr")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("x"), vec![sym("i"), 8]]
                        ],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p2"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h1-load-ptr-dst",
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
                        vec![
                            sym("="),
                            vec![sym("p2"), sym("ptr")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("x"), vec![sym("i"), 8]]
                        ],
                        vec![sym("="), vec![sym("v"), sym("val")], vec![sym("l.tag"), sym("p2"), vec![sym("i"), 1]]],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h1-xchg-ptr",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("o"), sym("i64")],
                            vec![sym("l.xchg"), vec![sym("type"), sym("i64")], sym("x"), vec![sym("i"), 8], sym("p")],
                            vec![sym("ord"), sym("sc")]
                        ],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h2-tc-ptr-launder",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("l.tc.store"), vec![sym("i"), 0], sym("p")],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("="), vec![sym("p2"), sym("ptr")], vec![sym("l.tc.load"), vec![sym("i"), 0]]],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p2"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h2-tc-public-slot-ptr",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("l.tc.store"), vec![sym("sym"), sym("mv-count")], sym("p")],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![
                            sym("="),
                            vec![sym("p2"), sym("ptr")],
                            vec![sym("l.tc.load"), vec![sym("sym"), sym("mv-count")]]
                        ],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p2"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h2-tc-ptr-dst",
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
                        vec![
                            sym("="),
                            vec![sym("p2"), sym("ptr")],
                            vec![sym("l.tc.load"), vec![sym("sym"), sym("mv-count")]]
                        ],
                        vec![sym("="), vec![sym("v"), sym("val")], vec![sym("l.tag"), sym("p2"), vec![sym("i"), 1]]],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h2-tc-scanned-raw",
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
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("l.tc.store"), vec![sym("sym"), sym("extra-args")], vec![sym("i"), 0], sym("q")],
                        vec![
                            sym("="),
                            vec![sym("x2"), sym("val")],
                            vec![sym("l.tc.load"), vec![sym("sym"), sym("extra-args")], vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h2-tc-privileged-slot",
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
                        vec![
                            sym("="),
                            vec![sym("h"), sym("i64")],
                            vec![sym("l.tc.load"), vec![sym("sym"), sym("nursery-start")]]
                        ],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h3-bitcast-val",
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
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("="), vec![sym("x2"), sym("val")], vec![sym("l.bitcast"), sym("q")]],
                        vec![sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h3-raw-int-ptr",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.add"), sym("p"), vec![sym("i"), 0]]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("="), vec![sym("x2"), sym("val")], vec![sym("l.add"), sym("q"), vec![sym("i"), 0]]],
                        vec![sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h3-raw-int-val-dst",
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
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("="), vec![sym("x2"), sym("val")], vec![sym("l.add"), sym("q"), vec![sym("i"), 0]]],
                        vec![sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h3-select-val",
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
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![sym("="), vec![sym("c"), sym("b1")], vec![sym("l.eq"), sym("q"), sym("q")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("="), vec![sym("x2"), sym("val")], vec![sym("l.select"), sym("c"), sym("q"), sym("q")]],
                        vec![sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-m1-tailcall-ret-type",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("g"),
                    vec![vec![sym("y"), sym("val")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("y"), sym("val")]],
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("y")]],
                        vec![sym("ret"), sym("q")]
                    ]
                ],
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
                        vec![sym("tailcall"), vec![sym("sym"), sym("g")], sym("x")]
                    ]
                ]
            ]
        )
    ]
}

/// Negative suite group 14, suite entries 198-211 (section D: rev-1 R26 and follow-up type-discipline holes), in original order.
// local
fn xav_air_neg_group_14() -> Vec<Val> {
    vec![
        cons(
            "air-neg-r26-l1-call-rt-ptr-dst",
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
                        vec![
                            sym("="),
                            vec![sym("p"), sym("ptr")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_car")], sym("x")]
                        ],
                        vec![sym("="), vec![sym("v"), sym("val")], vec![sym("l.tag"), sym("p"), vec![sym("i"), 1]]],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-l1-call-clo-ptr-dst",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("call.clo"), sym("x"), sym("x")]],
                        vec![sym("="), vec![sym("v"), sym("val")], vec![sym("l.tag"), sym("p"), vec![sym("i"), 1]]],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-nogc-call-rt",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")],
                            vec![sym("attr"), sym("nogc"), true]
                        ],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-nogc-tailcall-rt",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![
                            sym("tailcall.rt"),
                            vec![sym("sym"), sym("rt_b_cons")],
                            sym("x"),
                            sym("p"),
                            vec![sym("attr"), sym("nogc"), true]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-privileged-module",
            vec![
                sym("air-module"),
                sym("m"),
                vec![sym("attrs"), sym("privileged")],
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.ptr.to.i64"), sym("p")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("="), vec![sym("p2"), sym("ptr")], vec![sym("l.i64.to.ptr"), sym("q")]],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("p2"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-catch-ret-ptr",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("h.catch-ret"), sym("p")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-switch-ptr",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("switch"), sym("p"), vec![vec![1, sym("a")]], vec![sym("default"), sym("b")]]
                    ],
                    vec![sym("block"), sym("a"), None, vec![sym("ret"), sym("x")]],
                    vec![sym("block"), sym("b"), None, vec![sym("ret"), sym("x")]]
                ]
            ]
        ),
        cons(
            "air-neg-r26-zext-val-dst",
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
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("="), vec![sym("x2"), sym("val")], vec![sym("l.zext"), sym("q")]],
                        vec![sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-fadd-val-dst",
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
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![sym("="), vec![sym("d"), sym("f64")], vec![sym("l.bitcast"), sym("q")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("="), vec![sym("x2"), sym("val")], vec![sym("l.fadd"), sym("d"), sym("d")]],
                        vec![sym("ret"), sym("x2")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-closure-capture-ptr",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("g"),
                    vec![vec![sym("y"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("block"), sym("entry"), vec![vec![sym("y"), sym("val")]], vec![sym("ret"), sym("y")]]
                ],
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("c"), sym("val")],
                            vec![sym("h.clo.new"), vec![sym("sym"), sym("g")], sym("p")]
                        ],
                        vec![sym("ret"), sym("c")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-closure-raw-sig",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("g"),
                    vec![vec![sym("y"), sym("val")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("y"), sym("val")]],
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("y")]],
                        vec![sym("ret"), sym("q")]
                    ]
                ],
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
                        vec![sym("="), vec![sym("c"), sym("val")], vec![sym("h.clo.new"), vec![sym("sym"), sym("g")]]],
                        vec![sym("="), vec![sym("r"), sym("val")], vec![sym("call.clo"), sym("c"), sym("x")]],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-ptr-result-sig",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("ptr")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("x"), sym("val")]],
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("ret"), sym("p")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-call-unknown-fn",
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
                        vec![
                            sym("="),
                            vec![sym("p"), sym("ptr")],
                            vec![sym("call"), vec![sym("sym"), sym("ext_fn")], sym("x")]
                        ],
                        vec![sym("="), vec![sym("v"), sym("val")], vec![sym("l.tag"), sym("p"), vec![sym("i"), 1]]],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-tailcall-unknown-fn",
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
                        vec![sym("tailcall"), vec![sym("sym"), sym("ext_fn")], sym("x")]
                    ]
                ]
            ]
        )
    ]
}

/// Negative suite group 15, suite entries 212-221 (section D: rev-1 R26 and follow-up type-discipline holes), in original order.
// local
fn xav_air_neg_group_15() -> Vec<Val> {
    vec![
        cons(
            "air-neg-r26-cycles-val-dst",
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
                        vec![sym("="), vec![sym("v"), sym("val")], vec![sym("l.cycles")]],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-term-as-inst",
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
                        vec![sym("="), vec![sym("v"), sym("val")], vec![sym("unreachable")]],
                        vec![sym("ret"), sym("v")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-invalid-dst-type",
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
                        vec![
                            sym("="),
                            vec![sym("p"), sym("pointer")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_car")], sym("x")]
                        ],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-var-results-raw",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("attrs"), sym("var-results")],
                    vec![sym("block"), sym("entry"), vec![vec![sym("x"), sym("val")]], vec![sym("ret")]]
                ]
            ]
        ),
        cons(
            "air-neg-r26-ret-guard-raw-target",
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
                        vec![
                            sym("tailcall.rt"),
                            vec![sym("sym"), sym("rt_raw_word")],
                            sym("x"),
                            vec![sym("attr"), sym("ret-guard"), "any"]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-catch-enter-non-blk",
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
                        vec![sym("h.catch.enter"), sym("x")],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-cas-ptr",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![
                            sym("="),
                            vec![sym("o"), sym("i64")],
                            vec![
                                sym("l.cas"),
                                vec![sym("type"), sym("i64")],
                                sym("x"),
                                vec![sym("i"), 8],
                                vec![sym("i"), 0],
                                sym("p")
                            ],
                            vec![sym("ord"), sym("sc")]
                        ],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-store-wb-raw",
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
                        vec![sym("="), vec![sym("q"), sym("i64")], vec![sym("l.val.bits"), sym("x")]],
                        vec![sym("l.store.wb"), sym("x"), vec![sym("i"), 8], sym("q")],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-h-op-ptr-arg",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("="), vec![sym("c"), sym("val")], vec![sym("h.cons"), sym("p"), sym("x")]],
                        vec![sym("ret"), sym("c")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r26-handler-ptr-param",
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
                        vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.addr"), sym("x")]],
                        vec![sym("h.catch.enter"), vec![sym("blk"), sym("hnd"), sym("p")]],
                        vec![
                            sym("="),
                            vec![sym("r"), sym("val")],
                            vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                        ],
                        vec![sym("h.catch.exit")],
                        vec![sym("ret"), sym("r")]
                    ],
                    vec![
                        sym("block"),
                        sym("hnd"),
                        vec![vec![sym("q"), sym("ptr")]],
                        vec![sym("attrs"), sym("handler")],
                        vec![
                            sym("="),
                            vec![sym("w"), sym("i64")],
                            vec![sym("l.load"), vec![sym("type"), sym("i64")], sym("q"), vec![sym("i"), 0]]
                        ],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        )
    ]
}

/// Negative suite group 16, suite entries 222-237 (section E: rev-1 R29 unreachable-block, closure, arena-exit and struct/case typing findings), in original order.
// local
fn xav_air_neg_group_16() -> Vec<Val> {
    vec![
        cons(
            "air-neg-r29-h1-dead-priv-op",
            vec![
                sym("air-module"),
                sym("test"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("attrs"), vec![sym("effects"), 127]],
                    vec![sym("block"), sym("entry"), vec![vec![sym("x"), sym("i64")]], vec![sym("ret"), sym("x")]],
                    vec![sym("block"), sym("dead"), None, vec![sym("l.hp.set"), sym("x")], vec![sym("ret"), sym("x")]]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h1-dead-type-err",
            vec![
                sym("air-module"),
                sym("test"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("block"), sym("entry"), vec![vec![sym("x"), sym("i64")]], vec![sym("ret"), sym("x")]],
                    vec![
                        sym("block"),
                        sym("dead"),
                        None,
                        vec![sym("="), vec![sym("v"), sym("val")], vec![sym("l.add"), sym("x"), vec![sym("i"), 1]]],
                        vec![sym("ret"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h1-dead-unknown-op",
            vec![
                sym("air-module"),
                sym("test"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("block"), sym("entry"), vec![vec![sym("x"), sym("i64")]], vec![sym("ret"), sym("x")]],
                    vec![
                        sym("block"),
                        sym("dead"),
                        None,
                        vec![sym("="), vec![sym("y"), sym("i64")], vec![sym("l.bogus.dead"), sym("x")]],
                        vec![sym("ret"), sym("y")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-clo-new-raw-cap",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("target"),
                    vec![vec![sym("y"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("block"), sym("entry"), vec![vec![sym("y"), sym("val")]], vec![sym("ret"), sym("y")]]
                ],
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("raw"), sym("i64")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("raw"), sym("i64")]],
                        vec![
                            sym("="),
                            vec![sym("c"), sym("val")],
                            vec![sym("h.clo.new"), vec![sym("sym"), sym("target")], sym("raw")]
                        ],
                        vec![sym("ret"), sym("c")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-clo-new-unknown-fn",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    None,
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        None,
                        vec![
                            sym("="),
                            vec![sym("c"), sym("val")],
                            vec![sym("h.clo.new"), vec![sym("sym"), sym("nonexistent_rt_fn")]]
                        ],
                        vec![sym("ret"), sym("c")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-clo-new-builtin-cap",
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
                        vec![
                            sym("="),
                            vec![sym("c"), sym("val")],
                            vec![sym("h.clo.new"), vec![sym("sym"), sym("car")], sym("x")]
                        ],
                        vec![sym("ret"), sym("c")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-call-clo-raw-dst",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("c"), sym("val")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("c"), sym("val")]],
                        vec![sym("="), vec![sym("r"), sym("i64")], vec![sym("call.clo"), sym("c")]],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-call-clo-raw-arg",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("c"), sym("val")], vec![sym("x"), sym("i64")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("c"), sym("val")], vec![sym("x"), sym("i64")]],
                        vec![sym("="), vec![sym("r"), sym("val")], vec![sym("call.clo"), sym("c"), sym("x")]],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-call-clo-raw-callee",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("c"), sym("i64")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("c"), sym("i64")]],
                        vec![sym("="), vec![sym("r"), sym("val")], vec![sym("call.clo"), sym("c")]],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-tailcall-clo-raw-ret",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("c"), sym("val")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("c"), sym("val")]],
                        vec![sym("tailcall.clo"), sym("c")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-tailcall-clo-raw-arg",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("c"), sym("val")], vec![sym("x"), sym("i64")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("c"), sym("val")], vec![sym("x"), sym("i64")]],
                        vec![sym("tailcall.clo"), sym("c"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-mv-call-raw-dst",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("c"), sym("val")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("c"), sym("val")]],
                        vec![sym("="), vec![sym("r"), sym("i64")], vec![sym("h.mv.call"), sym("c")]],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-mv-call-raw-arg",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("c"), sym("val")], vec![sym("x"), sym("i64")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("c"), sym("val")], vec![sym("x"), sym("i64")]],
                        vec![sym("="), vec![sym("r"), sym("val")], vec![sym("h.mv.call"), sym("c"), sym("x")]],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-h2-arena-exit-raw-dst",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("v"), sym("val")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("v"), sym("val")]],
                        vec![sym("="), vec![sym("r"), sym("i64")], vec![sym("h.arena.exit"), sym("v")]],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-l1-struct-get-raw-dst",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("x"), sym("val")]],
                        vec![sym("="), vec![sym("r"), sym("i64")], vec![sym("h.struct.get"), sym("x"), vec![sym("i"), 0]]],
                        vec![sym("ret"), sym("r")]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-r29-l1-case-raw-scrut",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("x"), sym("val")], vec![sym("q"), sym("i64")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("x"), sym("val")], vec![sym("q"), sym("i64")]],
                        vec![sym("h.case"), sym("q"), vec![vec![1, vec![sym("b1")]]], vec![sym("default"), vec![sym("b2")]]],
                        vec![sym("ret"), sym("x")]
                    ],
                    vec![sym("block"), sym("b1"), None, vec![sym("ret"), sym("x")]],
                    vec![sym("block"), sym("b2"), None, vec![sym("ret"), sym("x")]]
                ]
            ]
        )
    ]
}

/// Negative suite group 17, suite entry 238 (section E: rev-1 R29 unreachable-block, closure, arena-exit and struct/case typing findings), in original order.
// local
fn xav_air_neg_group_17() -> Vec<Val> {
    vec![
        cons(
            "air-neg-r29-l1-case-raw-dst",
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
                        vec![
                            sym("="),
                            vec![sym("r"), sym("i64")],
                            vec![sym("h.case"), sym("x"), vec![vec![1, vec![sym("b1")]]], vec![sym("default"), vec![sym("b2")]]]
                        ],
                        vec![sym("ret"), sym("x")]
                    ],
                    vec![sym("block"), sym("b1"), None, vec![sym("ret"), sym("x")]],
                    vec![sym("block"), sym("b2"), None, vec![sym("ret"), sym("x")]]
                ]
            ]
        )
    ]
}

/// Negative suite group 18, suite entries 239-260 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
// local
fn xav_air_neg_group_18() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-frame-copy-sib-base",
            "xfn_frame_sib_base",
            0,
            true,
            vec![0, "xfn_frame_sib_base"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![12, 4, 56],
            vec![1, 1, 5],
            vec![45, 1, 2, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-sib-index",
            "xfn_frame_sib_index",
            0,
            true,
            vec![0, "xfn_frame_sib_index"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![12, 4, 56],
            vec![1, 2, 5],
            vec![41, 1, 2, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-address-spill",
            "xfn_frame_addr_spill",
            0,
            true,
            vec![0, "xfn_frame_addr_spill"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![12, 4, 56],
            vec![14, 1, 5, -56],
            vec![3, 5, -64, 1],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-address-push",
            "xfn_frame_addr_push",
            0,
            true,
            vec![0, "xfn_frame_addr_push"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![14, 1, 4, 0],
            vec![18, 1],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-ambiguous-base",
            "xfn_frame_ambiguous",
            0,
            true,
            vec![0, "xfn_frame_ambiguous"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![12, 4, 56],
            vec![28, 7, 7],
            vec![5, "e", ".Lalt"],
            vec![14, 1, 5, -56],
            vec![7, ".Ljoin"],
            vec![0, ".Lalt"],
            vec![14, 1, 5, -64],
            vec![0, ".Ljoin"],
            vec![3, 1, 0, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-retaddr",
            "xfn_frame_retaddr_copy",
            0,
            true,
            vec![0, "xfn_frame_retaddr_copy"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![1, 1, 5],
            vec![3, 1, 8, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-saved-cs",
            "xfn_frame_saved_cs_copy",
            0,
            true,
            vec![0, "xfn_frame_saved_cs_copy"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![1, 1, 5],
            vec![3, 1, -16, 7],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-r2-float",
            "xfn_frame_r2_float_copy",
            0,
            true,
            vec![0, "xfn_frame_r2_float_copy"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![1, 1, 5],
            vec![96, 1, -16, 0],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-unframed-retaddr",
            "xfn_frame_unframed_retaddr",
            0,
            true,
            vec![0, "xfn_frame_unframed_retaddr"],
            vec![1, 1, 4],
            vec![3, 1, 0, 7],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-count-hdr",
            "xfn_frame_count_hdr_copy",
            2,
            true,
            vec![0, "xfn_frame_count_hdr_copy"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![12, 4, 16],
            vec![1, 1, 5],
            vec![142, 1, -8, 9999],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-heap",
            "xfn_frame_spill_heap",
            2,
            true,
            vec![0, "xfn_frame_spill_heap"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![14, 1, 5, -16],
            vec![3, 7, 0, 1],
            vec![2, 2, 7, 0],
            vec![4, 11, 1],
            vec![3, 2, 0, 11],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-gs",
            "xfn_frame_spill_gs",
            2,
            true,
            vec![0, "xfn_frame_spill_gs"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![14, 1, 5, -16],
            vec![71, 0, 1],
            vec![70, 2, 0],
            vec![4, 11, 1],
            vec![3, 2, 0, 11],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-partial",
            "xfn_frame_spill_partial",
            2,
            true,
            vec![0, "xfn_frame_spill_partial"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![12, 4, 16],
            vec![14, 1, 5, -16],
            vec![136, 5, -32, 1],
            vec![35, 1, 32],
            vec![136, 5, -28, 1],
            vec![2, 2, 5, -32],
            vec![4, 11, 1],
            vec![3, 2, 0, 11],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-xmm-cvt",
            "xfn_frame_xmm_cvt",
            2,
            true,
            vec![0, "xfn_frame_xmm_cvt"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![14, 1, 5, -16],
            vec![92, 0, 1],
            vec![93, 2, 0],
            vec![4, 11, 1],
            vec![3, 2, 0, 11],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-xmm-movq",
            "xfn_frame_xmm_movq",
            2,
            true,
            vec![0, "xfn_frame_xmm_movq"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![14, 1, 5, -16],
            vec![79, 0, 1],
            vec![80, 2, 0],
            vec![4, 11, 1],
            vec![3, 2, 0, 11],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-xor-sib",
            "xfn_frame_xor_sib",
            0,
            true,
            vec![0, "xfn_frame_xor_sib"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![27, 1, 1],
            vec![27, 1, 5],
            vec![45, 1, 2, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-xor-gc",
            "xfn_frame_xor_gc",
            2,
            true,
            vec![0, "xfn_frame_xor_gc"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![27, 1, 1],
            vec![27, 1, 5],
            vec![4, 11, 1],
            vec![3, 1, -16, 11],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-or-sib",
            "xfn_frame_or_sib",
            0,
            true,
            vec![0, "xfn_frame_or_sib"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![27, 1, 1],
            vec![25, 1, 5],
            vec![45, 1, 2, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-imul-gc",
            "xfn_frame_imul_gc",
            2,
            true,
            vec![0, "xfn_frame_imul_gc"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![1, 1, 5],
            vec![4, 11, 1],
            vec![37, 1, 11],
            vec![3, 1, -16, 11],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-shift-sib",
            "xfn_frame_shift_sib",
            0,
            true,
            vec![0, "xfn_frame_shift_sib"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![1, 1, 5],
            vec![34, 1, 0],
            vec![45, 1, 2, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-halves-sib",
            "xfn_frame_halves_sib",
            0,
            true,
            vec![0, "xfn_frame_halves_sib"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![1, 2, 5],
            vec![35, 2, 32],
            vec![34, 2, 32],
            vec![56, 1, 5],
            vec![25, 1, 2],
            vec![45, 1, 0, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-neg-sib",
            "xfn_frame_neg_sib",
            0,
            true,
            vec![0, "xfn_frame_neg_sib"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![1, 1, 5],
            vec![61, 1],
            vec![61, 1],
            vec![45, 1, 2, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        )
    ]
}

/// Negative suite group 19, suite entries 261-283 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
// local
fn xav_air_neg_group_19() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-frame-lea-raw-base",
            "xfn_frame_lea_raw_base",
            0,
            true,
            vec![0, "xfn_frame_lea_raw_base"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![27, 1, 1],
            vec![27, 1, 5],
            vec![14, 2, 1, 0],
            vec![3, 2, 0, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-rip",
            "xfn_frame_spill_rip",
            0,
            true,
            vec![0, "xfn_frame_spill_rip"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![14, 1, 5, -16],
            vec![17, "xpc_frame_spill", 1],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-word",
            "xfn_frame_spill_word",
            0,
            true,
            vec![0, "xfn_frame_spill_word"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![14, 1, 5, -16],
            vec![144, 7, 0, 1],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-byte",
            "xfn_frame_spill_byte",
            0,
            true,
            vec![0, "xfn_frame_spill_byte"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![14, 1, 5, -16],
            vec![39, 7, 0, 1],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-sib-data",
            "xfn_frame_spill_sib_data",
            0,
            true,
            vec![0, "xfn_frame_spill_sib_data"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![14, 1, 5, -16],
            vec![45, 7, 2, 1],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-spill-xchg",
            "xfn_frame_spill_xchg",
            0,
            true,
            vec![0, "xfn_frame_spill_xchg"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![14, 1, 5, -16],
            vec![73, 7, 0, 1],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-push-rsp",
            "xfn_frame_push_rsp",
            0,
            true,
            vec![0, "xfn_frame_push_rsp"],
            vec![18, 4],
            vec![19, 1],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-save-other-base",
            "xfn_frame_catch_other",
            0,
            true,
            vec![0, "xfn_frame_catch_other"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![3, 7, 8, 5],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-save-wrong-off",
            "xfn_frame_catch_wrong_off",
            0,
            true,
            vec![0, "xfn_frame_catch_wrong_off"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![70, 2, 0],
            vec![11, 2, 8704],
            vec![3, 2, 24, 5],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-save-copy",
            "xfn_frame_catch_copy",
            0,
            true,
            vec![0, "xfn_frame_catch_copy"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![70, 2, 0],
            vec![11, 2, 8704],
            vec![1, 1, 5],
            vec![3, 2, 8, 1],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-save-fake-slot",
            "xfn_frame_catch_fake",
            0,
            true,
            vec![0, "xfn_frame_catch_fake"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![70, 2, 8],
            vec![11, 2, 8704],
            vec![3, 2, 8, 5],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-mv-marker-wrong-off",
            "xfn_frame_mv_wrong_off",
            0,
            true,
            vec![0, "xfn_frame_mv_wrong_off"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![14, 11, 5, 8],
            vec![71, 224, 11],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-mv-marker-wrong-slot",
            "xfn_frame_mv_wrong_slot",
            0,
            true,
            vec![0, "xfn_frame_mv_wrong_slot"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![14, 11, 5, 16],
            vec![71, 216, 11],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-rep-movs",
            "xfn_frame_rep_movs",
            0,
            true,
            vec![0, "xfn_frame_rep_movs"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![14, 7, 5, -16],
            vec![4, 1, 2],
            vec![55],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-syscall-arg",
            "xfn_frame_syscall_arg",
            0,
            true,
            vec![0, "xfn_frame_syscall_arg"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![4, 0, 0],
            vec![4, 7, 0],
            vec![14, 6, 5, -16],
            vec![4, 2, 8],
            vec![53],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-tc-stack-word",
            "xfn_frame_tc_stack_word",
            0,
            true,
            vec![0, "xfn_frame_tc_stack_word"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![70, 1, 224],
            vec![3, 1, 0, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-stale-copy",
            "xfn_frame_stale_copy",
            0,
            true,
            vec![0, "xfn_frame_stale_copy"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![1, 1, 5],
            vec![1, 4, 5],
            vec![19, 5],
            vec![3, 1, 8, 7],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-pop-rbp-rbx",
            "xfn_frame_pop_rbp_rbx",
            2,
            true,
            vec![0, "xfn_frame_pop_rbp_rbx"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![1, 4, 5],
            vec![19, 5],
            vec![1, 10, 5],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 3, 10],
            vec![9, "rt_b_cons"],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-guard-rbx",
            "xfn_frame_guard_rbx",
            2,
            true,
            vec![0, "xfn_frame_guard_rbx"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 3, 5],
            vec![13, 3, 7],
            vec![5, "ne", 9],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-guard-imul-rbx",
            "xfn_frame_guard_imul_rbx",
            2,
            true,
            vec![0, "xfn_frame_guard_imul_rbx"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 3, 5],
            vec![13, 3, 7],
            vec![5, "ne", 9],
            vec![4, 11, 1],
            vec![37, 3, 11],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-zero-guard-rbx",
            "xfn_frame_zero_guard_rbx",
            2,
            true,
            vec![0, "xfn_frame_zero_guard_rbx"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 3, 5],
            vec![28, 3, 3],
            vec![5, "ne", 9],
            vec![4, 11, 1],
            vec![37, 3, 11],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-chain-forged",
            "xfn_frame_chain_forged",
            0,
            true,
            vec![0, "xfn_frame_chain_forged"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![71, 208, 7],
            vec![70, 1, 208],
            vec![14, 2, 1, 32],
            vec![3, 2, 8, 5],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-chain-imm",
            "xfn_frame_chain_imm",
            0,
            true,
            vec![0, "xfn_frame_chain_imm"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![20, 7],
            vec![20, 7],
            vec![150, 208, 64],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        )
    ]
}

/// Negative MIR tests 966..977 (W8-7): a static closure record (`xclo_*`, 40 bytes, no captured slot) never reaches a
/// closure body that reads its captured values from r10: not through its own code word, a closure dispatcher or another
/// function, not as the environment of a direct, rt_tail_guard or back-edge transfer (spilled to the frame or merged by
/// cmov included), and a same-unit static record names a function the dump defines (xav-sclo-err).
// local
fn xav_air_neg_group_46() -> Vec<Val> {
    vec![
        cons(
            "air-mir-neg-w87-sclo-codeword-call",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_w87c_1",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_1"],
                            vec![15, 7, "xclo_lam_t_8701"],
                            vec![11, 7, 4],
                            vec![14, 11, 7, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw87x"],
                            vec![1, 10, 7],
                            vec![2, 11, 10, 4],
                            vec![60, 11],
                            vec![0, ".Lw87x"],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_lam_8701", 0, 80, true, vec![vec![0, "xfn_lam_8701"], vec![2, 0, 10, 36], vec![21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-callclo",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_w87c_2",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_2"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![15, 7, "xclo_lam_f3_8702"],
                            vec![11, 7, 4],
                            vec![4, 6, 0],
                            vec![4, 2, 0],
                            vec![9, "rt_call_clo"],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_lam_8702", 0, 80, true, vec![vec![0, "xfn_lam_8702"], vec![2, 0, 10, 36], vec![21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-pass-value",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_w87c_3",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_w87c_3"], vec![15, 7, "xclo_lam_t_8703"], vec![11, 7, 4], vec![7, "xfn_w87c_3b"]]
                    ],
                    vec![
                        "xfn_w87c_3b",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_3b"],
                            vec![14, 11, 7, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw87x"],
                            vec![1, 10, 7],
                            vec![2, 11, 10, 4],
                            vec![60, 11],
                            vec![0, ".Lw87x"],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_lam_8703", 0, 80, true, vec![vec![0, "xfn_lam_8703"], vec![2, 0, 10, 36], vec![21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-direct-env",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_w87c_4",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_4"],
                            vec![15, 10, "xclo_w87c_4"],
                            vec![11, 10, 4],
                            vec![14, 11, 10, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw87x"],
                            vec![7, "xfn_lam_8704"],
                            vec![0, ".Lw87x"],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_lam_8704", 0, 80, true, vec![vec![0, "xfn_lam_8704"], vec![2, 0, 10, 36], vec![21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-back-edge",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_w87c_5",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_5"],
                            vec![14, 11, 7, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw87x"],
                            vec![1, 10, 7],
                            vec![2, 11, 10, 4],
                            vec![60, 11],
                            vec![0, ".Lw87x"],
                            vec![21]
                        ]
                    ],
                    vec![
                        "xfn_lam_8705",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_lam_8705"],
                            vec![2, 0, 10, 36],
                            vec![10, 0, 0],
                            vec![5, "e", ".Lw87q"],
                            vec![15, 10, "xclo_w87c_5"],
                            vec![11, 10, 4],
                            vec![14, 11, 10, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw87q"],
                            vec![7, "xfn_lam_8705"],
                            vec![0, ".Lw87q"],
                            vec![21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-tailguard-entry",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_w87c_6",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_6"],
                            vec![15, 10, "xclo_w87c_6"],
                            vec![11, 10, 4],
                            vec![14, 11, 10, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw87x"],
                            vec![15, 11, "xfn_lam_8706"],
                            vec![4, 0, 1],
                            vec![7, "rt_tail_guard"],
                            vec![0, ".Lw87x"],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_lam_8706", 0, 80, true, vec![vec![0, "xfn_lam_8706"], vec![2, 0, 10, 36], vec![21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-spill-env",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_w87c_7",
                        1,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_7"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![12, 4, 8],
                            vec![15, 7, "xclo_w87c_7"],
                            vec![11, 7, 4],
                            vec![3, 5, -16, 7],
                            vec![2, 10, 5, -16],
                            vec![14, 11, 10, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw87x"],
                            vec![9, "xfn_lam_8707"],
                            vec![0, ".Lw87x"],
                            vec![142, 5, -16, 7],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_lam_8707", 0, 80, true, vec![vec![0, "xfn_lam_8707"], vec![2, 0, 10, 36], vec![21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-cmov-env",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_w87c_8",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_8"],
                            vec![15, 6, "xclo_w87c_8"],
                            vec![11, 6, 4],
                            vec![10, 1, 0],
                            vec![76, "e", 7, 6],
                            vec![14, 11, 7, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw87x"],
                            vec![1, 10, 7],
                            vec![7, "xfn_lam_8708"],
                            vec![0, ".Lw87x"],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_lam_8708", 0, 80, true, vec![vec![0, "xfn_lam_8708"], vec![2, 0, 10, 36], vec![21]]]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-w87-sclo-undefined",
            "xfn_w87c_9",
            0,
            true,
            vec![0, "xfn_w87c_9"],
            vec![15, 7, "xclo_lam_t_8709"],
            vec![11, 7, 4],
            vec![14, 11, 7, -4],
            vec![13, 11, 7],
            vec![5, "ne", ".Lw87x"],
            vec![1, 10, 7],
            vec![2, 11, 10, 4],
            vec![60, 11],
            vec![0, ".Lw87x"],
            vec![21]
        ),
        cons(
            "air-mir-neg-w87-sclo-toplevel-reader",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_w87c_10",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_10"],
                            vec![15, 7, "xclo_w87c_10r"],
                            vec![11, 7, 4],
                            vec![14, 11, 7, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw87x"],
                            vec![1, 10, 7],
                            vec![2, 11, 10, 4],
                            vec![60, 11],
                            vec![0, ".Lw87x"],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_w87c_10r", 0, 80, true, vec![vec![0, "xfn_w87c_10r"], vec![2, 0, 10, 36], vec![21]]],
                    vec![
                        "xfn_w87c_10p",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_10p"],
                            vec![14, 11, 7, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw87y"],
                            vec![1, 10, 7],
                            vec![7, "xfn_w87c_10r"],
                            vec![0, ".Lw87y"],
                            vec![21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-objpfx-lambda",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_w87c_11",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_11"],
                            vec![15, 7, "o5a1_xclo_lam_f2_8711"],
                            vec![11, 7, 4],
                            vec![7, "xfn_w87c_3b"]
                        ]
                    ],
                    vec![
                        "xfn_w87c_3b",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_3b"],
                            vec![14, 11, 7, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw87x"],
                            vec![1, 10, 7],
                            vec![2, 11, 10, 4],
                            vec![60, 11],
                            vec![0, ".Lw87x"],
                            vec![21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-neg-w87-sclo-forwarding-reader",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_w87c_12",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_w87c_12"],
                            vec![15, 7, "xclo_lam_t_8712"],
                            vec![11, 7, 4],
                            vec![14, 11, 7, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw87x"],
                            vec![1, 10, 7],
                            vec![2, 11, 10, 4],
                            vec![60, 11],
                            vec![0, ".Lw87x"],
                            vec![21]
                        ]
                    ],
                    vec!["xfn_lam_8712", 0, 80, true, vec![vec![0, "xfn_lam_8712"], vec![7, "xfn_lam_8713"]]],
                    vec!["xfn_lam_8713", 0, 80, true, vec![vec![0, "xfn_lam_8713"], vec![2, 0, 10, 36], vec![21]]]
                ]
            ]
        )
    ]
}

/// Negative MIR tests 986..997 (R85 / R85b / R85c / R85d): cross-unit exported entries (`xfn:*`), XAO top-level entries
/// (`xfn_xa_top_*`), and bare whole-program top-level functions (`xfn_*` outside `xfn_lam_*`) may never read r10 on
/// entry even when grounded locally; mid-function `xfn_*`/`xfn:*` label definitions are forbidden; Tier A `lea-rip`
/// refuses undefined non-exported code labels; and every `<pfx>xclo_lam_*` static closure record is unit-private.
// local
fn xav_air_neg_group_47() -> Vec<Val> {
    vec![
        cons(
            "air-mir-neg-r85-ext-xfn-colon-reader",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec!["xfn:r85g1", 0, 80, true, vec![vec![0, "xfn:r85g1"], vec![15, 11, "xfn:r85e1"], vec![21]]],
                    vec!["xfn:r85e1", 0, 80, true, vec![vec![0, "xfn:r85e1"], vec![2, 0, 10, 36], vec![21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-r85-ext-xfn-colon-fwd",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec!["xfn:r85g2", 0, 80, true, vec![vec![0, "xfn:r85g2"], vec![15, 11, "xfn:r85e2"], vec![21]]],
                    vec!["xfn:r85e2", 0, 80, true, vec![vec![0, "xfn:r85e2"], vec![7, "xfn_lam_8502"]]],
                    vec!["xfn_lam_8502", 0, 80, true, vec![vec![0, "xfn_lam_8502"], vec![2, 0, 10, 36], vec![21]]]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-lrip-bare-xfn",
            "xfn_r85b1",
            0,
            true,
            vec![0, "xfn_r85b1"],
            vec![4, 10, 42],
            vec![15, 11, "xfn_evil"],
            vec![60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-lrip-lam",
            "xfn_r85b2",
            0,
            true,
            vec![0, "xfn_r85b2"],
            vec![4, 10, 42],
            vec![15, 11, "xfn_lam_77"],
            vec![60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-lrip-pfxlam",
            "xfn_r85b3",
            0,
            true,
            vec![0, "xfn_r85b3"],
            vec![4, 10, 42],
            vec![15, 11, "o5a1_xfn_lam_77"],
            vec![60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-lrip-dash-pfx",
            "xfn_r85b4",
            0,
            true,
            vec![0, "xfn_r85b4"],
            vec![4, 10, 42],
            vec![15, 11, "o-5_xfn:evil"],
            vec![60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-sclo-pfxlam-noncanon",
            "xfn_r85b5",
            0,
            true,
            vec![0, "xfn_r85b5"],
            vec![15, 0, "o5a1_xclo_lam_foo"],
            vec![11, 0, 4],
            vec![21]
        ),
        cons(
            "air-mir-neg-r85c-mid-xfn-colon-lbl",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn:r85cg",
                        0,
                        80,
                        true,
                        vec![
                            vec![0, "xfn:r85cg"],
                            vec![14, 11, 7, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lr85x"],
                            vec![1, 10, 7],
                            vec![0, "xfn:mid"],
                            vec![2, 0, 10, 36],
                            vec![0, ".Lr85x"],
                            vec![21]
                        ]
                    ]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-r85c-mid-xfn-pfx-lbl",
            "xfn_r85c2",
            0,
            true,
            vec![0, "xfn_r85c2"],
            vec![0, "o5a1_xfn_mid"],
            vec![21]
        ),
        cons(
            "air-mir-neg-r85c-xaotop-reader",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_r85c3",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_r85c3"], vec![15, 11, "xfn_xa_top_o9c3_"], vec![21]]
                    ],
                    vec![
                        "xfn_xa_top_o9c3_",
                        0,
                        80,
                        true,
                        vec![vec![0, "xfn_xa_top_o9c3_"], vec![2, 0, 10, 36], vec![21]]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-neg-r85d-wp-top-reader",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec!["xfn_r85d1", 0, 80, true, vec![vec![0, "xfn_r85d1"], vec![15, 11, "xfn_r85d1e"], vec![21]]],
                    vec!["xfn_r85d1e", 0, 80, true, vec![vec![0, "xfn_r85d1e"], vec![2, 0, 10, 36], vec![21]]]
                ]
            ]
        ),
        cons(
            "air-mir-neg-r85d-wp-top-fwd",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec!["xfn_r85d2", 0, 80, true, vec![vec![0, "xfn_r85d2"], vec![15, 11, "xfn_r85d2e"], vec![21]]],
                    vec!["xfn_r85d2e", 0, 80, true, vec![vec![0, "xfn_r85d2e"], vec![7, "xfn_lam_85d2"]]],
                    vec!["xfn_lam_85d2", 0, 80, true, vec![vec![0, "xfn_lam_85d2"], vec![2, 0, 10, 36], vec![21]]]
                ]
            ]
        )
    ]
}

/// W9-3 negative case `name`: a framed function `fname` that allocates a heap closure for `code` with `nenv` captured
/// slots (rt_alloc_clo), guards it, makes it the environment r10 (rdi no longer the code address) and then runs
/// `tail` (the transfer under test, from instruction 15), plus the extra function entries `more`.
// local
fn xav_w93_heap(name: String, fname: String, code: String, nenv: i64, tail_2: Vec<Val>, more: Vec<Val>) -> Vec<Val> {
    cons(
        name,
        vec![
            sym("xa-air-mir-dump"),
            "neg",
            None,
            None,
            cons(
                vec![
                    fname,
                    0,
                    80,
                    true,
                    append(
                        vec![
                            vec![0, fname],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 0],
                            vec![12, 4, 8],
                            vec![15, 7, code],
                            vec![4, 6, 8],
                            vec![4, 2, nenv],
                            vec![4, 1, 7],
                            vec![9, "rt_alloc_clo"],
                            vec![14, 11, 0, -4],
                            vec![13, 11, 7],
                            vec![5, "ne", ".Lw93x"],
                            vec![1, 10, 0],
                            vec![4, 7, 8]
                        ],
                        append(tail_2, vec![vec![0, ".Lw93x"], vec![1, 4, 5], vec![19, 5], vec![21]])
                    )
                ],
                more
            )
        ]
    )
}

/// W9-3 fixture: the unframed function entry `fname` whose body is `insts` after its entry label.
// local
fn xav_w93_fn(fname: String, insts: Vec<Val>) -> Vec<Val> {
    vec![fname, 0, 80, true, cons(vec![0, fname], insts)]
}

/// W9-3 closure body `fname` that copies its environment r10 into rsi (as compiled lambdas do), loads its first
/// captured slot as a closure, calls it after an arity-`k` guard and dereferences the call result: rsi is an argument
/// of that call (and the result may be the environment) only when `k` is at least 2 (xav-amir-clo-arity-mask).
// local
fn xav_w93_clo_reader(fname: String, k: i64) -> Vec<Val> {
    xav_w93_fn(fname, vec![
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 8],
        vec![1, 6, 10],
        vec![2, 0, 10, 36],
        vec![14, 11, 0, -4],
        vec![13, 11, 7],
        vec![5, "ne", ".Lw93q"],
        vec![2, 11, 0, 12],
        vec![10, 11, k],
        vec![5, "ne", ".Lw93q"],
        vec![1, 10, 0],
        vec![1, 7, 0],
        vec![2, 11, 0, 4],
        vec![59, 11],
        vec![2, 1, 0, 7],
        vec![0, ".Lw93q"],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ])
}

/// Negative suite group 48 (W9-3): a closure body that reads r10 on entry is entered only through the code word of its
/// own closure (or by itself with its unmodified entry r10): another function's guarded heap closure, a static record
/// laundered through a call return or the heap, and a jump back with another closure are refused.
// local
fn xav_air_neg_group_48() -> Vec<Val> {
    vec![
        xav_w93_heap("air-mir-neg-w93-heap-other-direct-jmp", "xfn_w93c_1", "xfn_lam_9301o", 0, vec![vec![1, 4, 5], vec![19, 5], vec![7, "xfn_lam_9301"]], vec![
            xav_w93_fn("xfn_lam_9301o", vec![vec![4, 0, 7], vec![21]]),
            xav_w93_fn("xfn_lam_9301", vec![vec![2, 0, 10, 36], vec![21]])
        ]),
        xav_w93_heap("air-mir-neg-w93-heap-other-direct-call", "xfn_w93c_2", "xfn_lam_9302o", 0, vec![vec![9, "xfn_lam_9302"]], vec![
            xav_w93_fn("xfn_lam_9302o", vec![vec![4, 0, 7], vec![21]]),
            xav_w93_fn("xfn_lam_9302", vec![vec![2, 0, 10, 36], vec![21]])
        ]),
        xav_w93_heap("air-mir-neg-w93-heap-other-tailguard-entry", "xfn_w93c_3", "xfn_lam_9303o", 0, vec![
            vec![1, 4, 5],
            vec![19, 5],
            vec![15, 11, "xfn_lam_9303"],
            vec![4, 0, 1],
            vec![7, "rt_tail_guard"]
        ], vec![
            xav_w93_fn("xfn_lam_9303o", vec![vec![4, 0, 7], vec![21]]),
            xav_w93_fn("xfn_lam_9303", vec![vec![2, 0, 10, 36], vec![21]])
        ]),
        xav_w93_heap("air-mir-neg-w93-heap-other-callr-entry", "xfn_w93c_4", "xfn_lam_9304o", 0, vec![vec![15, 11, "xfn_lam_9304"], vec![59, 11]], vec![
            xav_w93_fn("xfn_lam_9304o", vec![vec![4, 0, 7], vec![21]]),
            xav_w93_fn("xfn_lam_9304", vec![vec![2, 0, 10, 36], vec![21]])
        ]),
        xav_w93_heap("air-mir-neg-w93-heap-other-jcc", "xfn_w93c_5", "xfn_lam_9305o", 0, vec![vec![1, 4, 5], vec![19, 5], vec![10, 7, 0], vec![5, "e", "xfn_lam_9305"], vec![21]], vec![
            xav_w93_fn("xfn_lam_9305o", vec![vec![4, 0, 7], vec![21]]),
            xav_w93_fn("xfn_lam_9305", vec![vec![2, 0, 10, 36], vec![21]])
        ]),
        cons(
            "air-mir-neg-w93-param-direct-jmp",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    xav_w93_fn("xfn_w93c_6", vec![
                        vec![14, 11, 7, -4],
                        vec![13, 11, 7],
                        vec![5, "ne", ".Lw93x"],
                        vec![1, 10, 7],
                        vec![7, "xfn_lam_9306"],
                        vec![0, ".Lw93x"],
                        vec![21]
                    ]),
                    xav_w93_fn("xfn_lam_9306", vec![vec![2, 0, 10, 36], vec![21]])
                ]
            ]
        ),
        cons(
            "air-mir-neg-w93-launder-call-return",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    xav_w93_fn("xfn_w93c_7", vec![
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 8],
                        vec![9, "xfn_w93c_7r"],
                        vec![14, 11, 0, -4],
                        vec![13, 11, 7],
                        vec![5, "ne", ".Lw93x"],
                        vec![1, 10, 0],
                        vec![9, "xfn_lam_9307"],
                        vec![0, ".Lw93x"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]),
                    xav_w93_fn("xfn_w93c_7r", vec![vec![15, 0, "xclo_w93c_7r"], vec![11, 0, 4], vec![21]]),
                    xav_w93_fn("xfn_lam_9307", vec![vec![2, 0, 10, 36], vec![21]])
                ]
            ]
        ),
        cons(
            "air-mir-neg-w93-launder-heap-store",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    xav_w93_fn("xfn_w93c_8", vec![
                        vec![15, 0, "xclo_w93c_8"],
                        vec![11, 0, 4],
                        vec![3, 7, 7, 0],
                        vec![2, 1, 7, 7],
                        vec![14, 11, 1, -4],
                        vec![13, 11, 7],
                        vec![5, "ne", ".Lw93x"],
                        vec![1, 10, 1],
                        vec![7, "xfn_lam_9308"],
                        vec![0, ".Lw93x"],
                        vec![21]
                    ]),
                    xav_w93_fn("xfn_lam_9308", vec![vec![2, 0, 10, 36], vec![21]])
                ]
            ]
        ),
        cons(
            "air-mir-neg-w93-back-edge-other-closure",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    xav_w93_fn("xfn_lam_9309", vec![
                        vec![2, 0, 10, 36],
                        vec![14, 11, 6, -4],
                        vec![13, 11, 7],
                        vec![5, "ne", ".Lw93q"],
                        vec![1, 10, 6],
                        vec![7, "xfn_lam_9309"],
                        vec![0, ".Lw93q"],
                        vec![21]
                    ])
                ]
            ]
        ),
        cons(
            "air-mir-neg-w93-self-call-other-closure",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    xav_w93_fn("xfn_lam_9310", vec![
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 8],
                        vec![2, 0, 10, 36],
                        vec![14, 11, 6, -4],
                        vec![13, 11, 7],
                        vec![5, "ne", ".Lw93q"],
                        vec![1, 10, 6],
                        vec![9, "xfn_lam_9310"],
                        vec![0, ".Lw93q"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ])
                ]
            ]
        ),
        cons(
            "air-mir-neg-w93-self-tailguard-other-closure",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    xav_w93_fn("xfn_lam_9311", vec![
                        vec![2, 0, 10, 36],
                        vec![14, 11, 6, -4],
                        vec![13, 11, 7],
                        vec![5, "ne", ".Lw93q"],
                        vec![1, 10, 6],
                        vec![15, 11, "xfn_lam_9311"],
                        vec![4, 0, 1],
                        vec![7, "rt_tail_guard"],
                        vec![0, ".Lw93q"],
                        vec![21]
                    ])
                ]
            ]
        ),
        xav_w93_heap("air-mir-neg-w93-alloc-short", "xfn_w93c_12", "xfn_lam_9312", 1, vec![vec![2, 11, 10, 4], vec![59, 11]], vec![xav_w93_fn("xfn_lam_9312", vec![vec![2, 0, 10, 44], vec![21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-zero", "xfn_w93c_13", "xfn_lam_9313", 0, vec![vec![2, 11, 10, 4], vec![59, 11]], vec![xav_w93_fn("xfn_lam_9313", vec![vec![2, 0, 10, 36], vec![21]])]),
        cons(
            "air-mir-neg-w93-alloc-nonconst-nenv",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    xav_w93_fn("xfn_w93c_14", vec![
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 8],
                        vec![15, 7, "xfn_lam_9314"],
                        vec![1, 2, 6],
                        vec![4, 6, 8],
                        vec![4, 1, 7],
                        vec![9, "rt_alloc_clo"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]),
                    xav_w93_fn("xfn_lam_9314", vec![vec![2, 0, 10, 36], vec![21]])
                ]
            ]
        ),
        xav_w93_heap("air-mir-neg-w93-alloc-indexed-env", "xfn_w93c_15", "xfn_lam_9315", 8, vec![vec![2, 11, 10, 4], vec![59, 11]], vec![xav_w93_fn("xfn_lam_9315", vec![vec![4, 1, 0], vec![44, 0, 10, 1], vec![21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-env-escape", "xfn_w93c_16", "xfn_lam_9316", 8, vec![vec![2, 11, 10, 4], vec![59, 11]], vec![xav_w93_fn("xfn_lam_9316", vec![vec![3, 7, 7, 10], vec![2, 0, 10, 36], vec![21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-env-launder-call", "xfn_w93c_17", "xfn_lam_9317", 8, vec![vec![2, 11, 10, 4], vec![59, 11]], vec![
            xav_w93_fn("xfn_lam_9317", vec![
                vec![18, 5],
                vec![1, 5, 4],
                vec![20, 0],
                vec![12, 4, 8],
                vec![1, 7, 10],
                vec![9, "xfn_w93c_17i"],
                vec![2, 0, 0, 44],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]),
            xav_w93_fn("xfn_w93c_17i", vec![vec![1, 0, 7], vec![21]])
        ]),
        xav_w93_heap("air-mir-neg-w93-alloc-derived-offset", "xfn_w93c_18", "xfn_lam_9318", 1, vec![vec![2, 11, 10, 4], vec![59, 11]], vec![xav_w93_fn("xfn_lam_9318", vec![vec![14, 0, 10, 8], vec![2, 1, 0, 36], vec![21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-copy-read", "xfn_w93c_19", "xfn_lam_9319", 2, vec![vec![2, 11, 10, 4], vec![59, 11]], vec![xav_w93_fn("xfn_lam_9319", vec![vec![1, 1, 10], vec![2, 0, 1, 52], vec![21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-loop-pointer", "xfn_w93c_20", "xfn_lam_9320", 8, vec![vec![2, 11, 10, 4], vec![59, 11]], vec![
            xav_w93_fn("xfn_lam_9320", vec![
                vec![14, 0, 10, 36],
                vec![0, ".Lw93l"],
                vec![2, 1, 0, 0],
                vec![11, 0, 8],
                vec![10, 1, 7],
                vec![5, "ne", ".Lw93l"],
                vec![21]
            ])
        ]),
        xav_w93_heap("air-mir-neg-w93-alloc-undefined", "xfn_w93c_21", "xfn_lam_9321", 8, vec![vec![2, 11, 10, 4], vec![59, 11]], None),
        cons(
            "air-mir-neg-w93-alloc-tail-short",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    xav_w93_fn("xfn_w93c_22", vec![
                        vec![15, 7, "xfn_lam_9322"],
                        vec![4, 6, 8],
                        vec![4, 2, 0],
                        vec![4, 1, 7],
                        vec![7, "rt_alloc_clo"]
                    ]),
                    xav_w93_fn("xfn_lam_9322", vec![vec![2, 0, 10, 36], vec![21]])
                ]
            ]
        ),
        xav_w93_heap("air-mir-neg-w93-alloc-env-closure-arg", "xfn_w93c_23", "xfn_lam_9323", 8, vec![vec![2, 11, 10, 4], vec![59, 11]], vec![xav_w93_clo_reader("xfn_lam_9323", 2)]),
        xav_w93_heap("air-mir-neg-w93-alloc-env-self-store", "xfn_w93c_24", "xfn_lam_9324", 1, vec![vec![2, 11, 10, 4], vec![59, 11]], vec![xav_w93_fn("xfn_lam_9324", vec![vec![3, 10, 36, 10], vec![2, 1, 10, 36], vec![2, 0, 1, 44], vec![21]])]),
        xav_w93_heap("air-mir-neg-w93-alloc-env-copy-self-store", "xfn_w93c_25", "xfn_lam_9325", 1, vec![vec![2, 11, 10, 4], vec![59, 11]], vec![xav_w93_fn("xfn_lam_9325", vec![vec![1, 0, 10], vec![3, 0, 36, 0], vec![2, 1, 10, 36], vec![2, 0, 1, 44], vec![21]])]),
        cons(
            "air-mir-neg-w93-alloc-arity-short",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    xav_w93_fn("xfn_w93c_26", vec![
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 8],
                        vec![15, 7, "xfn_lam_9326"],
                        vec![4, 6, 1],
                        vec![4, 2, 0],
                        vec![4, 1, 7],
                        vec![9, "rt_alloc_clo"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]),
                    xav_w93_fn("xfn_lam_9326", vec![vec![1, 0, 6], vec![21]])
                ]
            ]
        ),
        cons(
            "air-mir-neg-w93-alloc-arity-nonconst",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    xav_w93_fn("xfn_w93c_27", vec![
                        vec![18, 5],
                        vec![1, 5, 4],
                        vec![20, 0],
                        vec![12, 4, 8],
                        vec![15, 7, "xfn_lam_9327"],
                        vec![1, 6, 2],
                        vec![4, 2, 0],
                        vec![4, 1, 7],
                        vec![9, "rt_alloc_clo"],
                        vec![1, 4, 5],
                        vec![19, 5],
                        vec![21]
                    ]),
                    xav_w93_fn("xfn_lam_9327", vec![vec![1, 0, 7], vec![21]])
                ]
            ]
        ),
        xav_w93_heap("air-mir-neg-w93-head-only-reader-callr-entry", "xfn_w93c_28", "xfn_lam_9328o", 0, vec![vec![15, 11, "xfn_lam_9328"], vec![59, 11]], vec![
            xav_w93_fn("xfn_lam_9328o", vec![vec![4, 0, 7], vec![21]]),
            xav_w93_fn("xfn_lam_9328", vec![vec![2, 0, 10, 4], vec![21]])
        ])
    ]
}

/// Negative suite group 49 (R86), cases 1014..1020: a fixnum guard right after spilling the tested register,
/// `(3 5 off tr) (13 tr 7) (5|6 ..)`, proves only that spill slot (xav-fx-guard-slot) and only on the ZF=1 edge; a
/// spilled nil (`'nfx`) left unproven reloads as a pointer, so `sub 8` forges a raw word, and a raw spill stays raw.
/// A zero-extended setcc, `(140 cc r) (141 r) (5|6 ..)`, proves r = 0 only on the edge where cc is false
/// (xav-zero-guard-shape).
// local
fn xav_air_neg_group_49() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-r86-fx-guard-spill-other-reg",
            "xfn_r86n1",
            2,
            true,
            vec![0, "xfn_r86n1"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 1, 7],
            vec![1, 2, 7],
            vec![3, 5, -56, 1],
            vec![13, 2, 7],
            vec![5, "ne", 9],
            vec![2, 0, 5, -56],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r86-fx-guard-spill-other-slot",
            "xfn_r86n2",
            2,
            true,
            vec![0, "xfn_r86n2"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 1, 7],
            vec![3, 5, -64, 1],
            vec![1, 2, 7],
            vec![3, 5, -56, 2],
            vec![13, 2, 7],
            vec![5, "ne", 9],
            vec![2, 0, 5, -64],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r86-fx-guard-spill-raw-slot",
            "xfn_r86n3",
            2,
            true,
            vec![0, "xfn_r86n3"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![1, 1, 7],
            vec![4, 11, 3],
            vec![37, 1, 11],
            vec![3, 5, -56, 1],
            vec![13, 1, 7],
            vec![5, "ne", 9],
            vec![2, 0, 5, -56],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r86-fx-guard-spill-polarity",
            "xfn_r86n4",
            2,
            true,
            vec![0, "xfn_r86n4"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![4, 1, 7],
            vec![3, 5, -56, 1],
            vec![13, 1, 7],
            vec![5, "ne", 1],
            vec![7, 9],
            vec![0, 1],
            vec![2, 0, 5, -56],
            vec![12, 0, 8],
            vec![3, 5, -24, 0],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r86-setcc-zero-polarity",
            "xfn_r86n5",
            2,
            true,
            vec![0, "xfn_r86n5"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![10, 7, 7],
            vec![140, "e", 6],
            vec![141, 6],
            vec![5, "e", 1],
            vec![7, 9],
            vec![0, 1],
            vec![3, 5, -24, 6],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r86-setcc-zero-other-reg",
            "xfn_r86n6",
            2,
            true,
            vec![0, "xfn_r86n6"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![10, 7, 7],
            vec![140, "e", 6],
            vec![141, 2],
            vec![5, "e", 9],
            vec![3, 5, -24, 6],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r86-setcc-zero-no-movzx",
            "xfn_r86n7",
            2,
            true,
            vec![0, "xfn_r86n7"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 2],
            vec![18, 3],
            vec![20, 7],
            vec![12, 4, 64],
            vec![10, 7, 7],
            vec![140, "e", 6],
            vec![5, "e", 9],
            vec![3, 5, -24, 6],
            vec![9, "rt_b_cons"],
            vec![0, 9],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        )
    ]
}

/// Group 50 of fault-injected MIR negative tests: the SIB vector moves 210 (load) / 211 (store) keep the shape, index,
/// scale and kind rules of the scalar SIB forms, never move a frame, thread-context, code-label or jump-table word into
/// an XMM register, and never store through a frame or thread-context base or index.
// local
fn xav_air_neg_group_50() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-sibvec-rsp-index",
            "xfn_sibvec_1021",
            0,
            true,
            vec![0, "xfn_sibvec_1021"],
            vec![1, 0, 7],
            vec![210, 0, 7, 4, 0, 0, 0],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-st-rsp-index",
            "xfn_sibvec_1022",
            0,
            true,
            vec![0, "xfn_sibvec_1022"],
            vec![1, 0, 7],
            vec![211, 7, 4, 0, 0, 0, 1],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-kind",
            "xfn_sibvec_1023",
            0,
            true,
            vec![0, "xfn_sibvec_1023"],
            vec![1, 0, 7],
            vec![210, 0, 7, 6, 0, 0, 4],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-scale",
            "xfn_sibvec_1024",
            0,
            true,
            vec![0, "xfn_sibvec_1024"],
            vec![1, 0, 7],
            vec![211, 7, 6, 0, 0, 4, 0],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-arity",
            "xfn_sibvec_1025",
            0,
            true,
            vec![0, "xfn_sibvec_1025"],
            vec![1, 0, 7],
            vec![210, 0, 7, 6, 0, 0],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-float-kind",
            "xfn_sibvec_1026",
            0,
            true,
            vec![0, "xfn_sibvec_1026"],
            vec![1, 0, 7],
            vec![211, 7, 6, 0, 0, 0, 1.5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-handler-xmm",
            "xfn_sibvec_1027",
            0,
            true,
            vec![0, "xfn_sibvec_1027"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![70, 1, 208],
            vec![10, 1, 0],
            vec![5, "e", 9],
            vec![14, 2, 1, 32],
            vec![70, 0, 0],
            vec![11, 0, 63392],
            vec![22, 2, 0],
            vec![5, "ae", "rt_err_catch_depth"],
            vec![7, 11],
            vec![0, 9],
            vec![70, 2, 0],
            vec![11, 2, 8704],
            vec![0, 11],
            vec![3, 2, 0, 1],
            vec![3, 2, 8, 5],
            vec![3, 2, 16, 4],
            vec![15, 0, 12],
            vec![3, 2, 24, 0],
            vec![71, 208, 2],
            vec![70, 1, 208],
            vec![4, 6, 0],
            vec![210, 15, 1, 6, 24, 0, 0],
            vec![80, 11, 15],
            vec![4, 2, 7],
            vec![4, 1, 7],
            vec![1, 0, 5],
            vec![59, 11],
            vec![70, 11, 208],
            vec![2, 11, 11, 0],
            vec![71, 208, 11],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21],
            vec![0, 12],
            vec![4, 6, 7],
            vec![3, 0, 8, 6],
            vec![9, "rt_type_err"]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-frame-xmm",
            "xfn_sibvec_1028",
            0,
            true,
            vec![0, "xfn_sibvec_1028"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![70, 1, 208],
            vec![10, 1, 0],
            vec![5, "e", 9],
            vec![14, 2, 1, 32],
            vec![70, 0, 0],
            vec![11, 0, 63392],
            vec![22, 2, 0],
            vec![5, "ae", "rt_err_catch_depth"],
            vec![7, 11],
            vec![0, 9],
            vec![70, 2, 0],
            vec![11, 2, 8704],
            vec![0, 11],
            vec![3, 2, 0, 1],
            vec![3, 2, 8, 5],
            vec![3, 2, 16, 4],
            vec![15, 0, 12],
            vec![3, 2, 24, 0],
            vec![71, 208, 2],
            vec![70, 1, 208],
            vec![4, 6, 0],
            vec![210, 15, 1, 6, 8, 0, 1],
            vec![80, 10, 15],
            vec![3, 10, 8, 6],
            vec![70, 11, 208],
            vec![2, 11, 11, 0],
            vec![71, 208, 11],
            vec![4, 0, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21],
            vec![0, 12],
            vec![9, "rt_type_err"]
        ),
        xav_amir_neg_jtbl("air-mir-neg-sibvec-jtbl-xmm", "xfn_sibvec_1029", 0, true, vec![vec!["xjtbl_1029", "xjta_1029"]], vec![0, "xfn_sibvec_1029"], vec![18, 5], vec![1, 5, 4], vec![20, 0], vec![4, 1, 0], vec![15, 10, "xjtbl_1029"], vec![210, 0, 10, 1, 0, 0, 0], vec![80, 11, 0], vec![4, 10, 7], vec![1, 0, 5], vec![59, 11], vec![4, 1, 0], vec![10, 1, 1], vec![5, "ae", "rt_type_err"], vec![15, 10, "xjtbl_1029"], vec![44, 11, 10, 1], vec![60, 11], vec![0, "xjta_1029"], vec![4, 0, 7], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg(
            "air-mir-neg-sibvec-frame-base-store",
            "xfn_sibvec_1030",
            0,
            true,
            vec![0, "xfn_sibvec_1030"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![12, 4, 56],
            vec![1, 1, 5],
            vec![211, 1, 2, 7, 0, 0, 0],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-frame-index-store",
            "xfn_sibvec_1031",
            0,
            true,
            vec![0, "xfn_sibvec_1031"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![12, 4, 56],
            vec![1, 2, 5],
            vec![211, 1, 2, 7, 16, 0, 1],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-tc-store",
            "xfn_sibvec_1032",
            0,
            true,
            vec![0, "xfn_sibvec_1032"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![70, 2, 0],
            vec![4, 1, 0],
            vec![211, 2, 1, 7, 0, 3, 3],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        )
    ]
}

/// Group 51 of fault-injected MIR negative tests: closure stack-slot spill/reload guards (`st-p`, pre-spill must-equality,
/// and guarded-register spill) never accept forged, aliased, partial-path, post-call, modified-reg, or unscanned slots.
// local
fn xav_air_neg_group_51() -> Vec<Val> {
    vec![
        xav_amir_neg(
            "air-mir-neg-r142-spill-and-guard-forged",
            "xfn_r142_1",
            1,
            true,
            vec![0, "xfn_r142_1"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 8],
            vec![11, 7, 8],
            vec![3, 5, -16, 7],
            vec![31, 7, 7],
            vec![10, 7, 4],
            vec![5, "ne", ".Lr142x"],
            vec![2, 10, 5, -16],
            vec![2, 11, 10, 4],
            vec![59, 11],
            vec![0, ".Lr142x"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r142-spill-and-guard-overwrite",
            "xfn_r142_2",
            1,
            true,
            vec![0, "xfn_r142_2"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 8],
            vec![3, 5, -16, 7],
            vec![31, 7, 7],
            vec![10, 7, 4],
            vec![5, "ne", ".Lr142x"],
            vec![11, 6, 8],
            vec![3, 5, -16, 6],
            vec![2, 10, 5, -16],
            vec![2, 11, 10, 4],
            vec![59, 11],
            vec![0, ".Lr142x"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r142-prespill-alias-clobber",
            "xfn_r142_3",
            1,
            true,
            vec![0, "xfn_r142_3"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 8],
            vec![3, 5, -16, 7],
            vec![14, 0, 5, -16],
            vec![3, 0, 0, 6],
            vec![4, 0, 7],
            vec![14, 11, 7, -4],
            vec![13, 11, 7],
            vec![5, "ne", ".Lr142x"],
            vec![1, 7, 6],
            vec![2, 10, 5, -16],
            vec![2, 11, 10, 4],
            vec![59, 11],
            vec![0, ".Lr142x"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r142-prespill-one-branch",
            "xfn_r142_4",
            1,
            true,
            vec![0, "xfn_r142_4"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![20, 7],
            vec![10, 6, 0],
            vec![5, "e", ".Lr142j"],
            vec![3, 5, -16, 7],
            vec![0, ".Lr142j"],
            vec![14, 11, 7, -4],
            vec![13, 11, 7],
            vec![5, "ne", ".Lr142x"],
            vec![1, 7, 6],
            vec![2, 10, 5, -16],
            vec![2, 11, 10, 4],
            vec![59, 11],
            vec![0, ".Lr142x"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r142-prespill-after-call",
            "xfn_r142_5",
            1,
            true,
            vec![0, "xfn_r142_5"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 8],
            vec![3, 5, -16, 7],
            vec![9, "rt_b_car"],
            vec![1, 7, 0],
            vec![14, 11, 7, -4],
            vec![13, 11, 7],
            vec![5, "ne", ".Lr142x"],
            vec![2, 10, 5, -16],
            vec![2, 11, 10, 4],
            vec![59, 11],
            vec![0, ".Lr142x"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r142-prespill-reg-modified",
            "xfn_r142_6",
            1,
            true,
            vec![0, "xfn_r142_6"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 8],
            vec![3, 5, -16, 7],
            vec![1, 7, 6],
            vec![14, 11, 7, -4],
            vec![13, 11, 7],
            vec![5, "ne", ".Lr142x"],
            vec![2, 10, 5, -16],
            vec![2, 11, 10, 4],
            vec![59, 11],
            vec![0, ".Lr142x"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r142-guard-spill-unscanned-gc",
            "xfn_r142_7",
            1,
            true,
            vec![0, "xfn_r142_7"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![20, 7],
            vec![12, 4, 16],
            vec![14, 11, 7, -4],
            vec![13, 11, 7],
            vec![5, "ne", ".Lr142x"],
            vec![3, 5, -24, 7],
            vec![9, "rt_b_cons"],
            vec![2, 10, 5, -24],
            vec![2, 11, 10, 4],
            vec![59, 11],
            vec![0, ".Lr142x"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-d4a-in8-raw-root",
            "xfn_d4a_1",
            1,
            true,
            vec![0, "xfn_d4a_1"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 8],
            vec![142, 5, -16, 7],
            vec![4, 0, 8],
            vec![227],
            vec![3, 5, -16, 0],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-d4a-rdmsr-raw-root",
            "xfn_d4a_2",
            1,
            true,
            vec![0, "xfn_d4a_2"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 8],
            vec![142, 5, -16, 7],
            vec![4, 2, 8],
            vec![233],
            vec![3, 5, -16, 2],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-d4a-rdrand-raw-root",
            "xfn_d4a_3",
            1,
            true,
            vec![0, "xfn_d4a_3"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 8],
            vec![142, 5, -16, 7],
            vec![4, 0, 8],
            vec![235, 0],
            vec![3, 5, -16, 0],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-div32-raw-root",
            "xfn_div32_1",
            1,
            true,
            vec![0, "xfn_div32_1"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 8],
            vec![142, 5, -16, 7],
            vec![4, 0, 8],
            vec![163, 2, 2],
            vec![238, 11],
            vec![3, 5, -16, 0],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vinserti128-imm2",
            "xfn_avx2_1",
            0,
            true,
            vec![0, "xfn_avx2_1"],
            vec![257, 0, 1, 2, 2],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vextracti128-imm2",
            "xfn_avx2_2",
            0,
            true,
            vec![0, "xfn_avx2_2"],
            vec![258, 0, 1, 2],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vpsrlq-imm256",
            "xfn_avx2_3",
            0,
            true,
            vec![0, "xfn_avx2_3"],
            vec![253, 0, 1, 256],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vmovq-frame-escape",
            "xfn_avx2_4",
            0,
            true,
            vec![0, "xfn_avx2_4"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![259, 0, 5],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vmovq-raw-root",
            "xfn_avx2_5",
            1,
            true,
            vec![0, "xfn_avx2_5"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 8],
            vec![142, 5, -16, 7],
            vec![4, 0, 8],
            vec![260, 0, 1],
            vec![3, 5, -16, 0],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-op264-oob",
            "xfn_avx2_6",
            0,
            true,
            vec![0, "xfn_avx2_6"],
            vec![266, 0, 1],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-roundsd-imm256",
            "xfn_rnd_imm",
            0,
            true,
            vec![0, "xfn_rnd_imm"],
            vec![262, 0, 1, 256],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-vprolq-imm256",
            "xfn_vprol_imm",
            0,
            true,
            vec![0, "xfn_vprol_imm"],
            vec![265, 0, 1, 256],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r16-op261-r12",
            "xfn_r16_op261",
            0,
            true,
            vec![0, "xfn_r16_op261"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![12, 4, 16],
            vec![261, 12, 5, -16],
            vec![4, 0, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-wr-slow-r10-fp",
            "xfn_wr_slow_fp",
            0,
            true,
            vec![0, "xfn_wr_slow_fp"],
            vec![1, 10, 5],
            vec![9, "rt_x64_wr_slow"],
            vec![4, 0, 7],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-wr-slow-r10-raw-ret",
            "xfn_wr_slow_raw",
            0,
            true,
            vec![0, "xfn_wr_slow_raw"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 16],
            vec![1, 10, 7],
            vec![9, "rt_x64_wr_slow"],
            vec![3, 5, -24, 10],
            vec![4, 7, 16],
            vec![9, "rt_alloc"],
            vec![4, 0, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-wr-slow-r11-dead",
            "xfn_wr_slow_r11",
            0,
            true,
            vec![0, "xfn_wr_slow_r11"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 1],
            vec![12, 4, 16],
            vec![1, 11, 7],
            vec![1, 10, 7],
            vec![9, "rt_x64_wr_slow"],
            vec![3, 5, -24, 11],
            vec![4, 7, 16],
            vec![9, "rt_alloc"],
            vec![4, 0, 7],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-wr-slow-r10-uninit",
            "xfn_wr_slow_u",
            0,
            true,
            vec![0, "xfn_wr_slow_u"],
            vec![9, "rt_x64_wr_slow"],
            vec![4, 0, 7],
            vec![21]
        ),
        cons(
            "air-neg-vpack-bad-ty",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("a"), sym("f64")], vec![sym("b"), sym("f64")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("a"), sym("f64")], vec![sym("b"), sym("f64")]],
                        vec![
                            sym("="),
                            vec![sym("v"), vec![sym("v"), sym("i64"), 2]],
                            vec![sym("v.pack"), vec![sym("type"), vec![sym("v"), sym("i64"), 2]], sym("a"), sym("b")]
                        ],
                        vec![sym("ret"), vec![sym("i"), 7]]
                    ]
                ]
            ]
        ),
        cons(
            "air-neg-vpackh-scalar",
            vec![
                sym("air-module"),
                sym("m"),
                vec![
                    sym("func"),
                    sym("f"),
                    vec![vec![sym("a"), sym("f64")], vec![sym("b"), sym("f64")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("block"),
                        sym("entry"),
                        vec![vec![sym("a"), sym("f64")], vec![sym("b"), sym("f64")]],
                        vec![
                            sym("="),
                            vec![sym("v"), vec![sym("v"), sym("f64"), 2]],
                            vec![sym("v.packh"), vec![sym("type"), vec![sym("v"), sym("f64"), 2]], sym("a"), sym("b")]
                        ],
                        vec![sym("ret"), vec![sym("i"), 7]]
                    ]
                ]
            ]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-je",
            "xfn_r17_bt1",
            0,
            true,
            vec![0, "xfn_r17_bt1"],
            vec![263, 7, 6],
            vec![5, "e", ".Lb"],
            vec![4, 0, 7],
            vec![21],
            vec![0, ".Lb"],
            vec![4, 0, 15],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-jne",
            "xfn_r17_bt2",
            0,
            true,
            vec![0, "xfn_r17_bt2"],
            vec![263, 7, 6],
            vec![5, "ne", ".Lb"],
            vec![4, 0, 7],
            vec![21],
            vec![0, ".Lb"],
            vec![4, 0, 15],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-jl",
            "xfn_r17_bt3",
            0,
            true,
            vec![0, "xfn_r17_bt3"],
            vec![263, 7, 6],
            vec![5, "l", ".Lb"],
            vec![4, 0, 7],
            vec![21],
            vec![0, ".Lb"],
            vec![4, 0, 15],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-cmove",
            "xfn_r17_bt4",
            0,
            true,
            vec![0, "xfn_r17_bt4"],
            vec![263, 7, 6],
            vec![76, "e", 0, 7],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-self-undef",
            "xfn_r17_bt5",
            0,
            true,
            vec![0, "xfn_r17_bt5"],
            vec![263, 10, 10],
            vec![5, "b", ".Lb"],
            vec![4, 0, 7],
            vec![21],
            vec![0, ".Lb"],
            vec![4, 0, 15],
            vec![21]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-merge",
            "xfn_r17_bt6",
            0,
            true,
            vec![0, "xfn_r17_bt6"],
            vec![263, 7, 6],
            vec![5, "b", ".La"],
            vec![0, ".La"],
            vec![5, "e", ".Lx"],
            vec![4, 0, 7],
            vec![21],
            vec![0, ".Lx"],
            vec![4, 0, 15],
            vec![21]
        )
    ]
}

/// A two-function AArch64 MIR dump of the function entries of single-function dumps `d1` and `d2` (xav-a64-dump,
/// xav-a64-w6-catch-fn), verified in that order.
// local
fn xav_a64_r159b_dump2(d1: Vec<Val>, d2: Vec<Val>) -> Vec<Val> {
    vec![sym("xa-air-a64-mir-dump"), "a64-test", None, None, vec![head(nth(4, d1)), head(nth(4, d2))]]
}

/// A thrower `tn` that runs `pre`, then delivers nil to rt_unwind_return, and a catcher `kn` (xav-a64-w6-catch-fn) that
/// calls it and runs `hnd` in its handler: whatever the thrower leaves in a caller-saved register reaches the handler.
// local
fn xav_a64_r159b_throw(tn: String, pre: Vec<Val>, kn: String, hnd: Vec<Val>) -> Vec<Val> {
    xav_a64_r159b_dump2(xav_a64_dump(
        tn,
        append(
            vec![vec![sym("lbl"), tn], vec![sym("stp-pre"), 29, 30, 31, -2], vec![sym("mov-rr"), 29, 31]],
            append(pre, vec![vec![sym("movz"), 0, 7, 0], vec![sym("b"), "rt_unwind_return"]])
        )
    ), xav_a64_w6_catch_fn(kn, vec![vec![sym("bl"), tn]], hnd))
}

/// A framed function that calls rt_b_car and then runs `body` before its epilogue.
// local
fn xav_a64_r159b_call_fn(fname: String, body: Vec<Val>) -> Vec<Val> {
    xav_a64_dump(
        fname,
        append(
            vec![
                vec![sym("lbl"), fname],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 32],
                vec![sym("bl"), "rt_b_car"]
            ],
            append(
                body,
                vec![vec![sym("mov-rr"), 31, 29], vec![sym("ldp-post"), 29, 30, 31, 2], vec![sym("ret")]]
            )
        )
    )
}

/// Negatives (R159b) on dead scratch: every x1..x25 is an unknown-offset pointer at a handler (rt_arena_unwind_to leaves
/// x28 + 61440 in x17, a thrower may leave x28 or its catcher's x29 in x8 and x11..x17), and x16/x17 are after a call (a
/// runtime routine may leave a TC pointer there). A dead x8 or x11..x17 may only be spilled whole to an own stack word,
/// whose reloads (whole, partial, pair or FP/SIMD) and copies stay dead.
// local
fn xav_a64_neg_r159b_cases() -> Vec<Val> {
    let un = "store through unknown-offset frame/TC pointer x";
    let es = "forbidden store escaping TC/frame/stack pointer to memory";
    vec![
        vec![
            "a64-neg-r159b-x17-arena-tc",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b01",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("sub-i12"), 17, 17, 15],
                    vec![sym("movz"), 0, 0, 0],
                    vec![sym("str-x"), 0, 17, 320],
                    vec![sym("str-x"), 0, 17, 496]
                ]
            ),
            concat("xfn_r159b01@38: ", un, "17")
        ],
        vec![
            "a64-neg-r159b-twofn-tc-x8",
            true,
            xav_a64_r159b_throw("xfn_r159bt08", vec![vec![sym("mov-rr"), 8, 28]], "xfn_r159bk08", vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 8, 496]]),
            concat("xfn_r159bk08@37: ", un, "8")
        ],
        vec![
            "a64-neg-r159b-twofn-tc-x11",
            true,
            xav_a64_r159b_throw("xfn_r159bt11", vec![vec![sym("mov-rr"), 11, 28]], "xfn_r159bk11", vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 11, 320]]),
            concat("xfn_r159bk11@37: ", un, "11")
        ],
        vec![
            "a64-neg-r159b-twofn-tc-x12",
            true,
            xav_a64_r159b_throw("xfn_r159bt12", vec![vec![sym("mov-rr"), 12, 28]], "xfn_r159bk12", vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 12, 496]]),
            concat("xfn_r159bk12@37: ", un, "12")
        ],
        vec![
            "a64-neg-r159b-twofn-tc-x13",
            true,
            xav_a64_r159b_throw("xfn_r159bt13", vec![vec![sym("mov-rr"), 13, 28]], "xfn_r159bk13", vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 13, 496]]),
            concat("xfn_r159bk13@37: ", un, "13")
        ],
        vec![
            "a64-neg-r159b-twofn-tc-x14",
            true,
            xav_a64_r159b_throw("xfn_r159bt14", vec![vec![sym("mov-rr"), 14, 28]], "xfn_r159bk14", vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 14, 496]]),
            concat("xfn_r159bk14@37: ", un, "14")
        ],
        vec![
            "a64-neg-r159b-twofn-tc-x15",
            true,
            xav_a64_r159b_throw("xfn_r159bt15", vec![vec![sym("mov-rr"), 15, 28]], "xfn_r159bk15", vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 15, 496]]),
            concat("xfn_r159bk15@37: ", un, "15")
        ],
        vec![
            "a64-neg-r159b-twofn-tc-x17",
            true,
            xav_a64_r159b_throw("xfn_r159bt17", vec![vec![sym("mov-rr"), 17, 28]], "xfn_r159bk17", vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 17, 496]]),
            concat("xfn_r159bk17@37: ", un, "17")
        ],
        vec![
            "a64-neg-r159b-twofn-fp-x11",
            true,
            xav_a64_r159b_throw("xfn_r159bt20", vec![vec![sym("ldr-x"), 11, 29, 0]], "xfn_r159bk20", vec![vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 11, 8]]),
            concat("xfn_r159bk20@37: ", un, "11")
        ],
        vec![
            "a64-neg-r159b-spill-reload-use",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b02",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("stur-x"), 17, 29, -144],
                    vec![sym("ldur-x"), 17, 29, -144],
                    vec![sym("sub-i12"), 17, 17, 15],
                    vec![sym("movz"), 0, 0, 0],
                    vec![sym("str-x"), 0, 17, 320]
                ]
            ),
            concat("xfn_r159b02@40: ", un, "17")
        ],
        vec![
            "a64-neg-r159b-spill-partial-overwrite",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b03",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("stur-x"), 17, 29, -144],
                    vec![sym("movz"), 0, 0, 0],
                    vec![sym("stur-w"), 0, 29, -144],
                    vec![sym("ldur-x"), 17, 29, -144],
                    vec![sym("str-x"), 0, 17, 0]
                ]
            ),
            concat("xfn_r159b03@40: ", un, "17")
        ],
        vec![
            "a64-neg-r159b-spill-merge-reload",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b17",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("stur-x"), 17, 29, -144],
                    vec![sym("cbz"), 0, ".Lm"],
                    vec![sym("movz"), 1, 0, 0],
                    vec![sym("lbl"), ".Lm"],
                    vec![sym("ldur-x"), 17, 29, -144],
                    vec![sym("movz"), 0, 0, 0],
                    vec![sym("str-x"), 0, 17, 320]
                ]
            ),
            concat("xfn_r159b17@42: ", un, "17")
        ],
        vec![
            "a64-neg-r159b-dead-overwritten-link",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b18",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("ldr-x"), 11, 29, 0], vec![sym("stur-x"), 11, 29, -144]]
            ),
            concat("xfn_r159b18@37: ", es)
        ],
        vec![
            "a64-neg-r159b-spill-fp-reload",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b04",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("stur-x"), 17, 29, -144], vec![sym("ldur-d"), 0, 29, -144]]
            ),
            "xfn_r159b04@37: saved frame link escapes into an FP/SIMD register"
        ],
        vec![
            "a64-neg-r159b-spill-reload-other",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b05",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("stur-x"), 11, 29, -144],
                    vec![sym("ldur-x"), 12, 29, -144],
                    vec![sym("str-x"), 0, 12, 0]
                ]
            ),
            concat("xfn_r159b05@38: ", un, "12")
        ],
        vec![
            "a64-neg-r159b-dead-heap-store",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b06",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("str-x"), 11, 0, 0]]
            ),
            concat("xfn_r159b06@36: ", es)
        ],
        vec![
            "a64-neg-r159b-dead-copy-callee-saved",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b07",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![vec![sym("mov-rr"), 20, 11], vec![sym("stur-x"), 20, 29, -144]]
            ),
            concat("xfn_r159b07@37: ", es)
        ],
        vec![
            "a64-neg-r159b-dead-merge-tc",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b08",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("cbz"), 0, ".Lm"],
                    vec![sym("mov-rr"), 11, 28],
                    vec![sym("lbl"), ".Lm"],
                    vec![sym("stur-x"), 11, 29, -144]
                ]
            ),
            concat("xfn_r159b08@39: ", es)
        ],
        vec![
            "a64-neg-r159b-postcall-x17-tc",
            true,
            xav_a64_dump(
                "xfn_r159b09",
                vec![
                    vec![sym("lbl"), "xfn_r159b09"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("bl"), "rt_b_car"],
                    vec![sym("sub-i12"), 17, 17, 15],
                    vec![sym("movz"), 0, 0, 0],
                    vec![sym("str-x"), 0, 17, 320],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            concat("xfn_r159b09@6: ", un, "17")
        ],
        vec![
            "a64-neg-r159b-postcall-x16-tc",
            true,
            xav_a64_dump(
                "xfn_r159b10",
                vec![
                    vec![sym("lbl"), "xfn_r159b10"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("bl"), "rt_b_car"],
                    vec![sym("movz"), 0, 0, 0],
                    vec![sym("str-x"), 0, 16, 496],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            concat("xfn_r159b10@5: ", un, "16")
        ],
        vec![
            "a64-neg-r159b-postcall-x17-escape",
            true,
            xav_a64_r159b_call_fn("xfn_r159b11", vec![vec![sym("str-x"), 17, 0, 0]]),
            concat("xfn_r159b11@5: ", es)
        ],
        vec![
            "a64-neg-r159b-postcall-pair-spill",
            true,
            xav_a64_r159b_call_fn("xfn_r159b12", vec![vec![sym("stp-off"), 16, 17, 31, 0]]),
            concat("xfn_r159b12@5: ", es)
        ]
    ]
}

/// Negatives (R159b) on the receive and deliveries: a handler that tears down its frame and sets up another at a new x29
/// revives no lane (the entry marker names the handler's own frame), and an exact tag-4 constant (a closure no
/// allocation made) may not be delivered to a handler in x0 (rt_unwind_return by branch, conditional branch or call) or
/// in a multi-value lane of an inline catch unwind tail.
// local
fn xav_a64_neg_r159b_cases_b() -> Vec<Val> {
    let fc = "is a forged closure (an exact tag-4 constant)";
    vec![
        vec![
            "a64-neg-r159b-recv-frame-reset",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b13",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("ldp-off"), 17, 16, 28, 27],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("sub-i"), 31, 31, 32],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("cmp-r"), 16, 29],
                    vec![sym("movz"), 16, 7, 0],
                    vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                    vec![sym("csel"), 1, 1, 16, "gt"],
                    vec![sym("str-x"), 1, 0, 0],
                    vec![sym("bl"), "rt_err_catch_depth"],
                    vec![sym("brk"), 0]
                ]
            ),
            "xfn_r159b13@46: forbidden store escaping TC/frame/stack pointer to memory"
        ],
        vec![
            "a64-neg-r159b-twofn-throw-forged-clo-x0",
            true,
            xav_a64_r159b_dump2(xav_a64_w6_catch_fn(
                "xfn_r159bk21",
                vec![vec![sym("bl"), "xfn_r159bt21"]],
                vec![vec![sym("movz"), 1, 0, 0], vec![sym("bl"), "rt_call_clo"]]
            ), xav_a64_dump(
                "xfn_r159bt21",
                vec![
                    vec![sym("lbl"), "xfn_r159bt21"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 4, 0],
                    vec![sym("movk"), 0, 4096, 1],
                    vec![sym("b"), "rt_unwind_return"]
                ]
            )),
            concat("xfn_r159bt21@5: catch-return value x0 ", fc)
        ],
        vec![
            "a64-neg-r159b-tail-forged-clo-x1",
            true,
            xav_a64_dump(
                "xfn_r159b14",
                vec![
                    vec![sym("lbl"), "xfn_r159b14"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 1, 0],
                    vec![sym("movz"), 1, 4, 0],
                    vec![sym("movk"), 1, 4096, 1],
                    vec![sym("ldr-x"), 9, 28, 208],
                    vec![sym("cbz"), 9, "rt_unwind_return"],
                    vec![sym("movz"), 16, 2, 0],
                    vec![sym("str-x"), 16, 28, 216],
                    vec![sym("ldr-x"), 16, 9, 8],
                    vec![sym("str-x"), 16, 28, 224],
                    vec![sym("ldr-x"), 16, 9, 0],
                    vec![sym("str-x"), 16, 28, 208],
                    vec![sym("ldp-off"), 29, 16, 9, 1],
                    vec![sym("mov-rr"), 31, 16],
                    vec![sym("ldr-x"), 16, 9, 24],
                    vec![sym("br"), 16]
                ]
            ),
            concat("xfn_r159b14@14: catch unwind tail delivers a forged closure (an exact tag-4 constant) in x1")
        ],
        vec![
            "a64-neg-r159b-deliver-cbz-forged-clo",
            true,
            xav_a64_dump(
                "xfn_r159b15",
                vec![
                    vec![sym("lbl"), "xfn_r159b15"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 4, 0],
                    vec![sym("movk"), 0, 4096, 1],
                    vec![sym("cbz"), 4, "rt_unwind_return"],
                    vec![sym("movz"), 0, 0, 0],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            concat("xfn_r159b15@5: catch-return value x0 ", fc)
        ],
        vec![
            "a64-neg-r159b-deliver-bl-forged-clo",
            true,
            xav_a64_dump(
                "xfn_r159b16",
                vec![
                    vec![sym("lbl"), "xfn_r159b16"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 4, 0],
                    vec![sym("movk"), 0, 4096, 1],
                    vec![sym("bl"), "rt_unwind_return"],
                    vec![sym("brk"), 0]
                ]
            ),
            concat("xfn_r159b16@5: catch-return value x0 ", fc)
        ]
    ]
}

/// Positives (R159b): the compiled call staging that saves and restores a dead x11 around a TC extra-argument store after
/// a handler joins (through x29 and through a computed stack pointer), the save and restore of a dead x16 around a
/// large-offset frame store after a call, and a copy of a dead scratch register spilled and reloaded.
// local
fn xav_a64_r159b_pos_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-pos-r159b-staging-save-x11",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159bp1",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("stur-x"), 11, 29, -144],
                    vec![sym("ldur-x"), 11, 29, -16],
                    vec![sym("str-x"), 11, 28, 512],
                    vec![sym("ldur-x"), 11, 29, -144]
                ]
            )
        ],
        vec![
            "a64-pos-r159b-staging-save-x11-sp",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159bp2",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("sub-i"), 17, 29, 144],
                    vec![sym("str-x"), 11, 17, 0],
                    vec![sym("str-x"), 0, 28, 512],
                    vec![sym("sub-i"), 11, 29, 144],
                    vec![sym("ldr-x"), 11, 11, 0]
                ]
            )
        ],
        vec![
            "a64-pos-r159b-large-off-save-x16",
            true,
            xav_a64_r159b_call_fn("xfn_r159bp3", vec![
                vec![sym("stur-x"), 0, 29, -8],
                vec![sym("ldur-x"), 17, 29, -8],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("str-x"), 16, 31, 0],
                vec![sym("sub-i"), 16, 29, 24],
                vec![sym("str-x"), 17, 16, 0],
                vec![sym("ldr-x"), 16, 31, 0],
                vec![sym("add-i"), 31, 31, 16],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("str-x"), 16, 31, 0],
                vec![sym("sub-i"), 16, 29, 32],
                vec![sym("str-x"), 17, 16, 0],
                vec![sym("ldr-x"), 16, 31, 0],
                vec![sym("add-i"), 31, 31, 16]
            ])
        ],
        vec![
            "a64-pos-r159b-dead-copy-spill",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159bp4",
                vec![vec![sym("bl"), "rt_b_car"]],
                vec![
                    vec![sym("mov-rr"), 12, 11],
                    vec![sym("stur-x"), 12, 29, -144],
                    vec![sym("ldur-x"), 12, 29, -144]
                ]
            )
        ]
    ]
}

/// A framed function with 32 bytes of locals that runs `body` before its epilogue (no call).
// local
fn xav_a64_r159c_fn(fname: String, body: Vec<Val>) -> Vec<Val> {
    xav_a64_dump(
        fname,
        append(
            vec![
                vec![sym("lbl"), fname],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 32]
            ],
            append(
                body,
                vec![vec![sym("mov-rr"), 31, 29], vec![sym("ldp-post"), 29, 30, 31, 2], vec![sym("ret")]]
            )
        )
    )
}

/// Negatives (R159c) on sp bounces: a dead scratch spill (stack-word bit 4) or a static label address spill (bit 2)
/// keeps its mark when sp rises over it and falls back (add-i / add-i12 / add-ext / ldp-post / mov sp, x29 / a call /
/// the unwinder), so the reload is still an unknown-offset pointer, a refused FP/SIMD reload or a static address, and a
/// stale reload below sp never regains the dead-spill permission.
// local
fn xav_a64_neg_r159c_cases() -> Vec<Val> {
    let uw = "read of unwritten stack bytes";
    let bnc = vec![vec![sym("add-i"), 31, 31, 16], vec![sym("sub-i"), 31, 31, 16]];
    let esc = vec![
        vec![sym("sub-i12"), 17, 17, 15],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("str-x"), 0, 17, 320],
        vec![sym("str-x"), 0, 17, 496]
    ];
    vec![
        vec![
            "a64-neg-r159c-postcall-x17-bounce",
            None,
            xav_a64_r159b_call_fn("xfn_r159c01", append(vec![vec![sym("str-x"), 17, 31, 0]], append(bnc, cons(vec![sym("ldr-x"), 17, 31, 0], esc)))),
            concat("xfn_r159c01@8: ", uw)
        ],
        vec![
            "a64-neg-r159c-handler-x17-bounce",
            None,
            xav_a64_w6_catch_fn(
                "xfn_r159c02",
                vec![vec![sym("bl"), "rt_b_car"]],
                append(vec![vec![sym("str-x"), 17, 31, 0]], append(bnc, cons(vec![sym("ldr-x"), 17, 31, 0], esc)))
            ),
            concat("xfn_r159c02@39: ", uw)
        ],
        vec![
            "a64-neg-r159c-twofn-fp-x11-bounce",
            None,
            xav_a64_r159b_throw("xfn_r159ct03", vec![vec![sym("ldr-x"), 11, 29, 0]], "xfn_r159bk03", append(
                vec![vec![sym("str-x"), 11, 31, 0]],
                append(
                    bnc,
                    vec![vec![sym("ldr-x"), 11, 31, 0], vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 11, 8]]
                )
            )),
            concat("xfn_r159bk03@39: ", uw)
        ],
        vec![
            "a64-neg-r159c-bounce-fp-reload",
            None,
            xav_a64_r159b_call_fn("xfn_r159c04", append(
                vec![vec![sym("str-x"), 17, 31, 0]],
                append(
                    bnc,
                    vec![
                        vec![sym("ldr-d"), 0, 31, 0],
                        vec![sym("fmov-xd"), 1, 0],
                        vec![sym("sub-i12"), 1, 1, 15],
                        vec![sym("movz"), 0, 0, 0],
                        vec![sym("str-x"), 0, 1, 320]
                    ]
                )
            )),
            concat("xfn_r159c04@8: ", uw)
        ],
        vec![
            "a64-neg-r159c-label-spill-bounce",
            None,
            xav_a64_r159c_fn("xfn_r159c05", append(
                vec![vec![sym("adr-lbl"), 1, "xfn_r159c05"], vec![sym("str-x"), 1, 31, 0]],
                append(
                    bnc,
                    vec![vec![sym("ldr-x"), 1, 31, 0], vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 1, 0]]
                )
            )),
            concat("xfn_r159c05@8: ", uw)
        ],
        vec![
            "a64-neg-r159c-ldp-post-bounce",
            None,
            xav_a64_r159b_call_fn("xfn_r159c06", append(
                vec![
                    vec![sym("str-x"), 17, 31, 0],
                    vec![sym("ldp-post"), 1, 2, 31, 2],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("ldr-x"), 17, 31, 0]
                ],
                esc
            )),
            concat("xfn_r159c06@6: ", uw)
        ],
        vec![
            "a64-neg-r159c-mov-sp-fp-bounce",
            None,
            xav_a64_r159b_call_fn("xfn_r159c07", append(
                vec![
                    vec![sym("str-x"), 17, 31, 0],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("sub-i"), 31, 31, 32],
                    vec![sym("ldr-x"), 17, 31, 0]
                ],
                esc
            )),
            concat("xfn_r159c07@8: ", uw)
        ],
        vec![
            "a64-neg-r159c-bounce-return-x0",
            None,
            xav_a64_r159b_call_fn("xfn_r159c08", append(vec![vec![sym("str-x"), 17, 31, 0]], append(bnc, vec![vec![sym("ldr-x"), 0, 31, 0]]))),
            concat("xfn_r159c08@8: ", uw)
        ],
        vec![
            "a64-neg-r159c-add-i12-bounce",
            None,
            xav_a64_dump(
                "xfn_r159c09",
                append(
                    vec![
                        vec![sym("lbl"), "xfn_r159c09"],
                        vec![sym("stp-pre"), 29, 30, 31, -2],
                        vec![sym("mov-rr"), 29, 31],
                        vec![sym("sub-i12"), 31, 31, 1],
                        vec![sym("bl"), "rt_b_car"],
                        vec![sym("str-x"), 17, 31, 0],
                        vec![sym("add-i12"), 31, 31, 1],
                        vec![sym("sub-i12"), 31, 31, 1],
                        vec![sym("ldr-x"), 17, 31, 0]
                    ],
                    append(
                        esc,
                        vec![vec![sym("mov-rr"), 31, 29], vec![sym("ldp-post"), 29, 30, 31, 2], vec![sym("ret")]]
                    )
                )
            ),
            concat("xfn_r159c09@8: ", uw)
        ],
        vec![
            "a64-neg-r159c-add-ext-bounce",
            None,
            xav_a64_r159b_call_fn("xfn_r159c10", append(
                vec![
                    vec![sym("str-x"), 17, 31, 0],
                    vec![sym("movz"), 9, 16, 0],
                    vec![sym("add-ext"), 31, 31, 9],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("ldr-x"), 17, 31, 0]
                ],
                esc
            )),
            concat("xfn_r159c10@9: ", uw)
        ],
        vec![
            "a64-neg-r159c-below-sp-reload-respill",
            None,
            xav_a64_r159b_call_fn("xfn_r159c11", vec![
                vec![sym("str-x"), 17, 31, 0],
                vec![sym("add-i"), 31, 31, 16],
                vec![sym("ldur-x"), 17, 31, -16],
                vec![sym("str-x"), 17, 31, 0]
            ]),
            "xfn_r159c11@8: forbidden store escaping TC/frame/stack pointer to memory"
        ],
        vec![
            "a64-neg-r159c-call-between-bounce",
            None,
            xav_a64_r159b_call_fn("xfn_r159c12", append(
                vec![
                    vec![sym("str-x"), 17, 31, 0],
                    vec![sym("add-i"), 31, 31, 16],
                    vec![sym("bl"), "rt_b_car"],
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("ldr-x"), 17, 31, 0]
                ],
                esc
            )),
            concat("xfn_r159c12@9: ", uw)
        ],
        vec![
            "a64-neg-r159c-label-pair-bounce",
            None,
            xav_a64_r159c_fn("xfn_r159c13", append(
                vec![vec![sym("adr-lbl"), 1, "xfn_r159c13"], vec![sym("stp-off"), 1, 1, 31, 0]],
                append(
                    bnc,
                    vec![vec![sym("ldp-off"), 2, 3, 31, 0], vec![sym("movz"), 0, 0, 0], vec![sym("str-x"), 0, 3, 0]]
                )
            )),
            concat("xfn_r159c13@8: ", uw)
        ],
        vec![
            "a64-neg-r159c-unwind-releases-label",
            None,
            xav_a64_w6_catch_fn(
                "xfn_r159c14",
                vec![
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("adr-lbl"), 3, "xfn_r159c14"],
                    vec![sym("str-x"), 3, 31, 0],
                    vec![sym("bl"), "rt_b_car"],
                    vec![sym("add-i"), 31, 31, 16]
                ],
                vec![
                    vec![sym("sub-i"), 31, 31, 16],
                    vec![sym("ldr-x"), 3, 31, 0],
                    vec![sym("movz"), 0, 0, 0],
                    vec![sym("str-x"), 0, 3, 0],
                    vec![sym("add-i"), 31, 31, 16]
                ]
            ),
            concat("xfn_r159c14@41: ", uw)
        ],
        vec![
            "a64-neg-r159c-released-word-not-eligible",
            None,
            xav_a64_r159c_fn("xfn_r159c18", append(
                vec![vec![sym("str-x"), 0, 31, 0]],
                append(
                    bnc,
                    vec![vec![sym("ldr-x"), 0, 31, 0], vec![sym("movz"), 1, 0, 0], vec![sym("bl"), "rt_call_clo"]]
                )
            )),
            concat("xfn_r159c18@7: ", uw)
        ]
    ]
}

/// Negatives (R159c) on forged closure constants: `movn` and a `movk` at halfword 3 or on a `movn` word keep an exact
/// 48-bit sign-extended constant, so a tag-4 word built without ALU ops is no deliverable caught value.
// local
fn xav_a64_neg_r159c_cases_b() -> Vec<Val> {
    let fc = "catch-return value x0 is a forged closure (an exact tag-4 constant)";
    vec![
        vec![
            "a64-neg-r159c-forged-movk-hw3",
            None,
            xav_a64_dump(
                "xfn_r159c15",
                vec![
                    vec![sym("lbl"), "xfn_r159c15"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 4, 0],
                    vec![sym("movk"), 0, 4096, 1],
                    vec![sym("movk"), 0, 0, 3],
                    vec![sym("b"), "rt_unwind_return"]
                ]
            ),
            concat("xfn_r159c15@6: ", fc)
        ],
        vec![
            "a64-neg-r159c-forged-movn",
            None,
            xav_a64_dump(
                "xfn_r159c16",
                vec![
                    vec![sym("lbl"), "xfn_r159c16"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movn"), 0, 3, 0],
                    vec![sym("b"), "rt_unwind_return"]
                ]
            ),
            concat("xfn_r159c16@4: ", fc)
        ],
        vec![
            "a64-neg-r159c-forged-movn-movk",
            None,
            xav_a64_dump(
                "xfn_r159c17",
                vec![
                    vec![sym("lbl"), "xfn_r159c17"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movn"), 0, 0, 0],
                    vec![sym("movk"), 0, 65532, 0],
                    vec![sym("b"), "rt_unwind_return"]
                ]
            ),
            concat("xfn_r159c17@5: ", fc)
        ],
        vec![
            "a64-neg-r159c-movn-movk-sp-sign",
            None,
            xav_a64_r159c_fn("xfn_r159c19", vec![vec![sym("movn"), 9, 0, 0], vec![sym("movk"), 9, 65520, 0], vec![sym("sub-ext"), 31, 31, 9]]),
            "xfn_r159c19@6: unaligned or out-of-range sp ext adjustment"
        ]
    ]
}

/// Positives (R159c): exact non-tag-4 `movn` / halfword-3 constants are deliverable, and a dead x16 save slot that sp
/// released and re-exposed is clean again once rewritten whole.
// local
fn xav_a64_r159c_pos_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-pos-r159c-deliver-movn",
            true,
            xav_a64_dump(
                "xfn_r159cp1",
                vec![
                    vec![sym("lbl"), "xfn_r159cp1"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movn"), 0, 0, 0],
                    vec![sym("b"), "rt_unwind_return"]
                ]
            )
        ],
        vec![
            "a64-pos-r159c-deliver-movk-hw3",
            true,
            xav_a64_dump(
                "xfn_r159cp2",
                vec![
                    vec![sym("lbl"), "xfn_r159cp2"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("movz"), 0, 8, 0],
                    vec![sym("movk"), 0, 0, 3],
                    vec![sym("b"), "rt_unwind_return"]
                ]
            )
        ],
        vec![
            "a64-pos-r159c-released-dead-slot-rewritten",
            true,
            xav_a64_r159b_call_fn("xfn_r159cp3", vec![
                vec![sym("stur-x"), 0, 29, -8],
                vec![sym("ldur-x"), 17, 29, -8],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("str-x"), 16, 31, 0],
                vec![sym("sub-i"), 16, 29, 24],
                vec![sym("str-x"), 17, 16, 0],
                vec![sym("ldr-x"), 16, 31, 0],
                vec![sym("add-i"), 31, 31, 16],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("movz"), 1, 5, 0],
                vec![sym("str-x"), 1, 31, 0],
                vec![sym("ldr-x"), 2, 31, 0],
                vec![sym("str-x"), 2, 28, 512],
                vec![sym("add-i"), 31, 31, 16]
            ])
        ]
    ]
}

