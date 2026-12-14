% [Alien pure view (erlang) | 43 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_amir_cat_segs/2, xav_amir_catch_enter_seq/3, xav_amir_catch_exit_seq/0, xav_amir_catch_ret_tail_seq/1, xav_amir_catch_arena_seq/0]).

%% Helper for AIR negative MIR cases carrying explicit 6th-element jump-table target metadata.
% @macro
xav_amir_neg_jtbl(Name, FnLbl, MetaNgc, Noguard, Jtbls, Insts) ->
    [cons, Name, [list, [quote, 'xa-air-mir-dump'], "neg", nil, nil, [list, [list, FnLbl, MetaNgc, 80, Noguard, ([list] ++ Insts), Jtbls]]]].

%% Helper for AIR negative MIR cases assembled from instruction segments (lists of instructions, such as
%% xav-amir-catch-enter-seq), concatenated in order into one function like xav-amir-neg.
% @macro
xav_amir_neg_segs(Name, FnLbl, MetaNgc, Noguard, Segs) ->
    [cons, Name, [list, [quote, 'xa-air-mir-dump'], "neg", nil, nil, [list, [list, FnLbl, MetaNgc, 80, Noguard, ['xav-amir-cat-segs', ([list] ++ Segs), nil]]]]].

%% Concatenate the instruction lists `segs` in order (onto the reversed prefix `acc`).
% -spec xav_amir_cat_segs(list(), list()) -> list().
xav_amir_cat_segs(Segs, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> lists:reverse(Acc);
        false -> xav_amir_cat_segs(al_cdr(Segs), xav_rev_append(al_car(Segs), Acc))
    end.

%% The compiled h.catch.enter sequence through rax/rcx/rdx: test gs:[208], take `ctop + 32` on a non-empty chain
%% (depth-checked against gs:[0] + 63392) or gs:[0] + 8704 on an empty one, fill the record with the handler local
%% label `h` and install it; `l1` and `l2` name its two internal local labels.
% -spec xav_amir_catch_enter_seq(any(), any(), any()) -> list().
xav_amir_catch_enter_seq(H, L1, L2) ->
    [
        [70, 1, 208],
        [10, 1, 0],
        [5, "e", L1],
        [14, 2, 1, 32],
        [70, 0, 0],
        [11, 0, 63392],
        [22, 2, 0],
        [5, "ae", "rt_err_catch_depth"],
        [7, L2],
        [0, L1],
        [70, 2, 0],
        [11, 2, 8704],
        [0, L2],
        [3, 2, 0, 1],
        [3, 2, 8, 5],
        [3, 2, 16, 4],
        [15, 0, H],
        [3, 2, 24, 0],
        [71, 208, 2]
    ].

%% The compiled h.catch.exit sequence: gs:[208] := the innermost record's prev link.
% -spec xav_amir_catch_exit_seq() -> list().
xav_amir_catch_exit_seq() ->
    [[70, 11, 208], [2, 11, 11, 0], [71, 208, 11]].

%% The compiled multi-value h.catch-ret unwind tail delivering `k` values (xav-amir-catch-ret-tail-p).
% -spec xav_amir_catch_ret_tail_seq(any()) -> list().
xav_amir_catch_ret_tail_seq(K) ->
    [
        [4, 11, K],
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
    ].

%% The compiled multi-value h.catch-ret arena-unwind block (xav-amir-catch-arena-unwind-p).
% -spec xav_amir_catch_arena_seq() -> list().
xav_amir_catch_arena_seq() ->
    [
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
    ].

%% Negative suite group 01, suite entries 1-13 (section A: AIR-H/AIR-L CFG, SSA dominance and Rule P1 fault injections), in original order.
% local
% -spec xav_air_neg_group_01() -> list().
xav_air_neg_group_01() ->
    [
        al_cons("air-neg-missing-term", [
            'air-module',
            m,
            [func, f, [[x, val]], '->', [val], [block, entry, [[x, val]], ['=', [v0, i64], ['l.val.bits', x]]]]
        ]),
        al_cons("air-neg-mid-block-term", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], [ret, x], ['=', [v0, i64], ['l.val.bits', x]], [ret, x]]
            ]
        ]),
        al_cons("air-neg-bad-jump-target", [
            'air-module',
            m,
            [func, f, [[x, val]], '->', [val], [block, entry, [[x, val]], [jump, nonexistent_blk]]]
        ]),
        al_cons("air-neg-bad-br-target", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [c, b1], ['l.eq', [i, 1], [i, 1]]], [br, c, ok_blk, missing_else]],
                [block, ok_blk, nil, [ret, x]]
            ]
        ]),
        al_cons("air-neg-bad-block-arity", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], [jump, join, x, x]],
                [block, join, [[y, val]], [ret, y]]
            ]
        ]),
        al_cons("air-neg-dup-ssa-def", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [v0, i64], ['l.val.bits', x]],
                    ['=', [v0, i64], ['l.add', v0, [i, 1]]],
                    [ret, x]
                ]
            ]
        ]),
        al_cons("air-neg-undef-ssa-use", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [v0, i64], ['l.add', ghost_var, [i, 1]]], [ret, x]]
            ]
        ]),
        al_cons("air-neg-non-dom-use", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [c, b1], ['l.eq', [i, 1], [i, 1]]], [br, c, left, right]],
                [block, left, nil, ['=', [lv, i64], ['l.val.bits', x]], [jump, merge]],
                [block, right, nil, [jump, merge]],
                [block, merge, nil, ['=', [bad, i64], ['l.add', lv, [i, 1]]], [ret, x]]
            ]
        ]),
        al_cons("air-neg-p1-ptr-across-safepoint", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [w, i64], ['l.load', [type, i64], p, [i, 0]]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-p1-untagged-alloc", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.alloc', [i, 24], [i, 0]]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-p1-ptr-passed-to-call", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_print], p]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-p1-ptr-tailcall", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [p, ptr], ['l.addr', x]], ['tailcall.rt', [sym, rt_b_print], p]]
            ]
        ]),
        al_cons("air-neg-p1-lying-callee-attrs", [
            'air-module',
            m,
            [
                func,
                g,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [c, val], ['h.cons', x, x]], [ret, c]]
            ],
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['=', [r, val], [call, [sym, g], x]],
                    ['=', [w, i64], ['l.load', [type, i64], p, [i, 0]]],
                    [ret, r]
                ]
            ]
        ])
    ].

%% Negative suite group 02, suite entries 14-34 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
% local
% -spec xav_air_neg_group_02() -> list().
xav_air_neg_group_02() ->
    [
        xav_amir_neg("air-mir-neg-fallthrough-eof", "xfn_aneg12", 0, true, [0, "xfn_aneg12"], [4, 0, 8]),
        xav_amir_neg(
            "air-mir-neg-bad-jmp-target",
            "xfn_aneg13",
            0,
            true,
            [0, "xfn_aneg13"],
            [7, 9999],
            [21]
        ),
        xav_amir_neg("air-mir-neg-missing-guard", "xfn_aneg14", 0, nil, [0, "xfn_aneg14"], [4, 0, 8], [21]),
        xav_amir_neg(
            "air-mir-neg-stack-merge",
            "xfn_aneg15",
            0,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
        xav_amir_neg_jtbl(
            "air-mir-neg-jtbl-clobber-spoof",
            "xfn_aneg25",
            1,
            true,
            [["xjtbl_0", "xjta_0"]],
            [[0, "xfn_aneg25"], [18, 5], [1, 5, 4], [20, 1], [18, 3], [12, 4, 64], [4, 0, 0], [15, 11, "xjtbl_0"], [44, 11, 11, 0], [4, 11, 12345], [60, 11], [0, "xjta_0"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-fx-guard-self-fallthrough",
            "xfn_aneg26",
            2,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
    ].

%% Negative suite group 03, suite entries 35-53 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
% local
% -spec xav_air_neg_group_03() -> list().
xav_air_neg_group_03() ->
    [
        xav_amir_neg(
            "air-mir-neg-call-clobbered-rcx-gc-slot",
            "xfn_aneg31",
            2,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
    ].

%% Negative suite group 04, suite entries 54-68 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
% local
% -spec xav_air_neg_group_04() -> list().
xav_air_neg_group_04() ->
    [
        xav_amir_neg(
            "air-mir-neg-gcd-count-above-limit",
            "xfn_aneg50",
            60,
            true,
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
            true,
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
            true,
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
            true,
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
        al_cons("air-neg-catch-nonhandler", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['h.catch.enter', [blk, hnd]], ['h.catch.exit'], [ret, x]],
                [block, hnd, [[y, val]], [ret, y]]
            ]
        ]),
        al_cons("air-neg-catch-ptr-param", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['h.catch.enter', [blk, hnd]], ['h.catch.exit'], [ret, x]],
                [block, hnd, [[p, ptr]], [attrs, handler], [ret, x]]
            ]
        ]),
        xav_amir_neg(
            "air-mir-neg-untag-rbp-launder",
            "xfn_aneg55",
            2,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
    ].

%% Negative suite group 05, suite entries 69-80 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
% local
% -spec xav_air_neg_group_05() -> list().
xav_air_neg_group_05() ->
    [
        xav_amir_neg(
            "air-mir-neg-n22-tail-missing-jmp",
            "xfn_aneg64",
            3,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
        xav_amir_neg_jtbl(
            "air-mir-neg-jtbl-own-arm-raw",
            "xfn_aneg69",
            2,
            true,
            [["xjtbl_3", "xjtd_1", "xjta_2"], ["xjtbl_6", "xjtd_4", "xjta_5"]],
            [[0, "xfn_aneg69"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 0], [15, 11, "xjtbl_3"], [44, 11, 11, 0], [60, 11], [0, "xjtd_1"], [7, ".Lj69"], [0, "xjta_2"], [7, ".Lj69"], [0, ".Lj69"], [4, 0, 13], [4, 1, 0], [15, 11, "xjtbl_6"], [44, 11, 11, 1], [60, 11], [0, "xjtd_4"], [7, ".Le69"], [0, "xjta_5"], [3, 5, -24, 0], [9, "rt_b_cons"], [7, ".Le69"], [0, ".Le69"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg_jtbl(
            "air-mir-neg-jtbl-alias-raw",
            "xfn_aneg70",
            2,
            true,
            [["xjtbl_4", "xjtd_2", "xjta_3", "xjta_b_1"]],
            [[0, "xfn_aneg70"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 0], [15, 11, "xjtbl_4"], [44, 11, 11, 0], [4, 0, 13], [60, 11], [0, "xjtd_2"], [7, ".Le70"], [0, "xjta_3"], [7, ".Le70"], [0, "xjta_b_1"], [3, 5, -24, 0], [9, "rt_b_cons"], [7, ".Le70"], [0, ".Le70"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        ["air-mir-neg-cond-tail-framed" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                ["xfn_actgt71", 0, 80, true, [[0, "xfn_actgt71"], [4, 0, 8], [21]]],
                [
                    "xfn_aneg71",
                    3,
                    80,
                    true,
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
        ]],
        ["air-mir-neg-cond-tail-rbp-saved" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                ["xfn_actgt72", 0, 80, true, [[0, "xfn_actgt72"], [4, 0, 8], [21]]],
                [
                    "xfn_aneg72",
                    0,
                    80,
                    true,
                    [[0, "xfn_aneg72"], [18, 5], [13, 7, 7], [5, "e", "xfn_actgt72"], [19, 5], [4, 0, 8], [21]]
                ]
            ]
        ]],
        ["air-mir-neg-cond-tail-dirty-rbx" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                ["xfn_actgt73", 0, 80, true, [[0, "xfn_actgt73"], [4, 0, 8], [21]]],
                [
                    "xfn_aneg73",
                    1,
                    80,
                    true,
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
        ]],
        xav_amir_neg(
            "air-mir-neg-cond-tail-not-entry",
            "xfn_aneg74",
            0,
            true,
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
            true,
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
    ].

%% Negative suite group 06, suite entries 81-97 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
% local
% -spec xav_air_neg_group_06() -> list().
xav_air_neg_group_06() ->
    [
        xav_amir_neg(
            "air-mir-neg-r203-rbp0-launder",
            "xfn_aneg76",
            2,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
            [0, "xfn_aneg84"],
            [99999999999999999999999999999999, 1],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-shape-bigint-meta-ngc",
            "xfn_aneg85",
            99999999999999999999999999999999,
            true,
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
            true,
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
            true,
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
        xav_amir_neg_jtbl(
            "air-mir-neg-jtbl-meta-unaccounted-arm",
            "xfn_aneg88",
            2,
            true,
            [["xjtbl_3", "xjta_2"]],
            [[0, "xfn_aneg88"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 13], [15, 11, "xjtbl_3"], [44, 11, 11, 0], [60, 11], [0, "xjta_2"], [7, ".Le88"], [0, "xjta_5"], [3, 5, -24, 0], [9, "rt_b_cons"], [7, ".Le88"], [0, ".Le88"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg_jtbl(
            "air-mir-neg-jtbl-meta-missing-table",
            "xfn_aneg89",
            2,
            true,
            nil,
            [[0, "xfn_aneg89"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 8], [15, 11, "xjtbl_3"], [44, 11, 11, 0], [60, 11], [0, "xjta_2"], [7, ".Le89"], [0, ".Le89"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg_jtbl(
            "air-mir-neg-jtbl-meta-unreached-table",
            "xfn_aneg90",
            2,
            true,
            [["xjtbl_3", "xjta_2"], ["xjtbl_99", "xjta_5"]],
            [[0, "xfn_aneg90"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 13], [15, 11, "xjtbl_3"], [44, 11, 11, 0], [60, 11], [0, "xjta_2"], [7, ".Le90"], [0, "xjta_5"], [3, 5, -24, 0], [9, "rt_b_cons"], [7, ".Le90"], [0, ".Le90"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg_jtbl(
            "air-mir-neg-jtbl-meta-unknown-target",
            "xfn_aneg91",
            2,
            true,
            [["xjtbl_3", "xjta_2", "xjta_999"]],
            [[0, "xfn_aneg91"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 8], [15, 11, "xjtbl_3"], [44, 11, 11, 0], [60, 11], [0, "xjta_2"], [7, ".Le91"], [0, ".Le91"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-imul-mov-imm-param",
            "xfn_aneg92",
            2,
            true,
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
    ].

%% Negative suite group 07, suite entries 98-116 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
% local
% -spec xav_air_neg_group_07() -> list().
xav_air_neg_group_07() ->
    [
        xav_amir_neg(
            "air-mir-neg-imul-mov-imm-any",
            "xfn_aneg93b",
            2,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
    ].

%% Negative suite group 08, suite entries 117-134 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
% local
% -spec xav_air_neg_group_08() -> list().
xav_air_neg_group_08() ->
    [
        xav_amir_neg(
            "air-mir-neg-deep-movsd-reload",
            "xfn_aneg112",
            2,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
    ].

%% Negative suite group 09, suite entries 135-152 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
% local
% -spec xav_air_neg_group_09() -> list().
xav_air_neg_group_09() ->
    [
        xav_amir_neg(
            "air-mir-neg-rdtsc-launder",
            "xfn_aneg133",
            2,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
        ["air-mir-neg-empty-air-with-mir" | [
            'xa-air-mir-dump',
            "neg",
            ['air-module', m],
            nil,
            [
                [
                    "xfn_aneg143",
                    2,
                    80,
                    true,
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
        ]],
        xav_amir_neg(
            "air-mir-neg-fx-guard-rbp-copy",
            "xfn_aneg144",
            2,
            true,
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
            true,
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
            true,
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
            true,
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
    ].

%% Negative suite group 10, suite entries 153-167 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order.
% local
% -spec xav_air_neg_group_10() -> list().
xav_air_neg_group_10() ->
    [
        xav_amir_neg(
            "air-mir-neg-copy-eq-handler-path",
            "xfn_aneg148",
            2,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
    ].

%% Negative suite group 11, suite entries 168-182 (section C: AIR type discipline behind Rule P1), in original order.
% local
% -spec xav_air_neg_group_11() -> list().
xav_air_neg_group_11() ->
    [
        al_cons("air-neg-r16-addr-dst-i64", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, i64], ['l.addr', x]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [w, i64], ['l.load', [type, i64], p, [i, 0]]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-r16-addr-dst-val", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, val], ['l.addr', x]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [w, i64], ['l.load', [type, i64], p, [i, 0]]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-r16-unknown-op", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['=', [r, val], ['h.bogus.alloc', x, x]],
                    ['=', [w, i64], ['l.load', [type, i64], p, [i, 0]]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-r16-priv-ptr-launder", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['=', [q, i64], ['l.ptr.to.i64', p]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [p2, ptr], ['l.i64.to.ptr', q]],
                    ['=', [w, i64], ['l.load', [type, i64], p2, [i, 0]]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-r16-priv-val-from-bits", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [q, i64], ['l.val.bits', x]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [x2, val], ['l.val.from.i64', q]],
                    [ret, x2]
                ]
            ]
        ]),
        al_cons("air-neg-r16-edge-ptr-to-i64", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [p, ptr], ['l.addr', x]], [jump, nxt, p]],
                [
                    block,
                    nxt,
                    [[p2, i64]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [w, i64], ['l.load', [type, i64], p2, [i, 0]]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-r16-ret-raw-bits", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [q, i64], ['l.val.bits', x]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    [ret, q]
                ]
            ]
        ]),
        al_cons("air-neg-r16-call-arg-type", [
            'air-module',
            m,
            [func, g, [[y, val]], '->', [val], [block, entry, [[y, val]], [ret, y]]],
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [q, i64], ['l.val.bits', x]],
                    ['=', [r, val], [call, [sym, g], q]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-r16-br-val-cond", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], [br, x, yes, no]],
                [block, yes, nil, [ret, x]],
                [block, no, nil, [ret, x]]
            ]
        ]),
        al_cons("air-neg-r16-entry-extra-param", [
            'air-module',
            m,
            [func, f, [[x, val]], '->', [val], [block, entry, [[x, val], [y, val]], [ret, y]]]
        ]),
        al_cons("air-neg-r16-tag-non-ptr", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [q, i64], ['l.val.bits', x]],
                    ['=', [v, val], ['l.tag', q, [i, 1]]],
                    [ret, v]
                ]
            ]
        ]),
        al_cons("air-neg-r16-const-ptr-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['h.const', [i, 8]]],
                    ['=', [v, val], ['l.tag', p, [i, 1]]],
                    [ret, v]
                ]
            ]
        ]),
        al_cons("air-neg-r16-op-arity", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [s, val], ['h.add', x, x, x]], [ret, s]]
            ]
        ]),
        al_cons("air-neg-r16-empty-dump", ['xa-air-mir-dump', "neg", nil, nil, nil]),
        al_cons("air-neg-r16-unknown-item", [
            'air-module',
            m,
            [junk, 1],
            [func, f, [[x, val]], '->', [val], [block, entry, [[x, val]], [ret, x]]]
        ])
    ].

%% Negative suite group 12, suite entries 183-184 (section C: AIR type discipline behind Rule P1), in original order.
% local
% -spec xav_air_neg_group_12() -> list().
xav_air_neg_group_12() ->
    [
        xav_amir_neg(
            "air-mir-neg-r16-bigint-imm64",
            "xfn_aneg171",
            0,
            true,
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
        al_cons("air-neg-r16-ptr-through-memory", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['l.store', [type, ptr], x, [i, 8], p],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [p2, ptr], ['l.load', [type, ptr], x, [i, 8]]],
                    ['=', [w, i64], ['l.load', [type, i64], p2, [i, 0]]],
                    [ret, r]
                ]
            ]
        ])
    ].

%% Negative suite group 13, suite entries 185-197 (section D: rev-1 R26 and follow-up type-discipline holes), in original order.
% local
% -spec xav_air_neg_group_13() -> list().
xav_air_neg_group_13() ->
    [
        al_cons("air-neg-r26-h1-ptr-via-i64-memory", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['l.store', [type, i64], x, [i, 8], p],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [p2, ptr], ['l.load', [type, i64], x, [i, 8]]],
                    ['=', [w, i64], ['l.load', [type, i64], p2, [i, 0]]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-r26-h1-load-ptr-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p2, ptr], ['l.load', [type, i64], x, [i, 8]]],
                    ['=', [v, val], ['l.tag', p2, [i, 1]]],
                    [ret, v]
                ]
            ]
        ]),
        al_cons("air-neg-r26-h1-xchg-ptr", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['=', [o, i64], ['l.xchg', [type, i64], x, [i, 8], p], [ord, sc]],
                    [ret, x]
                ]
            ]
        ]),
        al_cons("air-neg-r26-h2-tc-ptr-launder", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['l.tc.store', [i, 0], p],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [p2, ptr], ['l.tc.load', [i, 0]]],
                    ['=', [w, i64], ['l.load', [type, i64], p2, [i, 0]]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-r26-h2-tc-public-slot-ptr", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['l.tc.store', [sym, 'mv-count'], p],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [p2, ptr], ['l.tc.load', [sym, 'mv-count']]],
                    ['=', [w, i64], ['l.load', [type, i64], p2, [i, 0]]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-r26-h2-tc-ptr-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p2, ptr], ['l.tc.load', [sym, 'mv-count']]],
                    ['=', [v, val], ['l.tag', p2, [i, 1]]],
                    [ret, v]
                ]
            ]
        ]),
        al_cons("air-neg-r26-h2-tc-scanned-raw", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [q, i64], ['l.val.bits', x]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['l.tc.store', [sym, 'extra-args'], [i, 0], q],
                    ['=', [x2, val], ['l.tc.load', [sym, 'extra-args'], [i, 0]]],
                    [ret, x2]
                ]
            ]
        ]),
        al_cons("air-neg-r26-h2-tc-privileged-slot", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [h, i64], ['l.tc.load', [sym, 'nursery-start']]], [ret, x]]
            ]
        ]),
        al_cons("air-neg-r26-h3-bitcast-val", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [q, i64], ['l.val.bits', x]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [x2, val], ['l.bitcast', q]],
                    [ret, x2]
                ]
            ]
        ]),
        al_cons("air-neg-r26-h3-raw-int-ptr", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['=', [q, i64], ['l.add', p, [i, 0]]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [x2, val], ['l.add', q, [i, 0]]],
                    [ret, x2]
                ]
            ]
        ]),
        al_cons("air-neg-r26-h3-raw-int-val-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [q, i64], ['l.val.bits', x]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [x2, val], ['l.add', q, [i, 0]]],
                    [ret, x2]
                ]
            ]
        ]),
        al_cons("air-neg-r26-h3-select-val", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [q, i64], ['l.val.bits', x]],
                    ['=', [c, b1], ['l.eq', q, q]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [x2, val], ['l.select', c, q, q]],
                    [ret, x2]
                ]
            ]
        ]),
        al_cons("air-neg-r26-m1-tailcall-ret-type", [
            'air-module',
            m,
            [
                func,
                g,
                [[y, val]],
                '->',
                [i64],
                [block, entry, [[y, val]], ['=', [q, i64], ['l.val.bits', y]], [ret, q]]
            ],
            [func, f, [[x, val]], '->', [val], [block, entry, [[x, val]], [tailcall, [sym, g], x]]]
        ])
    ].

%% Negative suite group 14, suite entries 198-211 (section D: rev-1 R26 and follow-up type-discipline holes), in original order.
% local
% -spec xav_air_neg_group_14() -> list().
xav_air_neg_group_14() ->
    [
        al_cons("air-neg-r26-l1-call-rt-ptr-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['call.rt', [sym, rt_b_car], x]],
                    ['=', [v, val], ['l.tag', p, [i, 1]]],
                    [ret, v]
                ]
            ]
        ]),
        al_cons("air-neg-r26-l1-call-clo-ptr-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['call.clo', x, x]],
                    ['=', [v, val], ['l.tag', p, [i, 1]]],
                    [ret, v]
                ]
            ]
        ]),
        al_cons("air-neg-r26-nogc-call-rt", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x], [attr, nogc, true]],
                    ['=', [w, i64], ['l.load', [type, i64], p, [i, 0]]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-r26-nogc-tailcall-rt", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['tailcall.rt', [sym, rt_b_cons], x, p, [attr, nogc, true]]
                ]
            ]
        ]),
        al_cons("air-neg-r26-privileged-module", [
            'air-module',
            m,
            [attrs, privileged],
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['=', [q, i64], ['l.ptr.to.i64', p]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [p2, ptr], ['l.i64.to.ptr', q]],
                    ['=', [w, i64], ['l.load', [type, i64], p2, [i, 0]]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-r26-catch-ret-ptr", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [p, ptr], ['l.addr', x]], ['h.catch-ret', p]]
            ]
        ]),
        al_cons("air-neg-r26-switch-ptr", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [p, ptr], ['l.addr', x]], [switch, p, [[1, a]], [default, b]]],
                [block, a, nil, [ret, x]],
                [block, b, nil, [ret, x]]
            ]
        ]),
        al_cons("air-neg-r26-zext-val-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [q, i64], ['l.val.bits', x]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [x2, val], ['l.zext', q]],
                    [ret, x2]
                ]
            ]
        ]),
        al_cons("air-neg-r26-fadd-val-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [q, i64], ['l.val.bits', x]],
                    ['=', [d, f64], ['l.bitcast', q]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['=', [x2, val], ['l.fadd', d, d]],
                    [ret, x2]
                ]
            ]
        ]),
        al_cons("air-neg-r26-closure-capture-ptr", [
            'air-module',
            m,
            [func, g, [[y, val]], '->', [val], [block, entry, [[y, val]], [ret, y]]],
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['=', [c, val], ['h.clo.new', [sym, g], p]],
                    [ret, c]
                ]
            ]
        ]),
        al_cons("air-neg-r26-closure-raw-sig", [
            'air-module',
            m,
            [
                func,
                g,
                [[y, val]],
                '->',
                [i64],
                [block, entry, [[y, val]], ['=', [q, i64], ['l.val.bits', y]], [ret, q]]
            ],
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [c, val], ['h.clo.new', [sym, g]]],
                    ['=', [r, val], ['call.clo', c, x]],
                    [ret, r]
                ]
            ]
        ]),
        al_cons("air-neg-r26-ptr-result-sig", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [ptr],
                [block, entry, [[x, val]], ['=', [p, ptr], ['l.addr', x]], [ret, p]]
            ]
        ]),
        al_cons("air-neg-r26-call-unknown-fn", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], [call, [sym, ext_fn], x]],
                    ['=', [v, val], ['l.tag', p, [i, 1]]],
                    [ret, v]
                ]
            ]
        ]),
        al_cons("air-neg-r26-tailcall-unknown-fn", [
            'air-module',
            m,
            [func, f, [[x, val]], '->', [val], [block, entry, [[x, val]], [tailcall, [sym, ext_fn], x]]]
        ])
    ].

%% Negative suite group 15, suite entries 212-221 (section D: rev-1 R26 and follow-up type-discipline holes), in original order.
% local
% -spec xav_air_neg_group_15() -> list().
xav_air_neg_group_15() ->
    [
        al_cons("air-neg-r26-cycles-val-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [v, val], ['l.cycles']], [ret, v]]
            ]
        ]),
        al_cons("air-neg-r26-term-as-inst", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [v, val], [unreachable]], [ret, v]]
            ]
        ]),
        al_cons("air-neg-r26-invalid-dst-type", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [p, pointer], ['call.rt', [sym, rt_b_car], x]], [ret, x]]
            ]
        ]),
        al_cons("air-neg-r26-var-results-raw", [
            'air-module',
            m,
            [func, f, [[x, val]], '->', [i64], [attrs, 'var-results'], [block, entry, [[x, val]], [ret]]]
        ]),
        al_cons("air-neg-r26-ret-guard-raw-target", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['tailcall.rt', [sym, rt_raw_word], x, [attr, 'ret-guard', "any"]]]
            ]
        ]),
        al_cons("air-neg-r26-catch-enter-non-blk", [
            'air-module',
            m,
            [func, f, [[x, val]], '->', [val], [block, entry, [[x, val]], ['h.catch.enter', x], [ret, x]]]
        ]),
        al_cons("air-neg-r26-cas-ptr", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['=', [o, i64], ['l.cas', [type, i64], x, [i, 8], [i, 0], p], [ord, sc]],
                    [ret, x]
                ]
            ]
        ]),
        al_cons("air-neg-r26-store-wb-raw", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [q, i64], ['l.val.bits', x]],
                    ['l.store.wb', x, [i, 8], q],
                    [ret, x]
                ]
            ]
        ]),
        al_cons("air-neg-r26-h-op-ptr-arg", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['=', [c, val], ['h.cons', p, x]],
                    [ret, c]
                ]
            ]
        ]),
        al_cons("air-neg-r26-handler-ptr-param", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[x, val]],
                    ['=', [p, ptr], ['l.addr', x]],
                    ['h.catch.enter', [blk, hnd, p]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], x, x]],
                    ['h.catch.exit'],
                    [ret, r]
                ],
                [
                    block,
                    hnd,
                    [[q, ptr]],
                    [attrs, handler],
                    ['=', [w, i64], ['l.load', [type, i64], q, [i, 0]]],
                    [ret, x]
                ]
            ]
        ])
    ].

%% Negative suite group 16, suite entries 222-237 (section E: rev-1 R29 unreachable-block, closure, arena-exit and struct/case typing findings), in original order.
% local
% -spec xav_air_neg_group_16() -> list().
xav_air_neg_group_16() ->
    [
        al_cons("air-neg-r29-h1-dead-priv-op", [
            'air-module',
            test,
            [
                func,
                f,
                [[x, i64]],
                '->',
                [i64],
                [attrs, [effects, 127]],
                [block, entry, [[x, i64]], [ret, x]],
                [block, dead, nil, ['l.hp.set', x], [ret, x]]
            ]
        ]),
        al_cons("air-neg-r29-h1-dead-type-err", [
            'air-module',
            test,
            [
                func,
                f,
                [[x, i64]],
                '->',
                [i64],
                [block, entry, [[x, i64]], [ret, x]],
                [block, dead, nil, ['=', [v, val], ['l.add', x, [i, 1]]], [ret, x]]
            ]
        ]),
        al_cons("air-neg-r29-h1-dead-unknown-op", [
            'air-module',
            test,
            [
                func,
                f,
                [[x, i64]],
                '->',
                [i64],
                [block, entry, [[x, i64]], [ret, x]],
                [block, dead, nil, ['=', [y, i64], ['l.bogus.dead', x]], [ret, y]]
            ]
        ]),
        al_cons("air-neg-r29-h2-clo-new-raw-cap", [
            'air-module',
            m,
            [func, target, [[y, val]], '->', [val], [block, entry, [[y, val]], [ret, y]]],
            [
                func,
                f,
                [[raw, i64]],
                '->',
                [val],
                [block, entry, [[raw, i64]], ['=', [c, val], ['h.clo.new', [sym, target], raw]], [ret, c]]
            ]
        ]),
        al_cons("air-neg-r29-h2-clo-new-unknown-fn", [
            'air-module',
            m,
            [
                func,
                f,
                nil,
                '->',
                [val],
                [block, entry, nil, ['=', [c, val], ['h.clo.new', [sym, nonexistent_rt_fn]]], [ret, c]]
            ]
        ]),
        al_cons("air-neg-r29-h2-clo-new-builtin-cap", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [c, val], ['h.clo.new', [sym, car], x]], [ret, c]]
            ]
        ]),
        al_cons("air-neg-r29-h2-call-clo-raw-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[c, val]],
                '->',
                [i64],
                [block, entry, [[c, val]], ['=', [r, i64], ['call.clo', c]], [ret, r]]
            ]
        ]),
        al_cons("air-neg-r29-h2-call-clo-raw-arg", [
            'air-module',
            m,
            [
                func,
                f,
                [[c, val], [x, i64]],
                '->',
                [val],
                [block, entry, [[c, val], [x, i64]], ['=', [r, val], ['call.clo', c, x]], [ret, r]]
            ]
        ]),
        al_cons("air-neg-r29-h2-call-clo-raw-callee", [
            'air-module',
            m,
            [
                func,
                f,
                [[c, i64]],
                '->',
                [val],
                [block, entry, [[c, i64]], ['=', [r, val], ['call.clo', c]], [ret, r]]
            ]
        ]),
        al_cons("air-neg-r29-h2-tailcall-clo-raw-ret", [
            'air-module',
            m,
            [func, f, [[c, val]], '->', [i64], [block, entry, [[c, val]], ['tailcall.clo', c]]]
        ]),
        al_cons("air-neg-r29-h2-tailcall-clo-raw-arg", [
            'air-module',
            m,
            [
                func,
                f,
                [[c, val], [x, i64]],
                '->',
                [val],
                [block, entry, [[c, val], [x, i64]], ['tailcall.clo', c, x]]
            ]
        ]),
        al_cons("air-neg-r29-h2-mv-call-raw-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[c, val]],
                '->',
                [i64],
                [block, entry, [[c, val]], ['=', [r, i64], ['h.mv.call', c]], [ret, r]]
            ]
        ]),
        al_cons("air-neg-r29-h2-mv-call-raw-arg", [
            'air-module',
            m,
            [
                func,
                f,
                [[c, val], [x, i64]],
                '->',
                [val],
                [block, entry, [[c, val], [x, i64]], ['=', [r, val], ['h.mv.call', c, x]], [ret, r]]
            ]
        ]),
        al_cons("air-neg-r29-h2-arena-exit-raw-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[v, val]],
                '->',
                [i64],
                [block, entry, [[v, val]], ['=', [r, i64], ['h.arena.exit', v]], [ret, r]]
            ]
        ]),
        al_cons("air-neg-r29-l1-struct-get-raw-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [i64],
                [block, entry, [[x, val]], ['=', [r, i64], ['h.struct.get', x, [i, 0]]], [ret, r]]
            ]
        ]),
        al_cons("air-neg-r29-l1-case-raw-scrut", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val], [q, i64]],
                '->',
                [val],
                [block, entry, [[x, val], [q, i64]], ['h.case', q, [[1, [b1]]], [default, [b2]]], [ret, x]],
                [block, b1, nil, [ret, x]],
                [block, b2, nil, [ret, x]]
            ]
        ])
    ].

%% Negative suite group 17, suite entry 238 (section E: rev-1 R29 unreachable-block, closure, arena-exit and struct/case typing findings), in original order.
% local
% -spec xav_air_neg_group_17() -> list().
xav_air_neg_group_17() ->
    [
        al_cons("air-neg-r29-l1-case-raw-dst", [
            'air-module',
            m,
            [
                func,
                f,
                [[x, val]],
                '->',
                [val],
                [block, entry, [[x, val]], ['=', [r, i64], ['h.case', x, [[1, [b1]]], [default, [b2]]]], [ret, x]],
                [block, b1, nil, [ret, x]],
                [block, b2, nil, [ret, x]]
            ]
        ])
    ].

%% Negative suite group 18, suite entries 239-260 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
% local
% -spec xav_air_neg_group_18() -> list().
xav_air_neg_group_18() ->
    [
        xav_amir_neg(
            "air-mir-neg-frame-copy-sib-base",
            "xfn_frame_sib_base",
            0,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
            [0, "xfn_frame_unframed_retaddr"],
            [1, 1, 4],
            [3, 1, 0, 7],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-copy-count-hdr",
            "xfn_frame_count_hdr_copy",
            2,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
    ].

%% Negative suite group 19, suite entries 261-283 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order.
% local
% -spec xav_air_neg_group_19() -> list().
xav_air_neg_group_19() ->
    [
        xav_amir_neg(
            "air-mir-neg-frame-lea-raw-base",
            "xfn_frame_lea_raw_base",
            0,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
            [0, "xfn_frame_push_rsp"],
            [18, 4],
            [19, 1],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-frame-catch-save-other-base",
            "xfn_frame_catch_other",
            0,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
    ].

%% Negative MIR tests 966..977 (W8-7): a static closure record (`xclo_*`, 40 bytes, no captured slot) never reaches a
%% closure body that reads its captured values from r10: not through its own code word, a closure dispatcher or another
%% function, not as the environment of a direct, rt_tail_guard or back-edge transfer (spilled to the frame or merged by
%% cmov included), and a same-unit static record names a function the dump defines (xav-sclo-err).
% local
% -spec xav_air_neg_group_46() -> list().
xav_air_neg_group_46() ->
    [
        ["air-mir-neg-w87-sclo-codeword-call" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_w87c_1",
                    0,
                    80,
                    true,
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
                ["xfn_lam_8701", 0, 80, true, [[0, "xfn_lam_8701"], [2, 0, 10, 36], [21]]]
            ]
        ]],
        ["air-mir-neg-w87-sclo-callclo" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_w87c_2",
                    0,
                    80,
                    true,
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
                ["xfn_lam_8702", 0, 80, true, [[0, "xfn_lam_8702"], [2, 0, 10, 36], [21]]]
            ]
        ]],
        ["air-mir-neg-w87-sclo-pass-value" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_w87c_3",
                    0,
                    80,
                    true,
                    [[0, "xfn_w87c_3"], [15, 7, "xclo_lam_t_8703"], [11, 7, 4], [7, "xfn_w87c_3b"]]
                ],
                [
                    "xfn_w87c_3b",
                    0,
                    80,
                    true,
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
                ["xfn_lam_8703", 0, 80, true, [[0, "xfn_lam_8703"], [2, 0, 10, 36], [21]]]
            ]
        ]],
        ["air-mir-neg-w87-sclo-direct-env" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_w87c_4",
                    0,
                    80,
                    true,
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
                ["xfn_lam_8704", 0, 80, true, [[0, "xfn_lam_8704"], [2, 0, 10, 36], [21]]]
            ]
        ]],
        ["air-mir-neg-w87-sclo-back-edge" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_w87c_5",
                    0,
                    80,
                    true,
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
                    true,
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
        ]],
        ["air-mir-neg-w87-sclo-tailguard-entry" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_w87c_6",
                    0,
                    80,
                    true,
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
                ["xfn_lam_8706", 0, 80, true, [[0, "xfn_lam_8706"], [2, 0, 10, 36], [21]]]
            ]
        ]],
        ["air-mir-neg-w87-sclo-spill-env" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_w87c_7",
                    1,
                    80,
                    true,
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
                ["xfn_lam_8707", 0, 80, true, [[0, "xfn_lam_8707"], [2, 0, 10, 36], [21]]]
            ]
        ]],
        ["air-mir-neg-w87-sclo-cmov-env" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_w87c_8",
                    0,
                    80,
                    true,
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
                ["xfn_lam_8708", 0, 80, true, [[0, "xfn_lam_8708"], [2, 0, 10, 36], [21]]]
            ]
        ]],
        xav_amir_neg(
            "air-mir-neg-w87-sclo-undefined",
            "xfn_w87c_9",
            0,
            true,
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
        ["air-mir-neg-w87-sclo-toplevel-reader" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_w87c_10",
                    0,
                    80,
                    true,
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
                ["xfn_w87c_10r", 0, 80, true, [[0, "xfn_w87c_10r"], [2, 0, 10, 36], [21]]],
                [
                    "xfn_w87c_10p",
                    0,
                    80,
                    true,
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
        ]],
        ["air-mir-neg-w87-sclo-objpfx-lambda" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_w87c_11",
                    0,
                    80,
                    true,
                    [[0, "xfn_w87c_11"], [15, 7, "o5a1_xclo_lam_f2_8711"], [11, 7, 4], [7, "xfn_w87c_3b"]]
                ],
                [
                    "xfn_w87c_3b",
                    0,
                    80,
                    true,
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
        ]],
        ["air-mir-neg-w87-sclo-forwarding-reader" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_w87c_12",
                    0,
                    80,
                    true,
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
                ["xfn_lam_8712", 0, 80, true, [[0, "xfn_lam_8712"], [7, "xfn_lam_8713"]]],
                ["xfn_lam_8713", 0, 80, true, [[0, "xfn_lam_8713"], [2, 0, 10, 36], [21]]]
            ]
        ]]
    ].

%% Negative MIR tests 986..997 (R85 / R85b / R85c / R85d): cross-unit exported entries (`xfn:*`), XAO top-level entries
%% (`xfn_xa_top_*`), and bare whole-program top-level functions (`xfn_*` outside `xfn_lam_*`) may never read r10 on
%% entry even when grounded locally; mid-function `xfn_*`/`xfn:*` label definitions are forbidden; Tier A `lea-rip`
%% refuses undefined non-exported code labels; and every `<pfx>xclo_lam_*` static closure record is unit-private.
% local
% -spec xav_air_neg_group_47() -> list().
xav_air_neg_group_47() ->
    [
        ["air-mir-neg-r85-ext-xfn-colon-reader" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                ["xfn:r85g1", 0, 80, true, [[0, "xfn:r85g1"], [15, 11, "xfn:r85e1"], [21]]],
                ["xfn:r85e1", 0, 80, true, [[0, "xfn:r85e1"], [2, 0, 10, 36], [21]]]
            ]
        ]],
        ["air-mir-neg-r85-ext-xfn-colon-fwd" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                ["xfn:r85g2", 0, 80, true, [[0, "xfn:r85g2"], [15, 11, "xfn:r85e2"], [21]]],
                ["xfn:r85e2", 0, 80, true, [[0, "xfn:r85e2"], [7, "xfn_lam_8502"]]],
                ["xfn_lam_8502", 0, 80, true, [[0, "xfn_lam_8502"], [2, 0, 10, 36], [21]]]
            ]
        ]],
        xav_amir_neg(
            "air-mir-neg-r85b-lrip-bare-xfn",
            "xfn_r85b1",
            0,
            true,
            [0, "xfn_r85b1"],
            [4, 10, 42],
            [15, 11, "xfn_evil"],
            [60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-lrip-lam",
            "xfn_r85b2",
            0,
            true,
            [0, "xfn_r85b2"],
            [4, 10, 42],
            [15, 11, "xfn_lam_77"],
            [60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-lrip-pfxlam",
            "xfn_r85b3",
            0,
            true,
            [0, "xfn_r85b3"],
            [4, 10, 42],
            [15, 11, "o5a1_xfn_lam_77"],
            [60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-lrip-dash-pfx",
            "xfn_r85b4",
            0,
            true,
            [0, "xfn_r85b4"],
            [4, 10, 42],
            [15, 11, "o-5_xfn:evil"],
            [60, 11]
        ),
        xav_amir_neg(
            "air-mir-neg-r85b-sclo-pfxlam-noncanon",
            "xfn_r85b5",
            0,
            true,
            [0, "xfn_r85b5"],
            [15, 0, "o5a1_xclo_lam_foo"],
            [11, 0, 4],
            [21]
        ),
        ["air-mir-neg-r85c-mid-xfn-colon-lbl" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn:r85cg",
                    0,
                    80,
                    true,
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
        ]],
        xav_amir_neg(
            "air-mir-neg-r85c-mid-xfn-pfx-lbl",
            "xfn_r85c2",
            0,
            true,
            [0, "xfn_r85c2"],
            [0, "o5a1_xfn_mid"],
            [21]
        ),
        ["air-mir-neg-r85c-xaotop-reader" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                ["xfn_r85c3", 0, 80, true, [[0, "xfn_r85c3"], [15, 11, "xfn_xa_top_o9c3_"], [21]]],
                ["xfn_xa_top_o9c3_", 0, 80, true, [[0, "xfn_xa_top_o9c3_"], [2, 0, 10, 36], [21]]]
            ]
        ]],
        ["air-mir-neg-r85d-wp-top-reader" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                ["xfn_r85d1", 0, 80, true, [[0, "xfn_r85d1"], [15, 11, "xfn_r85d1e"], [21]]],
                ["xfn_r85d1e", 0, 80, true, [[0, "xfn_r85d1e"], [2, 0, 10, 36], [21]]]
            ]
        ]],
        ["air-mir-neg-r85d-wp-top-fwd" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                ["xfn_r85d2", 0, 80, true, [[0, "xfn_r85d2"], [15, 11, "xfn_r85d2e"], [21]]],
                ["xfn_r85d2e", 0, 80, true, [[0, "xfn_r85d2e"], [7, "xfn_lam_85d2"]]],
                ["xfn_lam_85d2", 0, 80, true, [[0, "xfn_lam_85d2"], [2, 0, 10, 36], [21]]]
            ]
        ]]
    ].

%% W9-3 negative case `name`: a framed function `fname` that allocates a heap closure for `code` with `nenv` captured
%% slots (rt_alloc_clo), guards it, makes it the environment r10 (rdi no longer the code address) and then runs
%% `tail` (the transfer under test, from instruction 15), plus the extra function entries `more`.
% local
% -spec xav_w93_heap(string(), string(), string(), integer(), list(), list()) -> list().
xav_w93_heap(Name, Fname, Code, Nenv, Tail, More) ->
    [Name | [
    'xa-air-mir-dump',
    "neg",
    nil,
    nil,
    al_cons([
        Fname,
        0,
        80,
        true,
        ([
            [0, Fname],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 8],
            [15, 7, Code],
            [4, 6, 8],
            [4, 2, Nenv],
            [4, 1, 7],
            [9, "rt_alloc_clo"],
            [14, 11, 0, -4],
            [13, 11, 7],
            [5, "ne", ".Lw93x"],
            [1, 10, 0],
            [4, 7, 8]
        ] ++ (Tail ++ [[0, ".Lw93x"], [1, 4, 5], [19, 5], [21]]))
    ], More)
]].

%% W9-3 fixture: the unframed function entry `fname` whose body is `insts` after its entry label.
% local
% -spec xav_w93_fn(string(), list()) -> list().
xav_w93_fn(Fname, Insts) ->
    [Fname, 0, 80, true, al_cons([0, Fname], Insts)].

%% W9-3 closure body `fname` that copies its environment r10 into rsi (as compiled lambdas do), loads its first
%% captured slot as a closure, calls it after an arity-`k` guard and dereferences the call result: rsi is an argument
%% of that call (and the result may be the environment) only when `k` is at least 2 (xav-amir-clo-arity-mask).
% local
% -spec xav_w93_clo_reader(string(), integer()) -> list().
xav_w93_clo_reader(Fname, K) ->
    xav_w93_fn(
        Fname,
        [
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
            [10, 11, K],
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
        ]
    ).

%% Negative suite group 48 (W9-3): a closure body that reads r10 on entry is entered only through the code word of its
%% own closure (or by itself with its unmodified entry r10): another function's guarded heap closure, a static record
%% laundered through a call return or the heap, and a jump back with another closure are refused.
% local
% -spec xav_air_neg_group_48() -> list().
xav_air_neg_group_48() ->
    [
        xav_w93_heap(
            "air-mir-neg-w93-heap-other-direct-jmp",
            "xfn_w93c_1",
            "xfn_lam_9301o",
            0,
            [[1, 4, 5], [19, 5], [7, "xfn_lam_9301"]],
            [xav_w93_fn("xfn_lam_9301o", [[4, 0, 7], [21]]), xav_w93_fn("xfn_lam_9301", [[2, 0, 10, 36], [21]])]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-heap-other-direct-call",
            "xfn_w93c_2",
            "xfn_lam_9302o",
            0,
            [[9, "xfn_lam_9302"]],
            [xav_w93_fn("xfn_lam_9302o", [[4, 0, 7], [21]]), xav_w93_fn("xfn_lam_9302", [[2, 0, 10, 36], [21]])]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-heap-other-tailguard-entry",
            "xfn_w93c_3",
            "xfn_lam_9303o",
            0,
            [[1, 4, 5], [19, 5], [15, 11, "xfn_lam_9303"], [4, 0, 1], [7, "rt_tail_guard"]],
            [xav_w93_fn("xfn_lam_9303o", [[4, 0, 7], [21]]), xav_w93_fn("xfn_lam_9303", [[2, 0, 10, 36], [21]])]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-heap-other-callr-entry",
            "xfn_w93c_4",
            "xfn_lam_9304o",
            0,
            [[15, 11, "xfn_lam_9304"], [59, 11]],
            [xav_w93_fn("xfn_lam_9304o", [[4, 0, 7], [21]]), xav_w93_fn("xfn_lam_9304", [[2, 0, 10, 36], [21]])]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-heap-other-jcc",
            "xfn_w93c_5",
            "xfn_lam_9305o",
            0,
            [[1, 4, 5], [19, 5], [10, 7, 0], [5, "e", "xfn_lam_9305"], [21]],
            [xav_w93_fn("xfn_lam_9305o", [[4, 0, 7], [21]]), xav_w93_fn("xfn_lam_9305", [[2, 0, 10, 36], [21]])]
        ),
        ["air-mir-neg-w93-param-direct-jmp" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                xav_w93_fn(
                    "xfn_w93c_6",
                    [
                        [14, 11, 7, -4],
                        [13, 11, 7],
                        [5, "ne", ".Lw93x"],
                        [1, 10, 7],
                        [7, "xfn_lam_9306"],
                        [0, ".Lw93x"],
                        [21]
                    ]
                ),
                xav_w93_fn("xfn_lam_9306", [[2, 0, 10, 36], [21]])
            ]
        ]],
        ["air-mir-neg-w93-launder-call-return" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                xav_w93_fn(
                    "xfn_w93c_7",
                    [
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
                    ]
                ),
                xav_w93_fn("xfn_w93c_7r", [[15, 0, "xclo_w93c_7r"], [11, 0, 4], [21]]),
                xav_w93_fn("xfn_lam_9307", [[2, 0, 10, 36], [21]])
            ]
        ]],
        ["air-mir-neg-w93-launder-heap-store" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                xav_w93_fn(
                    "xfn_w93c_8",
                    [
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
                    ]
                ),
                xav_w93_fn("xfn_lam_9308", [[2, 0, 10, 36], [21]])
            ]
        ]],
        ["air-mir-neg-w93-back-edge-other-closure" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                xav_w93_fn(
                    "xfn_lam_9309",
                    [
                        [2, 0, 10, 36],
                        [14, 11, 6, -4],
                        [13, 11, 7],
                        [5, "ne", ".Lw93q"],
                        [1, 10, 6],
                        [7, "xfn_lam_9309"],
                        [0, ".Lw93q"],
                        [21]
                    ]
                )
            ]
        ]],
        ["air-mir-neg-w93-self-call-other-closure" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                xav_w93_fn(
                    "xfn_lam_9310",
                    [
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
                    ]
                )
            ]
        ]],
        ["air-mir-neg-w93-self-tailguard-other-closure" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                xav_w93_fn(
                    "xfn_lam_9311",
                    [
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
                    ]
                )
            ]
        ]],
        xav_w93_heap(
            "air-mir-neg-w93-alloc-short",
            "xfn_w93c_12",
            "xfn_lam_9312",
            1,
            [[2, 11, 10, 4], [59, 11]],
            [xav_w93_fn("xfn_lam_9312", [[2, 0, 10, 44], [21]])]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-alloc-zero",
            "xfn_w93c_13",
            "xfn_lam_9313",
            0,
            [[2, 11, 10, 4], [59, 11]],
            [xav_w93_fn("xfn_lam_9313", [[2, 0, 10, 36], [21]])]
        ),
        ["air-mir-neg-w93-alloc-nonconst-nenv" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                xav_w93_fn(
                    "xfn_w93c_14",
                    [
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
                    ]
                ),
                xav_w93_fn("xfn_lam_9314", [[2, 0, 10, 36], [21]])
            ]
        ]],
        xav_w93_heap(
            "air-mir-neg-w93-alloc-indexed-env",
            "xfn_w93c_15",
            "xfn_lam_9315",
            8,
            [[2, 11, 10, 4], [59, 11]],
            [xav_w93_fn("xfn_lam_9315", [[4, 1, 0], [44, 0, 10, 1], [21]])]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-alloc-env-escape",
            "xfn_w93c_16",
            "xfn_lam_9316",
            8,
            [[2, 11, 10, 4], [59, 11]],
            [xav_w93_fn("xfn_lam_9316", [[3, 7, 7, 10], [2, 0, 10, 36], [21]])]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-alloc-env-launder-call",
            "xfn_w93c_17",
            "xfn_lam_9317",
            8,
            [[2, 11, 10, 4], [59, 11]],
            [
                xav_w93_fn(
                    "xfn_lam_9317",
                    [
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
                    ]
                ),
                xav_w93_fn("xfn_w93c_17i", [[1, 0, 7], [21]])
            ]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-alloc-derived-offset",
            "xfn_w93c_18",
            "xfn_lam_9318",
            1,
            [[2, 11, 10, 4], [59, 11]],
            [xav_w93_fn("xfn_lam_9318", [[14, 0, 10, 8], [2, 1, 0, 36], [21]])]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-alloc-copy-read",
            "xfn_w93c_19",
            "xfn_lam_9319",
            2,
            [[2, 11, 10, 4], [59, 11]],
            [xav_w93_fn("xfn_lam_9319", [[1, 1, 10], [2, 0, 1, 52], [21]])]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-alloc-loop-pointer",
            "xfn_w93c_20",
            "xfn_lam_9320",
            8,
            [[2, 11, 10, 4], [59, 11]],
            [
                xav_w93_fn(
                    "xfn_lam_9320",
                    [[14, 0, 10, 36], [0, ".Lw93l"], [2, 1, 0, 0], [11, 0, 8], [10, 1, 7], [5, "ne", ".Lw93l"], [21]]
                )
            ]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-alloc-undefined",
            "xfn_w93c_21",
            "xfn_lam_9321",
            8,
            [[2, 11, 10, 4], [59, 11]],
            nil
        ),
        ["air-mir-neg-w93-alloc-tail-short" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                xav_w93_fn(
                    "xfn_w93c_22",
                    [[15, 7, "xfn_lam_9322"], [4, 6, 8], [4, 2, 0], [4, 1, 7], [7, "rt_alloc_clo"]]
                ),
                xav_w93_fn("xfn_lam_9322", [[2, 0, 10, 36], [21]])
            ]
        ]],
        xav_w93_heap(
            "air-mir-neg-w93-alloc-env-closure-arg",
            "xfn_w93c_23",
            "xfn_lam_9323",
            8,
            [[2, 11, 10, 4], [59, 11]],
            [xav_w93_clo_reader("xfn_lam_9323", 2)]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-alloc-env-self-store",
            "xfn_w93c_24",
            "xfn_lam_9324",
            1,
            [[2, 11, 10, 4], [59, 11]],
            [xav_w93_fn("xfn_lam_9324", [[3, 10, 36, 10], [2, 1, 10, 36], [2, 0, 1, 44], [21]])]
        ),
        xav_w93_heap(
            "air-mir-neg-w93-alloc-env-copy-self-store",
            "xfn_w93c_25",
            "xfn_lam_9325",
            1,
            [[2, 11, 10, 4], [59, 11]],
            [xav_w93_fn("xfn_lam_9325", [[1, 0, 10], [3, 0, 36, 0], [2, 1, 10, 36], [2, 0, 1, 44], [21]])]
        ),
        ["air-mir-neg-w93-alloc-arity-short" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                xav_w93_fn(
                    "xfn_w93c_26",
                    [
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
                    ]
                ),
                xav_w93_fn("xfn_lam_9326", [[1, 0, 6], [21]])
            ]
        ]],
        ["air-mir-neg-w93-alloc-arity-nonconst" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                xav_w93_fn(
                    "xfn_w93c_27",
                    [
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
                    ]
                ),
                xav_w93_fn("xfn_lam_9327", [[1, 0, 7], [21]])
            ]
        ]],
        xav_w93_heap(
            "air-mir-neg-w93-head-only-reader-callr-entry",
            "xfn_w93c_28",
            "xfn_lam_9328o",
            0,
            [[15, 11, "xfn_lam_9328"], [59, 11]],
            [xav_w93_fn("xfn_lam_9328o", [[4, 0, 7], [21]]), xav_w93_fn("xfn_lam_9328", [[2, 0, 10, 4], [21]])]
        )
    ].

%% Negative suite group 49 (R86), cases 1014..1020: a fixnum guard right after spilling the tested register,
%% `(3 5 off tr) (13 tr 7) (5|6 ..)`, proves only that spill slot (xav-fx-guard-slot) and only on the ZF=1 edge; a
%% spilled nil (`'nfx`) left unproven reloads as a pointer, so `sub 8` forges a raw word, and a raw spill stays raw.
%% A zero-extended setcc, `(140 cc r) (141 r) (5|6 ..)`, proves r = 0 only on the edge where cc is false
%% (xav-zero-guard-shape).
% local
% -spec xav_air_neg_group_49() -> list().
xav_air_neg_group_49() ->
    [
        xav_amir_neg(
            "air-mir-neg-r86-fx-guard-spill-other-reg",
            "xfn_r86n1",
            2,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
    ].

%% Group 50 of fault-injected MIR negative tests: the SIB vector moves 210 (load) / 211 (store) keep the shape, index,
%% scale and kind rules of the scalar SIB forms, never move a frame, thread-context, code-label or jump-table word into
%% an XMM register, and never store through a frame or thread-context base or index.
% local
% -spec xav_air_neg_group_50() -> list().
xav_air_neg_group_50() ->
    [
        xav_amir_neg(
            "air-mir-neg-sibvec-rsp-index",
            "xfn_sibvec_1021",
            0,
            true,
            [0, "xfn_sibvec_1021"],
            [1, 0, 7],
            [210, 0, 7, 4, 0, 0, 0],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-st-rsp-index",
            "xfn_sibvec_1022",
            0,
            true,
            [0, "xfn_sibvec_1022"],
            [1, 0, 7],
            [211, 7, 4, 0, 0, 0, 1],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-kind",
            "xfn_sibvec_1023",
            0,
            true,
            [0, "xfn_sibvec_1023"],
            [1, 0, 7],
            [210, 0, 7, 6, 0, 0, 4],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-scale",
            "xfn_sibvec_1024",
            0,
            true,
            [0, "xfn_sibvec_1024"],
            [1, 0, 7],
            [211, 7, 6, 0, 0, 4, 0],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-arity",
            "xfn_sibvec_1025",
            0,
            true,
            [0, "xfn_sibvec_1025"],
            [1, 0, 7],
            [210, 0, 7, 6, 0, 0],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-float-kind",
            "xfn_sibvec_1026",
            0,
            true,
            [0, "xfn_sibvec_1026"],
            [1, 0, 7],
            [211, 7, 6, 0, 0, 0, 1.5],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-handler-xmm",
            "xfn_sibvec_1027",
            0,
            true,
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
            true,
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
        xav_amir_neg_jtbl(
            "air-mir-neg-sibvec-jtbl-xmm",
            "xfn_sibvec_1029",
            0,
            true,
            [["xjtbl_1029", "xjta_1029"]],
            [[0, "xfn_sibvec_1029"], [18, 5], [1, 5, 4], [20, 0], [4, 1, 0], [15, 10, "xjtbl_1029"], [210, 0, 10, 1, 0, 0, 0], [80, 11, 0], [4, 10, 7], [1, 0, 5], [59, 11], [4, 1, 0], [10, 1, 1], [5, "ae", "rt_type_err"], [15, 10, "xjtbl_1029"], [44, 11, 10, 1], [60, 11], [0, "xjta_1029"], [4, 0, 7], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-sibvec-frame-base-store",
            "xfn_sibvec_1030",
            0,
            true,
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
            true,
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
            true,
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
    ].

%% Group 51 of fault-injected MIR negative tests: closure stack-slot spill/reload guards (`st-p`, pre-spill must-equality,
%% and guarded-register spill) never accept forged, aliased, partial-path, post-call, modified-reg, or unscanned slots.
% local
% -spec xav_air_neg_group_51() -> list().
xav_air_neg_group_51() ->
    [
        xav_amir_neg(
            "air-mir-neg-r142-spill-and-guard-forged",
            "xfn_r142_1",
            1,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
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
            true,
            [0, "xfn_avx2_1"],
            [257, 0, 1, 2, 2],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vextracti128-imm2",
            "xfn_avx2_2",
            0,
            true,
            [0, "xfn_avx2_2"],
            [258, 0, 1, 2],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vpsrlq-imm256",
            "xfn_avx2_3",
            0,
            true,
            [0, "xfn_avx2_3"],
            [253, 0, 1, 256],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-avx2-vmovq-frame-escape",
            "xfn_avx2_4",
            0,
            true,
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
            true,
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
            true,
            [0, "xfn_avx2_6"],
            [267, 0, 1],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-roundsd-imm256",
            "xfn_rnd_imm",
            0,
            true,
            [0, "xfn_rnd_imm"],
            [262, 0, 1, 256],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-vprolq-imm256",
            "xfn_vprol_imm",
            0,
            true,
            [0, "xfn_vprol_imm"],
            [265, 0, 1, 256],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r16-op261-r12",
            "xfn_r16_op261",
            0,
            true,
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
            true,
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
            true,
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
            true,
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
            true,
            [0, "xfn_wr_slow_u"],
            [9, "rt_x64_wr_slow"],
            [4, 0, 7],
            [21]
        ),
        al_cons("air-neg-vpack-bad-ty", [
            'air-module',
            m,
            [
                func,
                f,
                [[a, f64], [b, f64]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[a, f64], [b, f64]],
                    ['=', [v, [v, i64, 2]], ['v.pack', [type, [v, i64, 2]], a, b]],
                    [ret, [i, 7]]
                ]
            ]
        ]),
        al_cons("air-neg-vpackh-scalar", [
            'air-module',
            m,
            [
                func,
                f,
                [[a, f64], [b, f64]],
                '->',
                [val],
                [
                    block,
                    entry,
                    [[a, f64], [b, f64]],
                    ['=', [v, [v, f64, 2]], ['v.packh', [type, [v, f64, 2]], a, b]],
                    [ret, [i, 7]]
                ]
            ]
        ]),
        xav_amir_neg(
            "air-mir-neg-r17-bt-je",
            "xfn_r17_bt1",
            0,
            true,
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
            true,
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
            true,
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
            true,
            [0, "xfn_r17_bt4"],
            [263, 7, 6],
            [76, "e", 0, 7],
            [21]
        ),
        xav_amir_neg(
            "air-mir-neg-r17-bt-self-undef",
            "xfn_r17_bt5",
            0,
            true,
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
            true,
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
    ].

%% A two-function AArch64 MIR dump of the function entries of single-function dumps `d1` and `d2` (xav-a64-dump,
%% xav-a64-w6-catch-fn), verified in that order.
% local
% -spec xav_a64_r159b_dump2(list(), list()) -> list().
xav_a64_r159b_dump2(D1, D2) ->
    ['xa-air-a64-mir-dump', "a64-test", nil, nil, [al_car(al_nth(4, D1)), al_car(al_nth(4, D2))]].

%% A thrower `tn` that runs `pre`, then delivers nil to rt_unwind_return, and a catcher `kn` (xav-a64-w6-catch-fn) that
%% calls it and runs `hnd` in its handler: whatever the thrower leaves in a caller-saved register reaches the handler.
% local
% -spec xav_a64_r159b_throw(string(), list(), string(), list()) -> list().
xav_a64_r159b_throw(Tn, Pre, Kn, Hnd) ->
    xav_a64_r159b_dump2(
        xav_a64_dump(
            Tn,
            ([[lbl, Tn], ['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31]] ++ (Pre ++ [[movz, 0, 7, 0], [b, "rt_unwind_return"]]))
        ),
        xav_a64_w6_catch_fn(Kn, [[bl, Tn]], Hnd)
    ).

%% A framed function that calls rt_b_car and then runs `body` before its epilogue.
% local
% -spec xav_a64_r159b_call_fn(string(), list()) -> list().
xav_a64_r159b_call_fn(Fname, Body) ->
    xav_a64_dump(
        Fname,
        ([
            [lbl, Fname],
            ['stp-pre', 29, 30, 31, -2],
            ['mov-rr', 29, 31],
            ['sub-i', 31, 31, 32],
            [bl, "rt_b_car"]
        ] ++ (Body ++ [['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], [ret]]))
    ).

%% Negatives (R159b) on dead scratch: every x1..x25 is an unknown-offset pointer at a handler (rt_arena_unwind_to leaves
%% x28 + 61440 in x17, a thrower may leave x28 or its catcher's x29 in x8 and x11..x17), and x16/x17 are after a call (a
%% runtime routine may leave a TC pointer there). A dead x8 or x11..x17 may only be spilled whole to an own stack word,
%% whose reloads (whole, partial, pair or FP/SIMD) and copies stay dead.
% local
% -spec xav_a64_neg_r159b_cases() -> list().
xav_a64_neg_r159b_cases() ->
    Un = "store through unknown-offset frame/TC pointer x",
    Es = "forbidden store escaping TC/frame/stack pointer to memory",
    [
        [
            "a64-neg-r159b-x17-arena-tc",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b01",
                [[bl, "rt_b_car"]],
                [['sub-i12', 17, 17, 15], [movz, 0, 0, 0], ['str-x', 0, 17, 320], ['str-x', 0, 17, 496]]
            ),
            ("xfn_r159b01@38: " ++ Un ++ "17")
        ],
        [
            "a64-neg-r159b-twofn-tc-x8",
            true,
            xav_a64_r159b_throw(
                "xfn_r159bt08",
                [['mov-rr', 8, 28]],
                "xfn_r159bk08",
                [[movz, 0, 0, 0], ['str-x', 0, 8, 496]]
            ),
            ("xfn_r159bk08@37: " ++ Un ++ "8")
        ],
        [
            "a64-neg-r159b-twofn-tc-x11",
            true,
            xav_a64_r159b_throw(
                "xfn_r159bt11",
                [['mov-rr', 11, 28]],
                "xfn_r159bk11",
                [[movz, 0, 0, 0], ['str-x', 0, 11, 320]]
            ),
            ("xfn_r159bk11@37: " ++ Un ++ "11")
        ],
        [
            "a64-neg-r159b-twofn-tc-x12",
            true,
            xav_a64_r159b_throw(
                "xfn_r159bt12",
                [['mov-rr', 12, 28]],
                "xfn_r159bk12",
                [[movz, 0, 0, 0], ['str-x', 0, 12, 496]]
            ),
            ("xfn_r159bk12@37: " ++ Un ++ "12")
        ],
        [
            "a64-neg-r159b-twofn-tc-x13",
            true,
            xav_a64_r159b_throw(
                "xfn_r159bt13",
                [['mov-rr', 13, 28]],
                "xfn_r159bk13",
                [[movz, 0, 0, 0], ['str-x', 0, 13, 496]]
            ),
            ("xfn_r159bk13@37: " ++ Un ++ "13")
        ],
        [
            "a64-neg-r159b-twofn-tc-x14",
            true,
            xav_a64_r159b_throw(
                "xfn_r159bt14",
                [['mov-rr', 14, 28]],
                "xfn_r159bk14",
                [[movz, 0, 0, 0], ['str-x', 0, 14, 496]]
            ),
            ("xfn_r159bk14@37: " ++ Un ++ "14")
        ],
        [
            "a64-neg-r159b-twofn-tc-x15",
            true,
            xav_a64_r159b_throw(
                "xfn_r159bt15",
                [['mov-rr', 15, 28]],
                "xfn_r159bk15",
                [[movz, 0, 0, 0], ['str-x', 0, 15, 496]]
            ),
            ("xfn_r159bk15@37: " ++ Un ++ "15")
        ],
        [
            "a64-neg-r159b-twofn-tc-x17",
            true,
            xav_a64_r159b_throw(
                "xfn_r159bt17",
                [['mov-rr', 17, 28]],
                "xfn_r159bk17",
                [[movz, 0, 0, 0], ['str-x', 0, 17, 496]]
            ),
            ("xfn_r159bk17@37: " ++ Un ++ "17")
        ],
        [
            "a64-neg-r159b-twofn-fp-x11",
            true,
            xav_a64_r159b_throw(
                "xfn_r159bt20",
                [['ldr-x', 11, 29, 0]],
                "xfn_r159bk20",
                [[movz, 0, 0, 0], ['str-x', 0, 11, 8]]
            ),
            ("xfn_r159bk20@37: " ++ Un ++ "11")
        ],
        [
            "a64-neg-r159b-spill-reload-use",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b02",
                [[bl, "rt_b_car"]],
                [
                    ['stur-x', 17, 29, -144],
                    ['ldur-x', 17, 29, -144],
                    ['sub-i12', 17, 17, 15],
                    [movz, 0, 0, 0],
                    ['str-x', 0, 17, 320]
                ]
            ),
            ("xfn_r159b02@40: " ++ Un ++ "17")
        ],
        [
            "a64-neg-r159b-spill-partial-overwrite",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b03",
                [[bl, "rt_b_car"]],
                [
                    ['stur-x', 17, 29, -144],
                    [movz, 0, 0, 0],
                    ['stur-w', 0, 29, -144],
                    ['ldur-x', 17, 29, -144],
                    ['str-x', 0, 17, 0]
                ]
            ),
            ("xfn_r159b03@40: " ++ Un ++ "17")
        ],
        [
            "a64-neg-r159b-spill-merge-reload",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b17",
                [[bl, "rt_b_car"]],
                [
                    ['stur-x', 17, 29, -144],
                    [cbz, 0, ".Lm"],
                    [movz, 1, 0, 0],
                    [lbl, ".Lm"],
                    ['ldur-x', 17, 29, -144],
                    [movz, 0, 0, 0],
                    ['str-x', 0, 17, 320]
                ]
            ),
            ("xfn_r159b17@42: " ++ Un ++ "17")
        ],
        [
            "a64-neg-r159b-dead-overwritten-link",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b18",
                [[bl, "rt_b_car"]],
                [['ldr-x', 11, 29, 0], ['stur-x', 11, 29, -144]]
            ),
            ("xfn_r159b18@37: " ++ Es)
        ],
        [
            "a64-neg-r159b-spill-fp-reload",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b04",
                [[bl, "rt_b_car"]],
                [['stur-x', 17, 29, -144], ['ldur-d', 0, 29, -144]]
            ),
            "xfn_r159b04@37: saved frame link escapes into an FP/SIMD register"
        ],
        [
            "a64-neg-r159b-spill-reload-other",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b05",
                [[bl, "rt_b_car"]],
                [['stur-x', 11, 29, -144], ['ldur-x', 12, 29, -144], ['str-x', 0, 12, 0]]
            ),
            ("xfn_r159b05@38: " ++ Un ++ "12")
        ],
        [
            "a64-neg-r159b-dead-heap-store",
            true,
            xav_a64_w6_catch_fn("xfn_r159b06", [[bl, "rt_b_car"]], [['str-x', 11, 0, 0]]),
            ("xfn_r159b06@36: " ++ Es)
        ],
        [
            "a64-neg-r159b-dead-copy-callee-saved",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b07",
                [[bl, "rt_b_car"]],
                [['mov-rr', 20, 11], ['stur-x', 20, 29, -144]]
            ),
            ("xfn_r159b07@37: " ++ Es)
        ],
        [
            "a64-neg-r159b-dead-merge-tc",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b08",
                [[bl, "rt_b_car"]],
                [[cbz, 0, ".Lm"], ['mov-rr', 11, 28], [lbl, ".Lm"], ['stur-x', 11, 29, -144]]
            ),
            ("xfn_r159b08@39: " ++ Es)
        ],
        [
            "a64-neg-r159b-postcall-x17-tc",
            true,
            xav_a64_dump(
                "xfn_r159b09",
                [
                    [lbl, "xfn_r159b09"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [bl, "rt_b_car"],
                    ['sub-i12', 17, 17, 15],
                    [movz, 0, 0, 0],
                    ['str-x', 0, 17, 320],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            ("xfn_r159b09@6: " ++ Un ++ "17")
        ],
        [
            "a64-neg-r159b-postcall-x16-tc",
            true,
            xav_a64_dump(
                "xfn_r159b10",
                [
                    [lbl, "xfn_r159b10"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [bl, "rt_b_car"],
                    [movz, 0, 0, 0],
                    ['str-x', 0, 16, 496],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            ("xfn_r159b10@5: " ++ Un ++ "16")
        ],
        [
            "a64-neg-r159b-postcall-x17-escape",
            true,
            xav_a64_r159b_call_fn("xfn_r159b11", [['str-x', 17, 0, 0]]),
            ("xfn_r159b11@5: " ++ Es)
        ],
        [
            "a64-neg-r159b-postcall-pair-spill",
            true,
            xav_a64_r159b_call_fn("xfn_r159b12", [['stp-off', 16, 17, 31, 0]]),
            ("xfn_r159b12@5: " ++ Es)
        ]
    ].

%% Negatives (R159b) on the receive and deliveries: a handler that tears down its frame and sets up another at a new x29
%% revives no lane (the entry marker names the handler's own frame), and an exact tag-4 constant (a closure no
%% allocation made) may not be delivered to a handler in x0 (rt_unwind_return by branch, conditional branch or call) or
%% in a multi-value lane of an inline catch unwind tail.
% local
% -spec xav_a64_neg_r159b_cases_b() -> list().
xav_a64_neg_r159b_cases_b() ->
    Fc = "is a forged closure (an exact tag-4 constant)",
    [
        [
            "a64-neg-r159b-recv-frame-reset",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159b13",
                [[bl, "rt_b_car"]],
                [
                    ['ldp-off', 17, 16, 28, 27],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    ['sub-i', 31, 31, 32],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['cmp-r', 16, 29],
                    [movz, 16, 7, 0],
                    ['ccmp-i', 17, 1, 4, "eq"],
                    [csel, 1, 1, 16, "gt"],
                    ['str-x', 1, 0, 0],
                    [bl, "rt_err_catch_depth"],
                    [brk, 0]
                ]
            ),
            "xfn_r159b13@46: forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-r159b-twofn-throw-forged-clo-x0",
            true,
            xav_a64_r159b_dump2(
                xav_a64_w6_catch_fn("xfn_r159bk21", [[bl, "xfn_r159bt21"]], [[movz, 1, 0, 0], [bl, "rt_call_clo"]]),
                xav_a64_dump(
                    "xfn_r159bt21",
                    [
                        [lbl, "xfn_r159bt21"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        [movz, 0, 4, 0],
                        [movk, 0, 4096, 1],
                        [b, "rt_unwind_return"]
                    ]
                )
            ),
            ("xfn_r159bt21@5: catch-return value x0 " ++ Fc)
        ],
        [
            "a64-neg-r159b-tail-forged-clo-x1",
            true,
            xav_a64_dump(
                "xfn_r159b14",
                [
                    [lbl, "xfn_r159b14"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 1, 0],
                    [movz, 1, 4, 0],
                    [movk, 1, 4096, 1],
                    ['ldr-x', 9, 28, 208],
                    [cbz, 9, "rt_unwind_return"],
                    [movz, 16, 2, 0],
                    ['str-x', 16, 28, 216],
                    ['ldr-x', 16, 9, 8],
                    ['str-x', 16, 28, 224],
                    ['ldr-x', 16, 9, 0],
                    ['str-x', 16, 28, 208],
                    ['ldp-off', 29, 16, 9, 1],
                    ['mov-rr', 31, 16],
                    ['ldr-x', 16, 9, 24],
                    [br, 16]
                ]
            ),
            "xfn_r159b14@14: catch unwind tail delivers a forged closure (an exact tag-4 constant) in x1"
        ],
        [
            "a64-neg-r159b-deliver-cbz-forged-clo",
            true,
            xav_a64_dump(
                "xfn_r159b15",
                [
                    [lbl, "xfn_r159b15"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 4, 0],
                    [movk, 0, 4096, 1],
                    [cbz, 4, "rt_unwind_return"],
                    [movz, 0, 0, 0],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            ("xfn_r159b15@5: catch-return value x0 " ++ Fc)
        ],
        [
            "a64-neg-r159b-deliver-bl-forged-clo",
            true,
            xav_a64_dump(
                "xfn_r159b16",
                [
                    [lbl, "xfn_r159b16"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 4, 0],
                    [movk, 0, 4096, 1],
                    [bl, "rt_unwind_return"],
                    [brk, 0]
                ]
            ),
            ("xfn_r159b16@5: catch-return value x0 " ++ Fc)
        ]
    ].

%% Positives (R159b): the compiled call staging that saves and restores a dead x11 around a TC extra-argument store after
%% a handler joins (through x29 and through a computed stack pointer), the save and restore of a dead x16 around a
%% large-offset frame store after a call, and a copy of a dead scratch register spilled and reloaded.
% local
% -spec xav_a64_r159b_pos_cases() -> list().
xav_a64_r159b_pos_cases() ->
    [
        [
            "a64-pos-r159b-staging-save-x11",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159bp1",
                [[bl, "rt_b_car"]],
                [
                    ['stur-x', 11, 29, -144],
                    ['ldur-x', 11, 29, -16],
                    ['str-x', 11, 28, 512],
                    ['ldur-x', 11, 29, -144]
                ]
            )
        ],
        [
            "a64-pos-r159b-staging-save-x11-sp",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159bp2",
                [[bl, "rt_b_car"]],
                [
                    ['sub-i', 17, 29, 144],
                    ['str-x', 11, 17, 0],
                    ['str-x', 0, 28, 512],
                    ['sub-i', 11, 29, 144],
                    ['ldr-x', 11, 11, 0]
                ]
            )
        ],
        [
            "a64-pos-r159b-large-off-save-x16",
            true,
            xav_a64_r159b_call_fn(
                "xfn_r159bp3",
                [
                    ['stur-x', 0, 29, -8],
                    ['ldur-x', 17, 29, -8],
                    ['sub-i', 31, 31, 16],
                    ['str-x', 16, 31, 0],
                    ['sub-i', 16, 29, 24],
                    ['str-x', 17, 16, 0],
                    ['ldr-x', 16, 31, 0],
                    ['add-i', 31, 31, 16],
                    ['sub-i', 31, 31, 16],
                    ['str-x', 16, 31, 0],
                    ['sub-i', 16, 29, 32],
                    ['str-x', 17, 16, 0],
                    ['ldr-x', 16, 31, 0],
                    ['add-i', 31, 31, 16]
                ]
            )
        ],
        [
            "a64-pos-r159b-dead-copy-spill",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159bp4",
                [[bl, "rt_b_car"]],
                [['mov-rr', 12, 11], ['stur-x', 12, 29, -144], ['ldur-x', 12, 29, -144]]
            )
        ]
    ].

%% A framed function with 32 bytes of locals that runs `body` before its epilogue (no call).
% local
% -spec xav_a64_r159c_fn(string(), list()) -> list().
xav_a64_r159c_fn(Fname, Body) ->
    xav_a64_dump(
        Fname,
        ([[lbl, Fname], ['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31], ['sub-i', 31, 31, 32]] ++ (Body ++ [['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], [ret]]))
    ).

%% Negatives (R159c) on sp bounces: a dead scratch spill (stack-word bit 4) or a static label address spill (bit 2)
%% keeps its mark when sp rises over it and falls back (add-i / add-i12 / add-ext / ldp-post / mov sp, x29 / a call /
%% the unwinder), so the reload is still an unknown-offset pointer, a refused FP/SIMD reload or a static address, and a
%% stale reload below sp never regains the dead-spill permission.
% local
% -spec xav_a64_neg_r159c_cases() -> list().
xav_a64_neg_r159c_cases() ->
    Uw = "read of unwritten stack bytes",
    Bnc = [['add-i', 31, 31, 16], ['sub-i', 31, 31, 16]],
    Esc = [['sub-i12', 17, 17, 15], [movz, 0, 0, 0], ['str-x', 0, 17, 320], ['str-x', 0, 17, 496]],
    [
        [
            "a64-neg-r159c-postcall-x17-bounce",
            nil,
            xav_a64_r159b_call_fn(
                "xfn_r159c01",
                ([['str-x', 17, 31, 0]] ++ (Bnc ++ al_cons(['ldr-x', 17, 31, 0], Esc)))
            ),
            ("xfn_r159c01@8: " ++ Uw)
        ],
        [
            "a64-neg-r159c-handler-x17-bounce",
            nil,
            xav_a64_w6_catch_fn(
                "xfn_r159c02",
                [[bl, "rt_b_car"]],
                ([['str-x', 17, 31, 0]] ++ (Bnc ++ al_cons(['ldr-x', 17, 31, 0], Esc)))
            ),
            ("xfn_r159c02@39: " ++ Uw)
        ],
        [
            "a64-neg-r159c-twofn-fp-x11-bounce",
            nil,
            xav_a64_r159b_throw(
                "xfn_r159ct03",
                [['ldr-x', 11, 29, 0]],
                "xfn_r159bk03",
                ([['str-x', 11, 31, 0]] ++ (Bnc ++ [['ldr-x', 11, 31, 0], [movz, 0, 0, 0], ['str-x', 0, 11, 8]]))
            ),
            ("xfn_r159bk03@39: " ++ Uw)
        ],
        [
            "a64-neg-r159c-bounce-fp-reload",
            nil,
            xav_a64_r159b_call_fn(
                "xfn_r159c04",
                ([['str-x', 17, 31, 0]] ++ (Bnc ++ [
                    ['ldr-d', 0, 31, 0],
                    ['fmov-xd', 1, 0],
                    ['sub-i12', 1, 1, 15],
                    [movz, 0, 0, 0],
                    ['str-x', 0, 1, 320]
                ]))
            ),
            ("xfn_r159c04@8: " ++ Uw)
        ],
        [
            "a64-neg-r159c-label-spill-bounce",
            nil,
            xav_a64_r159c_fn(
                "xfn_r159c05",
                ([['adr-lbl', 1, "xfn_r159c05"], ['str-x', 1, 31, 0]] ++ (Bnc ++ [['ldr-x', 1, 31, 0], [movz, 0, 0, 0], ['str-x', 0, 1, 0]]))
            ),
            ("xfn_r159c05@8: " ++ Uw)
        ],
        [
            "a64-neg-r159c-ldp-post-bounce",
            nil,
            xav_a64_r159b_call_fn(
                "xfn_r159c06",
                ([['str-x', 17, 31, 0], ['ldp-post', 1, 2, 31, 2], ['sub-i', 31, 31, 16], ['ldr-x', 17, 31, 0]] ++ Esc)
            ),
            ("xfn_r159c06@6: " ++ Uw)
        ],
        [
            "a64-neg-r159c-mov-sp-fp-bounce",
            nil,
            xav_a64_r159b_call_fn(
                "xfn_r159c07",
                ([['str-x', 17, 31, 0], ['mov-rr', 31, 29], ['sub-i', 31, 31, 32], ['ldr-x', 17, 31, 0]] ++ Esc)
            ),
            ("xfn_r159c07@8: " ++ Uw)
        ],
        [
            "a64-neg-r159c-bounce-return-x0",
            nil,
            xav_a64_r159b_call_fn("xfn_r159c08", ([['str-x', 17, 31, 0]] ++ (Bnc ++ [['ldr-x', 0, 31, 0]]))),
            ("xfn_r159c08@8: " ++ Uw)
        ],
        [
            "a64-neg-r159c-add-i12-bounce",
            nil,
            xav_a64_dump(
                "xfn_r159c09",
                ([
                    [lbl, "xfn_r159c09"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i12', 31, 31, 1],
                    [bl, "rt_b_car"],
                    ['str-x', 17, 31, 0],
                    ['add-i12', 31, 31, 1],
                    ['sub-i12', 31, 31, 1],
                    ['ldr-x', 17, 31, 0]
                ] ++ (Esc ++ [['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], [ret]]))
            ),
            ("xfn_r159c09@8: " ++ Uw)
        ],
        [
            "a64-neg-r159c-add-ext-bounce",
            nil,
            xav_a64_r159b_call_fn(
                "xfn_r159c10",
                ([
                    ['str-x', 17, 31, 0],
                    [movz, 9, 16, 0],
                    ['add-ext', 31, 31, 9],
                    ['sub-i', 31, 31, 16],
                    ['ldr-x', 17, 31, 0]
                ] ++ Esc)
            ),
            ("xfn_r159c10@9: " ++ Uw)
        ],
        [
            "a64-neg-r159c-below-sp-reload-respill",
            nil,
            xav_a64_r159b_call_fn(
                "xfn_r159c11",
                [['str-x', 17, 31, 0], ['add-i', 31, 31, 16], ['ldur-x', 17, 31, -16], ['str-x', 17, 31, 0]]
            ),
            "xfn_r159c11@8: forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-r159c-call-between-bounce",
            nil,
            xav_a64_r159b_call_fn(
                "xfn_r159c12",
                ([
                    ['str-x', 17, 31, 0],
                    ['add-i', 31, 31, 16],
                    [bl, "rt_b_car"],
                    ['sub-i', 31, 31, 16],
                    ['ldr-x', 17, 31, 0]
                ] ++ Esc)
            ),
            ("xfn_r159c12@9: " ++ Uw)
        ],
        [
            "a64-neg-r159c-label-pair-bounce",
            nil,
            xav_a64_r159c_fn(
                "xfn_r159c13",
                ([['adr-lbl', 1, "xfn_r159c13"], ['stp-off', 1, 1, 31, 0]] ++ (Bnc ++ [['ldp-off', 2, 3, 31, 0], [movz, 0, 0, 0], ['str-x', 0, 3, 0]]))
            ),
            ("xfn_r159c13@8: " ++ Uw)
        ],
        [
            "a64-neg-r159c-unwind-releases-label",
            nil,
            xav_a64_w6_catch_fn(
                "xfn_r159c14",
                [
                    ['sub-i', 31, 31, 16],
                    ['adr-lbl', 3, "xfn_r159c14"],
                    ['str-x', 3, 31, 0],
                    [bl, "rt_b_car"],
                    ['add-i', 31, 31, 16]
                ],
                [
                    ['sub-i', 31, 31, 16],
                    ['ldr-x', 3, 31, 0],
                    [movz, 0, 0, 0],
                    ['str-x', 0, 3, 0],
                    ['add-i', 31, 31, 16]
                ]
            ),
            ("xfn_r159c14@41: " ++ Uw)
        ],
        [
            "a64-neg-r159c-released-word-not-eligible",
            nil,
            xav_a64_r159c_fn(
                "xfn_r159c18",
                ([['str-x', 0, 31, 0]] ++ (Bnc ++ [['ldr-x', 0, 31, 0], [movz, 1, 0, 0], [bl, "rt_call_clo"]]))
            ),
            ("xfn_r159c18@7: " ++ Uw)
        ]
    ].

%% Negatives (R159c) on forged closure constants: `movn` and a `movk` at halfword 3 or on a `movn` word keep an exact
%% 48-bit sign-extended constant, so a tag-4 word built without ALU ops is no deliverable caught value.
% local
% -spec xav_a64_neg_r159c_cases_b() -> list().
xav_a64_neg_r159c_cases_b() ->
    Fc = "catch-return value x0 is a forged closure (an exact tag-4 constant)",
    [
        [
            "a64-neg-r159c-forged-movk-hw3",
            nil,
            xav_a64_dump(
                "xfn_r159c15",
                [
                    [lbl, "xfn_r159c15"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 4, 0],
                    [movk, 0, 4096, 1],
                    [movk, 0, 0, 3],
                    [b, "rt_unwind_return"]
                ]
            ),
            ("xfn_r159c15@6: " ++ Fc)
        ],
        [
            "a64-neg-r159c-forged-movn",
            nil,
            xav_a64_dump(
                "xfn_r159c16",
                [
                    [lbl, "xfn_r159c16"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movn, 0, 3, 0],
                    [b, "rt_unwind_return"]
                ]
            ),
            ("xfn_r159c16@4: " ++ Fc)
        ],
        [
            "a64-neg-r159c-forged-movn-movk",
            nil,
            xav_a64_dump(
                "xfn_r159c17",
                [
                    [lbl, "xfn_r159c17"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movn, 0, 0, 0],
                    [movk, 0, 65532, 0],
                    [b, "rt_unwind_return"]
                ]
            ),
            ("xfn_r159c17@5: " ++ Fc)
        ],
        [
            "a64-neg-r159c-movn-movk-sp-sign",
            nil,
            xav_a64_r159c_fn("xfn_r159c19", [[movn, 9, 0, 0], [movk, 9, 65520, 0], ['sub-ext', 31, 31, 9]]),
            "xfn_r159c19@6: unaligned or out-of-range sp ext adjustment"
        ]
    ].

%% Positives (R159c): exact non-tag-4 `movn` / halfword-3 constants are deliverable, and a dead x16 save slot that sp
%% released and re-exposed is clean again once rewritten whole.
% local
% -spec xav_a64_r159c_pos_cases() -> list().
xav_a64_r159c_pos_cases() ->
    [
        [
            "a64-pos-r159c-deliver-movn",
            true,
            xav_a64_dump(
                "xfn_r159cp1",
                [
                    [lbl, "xfn_r159cp1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movn, 0, 0, 0],
                    [b, "rt_unwind_return"]
                ]
            )
        ],
        [
            "a64-pos-r159c-deliver-movk-hw3",
            true,
            xav_a64_dump(
                "xfn_r159cp2",
                [
                    [lbl, "xfn_r159cp2"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 8, 0],
                    [movk, 0, 0, 3],
                    [b, "rt_unwind_return"]
                ]
            )
        ],
        [
            "a64-pos-r159c-released-dead-slot-rewritten",
            true,
            xav_a64_r159b_call_fn(
                "xfn_r159cp3",
                [
                    ['stur-x', 0, 29, -8],
                    ['ldur-x', 17, 29, -8],
                    ['sub-i', 31, 31, 16],
                    ['str-x', 16, 31, 0],
                    ['sub-i', 16, 29, 24],
                    ['str-x', 17, 16, 0],
                    ['ldr-x', 16, 31, 0],
                    ['add-i', 31, 31, 16],
                    ['sub-i', 31, 31, 16],
                    [movz, 1, 5, 0],
                    ['str-x', 1, 31, 0],
                    ['ldr-x', 2, 31, 0],
                    ['str-x', 2, 28, 512],
                    ['add-i', 31, 31, 16]
                ]
            )
        ]
    ].

%% Alien semantics helpers

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

