% [Alien pure view (erlang) | 16 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_modexp_data/0, xa_air_rt_w1d_modexp_nonx64_stubs/0, xa_air_rt_w1d_modexp_routines/0]).

%% Static modexp data: lazy CPUID flag word (8 B) and parameter validation error message.
xa_air_rt_w1d_modexp_data() ->
    [
        [data, "rt_d_modexp_hw_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
        [
            data,
            "rt_d_modexp_bad",
            "string",
            "bytes-modexp-ct: invalid modulus (odd >= 3, 1..512 bytes) or input length (> 512 bytes)\n"
        ]
    ].

%% Portable fallback stubs for targets without the x86-64 BMI2+ADX+AVX2 Montgomery leaves.
xa_air_rt_w1d_modexp_nonx64_stubs() ->
    [
        [routine, "rt_modexp_hw_probe", [[dummy, i64]], '->', [i64], [attrs, noguard], [ret, 1]],
        [
            routine,
            "rt_mont_mul_hw",
            [[dp, i64], [ap, i64], [bp, i64], [mp, i64], [tp, i64], [nl, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, 0]
        ],
        [
            routine,
            "rt_mont_sqr_hw",
            [[dp, i64], [ap, i64], [mp, i64], [tp, i64], [nl, i64], [cnt, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, 0]
        ],
        [
            routine,
            "rt_mont_gather_hw",
            [[dp, i64], [tblp, i64], [idx, i64], [nl, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, 0]
        ],
        [
            routine,
            "rt_mont_rmodn_hw",
            [[dp, i64], [mp, i64], [tp, i64], [nl, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, 0]
        ],
        [
            routine,
            "rt_p384_mont_mul_hw",
            [[dp, i64], [ap, i64], [bp, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, 0]
        ],
        [
            routine,
            "rt_p384_mont_sq_hw",
            [[dp, i64], [ap, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, 0]
        ],
        [
            routine,
            "rt_p384_add_hw",
            [[dp, i64], [ap, i64], [bp, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, 0]
        ],
        [
            routine,
            "rt_p384_sub_hw",
            [[dp, i64], [ap, i64], [bp, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, 0]
        ],
        [
            routine,
            "rt_p384_lookup_hw",
            [[dp, i64], [tp, i64], [k, i64], [e, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, 0]
        ]
    ].

%% Lazy HW dispatch probe, portable 64-bit CIOS Montgomery multiply, and mul/sqr dispatch wrappers.
% local
xa_air_rt_w1d_modexp_mul_routines() ->
    [
        [
            routine,
            "rt_w1d_modexp_hw_flags",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [fp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_modexp_hw_flags"]]]],
                    [f, i64, [load, i64, fp, 0]]
                ],
                ['if', ['!=', f, 0], [ret, f]],
                ['let', [[v, i64, [call, "rt_modexp_hw_probe", 0]]], [store, i64, fp, 0, v], [ret, v]]
            ]
        ],
        [
            routine,
            "rt_w1d_modexp_mont_mul_sw",
            [[dp, i64], [ap, i64], [bp, i64], [mp, i64], [tp, i64], [nl, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [d, ptr, ['i64->ptr', dp]],
                    [a, ptr, ['i64->ptr', ap]],
                    [b, ptr, ['i64->ptr', bp]],
                    [n, ptr, ['i64->ptr', mp]],
                    [true, ptr, ['i64->ptr', tp]],
                    [n0, i64, [load, i64, ['i64->ptr', tp], 1040]],
                    [nb, i64, [shl, nl, 3]],
                    [z, i64, 0],
                    [i, i64, 0]
                ],
                [while, ['<=', z, nb], [store, i64, true, z, 0], ['set!', z, ['+', z, 8]]],
                [
                    while,
                    ['<', i, nb],
                    [
                        'let',
                        [[bi, i64, [load, i64, b, i]], [c, i64, 0], [j, i64, 0]],
                        [
                            while,
                            ['<', j, nb],
                            [
                                'let*',
                                [
                                    [aj, i64, [load, i64, a, j]],
                                    [lo, i64, ['*', aj, bi]],
                                    [hi, i64, [umulh, aj, bi]],
                                    [tj, i64, [load, i64, true, j]],
                                    [s1, i64, ['+', tj, lo]],
                                    [c1, i64, [select, ['u<', s1, tj], 1, 0]],
                                    [s2, i64, ['+', s1, c]],
                                    [c2, i64, [select, ['u<', s2, s1], 1, 0]]
                                ],
                                [store, i64, true, j, s2],
                                ['set!', c, ['+', hi, ['+', c1, c2]]]
                            ],
                            ['set!', j, ['+', j, 8]]
                        ],
                        [
                            'let*',
                            [[tn, i64, [load, i64, true, nb]], [s3, i64, ['+', tn, c]]],
                            [store, i64, true, nb, s3],
                            [store, i64, true, ['+', nb, 8], [select, ['u<', s3, tn], 1, 0]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [m, i64, ['*', [load, i64, true, 0], n0]],
                            [n0w, i64, [load, i64, n, 0]],
                            [lo0, i64, ['*', m, n0w]],
                            [hi0, i64, [umulh, m, n0w]],
                            [s0, i64, ['+', [load, i64, true, 0], lo0]],
                            [c, i64, ['+', hi0, [select, ['u<', s0, lo0], 1, 0]]],
                            [j, i64, 8]
                        ],
                        [
                            while,
                            ['<', j, nb],
                            [
                                'let*',
                                [
                                    [nj, i64, [load, i64, n, j]],
                                    [lo, i64, ['*', m, nj]],
                                    [hi, i64, [umulh, m, nj]],
                                    [tj, i64, [load, i64, true, j]],
                                    [s1, i64, ['+', tj, lo]],
                                    [c1, i64, [select, ['u<', s1, tj], 1, 0]],
                                    [s2, i64, ['+', s1, c]],
                                    [c2, i64, [select, ['u<', s2, s1], 1, 0]]
                                ],
                                [store, i64, true, ['-', j, 8], s2],
                                ['set!', c, ['+', hi, ['+', c1, c2]]]
                            ],
                            ['set!', j, ['+', j, 8]]
                        ],
                        [
                            'let*',
                            [
                                [tn, i64, [load, i64, true, nb]],
                                [s3, i64, ['+', tn, c]],
                                [c3, i64, [select, ['u<', s3, tn], 1, 0]]
                            ],
                            [store, i64, true, ['-', nb, 8], s3],
                            [store, i64, true, nb, ['+', [load, i64, true, ['+', nb, 8]], c3]]
                        ]
                    ],
                    ['set!', i, ['+', i, 8]]
                ],
                [
                    'let',
                    [['bor', i64, 0], [j, i64, 0]],
                    [
                        while,
                        ['<', j, nb],
                        [
                            'let*',
                            [
                                [tj, i64, [load, i64, true, j]],
                                [nj, i64, [load, i64, n, j]],
                                [d1, i64, ['-', tj, nj]],
                                [b1, i64, [select, ['u<', tj, nj], 1, 0]],
                                [d2, i64, ['-', d1, 'bor']],
                                [b2, i64, [select, ['u<', d1, 'bor'], 1, 0]]
                            ],
                            [store, i64, d, j, d2],
                            ['set!', 'bor', ['or', b1, b2]]
                        ],
                        ['set!', j, ['+', j, 8]]
                    ],
                    [
                        'let',
                        [[keep, i64, ['-', 0, [select, ['u<', [load, i64, true, nb], 'bor'], 1, 0]]], [k, i64, 0]],
                        [
                            while,
                            ['<', k, nb],
                            [
                                'let',
                                [[tv, i64, [load, i64, true, k]], [dv, i64, [load, i64, d, k]]],
                                [store, i64, d, k, ['xor', dv, ['and', keep, ['xor', tv, dv]]]]
                            ],
                            ['set!', k, ['+', k, 8]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_modexp_mont_mul",
            [[dp, i64], [ap, i64], [bp, i64], [sb, i64], [nl, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', ['and', hw, 2], 0],
                ['call-void', "rt_mont_mul_hw", dp, ap, bp, sb, ['+', sb, 3072], nl],
                ['call-void', "rt_w1d_modexp_mont_mul_sw", dp, ap, bp, sb, ['+', sb, 3072], nl]
            ]
        ],
        [
            routine,
            "rt_w1d_modexp_mont_sqr_n",
            [[dp, i64], [sb, i64], [nl, i64], [cnt, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', ['and', hw, 2], 0],
                ['call-void', "rt_mont_sqr_hw", dp, dp, sb, ['+', sb, 3072], nl, cnt],
                [
                    'let',
                    [[i, i64, 0]],
                    [
                        while,
                        ['<', i, cnt],
                        ['call-void', "rt_w1d_modexp_mont_mul_sw", dp, dp, dp, sb, ['+', sb, 3072], nl],
                        ['set!', i, ['+', i, 1]]
                    ]
                ]
            ]
        ]
    ].

%% Constant-time limb arithmetic helpers: fused 2-pass modular doubling and modular addition.
% local
xa_air_rt_w1d_modexp_arith_routines() ->
    [
        [
            routine,
            "rt_w1d_modexp_dbl_mod",
            [[dp, i64], [mp, i64], [tmp_p, i64], [nl, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [d, ptr, ['i64->ptr', dp]],
                    [n, ptr, ['i64->ptr', mp]],
                    [u, ptr, ['i64->ptr', tmp_p]],
                    [nb, i64, [shl, nl, 3]],
                    [carry, i64, 0],
                    ['bor', i64, 0],
                    [j, i64, 0]
                ],
                [
                    while,
                    ['<', j, nb],
                    [
                        'let*',
                        [
                            [x, i64, [load, i64, d, j]],
                            [y, i64, ['or', [shl, x, 1], carry]],
                            [nj, i64, [load, i64, n, j]],
                            [d1, i64, ['-', y, nj]],
                            [b1, i64, [select, ['u<', y, nj], 1, 0]],
                            [d2, i64, ['-', d1, 'bor']],
                            [b2, i64, [select, ['u<', d1, 'bor'], 1, 0]]
                        ],
                        ['set!', carry, [shr, x, 63]],
                        [store, i64, d, j, y],
                        [store, i64, u, j, d2],
                        ['set!', 'bor', ['or', b1, b2]]
                    ],
                    ['set!', j, ['+', j, 8]]
                ],
                [
                    'let',
                    [[keep, i64, ['-', 0, [select, ['u<', carry, 'bor'], 1, 0]]], [k, i64, 0]],
                    [
                        while,
                        ['<', k, nb],
                        [
                            'let',
                            [[xv, i64, [load, i64, d, k]], [uv, i64, [load, i64, u, k]]],
                            [store, i64, d, k, ['xor', uv, ['and', keep, ['xor', xv, uv]]]]
                        ],
                        ['set!', k, ['+', k, 8]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_modexp_add_mod",
            [[dp, i64], [ap, i64], [bp, i64], [mp, i64], [tmp_p, i64], [nl, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [d, ptr, ['i64->ptr', dp]],
                    [a, ptr, ['i64->ptr', ap]],
                    [b, ptr, ['i64->ptr', bp]],
                    [n, ptr, ['i64->ptr', mp]],
                    [u, ptr, ['i64->ptr', tmp_p]],
                    [nb, i64, [shl, nl, 3]],
                    [carry, i64, 0],
                    ['bor', i64, 0],
                    [j, i64, 0]
                ],
                [
                    while,
                    ['<', j, nb],
                    [
                        'let*',
                        [
                            [aj, i64, [load, i64, a, j]],
                            [bj, i64, [load, i64, b, j]],
                            [s1, i64, ['+', aj, bj]],
                            [c1, i64, [select, ['u<', s1, aj], 1, 0]],
                            [s2, i64, ['+', s1, carry]],
                            [c2, i64, [select, ['u<', s2, s1], 1, 0]],
                            [nj, i64, [load, i64, n, j]],
                            [d1, i64, ['-', s2, nj]],
                            [b1, i64, [select, ['u<', s2, nj], 1, 0]],
                            [d2, i64, ['-', d1, 'bor']],
                            [b2, i64, [select, ['u<', d1, 'bor'], 1, 0]]
                        ],
                        [store, i64, d, j, s2],
                        [store, i64, u, j, d2],
                        ['set!', carry, ['or', c1, c2]],
                        ['set!', 'bor', ['or', b1, b2]]
                    ],
                    ['set!', j, ['+', j, 8]]
                ],
                [
                    'let',
                    [[keep, i64, ['-', 0, [select, ['u<', carry, 'bor'], 1, 0]]], [k, i64, 0]],
                    [
                        while,
                        ['<', k, nb],
                        [
                            'let',
                            [[sv, i64, [load, i64, d, k]], [uv, i64, [load, i64, u, k]]],
                            [store, i64, d, k, ['xor', uv, ['and', keep, ['xor', sv, uv]]]]
                        ],
                        ['set!', k, ['+', k, 8]]
                    ]
                ]
            ]
        ]
    ].

%% Big-endian byte pack/unpack and constant-time masked 16-entry table gather (AVX2 + portable).
% local
xa_air_rt_w1d_modexp_io_routines() ->
    [
        [
            routine,
            "rt_w1d_modexp_unpack_be",
            [[dp, i64], [sp, i64], [blen, i64], [nl, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [d, ptr, ['i64->ptr', dp]],
                    [s, ptr, ['i64->ptr', sp]],
                    [nb, i64, [shl, nl, 3]],
                    [j, i64, 0],
                    [k, i64, 0]
                ],
                [while, ['<', j, nb], [store, i64, d, j, 0], ['set!', j, ['+', j, 8]]],
                [
                    while,
                    ['<', k, blen],
                    [
                        'let*',
                        [
                            [bv, i64, [zext, i64, [load, i8, s, ['-', ['-', blen, 1], k]]]],
                            [off, i64, [shl, [shr, k, 3], 3]],
                            [sh, i64, [shl, ['and', k, 7], 3]]
                        ],
                        [store, i64, d, off, ['or', [load, i64, d, off], [shl, bv, sh]]]
                    ],
                    ['set!', k, ['+', k, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_modexp_pack_be",
            [[op, i64], [sp, i64], [mlen, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[o, ptr, ['i64->ptr', op]], [s, ptr, ['i64->ptr', sp]], [k, i64, 0]],
                [
                    while,
                    ['<', k, mlen],
                    [
                        'let*',
                        [
                            [w, i64, [load, i64, s, [shl, [shr, k, 3], 3]]],
                            [bv, i64, ['and', [shr, w, [shl, ['and', k, 7], 3]], 255]]
                        ],
                        [store, i8, o, ['-', ['-', mlen, 1], k], [trunc, i8, bv]]
                    ],
                    ['set!', k, ['+', k, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_modexp_ct_gather",
            [[dp, i64], [tblp, i64], [idx, i64], [nl, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', ['and', hw, 2], 0],
                ['call-void', "rt_mont_gather_hw", dp, tblp, idx, nl],
                [
                    'let',
                    [[d, ptr, ['i64->ptr', dp]], [nb, i64, [shl, nl, 3]], [j, i64, 0], [k, i64, 0]],
                    [while, ['<', j, nb], [store, i64, d, j, 0], ['set!', j, ['+', j, 8]]],
                    [
                        while,
                        ['<', k, 16],
                        [
                            'let*',
                            [
                                [diff, i64, ['xor', k, idx]],
                                [nz, i64, [shr, ['or', diff, ['-', 0, diff]], 63]],
                                [mask, i64, ['-', nz, 1]],
                                [ep, ptr, ['i64->ptr', ['+', tblp, ['*', k, nb]]]],
                                [o, i64, 0]
                            ],
                            [
                                while,
                                ['<', o, nb],
                                [store, i64, d, o, ['or', [load, i64, d, o], ['and', [load, i64, ep, o], mask]]],
                                ['set!', o, ['+', o, 8]]
                            ]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ]
                ]
            ]
        ]
    ].

%% Montgomery setup (`R mod N`, `R^2 mod N`), Horner base reduction, and 4-bit window step.
% local
xa_air_rt_w1d_modexp_prep_routines() ->
    [
        [
            routine,
            "rt_w1d_modexp_setup_r2",
            [[sb, i64], [nl, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [omp, i64, ['+', sb, 1024]],
                    [r2p, i64, ['+', sb, 512]],
                    [winp, i64, ['+', sb, 2560]],
                    [tmpp, i64, ['+', sb, 2048]],
                    [om, ptr, ['i64->ptr', ['+', sb, 1024]]],
                    [nb, i64, [shl, nl, 3]]
                ],
                [
                    'if',
                    ['!=', ['and', hw, 2], 0],
                    ['call-void', "rt_mont_rmodn_hw", omp, sb, tmpp, nl],
                    [
                        'let',
                        [[j, i64, 0], [bits, i64, [shl, nl, 6]], [b, i64, 0]],
                        [while, ['<', j, nb], [store, i64, om, j, 0], ['set!', j, ['+', j, 8]]],
                        [store, i64, om, 0, 1],
                        [
                            while,
                            ['<', b, bits],
                            ['call-void', "rt_w1d_modexp_dbl_mod", omp, sb, tmpp, nl],
                            ['set!', b, ['+', b, 1]]
                        ]
                    ]
                ],
                [memcpy, ['i64->ptr', winp], om, nb],
                ['call-void', "rt_w1d_modexp_dbl_mod", winp, sb, tmpp, nl],
                ['call-void', "rt_w1d_modexp_mont_sqr_n", winp, sb, nl, 6, hw],
                [memcpy, ['i64->ptr', r2p], om, nb],
                [
                    'let',
                    [[e, i64, nl]],
                    [
                        while,
                        ['>', e, 0],
                        [
                            'if',
                            ['!=', ['and', e, 1], 0],
                            ['call-void', "rt_w1d_modexp_mont_mul", r2p, r2p, winp, sb, nl, hw]
                        ],
                        ['set!', e, [shr, e, 1]],
                        ['if', ['>', e, 0], ['call-void', "rt_w1d_modexp_mont_sqr_n", winp, sb, nl, 1, hw]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_modexp_reduce_base",
            [[sb, i64], [bp, i64], [blen, i64], [nl, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [accp, i64, ['+', sb, 1536]],
                    [r2p, i64, ['+', sb, 512]],
                    [tmpp, i64, ['+', sb, 2048]],
                    [winp, i64, ['+', sb, 2560]],
                    [ap, ptr, ['i64->ptr', ['+', sb, 1536]]],
                    [cbytes, i64, [shl, nl, 3]],
                    [j, i64, 0]
                ],
                [while, ['<', j, cbytes], [store, i64, ap, j, 0], ['set!', j, ['+', j, 8]]],
                [
                    'if',
                    ['>', blen, 0],
                    [
                        'let',
                        [[first, i64, blen]],
                        [while, ['>', first, cbytes], ['set!', first, ['-', first, cbytes]]],
                        ['call-void', "rt_w1d_modexp_unpack_be", winp, bp, first, nl],
                        ['call-void', "rt_w1d_modexp_mont_mul", accp, winp, r2p, sb, nl, hw],
                        [
                            'let',
                            [[pos, i64, first]],
                            [
                                while,
                                ['<', pos, blen],
                                ['call-void', "rt_w1d_modexp_mont_mul", tmpp, accp, r2p, sb, nl, hw],
                                ['call-void', "rt_w1d_modexp_unpack_be", winp, ['+', bp, pos], cbytes, nl],
                                ['call-void', "rt_w1d_modexp_mont_mul", accp, winp, r2p, sb, nl, hw],
                                ['call-void', "rt_w1d_modexp_add_mod", accp, tmpp, accp, sb, winp, nl],
                                ['set!', pos, ['+', pos, cbytes]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_modexp_step4",
            [[sb, i64], [nib, i64], [nl, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[accp, i64, ['+', sb, 1536]], [winp, i64, ['+', sb, 2560]], [tblp, i64, ['+', sb, 4128]]],
                ['call-void', "rt_w1d_modexp_mont_sqr_n", accp, sb, nl, 4, hw],
                ['call-void', "rt_w1d_modexp_ct_gather", winp, tblp, nib, nl, hw],
                ['call-void', "rt_w1d_modexp_mont_mul", accp, accp, winp, sb, nl, hw]
            ]
        ]
    ].

%% Exponentiation driver and `bytes-modexp-ct` builtin entrypoint.
% local
xa_air_rt_w1d_modexp_entry_routines() ->
    [
        [
            routine,
            "rt_w1d_modexp_raw",
            [[ob, i64], [oe, i64], [om, i64], [oo, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [blen, i64, [load, i64, ['i64->ptr', ob], 8]],
                    [elen, i64, [load, i64, ['i64->ptr', oe], 8]],
                    [mlen, i64, [load, i64, ['i64->ptr', om], 8]],
                    [nl, i64, [shr, ['+', mlen, 7], 3]],
                    [stride, i64, [shl, nl, 3]],
                    [hw, i64, [call, "rt_w1d_modexp_hw_flags"]],
                    [scr, ptr, [alloca, 12800]],
                    [sb, i64, ['ptr->i64', scr]],
                    [omp, i64, ['+', sb, 1024]],
                    [accp, i64, ['+', sb, 1536]],
                    [tmpp, i64, ['+', sb, 2048]],
                    [winp, i64, ['+', sb, 2560]],
                    [tblp, i64, ['+', sb, 4128]]
                ],
                ['call-void', "rt_w1d_modexp_unpack_be", sb, ['+', om, 16], mlen, nl],
                [
                    'let*',
                    [[w0, i64, [load, i64, ['i64->ptr', sb], 0]], [inv, i64, 1]],
                    ['set!', inv, ['*', inv, ['-', 2, ['*', w0, inv]]]],
                    ['set!', inv, ['*', inv, ['-', 2, ['*', w0, inv]]]],
                    ['set!', inv, ['*', inv, ['-', 2, ['*', w0, inv]]]],
                    ['set!', inv, ['*', inv, ['-', 2, ['*', w0, inv]]]],
                    ['set!', inv, ['*', inv, ['-', 2, ['*', w0, inv]]]],
                    ['set!', inv, ['*', inv, ['-', 2, ['*', w0, inv]]]],
                    [store, i64, ['i64->ptr', ['+', sb, 3072]], 1040, ['-', 0, inv]]
                ],
                ['call-void', "rt_w1d_modexp_setup_r2", sb, nl, hw],
                ['call-void', "rt_w1d_modexp_reduce_base", sb, ['+', ob, 16], blen, nl, hw],
                [memcpy, ['i64->ptr', tblp], ['i64->ptr', omp], stride],
                [memcpy, ['i64->ptr', ['+', tblp, stride]], ['i64->ptr', accp], stride],
                [
                    'let',
                    [[k, i64, 2]],
                    [
                        while,
                        ['<', k, 16],
                        [
                            'call-void',
                            "rt_w1d_modexp_mont_mul",
                            ['+', tblp, ['*', k, stride]],
                            ['+', tblp, ['*', ['-', k, 1], stride]],
                            ['+', tblp, stride],
                            sb,
                            nl,
                            hw
                        ],
                        ['set!', k, ['+', k, 1]]
                    ]
                ],
                [
                    'if',
                    ['==', elen, 0],
                    [memcpy, ['i64->ptr', accp], ['i64->ptr', omp], stride],
                    [
                        'let*',
                        [[es, ptr, ['i64->ptr', ['+', oe, 16]]], [b0, i64, [zext, i64, [load, i8, es, 0]]], [i, i64, 1]],
                        ['call-void', "rt_w1d_modexp_ct_gather", accp, tblp, [shr, b0, 4], nl, hw],
                        ['call-void', "rt_w1d_modexp_step4", sb, ['and', b0, 15], nl, hw],
                        [
                            while,
                            ['<', i, elen],
                            [
                                'let',
                                [[eb, i64, [zext, i64, [load, i8, es, i]]]],
                                ['call-void', "rt_w1d_modexp_step4", sb, [shr, eb, 4], nl, hw],
                                ['call-void', "rt_w1d_modexp_step4", sb, ['and', eb, 15], nl, hw]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ]
                ],
                [
                    'let',
                    [[j, i64, 0]],
                    [while, ['<', j, stride], [store, i64, ['i64->ptr', winp], j, 0], ['set!', j, ['+', j, 8]]]
                ],
                [store, i64, ['i64->ptr', winp], 0, 1],
                ['call-void', "rt_w1d_modexp_mont_mul", tmpp, accp, winp, sb, nl, hw],
                ['call-void', "rt_w1d_modexp_pack_be", ['+', oo, 16], tmpp, mlen],
                ['call-void', "rt_w1d_aead_zero_buf", scr, ['+', 4128, [shl, stride, 4]]]
            ]
        ],
        [
            routine,
            "rt_w1d_modexp_scrub_stack",
            nil,
            '->',
            nil,
            [attrs, noguard, noinline],
            ['let', [[buf, ptr, [alloca, 14336]]], ['call-void', "rt_w1d_aead_zero_buf", buf, 14336]]
        ],
        [
            routine,
            "rt_b_bytes_modexp_ct",
            [[base, val], [exp, val], [mod, val]],
            '->',
            [val],
            [
                'let',
                [[wb, i64, ['val->i64', base]], [we, i64, ['val->i64', exp]], [wm, i64, ['val->i64', mod]]],
                [
                    'if',
                    ['or', ['!=', ['and', wb, 7], 2], ['!=', ['and', we, 7], 2], ['!=', ['and', wm, 7], 2]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'let',
                    [
                        [blen, i64, [load, i64, ['i64->ptr', ['-', wb, 2]], 8]],
                        [elen, i64, [load, i64, ['i64->ptr', ['-', we, 2]], 8]],
                        [mlen, i64, [load, i64, ['i64->ptr', ['-', wm, 2]], 8]]
                    ],
                    [
                        'if',
                        ['or', ['u>', ['-', mlen, 1], 511], ['u>', blen, 512], ['u>', elen, 512]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_modexp_bad"]], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [
                            [mp0, ptr, ['i64->ptr', ['+', ['-', wm, 2], 16]]],
                            [last, i64, [zext, i64, [load, i8, mp0, ['-', mlen, 1]]]],
                            [hi_or, i64, 0],
                            [i, i64, 0]
                        ],
                        [
                            while,
                            ['<', i, ['-', mlen, 1]],
                            ['set!', hi_or, ['or', hi_or, [zext, i64, [load, i8, mp0, i]]]],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [
                            'let',
                            [
                                [
                                    bad,
                                    i64,
                                    [
                                        'or',
                                        ['xor', ['and', last, 1], 1],
                                        ['and', [select, ['==', hi_or, 0], 1, 0], [select, ['<', last, 3], 1, 0]]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', bad, 0],
                                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_modexp_bad"]], [ret, [nil]]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        [
                            'let*',
                            [[nl, i64, [shr, ['+', mlen, 7], 3]], [nl2, i64, ['*', nl, nl]]],
                            [
                                'call-void',
                                "rt_w1d_sb_charge",
                                ['+', ['+', 1, [shl, nl2, 2]], [shr, ['*', nl2, ['+', [shl, elen, 3], 48]], 2]]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [out, val, [call, "rt_str_alloc", mlen]],
                            [ob, i64, ['-', ['val->i64', base], 2]],
                            [oe, i64, ['-', ['val->i64', exp], 2]],
                            [om, i64, ['-', ['val->i64', mod], 2]],
                            [oo, i64, ['-', ['val->i64', out], 2]]
                        ],
                        ['call-void', "rt_w1d_modexp_raw", ob, oe, om, oo],
                        ['call-void', "rt_w1d_modexp_scrub_stack"],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Portable 6x64-bit P-384 field arithmetic (part 1): prime words, csub, add, and sub.
% local
xa_air_rt_w1d_p384_sw_lo() ->
    [
        [
            routine,
            "rt_w1d_ecc_p384_pw",
            [[i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                ret,
                [
                    select,
                    ['==', i, 0],
                    4294967295,
                    [select, ['==', i, 1], -4294967296, [select, ['==', i, 2], -2, -1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_csub",
            [[dp, i64], [sp, i64], [top, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [d, ptr, ['i64->ptr', dp]],
                    [s, ptr, ['i64->ptr', sp]],
                    [u, ptr, [alloca, 48]],
                    [w, i64, 0],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, 6],
                    [
                        'let*',
                        [
                            [o, i64, [shl, i, 3]],
                            [x, i64, [load, i64, s, o]],
                            [pj, i64, [call, "rt_w1d_ecc_p384_pw", i]],
                            [y, i64, ['-', x, pj]]
                        ],
                        [store, i64, u, o, ['-', y, w]],
                        ['set!', w, ['+', [select, ['u<', x, pj], 1, 0], [select, ['u<', y, w], 1, 0]]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'let',
                    [[keep, i64, ['-', 0, [select, ['u<', top, w], 1, 0]]], [j, i64, 0]],
                    [
                        while,
                        ['<', j, 48],
                        [
                            'let',
                            [[x, i64, [load, i64, s, j]], [y, i64, [load, i64, u, j]]],
                            [store, i64, d, j, ['xor', y, ['and', keep, ['xor', x, y]]]],
                            [store, i64, u, j, 0]
                        ],
                        ['set!', j, ['+', j, 8]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_add_sw",
            [[dp, i64], [ap, i64], [bp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [a, ptr, ['i64->ptr', ap]],
                    [b, ptr, ['i64->ptr', bp]],
                    [u, ptr, [alloca, 48]],
                    [c, i64, 0],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, 48],
                    [
                        'let*',
                        [[x, i64, [load, i64, a, i]], [s, i64, ['+', x, [load, i64, b, i]]], [s2, i64, ['+', s, c]]],
                        [store, i64, u, i, s2],
                        ['set!', c, ['+', [select, ['u<', s, x], 1, 0], [select, ['u<', s2, s], 1, 0]]]
                    ],
                    ['set!', i, ['+', i, 8]]
                ],
                ['call-void', "rt_w1d_ecc_p384_csub", dp, ['ptr->i64', u], c],
                [memset, u, 0, 48]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_sub_sw",
            [[dp, i64], [ap, i64], [bp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [d, ptr, ['i64->ptr', dp]],
                    [a, ptr, ['i64->ptr', ap]],
                    [b, ptr, ['i64->ptr', bp]],
                    [u, ptr, [alloca, 48]],
                    [w, i64, 0],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, 48],
                    [
                        'let*',
                        [[x, i64, [load, i64, a, i]], [y, i64, [load, i64, b, i]], [z, i64, ['-', x, y]]],
                        [store, i64, u, i, ['-', z, w]],
                        ['set!', w, ['+', [select, ['u<', x, y], 1, 0], [select, ['u<', z, w], 1, 0]]]
                    ],
                    ['set!', i, ['+', i, 8]]
                ],
                [
                    'let',
                    [[m, i64, ['-', 0, w]], [c, i64, 0], [j, i64, 0]],
                    [
                        while,
                        ['<', j, 6],
                        [
                            'let*',
                            [
                                [o, i64, [shl, j, 3]],
                                [x, i64, [load, i64, u, o]],
                                [s, i64, ['+', x, ['and', m, [call, "rt_w1d_ecc_p384_pw", j]]]],
                                [s2, i64, ['+', s, c]]
                            ],
                            [store, i64, d, o, s2],
                            [store, i64, u, o, 0],
                            ['set!', c, ['+', [select, ['u<', s, x], 1, 0], [select, ['u<', s2, s], 1, 0]]]
                        ],
                        ['set!', j, ['+', j, 1]]
                    ]
                ]
            ]
        ]
    ].

%% Portable 6x64-bit P-384 CIOS Montgomery multiply/square (multiply-free sparse reduction) and HW/SW dispatch.
% local
xa_air_rt_w1d_p384_sw_hi() ->
    [
        [
            routine,
            "rt_w1d_ecc_p384_mul_sw",
            [[dp, i64], [ap, i64], [bp, i64], [tp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[a, ptr, ['i64->ptr', ap]], [b, ptr, ['i64->ptr', bp]], [true, ptr, ['i64->ptr', tp]], [i, i64, 0]],
                [memset, true, 0, 64],
                [
                    while,
                    ['<', i, 48],
                    [
                        'let',
                        [[bi, i64, [load, i64, b, i]], [c, i64, 0], [j, i64, 0]],
                        [
                            while,
                            ['<', j, 48],
                            [
                                'let*',
                                [
                                    [aj, i64, [load, i64, a, j]],
                                    [lo, i64, ['*', aj, bi]],
                                    [hi, i64, [umulh, aj, bi]],
                                    [tj, i64, [load, i64, true, j]],
                                    [s1, i64, ['+', tj, lo]],
                                    [s2, i64, ['+', s1, c]]
                                ],
                                [store, i64, true, j, s2],
                                ['set!', c, ['+', hi, ['+', [select, ['u<', s1, tj], 1, 0], [select, ['u<', s2, s1], 1, 0]]]]
                            ],
                            ['set!', j, ['+', j, 8]]
                        ],
                        [
                            'let*',
                            [[t6, i64, [load, i64, true, 48]], [s6, i64, ['+', t6, c]]],
                            [store, i64, true, 48, s6],
                            [store, i64, true, 56, [select, ['u<', s6, t6], 1, 0]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [t0, i64, [load, i64, true, 0]],
                            [lv, i64, [shl, t0, 32]],
                            [m, i64, ['+', t0, lv]],
                            [cf, i64, [select, ['u<', m, t0], 1, 0]],
                            [hv, i64, [shr, m, 32]],
                            [c0, i64, ['+', hv, cf]],
                            [v1, i64, [load, i64, true, 8]],
                            [r1, i64, ['+', v1, c0]],
                            [c, i64, [select, ['u<', r1, v1], 1, 0]],
                            [k, i64, 16]
                        ],
                        [store, i64, true, 8, r1],
                        [
                            while,
                            ['<', k, 48],
                            [
                                'let*',
                                [[vk, i64, [load, i64, true, k]], [rk, i64, ['+', vk, c]]],
                                [store, i64, true, k, rk],
                                ['set!', c, [select, ['u<', rk, vk], 1, 0]]
                            ],
                            ['set!', k, ['+', k, 8]]
                        ],
                        [
                            'let*',
                            [
                                [v6, i64, [load, i64, true, 48]],
                                [r6a, i64, ['+', v6, m]],
                                [c6a, i64, [select, ['u<', r6a, v6], 1, 0]],
                                [r6b, i64, ['+', r6a, c]],
                                [c6b, i64, [select, ['u<', r6b, r6a], 1, 0]]
                            ],
                            [store, i64, true, 48, r6b],
                            [store, i64, true, 56, ['+', [load, i64, true, 56], ['+', c6a, c6b]]]
                        ],
                        [
                            'let*',
                            [
                                [mh, i64, ['+', m, hv]],
                                [mh_hi, i64, [select, ['u<', mh, m], 1, 0]],
                                [u1, i64, [load, i64, true, 8]],
                                ['bor', i64, [select, ['u<', u1, lv], 1, 0]],
                                [u2, i64, [load, i64, true, 16]],
                                [d2a, i64, ['-', u2, mh]],
                                [b2a, i64, [select, ['u<', u2, mh], 1, 0]],
                                [d2b, i64, ['-', d2a, 'bor']],
                                [b2b, i64, [select, ['u<', d2a, 'bor'], 1, 0]],
                                [q, i64, 24]
                            ],
                            [store, i64, true, 0, ['-', u1, lv]],
                            [store, i64, true, 8, d2b],
                            ['set!', 'bor', ['+', mh_hi, ['+', b2a, b2b]]],
                            [
                                while,
                                ['<', q, 56],
                                [
                                    'let',
                                    [[uq, i64, [load, i64, true, q]]],
                                    [store, i64, true, ['-', q, 8], ['-', uq, 'bor']],
                                    ['set!', 'bor', [select, ['u<', uq, 'bor'], 1, 0]]
                                ],
                                ['set!', q, ['+', q, 8]]
                            ],
                            [store, i64, true, 48, ['-', [load, i64, true, 56], 'bor']],
                            [store, i64, true, 56, 0]
                        ]
                    ],
                    ['set!', i, ['+', i, 8]]
                ],
                ['call-void', "rt_w1d_ecc_p384_csub", dp, tp, [load, i64, true, 48]],
                [memset, true, 0, 64]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_sqr_sw",
            [[dp, i64], [ap, i64], [n, i64], [tp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[src, i64, ap], [k, i64, 0]],
                [
                    while,
                    ['<', k, n],
                    ['call-void', "rt_w1d_ecc_p384_mul_sw", dp, src, src, tp],
                    ['set!', src, dp],
                    ['set!', k, ['+', k, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_mul",
            [[dp, i64], [ap, i64], [bp, i64], [hw, i64], [tp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', hw, 0],
                ['call-void', "rt_p384_mont_mul_hw", dp, ap, bp],
                ['call-void', "rt_w1d_ecc_p384_mul_sw", dp, ap, bp, tp]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_sqr",
            [[dp, i64], [ap, i64], [n, i64], [hw, i64], [tp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', hw, 0],
                ['call-void', "rt_p384_mont_sq_hw", dp, ap, n],
                ['call-void', "rt_w1d_ecc_p384_sqr_sw", dp, ap, n, tp]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_add",
            [[dp, i64], [ap, i64], [bp, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', hw, 0],
                ['call-void', "rt_p384_add_hw", dp, ap, bp],
                ['call-void', "rt_w1d_ecc_p384_add_sw", dp, ap, bp]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_sub",
            [[dp, i64], [ap, i64], [bp, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', hw, 0],
                ['call-void', "rt_p384_sub_hw", dp, ap, bp],
                ['call-void', "rt_w1d_ecc_p384_sub_sw", dp, ap, bp]
            ]
        ]
    ].

%% P-384 8x48 <-> 6x64 lane codec, branch-free zero mask, and signed 5-bit Booth window extractor.
% local
xa_air_rt_w1d_p384_codec() ->
    [
        [
            routine,
            "rt_w1d_ecc_p384_pack",
            [[dp, i64], [ap, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [a, ptr, ['i64->ptr', ap]],
                    [d, ptr, ['i64->ptr', dp]],
                    [m, i64, 281474976710655],
                    [l0, i64, ['and', [load, i64, a, 0], m]],
                    [l1, i64, ['and', [load, i64, a, 8], m]],
                    [l2, i64, ['and', [load, i64, a, 16], m]],
                    [l3, i64, ['and', [load, i64, a, 24], m]],
                    [l4, i64, ['and', [load, i64, a, 32], m]],
                    [l5, i64, ['and', [load, i64, a, 40], m]],
                    [l6, i64, ['and', [load, i64, a, 48], m]],
                    [l7, i64, ['and', [load, i64, a, 56], m]]
                ],
                [store, i64, d, 0, ['or', l0, [shl, l1, 48]]],
                [store, i64, d, 8, ['or', [shr, l1, 16], [shl, l2, 32]]],
                [store, i64, d, 16, ['or', [shr, l2, 32], [shl, l3, 16]]],
                [store, i64, d, 24, ['or', l4, [shl, l5, 48]]],
                [store, i64, d, 32, ['or', [shr, l5, 16], [shl, l6, 32]]],
                [store, i64, d, 40, ['or', [shr, l6, 32], [shl, l7, 16]]]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_unpack",
            [[dp, i64], [ap, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [a, ptr, ['i64->ptr', ap]],
                    [d, ptr, ['i64->ptr', dp]],
                    [m, i64, 281474976710655],
                    [w0, i64, [load, i64, a, 0]],
                    [w1, i64, [load, i64, a, 8]],
                    [w2, i64, [load, i64, a, 16]],
                    [w3, i64, [load, i64, a, 24]],
                    [w4, i64, [load, i64, a, 32]],
                    [w5, i64, [load, i64, a, 40]]
                ],
                [store, i64, d, 0, ['and', w0, m]],
                [store, i64, d, 8, ['and', ['or', [shr, w0, 48], [shl, w1, 16]], m]],
                [store, i64, d, 16, ['and', ['or', [shr, w1, 32], [shl, w2, 32]], m]],
                [store, i64, d, 24, [shr, w2, 16]],
                [store, i64, d, 32, ['and', w3, m]],
                [store, i64, d, 40, ['and', ['or', [shr, w3, 48], [shl, w4, 16]], m]],
                [store, i64, d, 48, ['and', ['or', [shr, w4, 32], [shl, w5, 32]], m]],
                [store, i64, d, 56, [shr, w5, 16]]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_zero_mask",
            [[ap, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [a, ptr, ['i64->ptr', ap]],
                    [
                        v,
                        i64,
                        [
                            'or',
                            ['or', [load, i64, a, 0], [load, i64, a, 8]],
                            [
                                'or',
                                ['or', [load, i64, a, 16], [load, i64, a, 24]],
                                ['or', [load, i64, a, 32], [load, i64, a, 40]]
                            ]
                        ]
                    ]
                ],
                [ret, ['-', [shr, ['or', v, ['-', 0, v]], 63], 1]]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_booth",
            [[kp, i64], [win, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[k, ptr, ['i64->ptr', kp]]],
                ['if', ['==', win, 0], [ret, ['and', [shl, [load, i64, k, 0], 1], 63]]],
                ['if', ['==', win, 76], [ret, ['and', [shr, [load, i64, k, 40], 59], 31]]],
                [
                    'let*',
                    [
                        [pos, i64, ['-', ['*', 5, win], 1]],
                        [wi, i64, [shr, pos, 6]],
                        [sh, i64, ['and', pos, 63]],
                        [lo, i64, [shr, [load, i64, k, [shl, wi, 3]], sh]],
                        [
                            hi,
                            i64,
                            [
                                'if',
                                ['and', ['>', sh, 58], ['<', wi, 5]],
                                [shl, [load, i64, k, [shl, ['+', wi, 1], 3]], ['-', 64, sh]],
                                0
                            ]
                        ]
                    ],
                    [ret, ['and', ['or', lo, hi], 63]]
                ]
            ]
        ]
    ].

%% P-384 Jacobian a = -3 point doubling (3M + 5S, complete on O) and Jacobian addition (11M + 5S).
% local
xa_air_rt_w1d_p384_pt_ops() ->
    [
        [
            routine,
            "rt_w1d_ecc_p384_dbl",
            [[pp, i64], [cnt, i64], [hw, i64], [tp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [st, ptr, [alloca, 336]],
                    [t0, i64, ['ptr->i64', st]],
                    [t1, i64, ['+', t0, 48]],
                    [t2, i64, ['+', t0, 96]],
                    [t3, i64, ['+', t0, 144]],
                    [t4, i64, ['+', t0, 192]],
                    [t5, i64, ['+', t0, 240]],
                    [t6, i64, ['+', t0, 288]],
                    [px, i64, pp],
                    [py, i64, ['+', pp, 48]],
                    [pz, i64, ['+', pp, 96]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, cnt],
                    ['call-void', "rt_w1d_ecc_p384_sqr", t0, pz, 1, hw, tp],
                    ['call-void', "rt_w1d_ecc_p384_sqr", t1, py, 1, hw, tp],
                    ['call-void', "rt_w1d_ecc_p384_mul", t2, px, t1, hw, tp],
                    ['call-void', "rt_w1d_ecc_p384_sub", t4, px, t0, hw],
                    ['call-void', "rt_w1d_ecc_p384_add", t5, px, t0, hw],
                    ['call-void', "rt_w1d_ecc_p384_mul", t3, t4, t5, hw, tp],
                    ['call-void', "rt_w1d_ecc_p384_add", t4, t3, t3, hw],
                    ['call-void', "rt_w1d_ecc_p384_add", t3, t4, t3, hw],
                    ['call-void', "rt_w1d_ecc_p384_add", t4, py, pz, hw],
                    ['call-void', "rt_w1d_ecc_p384_sqr", t4, t4, 1, hw, tp],
                    ['call-void', "rt_w1d_ecc_p384_sub", t4, t4, t1, hw],
                    ['call-void', "rt_w1d_ecc_p384_sub", pz, t4, t0, hw],
                    ['call-void', "rt_w1d_ecc_p384_add", t4, t2, t2, hw],
                    ['call-void', "rt_w1d_ecc_p384_add", t4, t4, t4, hw],
                    ['call-void', "rt_w1d_ecc_p384_add", t5, t4, t4, hw],
                    ['call-void', "rt_w1d_ecc_p384_sqr", t6, t3, 1, hw, tp],
                    ['call-void', "rt_w1d_ecc_p384_sub", px, t6, t5, hw],
                    ['call-void', "rt_w1d_ecc_p384_sub", t4, t4, px, hw],
                    ['call-void', "rt_w1d_ecc_p384_mul", t4, t3, t4, hw, tp],
                    ['call-void', "rt_w1d_ecc_p384_sqr", t6, t1, 1, hw, tp],
                    ['call-void', "rt_w1d_ecc_p384_add", t6, t6, t6, hw],
                    ['call-void', "rt_w1d_ecc_p384_add", t6, t6, t6, hw],
                    ['call-void', "rt_w1d_ecc_p384_add", t6, t6, t6, hw],
                    ['call-void', "rt_w1d_ecc_p384_sub", py, t4, t6, hw],
                    ['set!', i, ['+', i, 1]]
                ],
                ['call-void', "rt_w1d_aead_zero_buf", st, 336]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_jadd",
            [[pp, i64], [qp, i64], [neg, i64], [hw, i64], [tp, i64], [dbl_fb, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [st, ptr, [alloca, 912]],
                    [z1z1, i64, ['ptr->i64', st]],
                    [z2z2, i64, ['+', z1z1, 48]],
                    [u1, i64, ['+', z1z1, 96]],
                    [u2, i64, ['+', z1z1, 144]],
                    [s1, i64, ['+', z1z1, 192]],
                    [s2, i64, ['+', z1z1, 240]],
                    [hh, i64, ['+', z1z1, 288]],
                    [ii, i64, ['+', z1z1, 336]],
                    [jj, i64, ['+', z1z1, 384]],
                    [rr, i64, ['+', z1z1, 432]],
                    [vv, i64, ['+', z1z1, 480]],
                    [qy, i64, ['+', z1z1, 528]],
                    [rx, i64, ['+', z1z1, 576]],
                    [ry, i64, ['+', z1z1, 624]],
                    [rz, i64, ['+', z1z1, 672]],
                    [z0, i64, ['+', z1z1, 720]],
                    [dt, i64, ['+', z1z1, 768]],
                    [px, i64, pp],
                    [py, i64, ['+', pp, 48]],
                    [pz, i64, ['+', pp, 96]],
                    [qx, i64, qp],
                    [qy0, i64, ['+', qp, 48]],
                    [qz, i64, ['+', qp, 96]],
                    [nm, i64, ['-', 0, ['and', neg, 1]]],
                    [z1z, i64, [call, "rt_w1d_ecc_p384_zero_mask", pz]],
                    [z2z, i64, [call, "rt_w1d_ecc_p384_zero_mask", qz]]
                ],
                [memset, ['i64->ptr', z0], 0, 48],
                ['call-void', "rt_w1d_ecc_p384_sub", u1, z0, qy0, hw],
                [memcpy, ['i64->ptr', qy], ['i64->ptr', qy0], 48],
                ['call-void', "rt_w1d_ecc_cmov", qy, u1, 6, nm],
                ['call-void', "rt_w1d_ecc_p384_sqr", z1z1, pz, 1, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_sqr", z2z2, qz, 1, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_mul", u1, px, z2z2, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_mul", u2, qx, z1z1, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_mul", s1, qz, z2z2, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_mul", s1, py, s1, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_mul", s2, pz, z1z1, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_mul", s2, qy, s2, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_sub", hh, u2, u1, hw],
                ['call-void', "rt_w1d_ecc_p384_sub", rr, s2, s1, hw],
                ['call-void', "rt_w1d_ecc_p384_add", rr, rr, rr, hw],
                ['call-void', "rt_w1d_ecc_p384_add", ii, hh, hh, hw],
                ['call-void', "rt_w1d_ecc_p384_sqr", ii, ii, 1, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_mul", jj, hh, ii, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_mul", vv, u1, ii, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_sqr", rx, rr, 1, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_sub", rx, rx, jj, hw],
                ['call-void', "rt_w1d_ecc_p384_sub", rx, rx, vv, hw],
                ['call-void', "rt_w1d_ecc_p384_sub", rx, rx, vv, hw],
                ['call-void', "rt_w1d_ecc_p384_sub", ry, vv, rx, hw],
                ['call-void', "rt_w1d_ecc_p384_mul", ry, rr, ry, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_mul", u1, s1, jj, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_add", u1, u1, u1, hw],
                ['call-void', "rt_w1d_ecc_p384_sub", ry, ry, u1, hw],
                ['call-void', "rt_w1d_ecc_p384_add", rz, pz, qz, hw],
                ['call-void', "rt_w1d_ecc_p384_sqr", rz, rz, 1, hw, tp],
                ['call-void', "rt_w1d_ecc_p384_sub", rz, rz, z1z1, hw],
                ['call-void', "rt_w1d_ecc_p384_sub", rz, rz, z2z2, hw],
                ['call-void', "rt_w1d_ecc_p384_mul", rz, rz, hh, hw, tp],
                [
                    'if',
                    ['!=', dbl_fb, 0],
                    [
                        'let*',
                        [
                            [hz, i64, [call, "rt_w1d_ecc_p384_zero_mask", hh]],
                            [rzm, i64, [call, "rt_w1d_ecc_p384_zero_mask", rr]],
                            [dm, i64, ['and', ['and', hz, rzm], ['and', ['xor', z1z, -1], ['xor', z2z, -1]]]]
                        ],
                        [memcpy, ['i64->ptr', dt], ['i64->ptr', pp], 144],
                        ['call-void', "rt_w1d_ecc_p384_dbl", dt, 1, hw, tp],
                        ['call-void', "rt_w1d_ecc_cmov", rx, dt, 18, dm]
                    ]
                ],
                ['call-void', "rt_w1d_ecc_cmov", rx, qx, 6, z1z],
                ['call-void', "rt_w1d_ecc_cmov", ry, qy, 6, z1z],
                ['call-void', "rt_w1d_ecc_cmov", rz, qz, 6, z1z],
                ['call-void', "rt_w1d_ecc_cmov", rx, pp, 18, z2z],
                [memcpy, ['i64->ptr', pp], ['i64->ptr', rx], 144],
                ['call-void', "rt_w1d_aead_zero_buf", st, 912]
            ]
        ]
    ].

%% P-384 constant-time signed 5-bit Booth scalar multiplication, VM ops 17..25 dispatcher, fuel surcharge, and stack scrub.
% local
xa_air_rt_w1d_p384_mulp_ops() ->
    [
        [
            routine,
            "rt_w1d_ecc_p384_mulp",
            [[dp, i64], [kp, i64], [bp, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [st, ptr, [alloca, 2656]],
                    [tbl, i64, ['ptr->i64', st]],
                    [qpt, i64, ['+', tbl, 2304]],
                    [acc, i64, ['+', tbl, 2448]],
                    [tp, i64, ['+', tbl, 2592]],
                    [m, i64, 1],
                    [win, i64, 76]
                ],
                [memcpy, ['i64->ptr', tbl], ['i64->ptr', bp], 96],
                [
                    'let',
                    [[z1p, ptr, ['i64->ptr', ['+', tbl, 96]]]],
                    [store, i64, z1p, 0, -4294967295],
                    [store, i64, z1p, 8, 4294967295],
                    [store, i64, z1p, 16, 1],
                    [store, i64, z1p, 24, 0],
                    [store, i64, z1p, 32, 0],
                    [store, i64, z1p, 40, 0]
                ],
                [
                    while,
                    ['<', m, 16],
                    [
                        'let',
                        [[dst, i64, ['+', tbl, ['*', m, 144]]]],
                        [
                            'if',
                            ['!=', ['and', m, 1], 0],
                            [
                                progn,
                                [memcpy, ['i64->ptr', dst], ['i64->ptr', ['+', tbl, ['*', [shr, m, 1], 144]]], 144],
                                ['call-void', "rt_w1d_ecc_p384_dbl", dst, 1, hw, tp]
                            ],
                            [
                                progn,
                                [memcpy, ['i64->ptr', dst], ['i64->ptr', ['+', tbl, ['*', ['-', m, 1], 144]]], 144],
                                ['call-void', "rt_w1d_ecc_p384_jadd", dst, tbl, 0, hw, tp, 0]
                            ]
                        ]
                    ],
                    ['set!', m, ['+', m, 1]]
                ],
                [memset, ['i64->ptr', acc], 0, 144],
                [
                    while,
                    ['>=', win, 0],
                    [
                        'let*',
                        [
                            [w6, i64, [call, "rt_w1d_ecc_p384_booth", kp, win]],
                            [sign, i64, ['and', [shr, w6, 5], 1]],
                            [sm, i64, ['-', 0, sign]],
                            [wabs, i64, ['xor', w6, ['and', sm, 63]]],
                            [mag, i64, [shr, ['+', wabs, 1], 1]],
                            [idx, i64, ['-', mag, 1]]
                        ],
                        ['if', ['<', win, 76], ['call-void', "rt_w1d_ecc_p384_dbl", acc, 5, hw, tp]],
                        [
                            'if',
                            ['!=', hw, 0],
                            ['call-void', "rt_p384_lookup_hw", qpt, tbl, idx, 16],
                            ['call-void', "rt_w1d_ecc_lookup", qpt, tbl, 18, 16, idx]
                        ],
                        ['call-void', "rt_w1d_ecc_p384_jadd", acc, qpt, sign, hw, tp, [select, ['==', win, 0], 1, 0]]
                    ],
                    ['set!', win, ['-', win, 1]]
                ],
                [memcpy, ['i64->ptr', dp], ['i64->ptr', acc], 144],
                ['call-void', "rt_w1d_aead_zero_buf", st, 2656]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_op",
            [[w, i64], [sb, i64], [n, i64], [hw, i64], [tp, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [op, i64, ['and', w, 31]],
                    [f, i64, ['and', [shr, w, 5], 1]],
                    [d, i64, ['and', [shr, w, 6], 8191]],
                    [a, i64, ['and', [shr, w, 19], 65535]],
                    [b, i64, ['and', [shr, w, 35], 8191]],
                    [dp, i64, ['+', sb, [shl, d, 3]]],
                    [ap, i64, ['+', sb, [shl, a, 3]]],
                    [bp, i64, ['+', sb, [shl, b, 3]]]
                ],
                ['if', ['!=', f, 0], [ret, 0]],
                [
                    'if',
                    ['==', op, 17],
                    [
                        'if',
                        ['and', ['u<=', ['+', d, 6], n], ['u<=', ['+', a, 6], n], ['u<=', ['+', b, 6], n]],
                        [progn, ['call-void', "rt_w1d_ecc_p384_mul", dp, ap, bp, hw, tp], [ret, 1]],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['==', op, 18],
                    [
                        'if',
                        ['and', ['u<=', ['+', d, 6], n], ['u<=', ['+', a, 6], n], ['!=', b, 0]],
                        [progn, ['call-void', "rt_w1d_ecc_p384_sqr", dp, ap, b, hw, tp], [ret, 1]],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['==', op, 19],
                    [
                        'if',
                        ['and', ['u<=', ['+', d, 6], n], ['u<=', ['+', a, 6], n], ['u<=', ['+', b, 6], n]],
                        [progn, ['call-void', "rt_w1d_ecc_p384_add", dp, ap, bp, hw], [ret, 1]],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['==', op, 20],
                    [
                        'if',
                        ['and', ['u<=', ['+', d, 6], n], ['u<=', ['+', a, 6], n], ['u<=', ['+', b, 6], n]],
                        [progn, ['call-void', "rt_w1d_ecc_p384_sub", dp, ap, bp, hw], [ret, 1]],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['==', op, 21],
                    [
                        'if',
                        ['and', ['u<=', ['+', d, 6], n], ['u<=', ['+', a, 8], n]],
                        [progn, ['call-void', "rt_w1d_ecc_p384_pack", dp, ap], [ret, 1]],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['==', op, 22],
                    [
                        'if',
                        ['and', ['u<=', ['+', d, 8], n], ['u<=', ['+', a, 6], n]],
                        [progn, ['call-void', "rt_w1d_ecc_p384_unpack", dp, ap], [ret, 1]],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['==', op, 23],
                    [
                        'let*',
                        [
                            [c0, i64, ['and', [shr, w, 48], 255]],
                            [cn, i64, ['*', 6, ['+', c0, [select, ['==', c0, 0], 1, 0]]]]
                        ],
                        [
                            'if',
                            ['and', ['u<=', ['+', d, cn], n], ['u<=', ['+', a, cn], n], ['u<', b, n]],
                            [
                                progn,
                                ['call-void', "rt_w1d_ecc_cmov", dp, ap, cn, ['-', 0, ['and', [load, i64, ['i64->ptr', bp], 0], 1]]],
                                [ret, 1]
                            ],
                            [ret, 0]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', op, 24],
                    [
                        'if',
                        ['and', ['u<=', ['+', d, 18], n], ['u<=', ['+', a, 6], n], ['u<=', ['+', b, 12], n]],
                        [progn, ['call-void', "rt_w1d_ecc_p384_mulp", dp, ap, bp, hw], [ret, 1]],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['==', op, 25],
                    [
                        'if',
                        ['and', ['u<', d, n], ['u<=', ['+', a, 6], n]],
                        [
                            progn,
                            [store, i64, ['i64->ptr', dp], 0, ['and', [call, "rt_w1d_ecc_p384_zero_mask", ap], 1]],
                            [ret, 1]
                        ],
                        [ret, 0]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p384_fuel",
            [[w, i64], [op, i64], [c, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', op, 17], [ret, 8]],
            ['if', ['==', op, 18], [ret, ['*', ['and', [shr, w, 35], 8191], 10]]],
            ['if', ['and', ['u>=', op, 19], ['u<=', op, 22]], [ret, 2]],
            ['if', ['==', op, 23], [ret, ['*', c, 6]]],
            ['if', ['==', op, 24], [ret, 81920]],
            [ret, 0]
        ],
        [
            routine,
            "rt_w1d_ecc_scrub_stack",
            nil,
            '->',
            nil,
            [attrs, noguard, noinline],
            ['let', [[buf, ptr, [alloca, 7168]]], ['call-void', "rt_w1d_aead_zero_buf", buf, 7168]]
        ]
    ].

%% Field VM non-arithmetic op dispatcher (ops 4..25, including op 16 comb/vmul and P-384 ops 17..25).
% local
xa_air_rt_w1d_ecc_dispatch() ->
    [
        [
            routine,
            "rt_w1d_ecc_op",
            [[w, i64], [dp, i64], [ap, i64], [bp, i64], [tp, i64], [sb, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [op, i64, ['and', w, 31]],
                    [f, i64, ['and', [shr, w, 5], 1]],
                    [c0, i64, ['and', [shr, w, 48], 255]],
                    [c, i64, ['+', c0, [select, ['==', c0, 0], 1, 0]]],
                    [cn, i64, [shl, c, 2]],
                    [e, i64, [shr, w, 56]]
                ],
                [
                    'if',
                    ['==', op, 4],
                    [
                        'call-void',
                        "rt_w1d_ecc_cswap",
                        ap,
                        bp,
                        cn,
                        ['-', 0, ['and', [load, i64, ['i64->ptr', dp], 0], 1]]
                    ]
                ],
                [
                    'if',
                    ['==', op, 5],
                    ['call-void', "rt_w1d_ecc_cmov", dp, ap, cn, ['-', 0, ['and', [load, i64, ['i64->ptr', bp], 0], 1]]]
                ],
                ['if', ['==', op, 10], ['call-void', "rt_w1d_ecc_cmov", dp, ap, cn, -1]],
                ['if', ['==', op, 6], ['call-void', "rt_w1d_ecc_pack", dp, ap, f, tp]],
                ['if', ['==', op, 7], ['call-void', "rt_w1d_ecc_unpack", dp, ap, f, tp]],
                ['if', ['==', op, 8], [memcpy, ['i64->ptr', dp], ['i64->ptr', ap], [shl, c, 5]]],
                [
                    'if',
                    ['==', op, 9],
                    [
                        'let',
                        [[k, i64, [load, i64, ['i64->ptr', bp], 0]]],
                        [
                            'if',
                            ['and', ['!=', hw, 0], ['or', ['==', c, 2], ['==', c, 3]]],
                            ['call-void', "rt_ecc_lookup_hw", dp, ap, c, e, k],
                            ['call-void', "rt_w1d_ecc_lookup", dp, ap, cn, e, k]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', op, 11],
                    [
                        'let',
                        [[m, i64, ['-', 0, ['and', [load, i64, ['i64->ptr', bp], 0], 1]]]],
                        [
                            'if',
                            ['!=', hw, 0],
                            [
                                'if',
                                ['==', f, 0],
                                ['call-void', "rt_fe25519_sub_hw", tp, ['+', tp, 64], ap],
                                ['call-void', "rt_p256_sub_hw", tp, ['+', tp, 64], ap]
                            ],
                            ['call-void', "rt_w1d_ecc_sub", tp, ['+', tp, 64], ap, f]
                        ],
                        ['call-void', "rt_w1d_ecc_cmov", dp, ap, 4, -1],
                        ['call-void', "rt_w1d_ecc_cmov", dp, tp, 4, m]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_slow",
            [[w, i64], [cx, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [c, ptr, ['i64->ptr', cx]],
                    [sb, i64, [load, i64, c, 0]],
                    [n, i64, [load, i64, c, 8]],
                    [cb, i64, [load, i64, c, 16]],
                    [cl, i64, [load, i64, c, 24]],
                    [hw, i64, [load, i64, c, 128]],
                    [op, i64, ['and', w, 31]],
                    [f, i64, ['and', [shr, w, 5], 1]],
                    [d, i64, ['and', [shr, w, 6], 8191]],
                    [a, i64, ['and', [shr, w, 19], 65535]],
                    [b, i64, ['and', [shr, w, 35], 8191]]
                ],
                [
                    'if',
                    ['==', op, 12],
                    [
                        'let',
                        [[dn, i64, [select, ['==', f, 0], 16, 12]]],
                        [
                            'if',
                            ['and', ['u<=', ['+', d, dn], n], ['!=', b, 0]],
                            [
                                'let',
                                [[dp, i64, ['+', sb, [shl, d, 3]]], [e, i64, [shr, w, 56]]],
                                [
                                    'if',
                                    ['==', f, 0],
                                    [
                                        'if',
                                        ['!=', hw, 0],
                                        ['call-void', "rt_fe25519_ed_dbl_hw", dp, b, e],
                                        ['call-void', "rt_w1d_ecc_ed_dbl_sw", dp, b, e]
                                    ],
                                    [
                                        'if',
                                        ['!=', hw, 0],
                                        ['call-void', "rt_p256_dbl_hw", dp, b],
                                        ['call-void', "rt_w1d_ecc_p256_dbl_sw", dp, b]
                                    ]
                                ],
                                [ret, 1]
                            ],
                            [ret, 0]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', op, 13],
                    [
                        'let*',
                        [
                            [e, i64, [shr, w, 56]],
                            [c0, i64, ['and', [shr, w, 48], 255]],
                            [dn, i64, [select, ['==', f, 0], 16, 12]],
                            [an, i64, [select, ['==', f, 0], [select, ['!=', ['and', e, 2], 0], 16, 12], 8]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['u<=', ['+', d, dn], n],
                                ['u<=', ['+', a, an], n],
                                ['or', ['u>=', b, 8190], ['u<', b, n]],
                                ['or', ['==', f, 0], ['u<', c0, n]]
                            ],
                            [
                                'let',
                                [
                                    [dp, i64, ['+', sb, [shl, d, 3]]],
                                    [ap, i64, ['+', sb, [shl, a, 3]]],
                                    [
                                        neg,
                                        i64,
                                        [
                                            'if',
                                            ['==', b, 8191],
                                            0,
                                            ['if', ['==', b, 8190], 1, [load, i64, ['i64->ptr', ['+', sb, [shl, b, 3]]], 0]]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', f, 0],
                                    [
                                        'if',
                                        ['!=', hw, 0],
                                        ['call-void', "rt_fe25519_ed_add_hw", dp, ap, neg, e],
                                        ['call-void', "rt_w1d_ecc_ed_add_sw", dp, ap, neg, e]
                                    ],
                                    [
                                        'let',
                                        [[rp, i64, ['+', sb, [shl, c0, 3]]]],
                                        [
                                            'if',
                                            ['!=', hw, 0],
                                            ['call-void', "rt_p256_madd_hw", dp, ap, neg, rp],
                                            ['call-void', "rt_w1d_ecc_p256_madd_sw", dp, ap, neg, rp]
                                        ]
                                    ]
                                ],
                                [ret, 1]
                            ],
                            [ret, 0]
                        ]
                    ]
                ],
                [
                    'if',
                    ['and', ['==', op, 9], ['!=', hw, 0]],
                    [
                        'let*',
                        [
                            [c0, i64, ['and', [shr, w, 48], 255]],
                            [c1, i64, ['+', c0, [select, ['==', c0, 0], 1, 0]]],
                            [e, i64, [shr, w, 56]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['or', ['==', c1, 2], ['==', c1, 3]],
                                ['u<=', ['+', d, [shl, c1, 2]], n],
                                ['u<', b, n],
                                ['u<=', [shl, ['+', a, ['*', c1, e]], 5], cl]
                            ],
                            [
                                progn,
                                [
                                    'call-void',
                                    "rt_ecc_lookup_hw",
                                    ['+', sb, [shl, d, 3]],
                                    ['+', cb, [shl, a, 5]],
                                    c1,
                                    e,
                                    [load, i64, ['i64->ptr', ['+', sb, [shl, b, 3]]], 0]
                                ],
                                [ret, 1]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', op, 14],
                    [
                        'if',
                        ['and', ['u<=', ['+', d, 5], n], ['u<=', ['+', a, 5], n]],
                        [
                            progn,
                            [
                                'if',
                                ['==', f, 1],
                                ['call-void', "rt_w1d_ecc_inv_n", ['+', sb, [shl, d, 3]], ['+', sb, [shl, a, 3]]],
                                ['call-void', "rt_w1d_ecc_inv_n_pub", ['+', sb, [shl, d, 3]], ['+', sb, [shl, a, 3]]]
                            ],
                            [ret, 1]
                        ],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['==', op, 15],
                    [
                        'if',
                        ['==', f, 1],
                        [
                            'if',
                            [
                                'and',
                                ['u<=', 256, n],
                                ['u<=', ['+', d, 5], n],
                                ['u<=', ['+', b, 5], n],
                                ['u<=', [shl, ['+', a, 128], 5], cl]
                            ],
                            [
                                progn,
                                [
                                    'call-void',
                                    "rt_w1d_ecc_p256_straus",
                                    sb,
                                    ['+', cb, [shl, a, 5]],
                                    ['+', sb, [shl, d, 3]],
                                    ['+', sb, [shl, b, 3]],
                                    hw
                                ],
                                [ret, 1]
                            ],
                            [ret, 0]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['u<=', 310, n],
                                ['u<=', ['+', d, 256], n],
                                ['u<=', ['+', b, 256], n],
                                ['u<=', [shl, ['+', a, 96], 5], cl]
                            ],
                            [
                                progn,
                                [
                                    'call-void',
                                    "rt_w1d_ecc_ed_straus",
                                    sb,
                                    ['+', cb, [shl, a, 5]],
                                    ['+', sb, [shl, d, 3]],
                                    ['+', sb, [shl, b, 3]],
                                    hw
                                ],
                                [ret, 1]
                            ],
                            [ret, 0]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', op, 16],
                    [
                        'if',
                        ['and', ['==', f, 1], ['u<=', 220, n], ['u<=', ['+', d, 5], n]],
                        [
                            'if',
                            ['!=', [shr, w, 56], 0],
                            [progn, ['call-void', "rt_w1d_ecc_p256_vmul", sb, ['+', sb, [shl, d, 3]], hw], [ret, 1]],
                            [
                                'if',
                                ['u<=', [shl, ['+', a, 1024], 5], cl],
                                [
                                    progn,
                                    ['call-void', "rt_w1d_ecc_p256_comb", sb, ['+', cb, [shl, a, 5]], ['+', sb, [shl, d, 3]], hw],
                                    [ret, 1]
                                ],
                                [ret, 0]
                            ]
                        ],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['and', ['u>=', op, 17], ['u<=', op, 25]],
                    [ret, [call, "rt_w1d_ecc_p384_op", w, sb, n, hw, ['+', cx, 32]]]
                ],
                [
                    'let*',
                    [
                        [code, i64, [select, ['or', ['==', op, 8], ['==', op, 9]], 1, 0]],
                        [ok, i64, [call, "rt_w1d_ecc_ok", w, n, cl]]
                    ],
                    [
                        'if',
                        ['!=', ok, 0],
                        [
                            'call-void',
                            "rt_w1d_ecc_op",
                            w,
                            ['+', sb, [shl, d, 3]],
                            [select, ['==', code, 1], ['+', cb, [shl, a, 5]], ['+', sb, [shl, a, 3]]],
                            ['+', sb, [shl, b, 3]],
                            ['+', cx, 32],
                            sb,
                            hw
                        ]
                    ],
                    [ret, ok]
                ]
            ]
        ]
    ].

%% Field VM main interpreter loop, output lane sanitizer, and argument validator.
% local
xa_air_rt_w1d_ecc_vm_run() ->
    [
        [
            routine,
            "rt_w1d_ecc_run",
            [[sb, i64], [n, i64], [cb, i64], [cl, i64], [lo, i64], [hi, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [cx, ptr, [alloca, 136]],
                    [tp, i64, ['+', ['ptr->i64', cx], 32]],
                    [n4, i64, ['-', n, 4]],
                    [pc, i64, lo],
                    [ok, i64, 1],
                    [hw, i64, ['and', [call, "rt_w1d_ecc_hw_flags"], 2]]
                ],
                [memset, ['i64->ptr', ['+', tp, 64]], 0, 32],
                [store, i64, cx, 0, sb],
                [store, i64, cx, 8, n],
                [store, i64, cx, 16, cb],
                [store, i64, cx, 24, cl],
                [store, i64, cx, 128, hw],
                [
                    while,
                    ['and', ['<', pc, hi], ['!=', ok, 0]],
                    [
                        'let*',
                        [
                            [w, i64, [load, i64, ['i64->ptr', cb], [shl, pc, 3]]],
                            [op, i64, ['and', w, 63]],
                            [k, i64, ['and', w, 31]],
                            [d, i64, ['and', [shr, w, 6], 8191]],
                            [a, i64, ['and', [shr, w, 19], 65535]],
                            [b, i64, ['and', [shr, w, 35], 8191]]
                        ],
                        [
                            'if',
                            ['u<', k, 4],
                            [
                                'if',
                                ['>=', n4, 0],
                                [
                                    'if',
                                    ['and', ['u<=', d, n4], ['and', ['u<=', a, n4], ['if', ['==', k, 1], ['!=', b, 0], ['u<=', b, n4]]]],
                                    [
                                        'let',
                                        [
                                            [dp, i64, ['+', sb, [shl, d, 3]]],
                                            [ap, i64, ['+', sb, [shl, a, 3]]],
                                            [bp, i64, ['+', sb, [shl, b, 3]]],
                                            [f, i64, [shr, op, 5]]
                                        ],
                                        [
                                            'if',
                                            ['==', k, 0],
                                            [
                                                'if',
                                                ['!=', hw, 0],
                                                [
                                                    'if',
                                                    ['==', f, 0],
                                                    ['call-void', "rt_fe25519_mul_hw", dp, ap, bp],
                                                    ['call-void', "rt_p256_mont_mul_hw", dp, ap, bp]
                                                ],
                                                ['call-void', "rt_w1d_ecc_mul", dp, ap, bp, f, tp]
                                            ],
                                            [
                                                'if',
                                                ['==', k, 1],
                                                [
                                                    'if',
                                                    ['!=', hw, 0],
                                                    [
                                                        'if',
                                                        ['==', f, 0],
                                                        ['call-void', "rt_fe25519_sq_hw", dp, ap, b],
                                                        ['call-void', "rt_p256_mont_sq_hw", dp, ap, b]
                                                    ],
                                                    ['call-void', "rt_w1d_ecc_sqr", dp, ap, b, f, tp]
                                                ],
                                                [
                                                    'if',
                                                    ['!=', hw, 0],
                                                    [
                                                        'if',
                                                        ['==', k, 2],
                                                        [
                                                            'if',
                                                            ['==', f, 0],
                                                            ['call-void', "rt_fe25519_add_hw", dp, ap, bp],
                                                            ['call-void', "rt_p256_add_hw", dp, ap, bp]
                                                        ],
                                                        [
                                                            'if',
                                                            ['==', f, 0],
                                                            ['call-void', "rt_fe25519_sub_hw", dp, ap, bp],
                                                            ['call-void', "rt_p256_sub_hw", dp, ap, bp]
                                                        ]
                                                    ],
                                                    [
                                                        progn,
                                                        [
                                                            'if',
                                                            ['==', k, 2],
                                                            ['call-void', "rt_w1d_ecc_add", tp, ap, bp, f],
                                                            ['call-void', "rt_w1d_ecc_sub", tp, ap, bp, f]
                                                        ],
                                                        [memcpy, ['i64->ptr', dp], ['i64->ptr', tp], 32]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', ok, 0]
                                ],
                                ['set!', ok, 0]
                            ],
                            ['set!', ok, [call, "rt_w1d_ecc_slow", w, ['ptr->i64', cx]]]
                        ],
                        ['set!', pc, ['+', pc, 1]]
                    ]
                ],
                [memset, ['i64->ptr', tp], 0, 64],
                [ret, ok]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_san",
            [[sb, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[p, ptr, ['i64->ptr', sb]], [i, i64, 0]],
                [
                    while,
                    ['<', i, n],
                    ['let', [[o, i64, [shl, i, 3]]], [store, i64, p, o, ['and', [load, i64, p, o], 4503599627370495]]],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_chk",
            [[st, val], [code, val], [lo, val], [hi, val]],
            '->',
            [i64],
            [
                'let',
                [
                    [ws, i64, ['val->i64', st]],
                    [wc, i64, ['val->i64', code]],
                    [wl, i64, ['val->i64', lo]],
                    [wh, i64, ['val->i64', hi]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', ws, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', ws], -5], 248], 136]],
                    [progn, ['call-void', "rt_err_not_i64v", ws], [ret, 0]]
                ],
                ['if', ['!=', ['and', wc, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, 0]]],
                [
                    'if',
                    ['!=', ['or', ['and', wl, 7], ['and', wh, 7]], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, 0]]
                ],
                [
                    'let*',
                    [[u_lo, i64, [sar, wl, 3]], [u_hi, i64, [sar, wh, 3]], [r_hi, i64, ['and', u_hi, 4095]]],
                    [
                        'if',
                        [
                            'or',
                            ['<', u_lo, 0],
                            ['<', u_hi, 0],
                            ['>=', u_hi, 8192],
                            ['>', u_lo, r_hi],
                            ['u>', r_hi, [shr, [load, i64, ['i64->ptr', ['-', wc, 2]], 8], 3]]
                        ],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_ecc_bad"]], [ret, 0]]
                    ]
                ],
                [ret, 1]
            ]
        ]
    ].

%% Field VM execution driver, sandbox fuel precharge, and `i64-vec-ecc` copying/FBIP entrypoints.
% local
xa_air_rt_w1d_ecc_vm_entry() ->
    [
        [
            routine,
            "rt_w1d_ecc_exec",
            [[ws, i64], [code, val], [lo, val], [hi, val]],
            '->',
            nil,
            [
                'let*',
                [
                    [wc, i64, ['val->i64', code]],
                    [n, i64, [load, i64, ['i64->ptr', ws], 3]],
                    [u_lo, i64, [sar, ['val->i64', lo], 3]],
                    [u_hi, i64, [sar, ['val->i64', hi], 3]],
                    [r_hi, i64, ['and', u_hi, 4095]]
                ],
                [
                    'if',
                    ['<', u_lo, r_hi],
                    [
                        'let',
                        [
                            [
                                ok,
                                i64,
                                [
                                    call,
                                    "rt_w1d_ecc_run",
                                    ['+', ws, 11],
                                    n,
                                    ['+', wc, 14],
                                    [load, i64, ['i64->ptr', ['-', wc, 2]], 8],
                                    u_lo,
                                    r_hi
                                ]
                            ]
                        ],
                        ['call-void', "rt_w1d_ecc_scrub_stack"],
                        ['if', ['==', ok, 0], ['call-void', "rt_fatal_str", [data, "rt_d_ecc_bad"]]]
                    ]
                ],
                ['if', ['!=', ['and', u_hi, 4096], 0], ['call-void', "rt_w1d_ecc_san", ['+', ws, 11], n]]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_fuel",
            [[code, val], [lo, val], [hi, val], [n, i64]],
            '->',
            nil,
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', ['+', ['val->i64', code], 14]]],
                    [pc, i64, [sar, ['val->i64', lo], 3]],
                    [flags, i64, [sar, ['val->i64', hi], 3]],
                    ['end', i64, ['and', flags, 4095]],
                    [cost, i64, ['+', 1, [select, ['==', ['and', flags, 4096], 0], n, [shl, n, 1]]]]
                ],
                [
                    while,
                    ['<', pc, 'end'],
                    [
                        'let*',
                        [
                            [w, i64, [load, i64, p, [shl, pc, 3]]],
                            [op, i64, ['and', w, 31]],
                            [c0, i64, ['and', [shr, w, 48], 255]],
                            [c, i64, ['+', c0, [select, ['==', c0, 0], 1, 0]]]
                        ],
                        ['set!', cost, ['+', cost, 4]],
                        ['if', ['==', op, 1], ['set!', cost, ['+', cost, [shl, ['and', [shr, w, 35], 8191], 2]]]],
                        ['if', ['==', op, 12], ['set!', cost, ['+', cost, [shl, ['and', [shr, w, 35], 8191], 6]]]],
                        ['if', ['==', op, 13], ['set!', cost, ['+', cost, 64]]],
                        ['if', ['==', op, 14], ['set!', cost, ['+', cost, 128]]],
                        ['if', ['==', op, 15], ['set!', cost, ['+', cost, 24576]]],
                        ['if', ['==', op, 16], ['set!', cost, ['+', cost, [select, ['==', [shr, w, 56], 0], 16384, 24576]]]],
                        [
                            'if',
                            ['and', ['u>=', op, 17], ['u<=', op, 25]],
                            ['set!', cost, ['+', cost, [call, "rt_w1d_ecc_p384_fuel", w, op, c]]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['==', op, 4],
                                ['or', ['==', op, 5], ['or', ['==', op, 8], ['or', ['==', op, 9], ['==', op, 10]]]]
                            ],
                            ['set!', cost, ['+', cost, [shl, ['*', c, [select, ['==', op, 9], ['+', 1, [shr, w, 56]], 1]], 2]]]
                        ]
                    ],
                    ['set!', pc, ['+', pc, 1]]
                ],
                ['call-void', "rt_w1d_sb_charge", cost]
            ]
        ],
        [
            routine,
            "rt_b_i64_vec_ecc",
            [[st, val], [code, val], [lo, val], [hi, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_ecc_chk", st, code, lo, hi], 0], [ret, [nil]]],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                ['call-void', "rt_w1d_ecc_fuel", code, lo, hi, [load, i64, ['i64->ptr', ['val->i64', st]], 3]]
            ],
            [
                'let*',
                [
                    [cnt, i64, [load, i64, ['i64->ptr', ['val->i64', st]], 3]],
                    [totb, i64, ['+', 16, [shl, cnt, 3]]],
                    [pc, i64, [call, "rt_alloc", totb]]
                ],
                [memcpy, ['i64->ptr', pc], ['i64->ptr', ['-', ['val->i64', st], 5]], totb],
                [
                    store,
                    i64,
                    ['i64->ptr', pc],
                    0,
                    ['and', [load, i64, ['i64->ptr', ['-', ['val->i64', st], 5]], 0], -5]
                ],
                ['call-void', "rt_w1d_ecc_exec", ['+', pc, 5], code, lo, hi],
                [ret, ['i64->val', ['or', pc, 5]]]
            ]
        ],
        [
            routine,
            "rt_fbip_i64_vec_ecc",
            [[st, val], [code, val], [lo, val], [hi, val]],
            '->',
            [val],
            [
                'if',
                [
                    'or',
                    ['!=', ['and', [sar, ['val->i64', hi], 3], 4096], 0],
                    ['==', [call, "rt_w1d_i64v_inplace", st], 0]
                ],
                [tailcall, "rt_b_i64_vec_ecc", st, code, lo, hi]
            ],
            ['if', ['==', [call, "rt_w1d_ecc_chk", st, code, lo, hi], 0], [ret, [nil]]],
            ['call-void', "rt_w1d_ecc_exec", ['val->i64', st], code, lo, hi],
            [ret, st]
        ]
    ].

%% Complete modexp, P-384, and ECC VM dispatch/entry routine list merged into `xa-air-rt-w1d-routines`.
xa_air_rt_w1d_modexp_routines() ->
    xa_append_fast(
        xa_air_rt_w1d_modexp_mul_routines(),
        xa_append_fast(
            xa_air_rt_w1d_modexp_arith_routines(),
            xa_append_fast(
                xa_air_rt_w1d_modexp_io_routines(),
                xa_append_fast(
                    xa_air_rt_w1d_modexp_prep_routines(),
                    xa_append_fast(
                        xa_air_rt_w1d_modexp_entry_routines(),
                        xa_append_fast(
                            xa_air_rt_w1d_p384_sw_lo(),
                            xa_append_fast(
                                xa_air_rt_w1d_p384_sw_hi(),
                                xa_append_fast(
                                    xa_air_rt_w1d_p384_codec(),
                                    xa_append_fast(
                                        xa_air_rt_w1d_p384_pt_ops(),
                                        xa_append_fast(
                                            xa_air_rt_w1d_p384_mulp_ops(),
                                            xa_append_fast(
                                                xa_air_rt_w1d_ecc_dispatch(),
                                                xa_append_fast(xa_air_rt_w1d_ecc_vm_run(), xa_air_rt_w1d_ecc_vm_entry())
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
    ).

