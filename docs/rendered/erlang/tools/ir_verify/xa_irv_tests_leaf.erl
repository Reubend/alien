% [Alien pure view (erlang) | 2 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_air_neg_expected_leaf/0]).

%% Leaf-verifier negative AIR fixtures, each `(name . air-module-form)`.
% local
% -spec xav_air_neg_leaf_cases() -> list().
xav_air_neg_leaf_cases() ->
    [
        al_cons("air-neg-leaf-noguard-only", [
            'air-module',
            m,
            [func, f, [[x, val]], '->', [val], [attrs, noguard], [block, entry, [[x, val]], [ret, x]]]
        ]),
        al_cons("air-neg-leaf-no-tc-only", [
            'air-module',
            m,
            [func, f, [[x, val]], '->', [val], [attrs, 'no-tc'], [block, entry, [[x, val]], [ret, x]]]
        ]),
        al_cons("air-neg-leaf-bail-str", [
            'air-module',
            m,
            [func, f, [[x, val]], '->', [val], [block, entry, [[x, val]], [trap, "leaf_bail"]]]
        ]),
        al_cons("air-neg-leaf-bail-sym", [
            'air-module',
            m,
            [func, f, [[leaf_bail, val]], '->', [val], [block, entry, [[leaf_bail, val]], [trap, leaf_bail]]]
        ]),
        al_cons("air-neg-leaf-bail-imm-sym", [
            'air-module',
            m,
            [func, f, [[x, val]], '->', [val], [block, entry, [[x, val]], [trap, [sym, leaf_bail]]]]
        ]),
        al_cons("air-neg-leaf-bail-imm-kind", [
            'air-module',
            m,
            [func, f, [[x, val]], '->', [val], [block, entry, [[x, val]], [trap, [kind, leaf_bail]]]]
        ]),
        al_cons("air-neg-leaf-bail-imm-str", [
            'air-module',
            m,
            [func, f, [[x, val]], '->', [val], [block, entry, [[x, val]], [trap, [str, "leaf_bail"]]]]
        ]),
        al_cons("air-neg-leaf-bail-cold-branch", [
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
                    ['=', [w, i64], ['l.val.bits', x]],
                    ['=', [c, b1], ['l.eq', w, [i, 7]]],
                    [br, c, bail, ok]
                ],
                [block, ok, nil, [ret, x]],
                [block, bail, nil, [attrs, cold], [trap, "leaf_bail"]]
            ]
        ])
    ].

%% Expected rejection reasons for `xav-air-neg-leaf-cases`.
% -spec xav_air_neg_expected_leaf() -> xai_str_pair_list().
xav_air_neg_expected_leaf() ->
    [
        al_cons("air-neg-leaf-noguard-only", "f: function attr noguard requires a privileged module"),
        al_cons("air-neg-leaf-no-tc-only", "f: function attr no-tc requires a privileged module"),
        al_cons("air-neg-leaf-bail-str", "trap kind leaf_bail is reserved for compiler leaf clones"),
        al_cons("air-neg-leaf-bail-sym", "trap kind leaf_bail is reserved for compiler leaf clones"),
        al_cons("air-neg-leaf-bail-imm-sym", "trap kind leaf_bail is reserved for compiler leaf clones"),
        al_cons("air-neg-leaf-bail-imm-kind", "trap kind leaf_bail is reserved for compiler leaf clones"),
        al_cons("air-neg-leaf-bail-imm-str", "trap kind leaf_bail is reserved for compiler leaf clones"),
        al_cons("air-neg-leaf-bail-cold-branch", "trap kind leaf_bail is reserved for compiler leaf clones")
    ].

%% Alien semantics helpers

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

