% [Alien pure view (erlang) | 17 fns, 0 structs | 4 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_aead_apple_stubs/0, xa_air_rt_w1d_zc_crypto_routines/0, xa_air_rt_w1d_zc_emit_test_obj_cli/0, xa_air_rt_w1d_zc_dump_mir_cli/0]).

%% Lazy thread-safe no-TC hardware capability probes for AEAD (`rt_w1d_aead_hw_flags`) and SHA-256/SHA-1
%% (`rt_w1d_sha256_hw_flag`), supporting static ELFs (zero libc), Linux/Android `--lib` (getauxval + getenv),
%% and Apple arm64 (mandatory ARMv8.0-Crypto baseline + getenv).
% local
xa_air_rt_w1d_zc_hw_probes() ->
    [
        [
            routine,
            "rt_w1d_aead_hw_flags",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_aead_hw_flags"]]]],
                    [f, i64, ['load-acq', i64, p, 0]]
                ],
                ['if', ['!=', f, 0], [ret, f]],
                [
                    'let',
                    [[v, i64, 1]],
                    [
                        impl,
                        [wasm32, ['set!', v, 1]],
                        [windows, ['set!', v, 1]],
                        ['x86-64-none', ['set!', v, [call, "rt_aead_hw_probe", 0]]],
                        [freestanding, ['set!', v, 1]],
                        [static, ['set!', v, [call, "rt_aead_hw_probe", 0]]],
                        [
                            apple,
                            [
                                'let',
                                [[p_no, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_aead_no_hw"]], 14]]]],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', p_no, 0],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no], 0]], 49],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no], 1]], 0]
                                    ],
                                    ['set!', v, 1],
                                    ['set!', v, ['if', ['==', ['arch-id'], 1], 67, 1]]
                                ]
                            ]
                        ],
                        [
                            aarch64,
                            [
                                'let',
                                [[envp, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]]],
                                [
                                    'if',
                                    ['!=', envp, 0],
                                    ['set!', v, [call, "rt_aead_hw_probe", 0]],
                                    [
                                        'let',
                                        [[p_no, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_aead_no_hw"]], 14]]]],
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['!=', p_no, 0],
                                                ['==', [zext, i64, [load, i8, ['i64->ptr', p_no], 0]], 49],
                                                ['==', [zext, i64, [load, i8, ['i64->ptr', p_no], 1]], 0]
                                            ],
                                            ['set!', v, 1],
                                            [
                                                'let',
                                                [[hw, i64, ['call-ext-raw', "getauxval", 0, 16]]],
                                                ['set!', v, [call, "rt_aead_hw_probe", ['or', [shl, hw, 1], 1]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'x86-64',
                            [
                                'let',
                                [[envp, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]]],
                                [
                                    'if',
                                    ['!=', envp, 0],
                                    ['set!', v, [call, "rt_aead_hw_probe", 0]],
                                    [
                                        'let*',
                                        [
                                            [p_no, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_aead_no_hw"]], 14]]],
                                            [c0, i64, ['if', ['!=', p_no, 0], [zext, i64, [load, i8, ['i64->ptr', p_no], 0]], 0]],
                                            [
                                                c1,
                                                i64,
                                                ['if', ['and', ['>=', c0, 49], ['<=', c0, 52]], [zext, i64, [load, i8, ['i64->ptr', p_no], 1]], 1]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['and', ['==', c0, 49], ['==', c1, 0]],
                                            ['set!', v, 1],
                                            [
                                                'let',
                                                [[hw, i64, [call, "rt_aead_hw_probe", 0]]],
                                                [
                                                    'if',
                                                    ['and', ['==', c0, 50], ['==', c1, 0]],
                                                    ['set!', v, ['and', hw, -217]],
                                                    [
                                                        'if',
                                                        ['and', ['==', c0, 51], ['==', c1, 0]],
                                                        ['set!', v, ['and', hw, -193]],
                                                        ['if', ['and', ['==', c0, 52], ['==', c1, 0]], ['set!', v, ['and', hw, -129]], ['set!', v, hw]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [portable, ['set!', v, [call, "rt_aead_hw_probe", 0]]]
                    ],
                    ['store-rel', i64, p, 0, v],
                    [ret, v]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sha256_hw_flag",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0]]],
                [wasm32, [ret, 0]],
                [windows, [ret, 0]],
                [freestanding, [ret, 0]],
                [
                    apple,
                    [
                        'let',
                        [
                            [pp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha_hw_probed"]]]],
                            [sp, ptr, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]]]
                        ],
                        ['if', ['!=', ['load-acq', i64, pp, 0], 0], [ret, ['load-acq', i64, sp, 0]]],
                        [
                            'let*',
                            [
                                [p_ns, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_sha_ni"]], 14]]],
                                [p_s2, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_a64_sha2"]], 14]]],
                                [
                                    off1,
                                    i64,
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['!=', p_ns, 0],
                                            ['==', [zext, i64, [load, i8, ['i64->ptr', p_ns], 0]], 49],
                                            ['==', [zext, i64, [load, i8, ['i64->ptr', p_ns], 1]], 0]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    off2,
                                    i64,
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['!=', p_s2, 0],
                                            ['==', [zext, i64, [load, i8, ['i64->ptr', p_s2], 0]], 48],
                                            ['==', [zext, i64, [load, i8, ['i64->ptr', p_s2], 1]], 0]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [v, i64, ['if', ['or', ['!=', off1, 0], ['!=', off2, 0]], 0, 1]]
                            ],
                            ['store-rel', i64, sp, 0, v],
                            ['store-rel', i64, pp, 0, 1],
                            [ret, v]
                        ]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [pp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha_hw_probed"]]]],
                            [sp, ptr, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]]]
                        ],
                        ['if', ['!=', ['load-acq', i64, pp, 0], 0], [ret, ['load-acq', i64, sp, 0]]],
                        [
                            'let',
                            [[envp, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]]],
                            [
                                'if',
                                ['!=', envp, 0],
                                ['let', [[cur, i64, ['load-acq', i64, sp, 0]]], ['store-rel', i64, pp, 0, 1], [ret, cur]]
                            ],
                            [
                                'let*',
                                [
                                    [p_ns, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_sha_ni"]], 14]]],
                                    [p_s2, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_a64_sha2"]], 14]]],
                                    [
                                        off1,
                                        i64,
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['!=', p_ns, 0],
                                                ['==', [zext, i64, [load, i8, ['i64->ptr', p_ns], 0]], 49],
                                                ['==', [zext, i64, [load, i8, ['i64->ptr', p_ns], 1]], 0]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [
                                        off2,
                                        i64,
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['!=', p_s2, 0],
                                                ['==', [zext, i64, [load, i8, ['i64->ptr', p_s2], 0]], 48],
                                                ['==', [zext, i64, [load, i8, ['i64->ptr', p_s2], 1]], 0]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [v, i64, 0]
                                ],
                                [
                                    'if',
                                    ['and', ['==', off1, 0], ['==', off2, 0]],
                                    [
                                        'let',
                                        [[hw, i64, ['call-ext-raw', "getauxval", 0, 16]]],
                                        ['if', ['!=', ['and', hw, 64], 0], ['set!', v, ['if', ['!=', ['and', hw, 32], 0], 1, 2]]]
                                    ]
                                ],
                                ['store-rel', i64, sp, 0, v],
                                ['store-rel', i64, pp, 0, 1],
                                [ret, v]
                            ]
                        ]
                    ]
                ],
                [portable, [ret, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0]]]
            ]
        ]
    ].

%% Apple arm64 AEAD HW leaf stubs: mandatory ARMv8.0-Crypto AES/PMULL/NEON leaves use `a64-aead-hw` replacement,
%% while optional ARMv8.2 SHA-512/SHA3 and x64-only leaves remain portable stubs for full minos compatibility.
xa_air_rt_w1d_aead_apple_stubs() ->
    xa_append_fast(
        xa_append_fast(xa_air_rt_w1d_simd_x64_stubs(), xa_air_rt_w1d_aes_blk_stubs(true)),
        [
            [routine, "rt_sha512_hw_probe", [[dummy, i64]], '->', [i64], [attrs, noguard, 'no-tc'], [ret, 1]],
            [
                routine,
                "rt_sha512_blocks_hw",
                [[st, i64], [blk, i64], [n, i64], [kp, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [routine, "rt_aead_hw_probe", [[dummy, i64]], '->', [i64], [attrs, noguard, 'no-tc'], [ret, 67]],
            [
                routine,
                "rt_aead_aes128_ecb_hw",
                [[ctx, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc', noinline, 'a64-aead-hw'],
                [ret, 0]
            ],
            [
                routine,
                "rt_aead_aes128_gcm_hw",
                [[ctx, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc', noinline, 'a64-aead-hw'],
                [ret, 0]
            ],
            [
                routine,
                "rt_aead_aes256_gcm_hw",
                [[ctx, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc', noinline, 'a64-aead-hw'],
                [ret, 0]
            ],
            [
                routine,
                "rt_aead_chacha20_avx2",
                [[ctx, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc', noinline, 'a64-aead-hw'],
                [ret, 0]
            ],
            [routine, "rt_pqc_hw_probe", [[dummy, i64]], '->', [i64], [attrs, noguard, 'no-tc'], [ret, 1]],
            [
                routine,
                "rt_keccak4x_hw",
                [[stp, i64], [rcp, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_keccak1x_hw",
                [[stp, i64], [rcp, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_ntt_avx2",
                [[vp, i64], [mode, i64], [zt, i64], [aux, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_pqmul_avx2",
                [[dp, i64], [ap, i64], [bp, i64], [ctl, i64], [asb, i64], [zt, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [routine, "rt_ecc_hw_probe", [[dummy, i64]], '->', [i64], [attrs, noguard, 'no-tc'], [ret, 1]],
            [
                routine,
                "rt_fe25519_mul_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_sq_hw",
                [[dp, i64], [ap, i64], [n, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_mont_mul_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_mont_sq_hw",
                [[dp, i64], [ap, i64], [n, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_add_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_sub_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_add_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_sub_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_dbl_hw",
                [[pp, i64], [cnt, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_madd_hw",
                [[pp, i64], [qp, i64], [neg, i64], [rp, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_ed_dbl_hw",
                [[pp, i64], [cnt, i64], [wt, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_ed_add_hw",
                [[pp, i64], [qp, i64], [neg, i64], [fl, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ],
            [
                routine,
                "rt_ecc_lookup_hw",
                [[dp, i64], [tp, i64], [c, i64], [e, i64], [k, i64]],
                '->',
                [i64],
                [attrs, noguard, 'no-tc'],
                [ret, 0]
            ]
        ]
    ).

%% Validation, overlap, and DSE-immune zeroing helpers for borrowed-buffer zero-copy crypto kernels.
% local
xa_air_rt_w1d_zc_helpers() ->
    [
        [
            routine,
            "rt_zc_span_bad",
            [[p, i64], [n, i64], [max_n, i64], [req_nonnull, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['or', ['<', n, 0], ['>', n, max_n]], [ret, 1]],
            ['if', ['and', ['==', p, 0], ['or', ['!=', req_nonnull, 0], ['>', n, 0]]], [ret, 1]],
            ['if', ['and', ['>', n, 0], ['u<', ['+', p, n], p]], [ret, 1]],
            [ret, 0]
        ],
        [
            routine,
            "rt_zc_overlaps",
            [[a, i64], [alen, i64], [b, i64], [blen, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'if',
                ['and', ['>', alen, 0], ['>', blen, 0], ['u<', a, ['+', b, blen]], ['u<', b, ['+', a, alen]]],
                [ret, 1]
            ],
            [ret, 0]
        ],
        [
            routine,
            "rt_zc_zero_bytes",
            [[p, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc', noinline],
            ['if', ['or', ['<=', n, 0], ['==', p, 0]], [ret]],
            [
                'let',
                [[i, i64, 0]],
                [
                    while,
                    ['and', ['<', i, n], ['!=', ['and', ['+', p, i], 7], 0]],
                    ['store-rel', i8, ['i64->ptr', ['+', p, i]], 0, [trunc, i8, 0]],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    while,
                    ['<=', ['+', i, 8], n],
                    ['store-rel', i64, ['i64->ptr', ['+', p, i]], 0, 0],
                    ['set!', i, ['+', i, 8]]
                ],
                [
                    while,
                    ['<', i, n],
                    ['store-rel', i8, ['i64->ptr', ['+', p, i]], 0, [trunc, i8, 0]],
                    ['set!', i, ['+', i, 1]]
                ]
            ],
            [fence]
        ],
        [
            routine,
            "rt_zc_aead_check_seal",
            [[args, ptr], [req_klen, i64], [ctx, ptr]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['==', ['ptr->i64', args], 0], [ret, -1]],
            [
                'let*',
                [
                    [kp, i64, [load, i64, args, 0]],
                    [klen, i64, [load, i64, args, 8]],
                    [np, i64, [load, i64, args, 16]],
                    [nlen, i64, [load, i64, args, 24]],
                    [ap, i64, [load, i64, args, 32]],
                    [alen, i64, [load, i64, args, 40]],
                    [sp, i64, [load, i64, args, 48]],
                    [slen, i64, [load, i64, args, 56]],
                    [dp, i64, [load, i64, args, 64]],
                    [dcap, i64, [load, i64, args, 72]],
                    [tp, i64, [load, i64, args, 80]],
                    [tlen, i64, [load, i64, args, 88]]
                ],
                ['if', ['or', ['!=', klen, req_klen], ['!=', nlen, 12], ['!=', tlen, 16]], [ret, -1]],
                [
                    'if',
                    [
                        'or',
                        ['!=', [call, "rt_zc_span_bad", kp, klen, 32, 1], 0],
                        ['!=', [call, "rt_zc_span_bad", np, nlen, 12, 1], 0],
                        ['!=', [call, "rt_zc_span_bad", ap, alen, 1073741824, 0], 0],
                        ['!=', [call, "rt_zc_span_bad", sp, slen, 1073741824, 0], 0],
                        ['!=', [call, "rt_zc_span_bad", dp, dcap, 1073741824, 0], 0],
                        ['<', dcap, slen],
                        ['!=', [call, "rt_zc_span_bad", tp, tlen, 16, 1], 0]
                    ],
                    [ret, -1]
                ],
                ['if', ['and', ['!=', dp, sp], ['!=', [call, "rt_zc_overlaps", dp, slen, sp, slen], 0]], [ret, -1]],
                [
                    'if',
                    [
                        'or',
                        ['!=', [call, "rt_zc_overlaps", dp, slen, kp, klen], 0],
                        ['!=', [call, "rt_zc_overlaps", dp, slen, np, 12], 0],
                        ['!=', [call, "rt_zc_overlaps", dp, slen, ap, alen], 0],
                        ['!=', [call, "rt_zc_overlaps", dp, slen, tp, 16], 0],
                        ['!=', [call, "rt_zc_overlaps", tp, 16, sp, slen], 0],
                        ['!=', [call, "rt_zc_overlaps", tp, 16, kp, klen], 0],
                        ['!=', [call, "rt_zc_overlaps", tp, 16, np, 12], 0],
                        ['!=', [call, "rt_zc_overlaps", tp, 16, ap, alen], 0]
                    ],
                    [ret, -1]
                ],
                [store, i64, ctx, 0, kp],
                [store, i64, ctx, 8, np],
                [store, i64, ctx, 16, ap],
                [store, i64, ctx, 24, alen],
                [store, i64, ctx, 32, sp],
                [store, i64, ctx, 40, slen],
                [store, i64, ctx, 48, dp],
                [store, i64, ctx, 56, tp],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_zc_aead_check_open",
            [[args, ptr], [req_klen, i64], [ctx, ptr]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['==', ['ptr->i64', args], 0], [ret, -1]],
            [
                'let*',
                [
                    [kp, i64, [load, i64, args, 0]],
                    [klen, i64, [load, i64, args, 8]],
                    [np, i64, [load, i64, args, 16]],
                    [nlen, i64, [load, i64, args, 24]],
                    [ap, i64, [load, i64, args, 32]],
                    [alen, i64, [load, i64, args, 40]],
                    [sp, i64, [load, i64, args, 48]],
                    [slen, i64, [load, i64, args, 56]],
                    [tp, i64, [load, i64, args, 64]],
                    [tlen, i64, [load, i64, args, 72]],
                    [dp, i64, [load, i64, args, 80]],
                    [dcap, i64, [load, i64, args, 88]]
                ],
                ['if', ['or', ['!=', klen, req_klen], ['!=', nlen, 12], ['!=', tlen, 16]], [ret, -1]],
                [
                    'if',
                    [
                        'or',
                        ['!=', [call, "rt_zc_span_bad", kp, klen, 32, 1], 0],
                        ['!=', [call, "rt_zc_span_bad", np, nlen, 12, 1], 0],
                        ['!=', [call, "rt_zc_span_bad", ap, alen, 1073741824, 0], 0],
                        ['!=', [call, "rt_zc_span_bad", sp, slen, 1073741824, 0], 0],
                        ['!=', [call, "rt_zc_span_bad", tp, tlen, 16, 1], 0],
                        ['!=', [call, "rt_zc_span_bad", dp, dcap, 1073741824, 0], 0],
                        ['<', dcap, slen]
                    ],
                    [ret, -1]
                ],
                ['if', ['and', ['!=', dp, sp], ['!=', [call, "rt_zc_overlaps", dp, slen, sp, slen], 0]], [ret, -1]],
                [
                    'if',
                    [
                        'or',
                        ['!=', [call, "rt_zc_overlaps", dp, slen, kp, klen], 0],
                        ['!=', [call, "rt_zc_overlaps", dp, slen, np, 12], 0],
                        ['!=', [call, "rt_zc_overlaps", dp, slen, ap, alen], 0],
                        ['!=', [call, "rt_zc_overlaps", dp, slen, tp, 16], 0]
                    ],
                    [ret, -1]
                ],
                [store, i64, ctx, 0, kp],
                [store, i64, ctx, 8, np],
                [store, i64, ctx, 16, ap],
                [store, i64, ctx, 24, alen],
                [store, i64, ctx, 32, sp],
                [store, i64, ctx, 40, slen],
                [store, i64, ctx, 48, dp],
                [store, i64, ctx, 56, tp],
                [ret, 0]
            ]
        ]
    ].

%% Borrowed-buffer zero-copy AES-128/256-GCM seal and open kernels (zero GC/TC/alloc).
% local
xa_air_rt_w1d_zc_gcm_kernels() ->
    [
        [
            routine,
            "rt_zc_aes_gcm_seal_k",
            [[args, ptr], [klen, i64], [nr, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[ctx, ptr, [alloca, 112]]],
                ['if', ['!=', [call, "rt_zc_aead_check_seal", args, klen, ctx], 0], [ret, -1]],
                [
                    'let',
                    [[slen, i64, [load, i64, ctx, 40]]],
                    [store, i64, ctx, 64, 0],
                    [store, i64, ctx, 80, 12],
                    [store, i64, ctx, 88, 0],
                    [store, i64, ctx, 96, 0],
                    [store, i64, ctx, 104, 0],
                    [
                        'let',
                        [[ok, i64, [call, "rt_w1d_aes_gcm_dispatch", ctx, nr]]],
                        [ret, [select, ['==', ok, 1], slen, -1]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_zc_aes_gcm_open_k",
            [[args, ptr], [klen, i64], [nr, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[ctx, ptr, [alloca, 112]]],
                ['if', ['!=', [call, "rt_zc_aead_check_open", args, klen, ctx], 0], [ret, -1]],
                [
                    'let',
                    [
                        [slen, i64, [load, i64, ctx, 40]],
                        [dp, i64, [load, i64, ctx, 48]],
                        [fl, i64, [call, "rt_w1d_aead_hw_flags"]]
                    ],
                    [store, i64, ctx, 64, 1],
                    [store, i64, ctx, 72, fl],
                    [store, i64, ctx, 80, 12],
                    [store, i64, ctx, 88, 0],
                    [store, i64, ctx, 96, 0],
                    [store, i64, ctx, 104, 0],
                    [
                        'if',
                        ['!=', ['and', fl, 2], 0],
                        [
                            'let',
                            [
                                [
                                    ok,
                                    i64,
                                    [
                                        'if',
                                        ['==', nr, 14],
                                        [call, "rt_aead_aes256_gcm_hw", ['ptr->i64', ctx]],
                                        [call, "rt_aead_aes128_gcm_hw", ['ptr->i64', ctx]]
                                    ]
                                ]
                            ],
                            ['if', ['==', ok, 1], [ret, slen]],
                            ['if', ['>', slen, 0], ['call-void', "rt_zc_zero_bytes", dp, slen]],
                            [ret, -2]
                        ],
                        ['let', [[ok, i64, [call, "rt_w1d_aes_gcm_sw", ctx, nr]]], [ret, [select, ['==', ok, 1], slen, -2]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_zc_aes128_gcm_seal_ctx",
            [[args, ptr]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [tailcall, "rt_zc_aes_gcm_seal_k", args, 16, 10]
        ],
        [
            routine,
            "rt_zc_aes128_gcm_open_ctx",
            [[args, ptr]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [tailcall, "rt_zc_aes_gcm_open_k", args, 16, 10]
        ],
        [
            routine,
            "rt_zc_aes256_gcm_seal_ctx",
            [[args, ptr]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [tailcall, "rt_zc_aes_gcm_seal_k", args, 32, 14]
        ],
        [
            routine,
            "rt_zc_aes256_gcm_open_ctx",
            [[args, ptr]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [tailcall, "rt_zc_aes_gcm_open_k", args, 32, 14]
        ]
    ].

%% Borrowed-buffer zero-copy ChaCha20-Poly1305 seal and open kernels (zero GC/TC/alloc).
% local
xa_air_rt_w1d_zc_chacha_kernels() ->
    [
        [
            routine,
            "rt_zc_cc_aead_hw",
            [[ctx, ptr], [isdec, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [store, i64, ctx, 64, isdec],
            [store, i64, ctx, 72, 0],
            [
                'let',
                [[fl, i64, [load, i64, ctx, 80]], [ilen, i64, [load, i64, ctx, 40]]],
                [
                    'if',
                    ['and', ['!=', ['and', fl, 16], 0], ['>', ilen, 512]],
                    [ret, [call, "rt_aead_chacha20_avx512", ['ptr->i64', ctx]]],
                    [ret, [call, "rt_aead_chacha20_avx2", ['ptr->i64', ctx]]]
                ]
            ]
        ],
        [
            routine,
            "rt_zc_chacha20_poly1305_seal_ctx",
            [[args, ptr]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[ctx, ptr, [alloca, 88]]],
                ['if', ['!=', [call, "rt_zc_aead_check_seal", args, 32, ctx], 0], [ret, -1]],
                [
                    'let',
                    [[slen, i64, [load, i64, ctx, 40]], [fl, i64, [call, "rt_w1d_aead_hw_flags"]]],
                    [
                        'if',
                        ['!=', ['and', fl, 68], 0],
                        [
                            progn,
                            [store, i64, ctx, 80, fl],
                            ['let', [[ok, i64, [call, "rt_zc_cc_aead_hw", ctx, 0]]], [ret, [select, ['==', ok, 1], slen, -1]]]
                        ]
                    ],
                    [
                        'let',
                        [
                            [otk, ptr, [alloca, 64]],
                            [kp, i64, [load, i64, ctx, 0]],
                            [np, i64, [load, i64, ctx, 8]],
                            [dp, i64, [load, i64, ctx, 48]]
                        ],
                        ['call-void', "rt_w1d_chacha20_block_sw", kp, np, 0, otk],
                        [
                            'if',
                            ['>', slen, 0],
                            ['call-void', "rt_w1d_chacha20_xor_sw", kp, np, 1, [load, i64, ctx, 32], slen, dp]
                        ],
                        [
                            'call-void',
                            "rt_w1d_poly1305_aead",
                            otk,
                            [load, i64, ctx, 16],
                            [load, i64, ctx, 24],
                            dp,
                            slen,
                            [load, i64, ctx, 56]
                        ],
                        ['call-void', "rt_w1d_aead_zero_buf", otk, 64],
                        [ret, slen]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_zc_chacha20_poly1305_open_ctx",
            [[args, ptr]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[ctx, ptr, [alloca, 88]]],
                ['if', ['!=', [call, "rt_zc_aead_check_open", args, 32, ctx], 0], [ret, -1]],
                [
                    'let',
                    [
                        [slen, i64, [load, i64, ctx, 40]],
                        [dp, i64, [load, i64, ctx, 48]],
                        [fl, i64, [call, "rt_w1d_aead_hw_flags"]]
                    ],
                    [
                        'if',
                        ['!=', ['and', fl, 68], 0],
                        [
                            progn,
                            [store, i64, ctx, 80, fl],
                            ['if', ['==', [call, "rt_zc_cc_aead_hw", ctx, 1], 1], [ret, slen]],
                            ['if', ['>', slen, 0], ['call-void', "rt_zc_zero_bytes", dp, slen]],
                            [ret, -2]
                        ]
                    ],
                    [
                        'let',
                        [
                            [otk, ptr, [alloca, 64]],
                            [ctag, ptr, [alloca, 16]],
                            [kp, i64, [load, i64, ctx, 0]],
                            [np, i64, [load, i64, ctx, 8]],
                            [sp, i64, [load, i64, ctx, 32]]
                        ],
                        ['call-void', "rt_w1d_chacha20_block_sw", kp, np, 0, otk],
                        [
                            'call-void',
                            "rt_w1d_poly1305_aead",
                            otk,
                            [load, i64, ctx, 16],
                            [load, i64, ctx, 24],
                            sp,
                            slen,
                            ['ptr->i64', ctag]
                        ],
                        ['call-void', "rt_w1d_aead_zero_buf", otk, 64],
                        [
                            'let*',
                            [
                                [ok, i64, [call, "rt_w1d_aead_tag_eq", ['ptr->i64', ctag], [load, i64, ctx, 56]]],
                                [mask, i64, ['-', 0, ok]]
                            ],
                            ['call-void', "rt_w1d_aead_zero_buf", ctag, 16],
                            ['if', ['>', slen, 0], ['call-void', "rt_w1d_chacha20_xor_open_sw", kp, np, sp, slen, dp, mask]],
                            [ret, [select, ['==', ok, 1], slen, -2]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Borrowed-buffer zero-copy SHA-256 and HMAC-SHA256 kernels (register-arg no-TC entries, zero GC/alloc).
% local
xa_air_rt_w1d_zc_hash_kernels() ->
    [
        [
            routine,
            "rt_zc_sha256_raw",
            [[mp, i64], [mlen, i64], [op, i64], [ocap, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'if',
                [
                    'or',
                    ['!=', [call, "rt_zc_span_bad", mp, mlen, 1073741824, 0], 0],
                    ['!=', [call, "rt_zc_span_bad", op, ocap, 1073741824, 1], 0],
                    ['<', ocap, 32]
                ],
                [ret, -1]
            ],
            ['if', ['and', ['!=', op, mp], ['!=', [call, "rt_zc_overlaps", op, 32, mp, mlen], 0]], [ret, -1]],
            ['call-void', "rt_sha256_raw", mp, mlen, op],
            [ret, 32]
        ],
        [
            routine,
            "rt_zc_hmac_sha256_raw",
            [[kp, i64], [klen, i64], [mp, i64], [mlen, i64], [op, i64], [ocap, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'if',
                [
                    'or',
                    ['!=', [call, "rt_zc_span_bad", kp, klen, 1073741824, 0], 0],
                    ['!=', [call, "rt_zc_span_bad", mp, mlen, 1073741824, 0], 0],
                    ['!=', [call, "rt_zc_span_bad", op, ocap, 1073741824, 1], 0],
                    ['<', ocap, 32]
                ],
                [ret, -1]
            ],
            [
                'if',
                [
                    'or',
                    ['and', ['!=', op, mp], ['!=', [call, "rt_zc_overlaps", op, 32, mp, mlen], 0]],
                    ['!=', [call, "rt_zc_overlaps", op, 32, kp, klen], 0]
                ],
                [ret, -1]
            ],
            ['call-void', "rt_hmac_sha256_raw", kp, klen, mp, mlen, op],
            [ret, 32]
        ]
    ].

%% Boxed !ffi fallback helpers and hash wrappers (`rt_ffi_zc_sha256`, `rt_ffi_zc_hmac_sha256`), with Tier-1 sandbox -3
%% denial and live Wasm32 linear-memory bounds validation.
% local
xa_air_rt_w1d_zc_ffi_hash_wrappers() ->
    [
        [
            routine,
            "rt_ffi_zc_wasm_span_ok",
            [[p, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    wasm32,
                    ['if', ['or', ['<', n, 0], ['>', n, 1073741824]], [ret, 0]],
                    [
                        'let',
                        [[top, i64, [shl, [call, "rt_wasm_memory_size"], 16]]],
                        ['if', ['==', n, 0], [ret, ['if', ['u<=', p, top], 1, 0]]],
                        ['if', ['or', ['==', p, 0], ['u>', p, top], ['u>', n, ['-', top, p]]], [ret, 0]],
                        [ret, 1]
                    ]
                ],
                [portable, [ret, 1]]
            ]
        ],
        [
            routine,
            "rt_ffi_zc_pack2",
            [[args, ptr], [off, i64], [pv, val], [nv, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[p, i64, [call, "rt_ffi_val_to_u64", pv]], [n, i64, [call, "rt_ffi_val_to_i64", nv]]],
                [store, i64, args, off, p],
                [store, i64, args, ['+', off, 8], n],
                [tailcall, "rt_ffi_zc_wasm_span_ok", p, n]
            ]
        ],
        [
            routine,
            "rt_ffi_zc_sha256",
            [[mp, val], [ml, val], [op, val], [oc, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [
                    [m, i64, [call, "rt_ffi_val_to_u64", mp]],
                    [mn, i64, [call, "rt_ffi_val_to_i64", ml]],
                    [o, i64, [call, "rt_ffi_val_to_u64", op]],
                    [on, i64, [call, "rt_ffi_val_to_i64", oc]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', [call, "rt_ffi_zc_wasm_span_ok", m, mn], 0],
                        ['==', [call, "rt_ffi_zc_wasm_span_ok", o, on], 0]
                    ],
                    [ret, ['fix-word', [shl, -1, 3]]]
                ],
                ['let', [[rc, i64, [call, "rt_zc_sha256_raw", m, mn, o, on]]], [ret, ['fix-word', [shl, rc, 3]]]]
            ]
        ],
        [
            routine,
            "rt_ffi_zc_hmac_sha256",
            [[kp, val], [kl, val], [mp, val], [ml, val], [op, val], [oc, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [
                    [k, i64, [call, "rt_ffi_val_to_u64", kp]],
                    [kn, i64, [call, "rt_ffi_val_to_i64", kl]],
                    [m, i64, [call, "rt_ffi_val_to_u64", mp]],
                    [mn, i64, [call, "rt_ffi_val_to_i64", ml]],
                    [o, i64, [call, "rt_ffi_val_to_u64", op]],
                    [on, i64, [call, "rt_ffi_val_to_i64", oc]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', [call, "rt_ffi_zc_wasm_span_ok", k, kn], 0],
                        ['==', [call, "rt_ffi_zc_wasm_span_ok", m, mn], 0],
                        ['==', [call, "rt_ffi_zc_wasm_span_ok", o, on], 0]
                    ],
                    [ret, ['fix-word', [shl, -1, 3]]]
                ],
                [
                    'let',
                    [[rc, i64, [call, "rt_zc_hmac_sha256_raw", k, kn, m, mn, o, on]]],
                    [ret, ['fix-word', [shl, rc, 3]]]
                ]
            ]
        ]
    ].

%% Boxed !ffi fallback wrappers for the 6 zero-copy 12-arg AEAD builtins (per-algorithm direct dispatch for shaking).
% local
xa_air_rt_w1d_zc_ffi_aead_wrappers() ->
    [
        [
            routine,
            "rt_ffi_zc_aes128_gcm_seal",
            [
                [kp, val],
                [kl, val],
                [np, val],
                [nl, val],
                [ap, val],
                [al, val],
                [sp, val],
                [sl, val],
                [dp, val],
                [dc, val],
                [tp, val],
                [tl, val]
            ],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[args, ptr, [alloca, 96]]],
                [
                    'if',
                    [
                        'or',
                        ['==', [call, "rt_ffi_zc_pack2", args, 0, kp, kl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 16, np, nl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 32, ap, al], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 48, sp, sl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 64, dp, dc], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 80, tp, tl], 0]
                    ],
                    [ret, ['fix-word', [shl, -1, 3]]]
                ],
                ['let', [[rc, i64, [call, "rt_zc_aes128_gcm_seal_ctx", args]]], [ret, ['fix-word', [shl, rc, 3]]]]
            ]
        ],
        [
            routine,
            "rt_ffi_zc_aes128_gcm_open",
            [
                [kp, val],
                [kl, val],
                [np, val],
                [nl, val],
                [ap, val],
                [al, val],
                [sp, val],
                [sl, val],
                [tp, val],
                [tl, val],
                [dp, val],
                [dc, val]
            ],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[args, ptr, [alloca, 96]]],
                [
                    'if',
                    [
                        'or',
                        ['==', [call, "rt_ffi_zc_pack2", args, 0, kp, kl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 16, np, nl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 32, ap, al], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 48, sp, sl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 64, tp, tl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 80, dp, dc], 0]
                    ],
                    [ret, ['fix-word', [shl, -1, 3]]]
                ],
                ['let', [[rc, i64, [call, "rt_zc_aes128_gcm_open_ctx", args]]], [ret, ['fix-word', [shl, rc, 3]]]]
            ]
        ],
        [
            routine,
            "rt_ffi_zc_aes256_gcm_seal",
            [
                [kp, val],
                [kl, val],
                [np, val],
                [nl, val],
                [ap, val],
                [al, val],
                [sp, val],
                [sl, val],
                [dp, val],
                [dc, val],
                [tp, val],
                [tl, val]
            ],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[args, ptr, [alloca, 96]]],
                [
                    'if',
                    [
                        'or',
                        ['==', [call, "rt_ffi_zc_pack2", args, 0, kp, kl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 16, np, nl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 32, ap, al], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 48, sp, sl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 64, dp, dc], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 80, tp, tl], 0]
                    ],
                    [ret, ['fix-word', [shl, -1, 3]]]
                ],
                ['let', [[rc, i64, [call, "rt_zc_aes256_gcm_seal_ctx", args]]], [ret, ['fix-word', [shl, rc, 3]]]]
            ]
        ],
        [
            routine,
            "rt_ffi_zc_aes256_gcm_open",
            [
                [kp, val],
                [kl, val],
                [np, val],
                [nl, val],
                [ap, val],
                [al, val],
                [sp, val],
                [sl, val],
                [tp, val],
                [tl, val],
                [dp, val],
                [dc, val]
            ],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[args, ptr, [alloca, 96]]],
                [
                    'if',
                    [
                        'or',
                        ['==', [call, "rt_ffi_zc_pack2", args, 0, kp, kl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 16, np, nl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 32, ap, al], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 48, sp, sl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 64, tp, tl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 80, dp, dc], 0]
                    ],
                    [ret, ['fix-word', [shl, -1, 3]]]
                ],
                ['let', [[rc, i64, [call, "rt_zc_aes256_gcm_open_ctx", args]]], [ret, ['fix-word', [shl, rc, 3]]]]
            ]
        ],
        [
            routine,
            "rt_ffi_zc_chacha20_poly1305_seal",
            [
                [kp, val],
                [kl, val],
                [np, val],
                [nl, val],
                [ap, val],
                [al, val],
                [sp, val],
                [sl, val],
                [dp, val],
                [dc, val],
                [tp, val],
                [tl, val]
            ],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[args, ptr, [alloca, 96]]],
                [
                    'if',
                    [
                        'or',
                        ['==', [call, "rt_ffi_zc_pack2", args, 0, kp, kl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 16, np, nl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 32, ap, al], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 48, sp, sl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 64, dp, dc], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 80, tp, tl], 0]
                    ],
                    [ret, ['fix-word', [shl, -1, 3]]]
                ],
                [
                    'let',
                    [[rc, i64, [call, "rt_zc_chacha20_poly1305_seal_ctx", args]]],
                    [ret, ['fix-word', [shl, rc, 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_zc_chacha20_poly1305_open",
            [
                [kp, val],
                [kl, val],
                [np, val],
                [nl, val],
                [ap, val],
                [al, val],
                [sp, val],
                [sl, val],
                [tp, val],
                [tl, val],
                [dp, val],
                [dc, val]
            ],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[args, ptr, [alloca, 96]]],
                [
                    'if',
                    [
                        'or',
                        ['==', [call, "rt_ffi_zc_pack2", args, 0, kp, kl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 16, np, nl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 32, ap, al], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 48, sp, sl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 64, tp, tl], 0],
                        ['==', [call, "rt_ffi_zc_pack2", args, 80, dp, dc], 0]
                    ],
                    [ret, ['fix-word', [shl, -1, 3]]]
                ],
                [
                    'let',
                    [[rc, i64, [call, "rt_zc_chacha20_poly1305_open_ctx", args]]],
                    [ret, ['fix-word', [shl, rc, 3]]]
                ]
            ]
        ]
    ].

%% Exported Wave 1 Data zero-copy borrowed-buffer crypto and lazy HW probe routines.
xa_air_rt_w1d_zc_crypto_routines() ->
    xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_zc_hw_probes(),
            xa_air_rt_w1d_zc_helpers(),
            xa_air_rt_w1d_zc_gcm_kernels(),
            xa_air_rt_w1d_zc_chacha_kernels(),
            xa_air_rt_w1d_zc_hash_kernels(),
            xa_air_rt_w1d_zc_ffi_hash_wrappers(),
            xa_air_rt_w1d_zc_ffi_aead_wrappers()
        ]
    ).

%% Runtime symbols rooted and exported by the zero-copy crypto verification `.o` emitter.
% local
xa_air_rt_w1d_zc_test_roots() ->
    [
        "rt_zc_aes128_gcm_seal_ctx",
        "rt_zc_aes128_gcm_open_ctx",
        "rt_zc_aes256_gcm_seal_ctx",
        "rt_zc_aes256_gcm_open_ctx",
        "rt_zc_chacha20_poly1305_seal_ctx",
        "rt_zc_chacha20_poly1305_open_ctx",
        "rt_zc_sha256_raw",
        "rt_zc_hmac_sha256_raw",
        "rt_zc_zero_bytes",
        "rt_w1d_aead_hw_flags",
        "rt_w1d_sha256_hw_flag",
        "rt_w1d_aead_tag_eq"
    ].

%% Emit a standalone verified x86-64 ELF64 `.o` containing only the `rt_zc_*` no-TC call tree and HW leaves.
% local
% !caps: (!io !fs-rw)
xa_air_rt_w1d_zc_emit_x64(Td, Lmod, RtLmap, Cmod1, O2P, OutPath) ->
    Cr = xa_be_x64_compile_mod_full_opts(Lmod, RtLmap, Cmod1, (not al_truthy(O2P)), true, true, true),
    _Chk = case al_truthy(xa_air_err_p(Cr)) of
        true -> error(("zc-emit-x64: " ++ al_str(al_cdr(Cr))));
        false -> true
    end,
    Irs = al_car(al_cdr(Cr)),
    Cmod2 = al_car(al_cdr(al_cdr(Cr))),
    HwIr = xa_append_fast(
        xa_rt_aead_x64_ir(),
        xa_append_fast(
            lists:reverse(xa_air_m4b_tramp_shani_only_ir(nil)),
            lists:reverse(xa_rt_x64_detect_sse41_onto(nil))
        )
    ),
    Code = xa_norm_insts(xa_append_fast(HwIr, xa_obj_flatten_irs_rev(Irs, nil))),
    Rtd = lists:reverse(xa_asm(
    xa_rt_data_q(
        "rt_has_sse41",
        0,
        xa_rt_data_q("rt_has_sha_ni", 0, xa_rt_data_q("rt_cli_envp", 0, nil))
    ),
    align16(),
    label("m4b_shani_shuf"),
    xa_rt_act_emit_u32s_onto([66051, 67438087, 134810123, 202182159]),
    align16(),
    label("m4b_shani_k32"),
    xa_rt_act_emit_u32s_onto(xa_rt_act_sha_k_list()),
    align8()
)),
    Dat = xa_norm_insts(xa_append_fast(Rtd, xa_build_user_data(Cmod2))),
    Gdefs = ["rt_x64_detect_sha_ni" | al_cons("rt_has_sha_ni", xa_air_rt_w1d_zc_test_roots())],
    Defs = xa_obj_x64_collect_defs(Dat, xa_obj_x64_collect_defs(Code, #{})),
    Exts = xa_obj_x64_collect_exts(Code, Defs, #{}, nil),
    Bundle = xa_emit_x64_obj_bundle(Code, Dat, 0, Gdefs, Exts, [al_cons(target, Td)]),
    xa_obj_write_file(OutPath, xa_obj_elf_emit(Bundle)).

%% Emit a standalone verified AArch64 ELF64 or Apple Mach-O `.o` containing only the `rt_zc_*` no-TC call tree.
% local
% !caps: (!io !fs-rw)
xa_air_rt_w1d_zc_emit_a64(Td, Lmod, RtLmap, Cmod1, O2P, OutPath) ->
    Cr = xa_be_a64_compile_mod_full_opts(Lmod, RtLmap, Cmod1, (not al_truthy(O2P)), true, true, true),
    _Chk = case al_truthy(xa_air_err_p(Cr)) of
        true -> error(("zc-emit-a64: " ++ al_str(al_cdr(Cr))));
        false -> true
    end,
    Irs = al_car(al_cdr(Cr)),
    Cmod2 = al_car(al_cdr(al_cdr(Cr))),
    Code = xa_append_fast(xa_be_a64_tramp_sb_raw_ir(nil, true, nil, nil), xa_obj_flatten_irs_rev(Irs, nil)),
    Udata = xa_be_a64_x86data_to_a64_loop(xa_build_user_data(Cmod2), nil),
    Refs = xa_obj_a64_collect_ref_lbls(Udata, xa_obj_a64_collect_ref_lbls(Code, #{})),
    Rtd = xa_obj_a64_shake_rt_data_loop(xa_be_a64_rt_data_globals_base_tgt(Td, nil), Refs, nil, nil, nil, nil),
    Dat = xa_append_fast(Rtd, Udata),
    Gdefs = al_cons("rt_has_sha_ni", xa_air_rt_w1d_zc_test_roots()),
    Bundle = xa_be_a64_emit_obj_bundle(Code, Dat, 0, Gdefs, nil, Td, [al_cons('lib-p', true)]),
    xa_obj_write_file(
        OutPath,
        case al_truthy(xa_tgt_apple_p(Td)) of
            true -> xa_obj_macho_emit(Bundle);
            false -> xa_obj_elf_emit(Bundle)
        end
    ).

%% Shake `forms` to ONLY the transitive call tree of `roots` (zero GC/PAL/error roots), returning `(lmod . lmap)`.
% local
xa_air_rt_w1d_zc_shake_mod(Td, Roots) ->
    Forms = xa_air_rt_full_merged_forms_for(Td),
    Maps = xa_air_rt_raw_build_maps_and_lbls(Forms, #{}, #{}, xa_air_rt_default_sigs(), nil, #{}),
    BodyM = al_nth(0, Maps),
    AliasM = al_nth(1, Maps),
    Sigs = al_nth(2, Maps),
    Lmap = xa_air_rt_add_tramp_lbls(al_nth(4, Maps)),
    Visited = xa_air_rt_raw_worklist_indexed(Roots, #{}, AliasM, BodyM, Td, xa_air_rt_bclo_table(), nil),
    Kept = xa_air_rt_raw_filter_forms(Forms, Visited, nil),
    Dr = xa_air_rt_split_mod_items(Kept, nil, nil),
    Data = xa_air_rt_raw_live_data(al_car(Dr), Visited, nil),
    Fns = xa_air_l_fix_effects_opts(xa_air_rt_lower_routines(al_cdr(Dr), Td, Sigs), true),
    al_cons(xa_air_mk_mod("xa_rt_zc_test", Data, Fns, ["privileged"]), Lmap).

%% Compiler CLI entry (`--call xa-air-rt-w1d-zc-emit-test-obj-cli -- <target> <-O1|-O2> <out.o>`) for Wave 1 runtime tests.
% !caps: (!io !fs-rw)
xa_air_rt_w1d_zc_emit_test_obj_cli() ->
    Args = xa_obj_cli_after_dd(sys_argv()),
    Tname = al_car(Args),
    O2P = (al_car(al_cdr(Args)) =:= "-O2"),
    OutPath = al_nth(2, Args),
    Td = xa_tgt_lookup(Tname),
    _Tchk = case (Td =:= nil orelse Td =:= []) of
        true -> error(("zc-emit: unknown target " ++ Tname));
        false -> true
    end,
    Shk = xa_air_rt_w1d_zc_shake_mod(Td, xa_air_rt_w1d_zc_test_roots()),
    Lmod0 = al_car(Shk),
    Lmodr = case al_truthy(O2P) of
        true -> xa_air_opt_l_mod(Lmod0);
        false -> xa_air_ok(Lmod0)
    end,
    Lmod = case al_truthy(xa_air_err_p(Lmodr)) of
        true -> error(("zc-emit opt: " ++ al_str(al_cdr(Lmodr))));
        false -> al_cdr(Lmodr)
    end,
    Cmod0 = case al_truthy(O2P) of
        true -> xa_cmod_set_o2(xa_cmod_new(), [true, nil, nil, nil]);
        false -> xa_cmod_new()
    end,
    Cmod1 = xa_air_preintern_data_loop(xa_air_mod_data(Lmod), Cmod0),
    case al_truthy(xa_tgt_x64_p(Td)) of
        true -> xa_air_rt_w1d_zc_emit_x64(Td, Lmod, al_cdr(Shk), Cmod1, O2P, OutPath);
        false -> xa_air_rt_w1d_zc_emit_a64(Td, Lmod, al_cdr(Shk), Cmod1, O2P, OutPath)
    end,
    0.

%% True when AIR-L routine `afn` is a hand-emitted HW leaf stub (replaced by native asm at link time) to keep external
%% in CT dumps so `alien-ir-verify --ct-check --ct-rt` applies the audited HW leaf summaries instead of dummy `(ret 0)`.
% local
xa_air_rt_w1d_zc_hw_stub_p(Afn) ->
    Nm = al_str(xa_air_fn_name(Afn)),
    case xa_air_v_has_attr_p(xa_air_fn_attrs(Afn), "a64-aead-hw") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Nm =:= "rt_aead_hw_probe") orelse
                (Nm =:= "rt_aead_aes128_gcm_hw") orelse
                (Nm =:= "rt_aead_aes256_gcm_hw") orelse
                (Nm =:= "rt_aead_chacha20_avx2") orelse
                (Nm =:= "rt_aead_chacha20_avx512") orelse
                (Nm =:= "rt_sha256_blocks_shani"))
    end.

%% Filter out HW leaf stub functions from `fns` in order so CT dumps keep HW leaves external.
% local
xa_air_rt_w1d_zc_filter_stubs(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_air_rt_w1d_zc_hw_stub_p(al_car(Fns))) of
            true -> xa_air_rt_w1d_zc_filter_stubs(al_cdr(Fns), Acc);
            false -> xa_air_rt_w1d_zc_filter_stubs(al_cdr(Fns), al_cons(al_car(Fns), Acc))
        end
    end.

%% Compiler CLI entry (`--call xa-air-rt-w1d-zc-dump-mir-cli -- <target> <-O1|-O2> <out.airdump>`) dumping the exact
%% shaken `rt_zc_*` AIR-L and post-RA x86-64/AArch64 MIR for `alien-ir-verify --ct-check --ct-rt`.
% !caps: (!io !fs-rw !try)
xa_air_rt_w1d_zc_dump_mir_cli() ->
    Args = xa_obj_cli_after_dd(sys_argv()),
    Tname = al_car(Args),
    O2P = (al_car(al_cdr(Args)) =:= "-O2"),
    OutPath = al_nth(2, Args),
    Td = xa_tgt_lookup(Tname),
    _Tchk = case (Td =:= nil orelse Td =:= []) of
        true -> error(("zc-dump: unknown target " ++ Tname));
        false -> true
    end,
    Shk = xa_air_rt_w1d_zc_shake_mod(Td, xa_air_rt_w1d_zc_test_roots()),
    Lmod0 = al_car(Shk),
    Lmod1 = xa_air_mk_mod(
        xa_air_mod_name(Lmod0),
        xa_air_mod_data(Lmod0),
        xa_air_rt_w1d_zc_filter_stubs(xa_air_mod_funcs(Lmod0), nil),
        xa_air_mod_attrs(Lmod0)
    ),
    Lmodr = case al_truthy(O2P) of
        true -> xa_air_opt_l_mod(Lmod1);
        false -> xa_air_ok(Lmod1)
    end,
    Lmod = case al_truthy(xa_air_err_p(Lmodr)) of
        true -> error(("zc-dump opt: " ++ al_str(al_cdr(Lmodr))));
        false -> al_cdr(Lmodr)
    end,
    Vres = xa_air_verify_mod_opts(Lmod, true),
    _Vchk = case al_null(al_nth(0, Vres)) of
        true -> error(("zc-dump verify: " ++ al_str(al_nth(1, Vres))));
        false -> true
    end,
    Cmod0 = case al_truthy(O2P) of
        true -> xa_cmod_set_o2(xa_cmod_new(), [true, nil, nil, nil]);
        false -> xa_cmod_new()
    end,
    Cmod1 = xa_air_preintern_data_loop(xa_air_mod_data(Lmod), Cmod0),
    Dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(Lmod), #{}),
    Lfuncs = xa_air_mod_funcs(Lmod),
    Lmap = al_cdr(Shk),
    Sl = xa_air_print_mod(Lmod),
    X64P = xa_tgt_x64_p(Td),
    Root = case al_truthy(X64P) of
        true -> xa_be_x64_mir_dump_root();
        false -> xa_be_a64_mir_dump_root()
    end,
    Mstr = case al_truthy(X64P) of
        true -> case al_truthy(O2P) of
            true -> "\"rt-zc-o2\"";
            false -> "\"rt-zc-o1\""
        end;
        false -> case al_truthy(O2P) of
            true -> "\"rt-zc-a64-o2\"";
            false -> "\"rt-zc-a64-o1\""
        end
    end,
    Smir = case al_truthy(X64P) of
        true -> xa_dump_air_mir_fns_loop(Lfuncs, Lmap, Dm, Cmod1, nil, nil, ["(\n"]);
        false -> xa_dump_air_a64_fns_loop(Lfuncs, Lmap, Dm, Cmod1, xa_air_ra_target_a64(), #{}, nil, ["(\n"])
    end,
    xa_dump_air_a64_write(OutPath, [xa_cat5("(", Root, " ", Mstr, "\nnil\n"), Sl, "\n", Smir, ")\n"]),
    0.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

