% [Alien pure view (erlang) | 68 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_aead_data/0, xa_air_rt_w1d_keccak_data/0, xa_air_rt_w1d_kk_rc_halves/0, xa_air_rt_w1d_kk_u32_rev/2, xa_air_rt_w1d_kk_rc_bytes/2, xa_air_rt_w1d_kk_rho/0, xa_air_rt_w1d_kk_v/2, xa_air_rt_w1d_kk_rotl/2, xa_air_rt_w1d_kk_loads/2, xa_air_rt_w1d_kk_stores/2, xa_air_rt_w1d_kk_theta/3, xa_air_rt_w1d_kk_rhopi/3, xa_air_rt_w1d_kk_chi/2, xa_air_rt_w1d_keccak_f1600_routine/0, xa_air_rt_w1d_keccak_routines/0, xa_air_rt_w1d_pq_mldsa_zetas/0, xa_air_rt_w1d_pq_mlkem_zetas/0, xa_air_rt_w1d_pq_i32_bytes/2, xa_air_rt_w1d_pq_aux4/5, xa_air_rt_w1d_pq_zs/3, xa_air_rt_w1d_pq_aux_tbl/5, xa_air_rt_w1d_pq_aux_vals/0, xa_air_rt_w1d_pq_mul_zetas/3, xa_air_rt_w1d_pq_data/0, xa_air_rt_w1d_pq_ntt_routines/0, xa_air_rt_w1d_sha512_k_halves/0, xa_air_rt_w1d_sha512_iv_halves/0, xa_air_rt_w1d_sha384_iv_halves/0, xa_air_rt_w1d_sha512_data/0, xa_air_rt_w1d_rotr64/2, xa_air_rt_w1d_sha512_w/2, xa_air_rt_w1d_sha512_round_form/3, xa_air_rt_w1d_sha512_rounds/4, xa_air_rt_w1d_sha512_block_routine/0, xa_air_rt_w1d_sha512_routines/0, xa_air_rt_w1d_ecc_data/0, xa_air_rt_w1d_ecc_routines/0, xa_air_rt_w1d_aead_nonx64_stubs/0, xa_air_rt_w1d_aead_a64_stubs/0, xa_air_rt_w1d_aead_routines/0]).

%% Data definitions for AEAD, Keccak and SHA-512: lazy CPUID flag words, public AES Rcon, Keccak iota constants,
%% SHA-512 round constants and initial values, and error strings.
xa_air_rt_w1d_aead_data() ->
    xa_append_fast(
        [
            [data, "rt_d_aead_hw_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
            [data, "rt_d_aead_bad_key", "string", "AEAD: invalid key length\n"],
            [data, "rt_d_aead_bad_nonce", "string", "AEAD: invalid nonce length\n"],
            [data, "rt_d_aead_bad_blk", "string", "AES-128-ECB: block must be 16 bytes\n"],
            [data, "rt_d_aead_too_long", "string", "AEAD: plaintext exceeds the per-nonce length limit\n"],
            [data, "rt_d_aes_rcon", "raw", [1, 2, 4, 8, 16, 32, 64, 128, 27, 54, 0, 0, 0, 0, 0, 0]]
        ],
        xa_append_fast(
            xa_air_rt_w1d_keccak_data(),
            xa_append_fast(
                xa_air_rt_w1d_pq_data(),
                xa_append_fast(xa_air_rt_w1d_sha512_data(), xa_air_rt_w1d_ecc_data())
            )
        )
    ).

%% Keccak data: the 24 FIPS 202 iota round constants as little-endian 64-bit slots and the parameter error string.
xa_air_rt_w1d_keccak_data() ->
    [
        [data, "rt_d_keccak_rc", "raw", xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_kk_rc_halves(), nil)],
        [
            data,
            "rt_d_keccak_bad",
            "string",
            "Keccak: invalid sponge rate, domain byte, output length or state\n"
        ],
        [data, "rt_d_pqc_hw_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]]
    ].

%% Portable AES-128/256 key expansion (16 B -> 176 B, 32 B -> 240 B) and single-block encryption with `nr` rounds.
% local
xa_air_rt_w1d_aead_aes_sw() ->
    [
        [
            routine,
            "rt_w1d_aes_gf8_mul",
            [[x, i64], [y, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[a, i64, x], [b, i64, y], [p, i64, 0], [i, i64, 0]],
                [
                    while,
                    ['<', i, 8],
                    [
                        'let',
                        [[lo, i64, ['and', b, 72340172838076673]], [hi, i64, ['and', [shr, a, 7], 72340172838076673]]],
                        ['set!', p, ['xor', p, ['and', a, ['*', lo, 255]]]],
                        ['set!', a, ['xor', ['and', [shl, a, 1], -72340172838076674], ['*', hi, 27]]],
                        ['set!', b, [shr, b, 1]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, p]
            ]
        ],
        [
            routine,
            "rt_w1d_aes_byte_rot",
            [[x, i64], [n, i64], [mask, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, ['or', ['and', [shl, x, n], mask], ['and', [shr, x, ['-', 8, n]], ['xor', mask, -1]]]]
        ],
        [
            routine,
            "rt_w1d_aes_sub_bytes",
            [[x, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [a2, i64, [call, "rt_w1d_aes_gf8_mul", x, x]],
                    [a3, i64, [call, "rt_w1d_aes_gf8_mul", a2, x]],
                    [a6, i64, [call, "rt_w1d_aes_gf8_mul", a3, a3]],
                    [a12, i64, [call, "rt_w1d_aes_gf8_mul", a6, a6]],
                    [a15, i64, [call, "rt_w1d_aes_gf8_mul", a12, a3]],
                    [a30, i64, [call, "rt_w1d_aes_gf8_mul", a15, a15]],
                    [a60, i64, [call, "rt_w1d_aes_gf8_mul", a30, a30]],
                    [a120, i64, [call, "rt_w1d_aes_gf8_mul", a60, a60]],
                    [a240, i64, [call, "rt_w1d_aes_gf8_mul", a120, a120]],
                    [a252, i64, [call, "rt_w1d_aes_gf8_mul", a240, a12]],
                    [a, i64, [call, "rt_w1d_aes_gf8_mul", a252, a2]],
                    [r1, i64, [call, "rt_w1d_aes_byte_rot", a, 1, -72340172838076674]],
                    [r2, i64, [call, "rt_w1d_aes_byte_rot", a, 2, -217020518514230020]],
                    [r3, i64, [call, "rt_w1d_aes_byte_rot", a, 3, -506381209866536712]],
                    [r4, i64, [call, "rt_w1d_aes_byte_rot", a, 4, -1085102592571150096]]
                ],
                [ret, ['xor', ['xor', ['xor', a, r1], ['xor', r2, r3]], ['xor', r4, 7161677110969590627]]]
            ]
        ],
        [
            routine,
            "rt_w1d_aes128_expand_sw",
            [[kp, i64], [rk, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[rc, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_aes_rcon"]]]]],
                [memcpy, rk, ['i64->ptr', kp], 16],
                [
                    'let',
                    [[r, i64, 0]],
                    [
                        while,
                        ['<', r, 10],
                        [
                            'let*',
                            [
                                [po, i64, ['*', r, 16]],
                                [no, i64, ['+', po, 16]],
                                [word, i64, [zext, i64, [load, i32, rk, ['+', po, 12]]]],
                                [rot, i64, ['or', [shr, word, 8], [shl, word, 24]]],
                                [sb, i64, [call, "rt_w1d_aes_sub_bytes", rot]],
                                [first, i32, [trunc, i32, ['xor', sb, [zext, i64, [load, i8, rc, r]]]]]
                            ],
                            [store, i32, rk, no, [trunc, i32, ['xor', [zext, i64, [load, i32, rk, po]], [zext, i64, first]]]],
                            [
                                'let',
                                [[j, i64, 4]],
                                [
                                    while,
                                    ['<', j, 16],
                                    [
                                        store,
                                        i8,
                                        rk,
                                        ['+', no, j],
                                        [
                                            trunc,
                                            i8,
                                            [
                                                'xor',
                                                [zext, i64, [load, i8, rk, ['+', po, j]]],
                                                [zext, i64, [load, i8, rk, ['+', no, ['-', j, 4]]]]
                                            ]
                                        ]
                                    ],
                                    ['set!', j, ['+', j, 1]]
                                ]
                            ]
                        ],
                        ['set!', r, ['+', r, 1]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_aes256_expand_sw",
            [[kp, i64], [rk, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[rc, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_aes_rcon"]]]]],
                [memcpy, rk, ['i64->ptr', kp], 32],
                [
                    'let',
                    [[i, i64, 8]],
                    [
                        while,
                        ['<', i, 60],
                        [
                            'let*',
                            [
                                [prev, i64, [zext, i64, [load, i32, rk, ['*', ['-', i, 1], 4]]]],
                                [m, i64, ['and', i, 7]],
                                [rot, i64, ['or', [shr, prev, 8], [shl, prev, 24]]],
                                [
                                    tw,
                                    i64,
                                    [
                                        'if',
                                        ['==', m, 0],
                                        ['xor', [call, "rt_w1d_aes_sub_bytes", rot], [zext, i64, [load, i8, rc, ['-', [shr, i, 3], 1]]]],
                                        ['if', ['==', m, 4], [call, "rt_w1d_aes_sub_bytes", prev], prev]
                                    ]
                                ]
                            ],
                            [
                                store,
                                i32,
                                rk,
                                ['*', i, 4],
                                [trunc, i32, ['xor', [zext, i64, [load, i32, rk, ['*', ['-', i, 8], 4]]], tw]]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_aes_xtime",
            [[x, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[hi, i64, ['and', [shr, x, 7], 1]], [m, i64, ['-', 0, hi]]],
                [ret, ['and', ['xor', [shl, x, 1], ['and', m, 27]], 255]]
            ]
        ],
        [
            routine,
            "rt_w1d_aes_enc_sw",
            [[rk, ptr], [nr, i64], [inp, i64], [outp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[st, ptr, [alloca, 32]], [ip, ptr, ['i64->ptr', inp]], [op, ptr, ['i64->ptr', outp]], [i, i64, 0]],
                [
                    while,
                    ['<', i, 16],
                    [
                        store,
                        i8,
                        st,
                        i,
                        [trunc, i8, ['xor', [zext, i64, [load, i8, ip, i]], [zext, i64, [load, i8, rk, i]]]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'let',
                    [[r, i64, 1]],
                    [
                        while,
                        ['<=', r, nr],
                        [
                            'let',
                            [[ro, i64, ['*', r, 16]]],
                            [store, i64, st, 0, [call, "rt_w1d_aes_sub_bytes", [load, i64, st, 0]]],
                            [store, i64, st, 8, [call, "rt_w1d_aes_sub_bytes", [load, i64, st, 8]]],
                            [store, i8, st, 16, [load, i8, st, 0]],
                            [store, i8, st, 17, [load, i8, st, 5]],
                            [store, i8, st, 18, [load, i8, st, 10]],
                            [store, i8, st, 19, [load, i8, st, 15]],
                            [store, i8, st, 20, [load, i8, st, 4]],
                            [store, i8, st, 21, [load, i8, st, 9]],
                            [store, i8, st, 22, [load, i8, st, 14]],
                            [store, i8, st, 23, [load, i8, st, 3]],
                            [store, i8, st, 24, [load, i8, st, 8]],
                            [store, i8, st, 25, [load, i8, st, 13]],
                            [store, i8, st, 26, [load, i8, st, 2]],
                            [store, i8, st, 27, [load, i8, st, 7]],
                            [store, i8, st, 28, [load, i8, st, 12]],
                            [store, i8, st, 29, [load, i8, st, 1]],
                            [store, i8, st, 30, [load, i8, st, 6]],
                            [store, i8, st, 31, [load, i8, st, 11]],
                            [
                                'if',
                                ['<', r, nr],
                                [
                                    'let',
                                    [[c, i64, 0]],
                                    [
                                        while,
                                        ['<', c, 16],
                                        [
                                            'let*',
                                            [
                                                [a0, i64, [zext, i64, [load, i8, st, ['+', 16, c]]]],
                                                [a1, i64, [zext, i64, [load, i8, st, ['+', 17, c]]]],
                                                [a2, i64, [zext, i64, [load, i8, st, ['+', 18, c]]]],
                                                [a3, i64, [zext, i64, [load, i8, st, ['+', 19, c]]]],
                                                [t0, i64, ['xor', ['xor', a0, a1], ['xor', a2, a3]]],
                                                [x0, i64, [call, "rt_w1d_aes_xtime", ['xor', a0, a1]]],
                                                [x1, i64, [call, "rt_w1d_aes_xtime", ['xor', a1, a2]]],
                                                [x2, i64, [call, "rt_w1d_aes_xtime", ['xor', a2, a3]]],
                                                [x3, i64, [call, "rt_w1d_aes_xtime", ['xor', a3, a0]]]
                                            ],
                                            [
                                                store,
                                                i8,
                                                st,
                                                c,
                                                [trunc, i8, ['xor', ['xor', a0, ['xor', t0, x0]], [zext, i64, [load, i8, rk, ['+', ro, c]]]]]
                                            ],
                                            [
                                                store,
                                                i8,
                                                st,
                                                ['+', c, 1],
                                                [
                                                    trunc,
                                                    i8,
                                                    ['xor', ['xor', a1, ['xor', t0, x1]], [zext, i64, [load, i8, rk, ['+', ro, ['+', c, 1]]]]]
                                                ]
                                            ],
                                            [
                                                store,
                                                i8,
                                                st,
                                                ['+', c, 2],
                                                [
                                                    trunc,
                                                    i8,
                                                    ['xor', ['xor', a2, ['xor', t0, x2]], [zext, i64, [load, i8, rk, ['+', ro, ['+', c, 2]]]]]
                                                ]
                                            ],
                                            [
                                                store,
                                                i8,
                                                st,
                                                ['+', c, 3],
                                                [
                                                    trunc,
                                                    i8,
                                                    ['xor', ['xor', a3, ['xor', t0, x3]], [zext, i64, [load, i8, rk, ['+', ro, ['+', c, 3]]]]]
                                                ]
                                            ]
                                        ],
                                        ['set!', c, ['+', c, 4]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[k, i64, 0]],
                                    [
                                        while,
                                        ['<', k, 16],
                                        [
                                            store,
                                            i8,
                                            op,
                                            k,
                                            [
                                                trunc,
                                                i8,
                                                ['xor', [zext, i64, [load, i8, st, ['+', 16, k]]], [zext, i64, [load, i8, rk, ['+', ro, k]]]]
                                            ]
                                        ],
                                        ['set!', k, ['+', k, 1]]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', r, ['+', r, 1]]
                    ]
                ],
                ['call-void', "rt_w1d_aead_zero_buf", st, 32]
            ]
        ]
    ].

%% Portable GHASH helpers and buffer wipe (`rt_w1d_ghash_mul_sw`, `rt_w1d_ghash_update_sw`, `rt_w1d_gcm_tag_sw`, `rt_w1d_aead_zero_buf`).
% local
xa_air_rt_w1d_aead_ghash_sw() ->
    [
        [
            routine,
            "rt_w1d_ghash_mul_sw",
            [[x, ptr], [h, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [xh, i64, [load, i64, x, 0]],
                    [xl, i64, [load, i64, x, 8]],
                    [vh, i64, [load, i64, h, 0]],
                    [vl, i64, [load, i64, h, 8]],
                    [zh, i64, 0],
                    [zl, i64, 0],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, 128],
                    [
                        'let*',
                        [
                            [
                                bit,
                                i64,
                                ['if', ['<', i, 64], ['and', [shr, xh, ['-', 63, i]], 1], ['and', [shr, xl, ['-', 127, i]], 1]]
                            ],
                            [mask, i64, ['-', 0, bit]]
                        ],
                        ['set!', zh, ['xor', zh, ['and', vh, mask]]],
                        ['set!', zl, ['xor', zl, ['and', vl, mask]]],
                        [
                            'let*',
                            [[lsb, i64, ['and', vl, 1]], [rm, i64, ['-', 0, lsb]]],
                            ['set!', vl, ['or', [shr, vl, 1], [shl, vh, 63]]],
                            ['set!', vh, ['xor', [shr, vh, 1], ['and', rm, -2233785415175766016]]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [store, i64, x, 0, zh],
                [store, i64, x, 8, zl]
            ]
        ],
        [
            routine,
            "rt_w1d_ghash_update_sw",
            [[x, ptr], [h, ptr], [bp, i64], [blen, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[pos, i64, 0], [tmp, ptr, [alloca, 16]]],
                [
                    while,
                    ['<=', ['+', pos, 16], blen],
                    [
                        'let*',
                        [
                            [p, ptr, ['i64->ptr', ['+', bp, pos]]],
                            [bh, i64, [bswap64, [load, i64, p, 0]]],
                            [bl, i64, [bswap64, [load, i64, p, 8]]]
                        ],
                        [store, i64, x, 0, ['xor', [load, i64, x, 0], bh]],
                        [store, i64, x, 8, ['xor', [load, i64, x, 8], bl]],
                        ['call-void', "rt_w1d_ghash_mul_sw", x, h]
                    ],
                    ['set!', pos, ['+', pos, 16]]
                ],
                [
                    'if',
                    ['<', pos, blen],
                    [
                        'let',
                        [['rem', i64, ['-', blen, pos]]],
                        [store, i64, tmp, 0, 0],
                        [store, i64, tmp, 8, 0],
                        [memcpy, tmp, ['i64->ptr', ['+', bp, pos]], 'rem'],
                        [store, i64, x, 0, ['xor', [load, i64, x, 0], [bswap64, [load, i64, tmp, 0]]]],
                        [store, i64, x, 8, ['xor', [load, i64, x, 8], [bswap64, [load, i64, tmp, 8]]]],
                        ['call-void', "rt_w1d_ghash_mul_sw", x, h]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_gcm_tag_sw",
            [[x, ptr], [h, ptr], [ej0, ptr], [alen, i64], [ilen, i64], [tp, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [store, i64, x, 0, ['xor', [load, i64, x, 0], [shl, alen, 3]]],
            [store, i64, x, 8, ['xor', [load, i64, x, 8], [shl, ilen, 3]]],
            ['call-void', "rt_w1d_ghash_mul_sw", x, h],
            [store, i64, tp, 0, ['xor', [bswap64, [load, i64, x, 0]], [load, i64, ej0, 0]]],
            [store, i64, tp, 8, ['xor', [bswap64, [load, i64, x, 8]], [load, i64, ej0, 8]]]
        ],
        [
            routine,
            "rt_w1d_aead_zero_buf",
            [[p, ptr], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[base, i64, ['ptr->i64', p]], [i, i64, 0]],
                [
                    while,
                    ['<', i, n],
                    ['store-rel', i64, ['i64->ptr', ['+', base, i]], 0, 0],
                    ['set!', i, ['+', i, 8]]
                ]
            ],
            [fence]
        ]
    ].

%% Portable AES-128/256-GCM fallback (`rt_w1d_aes_gcm_sw`), supporting 12-byte and SP 800-38D §7.1 arbitrary-length IVs.
% local
xa_air_rt_w1d_aead_gcm_sw() ->
    [
        [
            routine,
            "rt_w1d_aes_gcm_sw",
            [[ctx, ptr], [nr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [kp, i64, [load, i64, ctx, 0]],
                    [np, i64, [load, i64, ctx, 8]],
                    [ap, i64, [load, i64, ctx, 16]],
                    [alen, i64, [load, i64, ctx, 24]],
                    [inp, i64, [load, i64, ctx, 32]],
                    [ilen, i64, [load, i64, ctx, 40]],
                    [outp, i64, [load, i64, ctx, 48]],
                    [tagp, i64, [load, i64, ctx, 56]],
                    [isdec, i64, [load, i64, ctx, 64]],
                    [nlen, i64, [load, i64, ctx, 80]],
                    [rk, ptr, [alloca, 240]],
                    [hraw, ptr, [alloca, 16]],
                    [h, ptr, [alloca, 16]],
                    [x, ptr, [alloca, 16]],
                    [j0, ptr, [alloca, 16]],
                    [ej0, ptr, [alloca, 16]],
                    [ks, ptr, [alloca, 16]]
                ],
                [
                    'if',
                    ['==', nr, 14],
                    ['call-void', "rt_w1d_aes256_expand_sw", kp, rk],
                    ['call-void', "rt_w1d_aes128_expand_sw", kp, rk]
                ],
                [store, i64, hraw, 0, 0],
                [store, i64, hraw, 8, 0],
                ['call-void', "rt_w1d_aes_enc_sw", rk, nr, ['ptr->i64', hraw], ['ptr->i64', hraw]],
                [store, i64, h, 0, [bswap64, [load, i64, hraw, 0]]],
                [store, i64, h, 8, [bswap64, [load, i64, hraw, 8]]],
                [
                    'if',
                    ['==', nlen, 12],
                    [progn, [memcpy, j0, ['i64->ptr', np], 12], [store, i32, j0, 12, [bswap32, [trunc, i32, 1]]]],
                    [
                        progn,
                        [store, i64, x, 0, 0],
                        [store, i64, x, 8, 0],
                        ['call-void', "rt_w1d_ghash_update_sw", x, h, np, nlen],
                        [store, i64, x, 8, ['xor', [load, i64, x, 8], [shl, nlen, 3]]],
                        ['call-void', "rt_w1d_ghash_mul_sw", x, h],
                        [store, i64, j0, 0, [bswap64, [load, i64, x, 0]]],
                        [store, i64, j0, 8, [bswap64, [load, i64, x, 8]]]
                    ]
                ],
                ['call-void', "rt_w1d_aes_enc_sw", rk, nr, ['ptr->i64', j0], ['ptr->i64', ej0]],
                [store, i64, x, 0, 0],
                [store, i64, x, 8, 0],
                ['call-void', "rt_w1d_ghash_update_sw", x, h, ap, alen],
                [
                    'let',
                    [[ok, i64, 1]],
                    [
                        'if',
                        ['!=', isdec, 0],
                        [
                            'let',
                            [[tag, ptr, [alloca, 16]]],
                            ['call-void', "rt_w1d_ghash_update_sw", x, h, inp, ilen],
                            ['call-void', "rt_w1d_gcm_tag_sw", x, h, ej0, alen, ilen, tag],
                            ['if', ['!=', [call, "rt_w1d_aead_tag_eq", ['ptr->i64', tag], tagp], 1], ['set!', ok, 0]],
                            ['call-void', "rt_w1d_aead_zero_buf", tag, 16]
                        ]
                    ],
                    [
                        'if',
                        ['==', ok, 1],
                        [
                            progn,
                            [
                                'let',
                                [
                                    [ctr, i64, ['and', ['+', [zext, i64, [bswap32, [load, i32, j0, 12]]], 1], 4294967295]],
                                    [pos, i64, 0]
                                ],
                                [
                                    while,
                                    ['<', pos, ilen],
                                    [store, i32, j0, 12, [bswap32, [trunc, i32, ctr]]],
                                    ['set!', ctr, ['and', ['+', ctr, 1], 4294967295]],
                                    ['call-void', "rt_w1d_aes_enc_sw", rk, nr, ['ptr->i64', j0], ['ptr->i64', ks]],
                                    [
                                        'let',
                                        [['rem', i64, ['-', ilen, pos]]],
                                        [
                                            'if',
                                            ['>=', 'rem', 16],
                                            [
                                                'let',
                                                [[ip, ptr, ['i64->ptr', ['+', inp, pos]]], [op, ptr, ['i64->ptr', ['+', outp, pos]]]],
                                                [store, i64, op, 0, ['xor', [load, i64, ip, 0], [load, i64, ks, 0]]],
                                                [store, i64, op, 8, ['xor', [load, i64, ip, 8], [load, i64, ks, 8]]],
                                                ['set!', pos, ['+', pos, 16]]
                                            ],
                                            [
                                                'let',
                                                [[k, i64, 0]],
                                                [
                                                    while,
                                                    ['<', k, 'rem'],
                                                    [
                                                        store,
                                                        i8,
                                                        ['i64->ptr', ['+', outp, ['+', pos, k]]],
                                                        0,
                                                        [
                                                            trunc,
                                                            i8,
                                                            [
                                                                'xor',
                                                                [zext, i64, [load, i8, ['i64->ptr', ['+', inp, ['+', pos, k]]], 0]],
                                                                [zext, i64, [load, i8, ks, k]]
                                                            ]
                                                        ]
                                                    ],
                                                    ['set!', k, ['+', k, 1]]
                                                ],
                                                ['set!', pos, ilen]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['==', isdec, 0],
                                [
                                    progn,
                                    ['call-void', "rt_w1d_ghash_update_sw", x, h, outp, ilen],
                                    ['call-void', "rt_w1d_gcm_tag_sw", x, h, ej0, alen, ilen, ['i64->ptr', tagp]]
                                ]
                            ]
                        ]
                    ],
                    ['call-void', "rt_w1d_aead_zero_buf", rk, 240],
                    ['call-void', "rt_w1d_aead_zero_buf", hraw, 16],
                    ['call-void', "rt_w1d_aead_zero_buf", h, 16],
                    ['call-void', "rt_w1d_aead_zero_buf", j0, 16],
                    ['call-void', "rt_w1d_aead_zero_buf", ej0, 16],
                    ['call-void', "rt_w1d_aead_zero_buf", ks, 16],
                    ['call-void', "rt_w1d_aead_zero_buf", x, 16],
                    [ret, ok]
                ]
            ]
        ]
    ].

%% Portable RFC 8439 ChaCha20 1-block and XOR stream routines (`rt_w1d_chacha20_block_sw`, `rt_w1d_chacha20_xor_sw`).
% local
xa_air_rt_w1d_aead_chacha_sw() ->
    [
        [
            routine,
            "rt_w1d_chacha20_block_sw",
            [[kp, i64], [np, i64], [ctr, i64], [out64, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [k, ptr, ['i64->ptr', kp]],
                    [n, ptr, ['i64->ptr', np]],
                    [s0, i64, 1634760805],
                    [s1, i64, 857760878],
                    [s2, i64, 2036477234],
                    [s3, i64, 1797285236],
                    [s4, i64, [zext, i64, [load, i32, k, 0]]],
                    [s5, i64, [zext, i64, [load, i32, k, 4]]],
                    [s6, i64, [zext, i64, [load, i32, k, 8]]],
                    [s7, i64, [zext, i64, [load, i32, k, 12]]],
                    [s8, i64, [zext, i64, [load, i32, k, 16]]],
                    [s9, i64, [zext, i64, [load, i32, k, 20]]],
                    [s10, i64, [zext, i64, [load, i32, k, 24]]],
                    [s11, i64, [zext, i64, [load, i32, k, 28]]],
                    [s12, i64, ctr],
                    [s13, i64, [zext, i64, [load, i32, n, 0]]],
                    [s14, i64, [zext, i64, [load, i32, n, 4]]],
                    [s15, i64, [zext, i64, [load, i32, n, 8]]],
                    [x0, i64, s0],
                    [x1, i64, s1],
                    [x2, i64, s2],
                    [x3, i64, s3],
                    [x4, i64, s4],
                    [x5, i64, s5],
                    [x6, i64, s6],
                    [x7, i64, s7],
                    [x8, i64, s8],
                    [x9, i64, s9],
                    [x10, i64, s10],
                    [x11, i64, s11],
                    [x12, i64, s12],
                    [x13, i64, s13],
                    [x14, i64, s14],
                    [x15, i64, s15],
                    [r, i64, 0]
                ],
                [
                    while,
                    ['<', r, 10],
                    ['set!', x0, ['+', x0, x4]],
                    ['set!', x12, [rotr32, ['xor', x12, x0], 16]],
                    ['set!', x8, ['+', x8, x12]],
                    ['set!', x4, [rotr32, ['xor', x4, x8], 20]],
                    ['set!', x0, ['+', x0, x4]],
                    ['set!', x12, [rotr32, ['xor', x12, x0], 24]],
                    ['set!', x8, ['+', x8, x12]],
                    ['set!', x4, [rotr32, ['xor', x4, x8], 25]],
                    ['set!', x1, ['+', x1, x5]],
                    ['set!', x13, [rotr32, ['xor', x13, x1], 16]],
                    ['set!', x9, ['+', x9, x13]],
                    ['set!', x5, [rotr32, ['xor', x5, x9], 20]],
                    ['set!', x1, ['+', x1, x5]],
                    ['set!', x13, [rotr32, ['xor', x13, x1], 24]],
                    ['set!', x9, ['+', x9, x13]],
                    ['set!', x5, [rotr32, ['xor', x5, x9], 25]],
                    ['set!', x2, ['+', x2, x6]],
                    ['set!', x14, [rotr32, ['xor', x14, x2], 16]],
                    ['set!', x10, ['+', x10, x14]],
                    ['set!', x6, [rotr32, ['xor', x6, x10], 20]],
                    ['set!', x2, ['+', x2, x6]],
                    ['set!', x14, [rotr32, ['xor', x14, x2], 24]],
                    ['set!', x10, ['+', x10, x14]],
                    ['set!', x6, [rotr32, ['xor', x6, x10], 25]],
                    ['set!', x3, ['+', x3, x7]],
                    ['set!', x15, [rotr32, ['xor', x15, x3], 16]],
                    ['set!', x11, ['+', x11, x15]],
                    ['set!', x7, [rotr32, ['xor', x7, x11], 20]],
                    ['set!', x3, ['+', x3, x7]],
                    ['set!', x15, [rotr32, ['xor', x15, x3], 24]],
                    ['set!', x11, ['+', x11, x15]],
                    ['set!', x7, [rotr32, ['xor', x7, x11], 25]],
                    ['set!', x0, ['+', x0, x5]],
                    ['set!', x15, [rotr32, ['xor', x15, x0], 16]],
                    ['set!', x10, ['+', x10, x15]],
                    ['set!', x5, [rotr32, ['xor', x5, x10], 20]],
                    ['set!', x0, ['+', x0, x5]],
                    ['set!', x15, [rotr32, ['xor', x15, x0], 24]],
                    ['set!', x10, ['+', x10, x15]],
                    ['set!', x5, [rotr32, ['xor', x5, x10], 25]],
                    ['set!', x1, ['+', x1, x6]],
                    ['set!', x12, [rotr32, ['xor', x12, x1], 16]],
                    ['set!', x11, ['+', x11, x12]],
                    ['set!', x6, [rotr32, ['xor', x6, x11], 20]],
                    ['set!', x1, ['+', x1, x6]],
                    ['set!', x12, [rotr32, ['xor', x12, x1], 24]],
                    ['set!', x11, ['+', x11, x12]],
                    ['set!', x6, [rotr32, ['xor', x6, x11], 25]],
                    ['set!', x2, ['+', x2, x7]],
                    ['set!', x13, [rotr32, ['xor', x13, x2], 16]],
                    ['set!', x8, ['+', x8, x13]],
                    ['set!', x7, [rotr32, ['xor', x7, x8], 20]],
                    ['set!', x2, ['+', x2, x7]],
                    ['set!', x13, [rotr32, ['xor', x13, x2], 24]],
                    ['set!', x8, ['+', x8, x13]],
                    ['set!', x7, [rotr32, ['xor', x7, x8], 25]],
                    ['set!', x3, ['+', x3, x4]],
                    ['set!', x14, [rotr32, ['xor', x14, x3], 16]],
                    ['set!', x9, ['+', x9, x14]],
                    ['set!', x4, [rotr32, ['xor', x4, x9], 20]],
                    ['set!', x3, ['+', x3, x4]],
                    ['set!', x14, [rotr32, ['xor', x14, x3], 24]],
                    ['set!', x9, ['+', x9, x14]],
                    ['set!', x4, [rotr32, ['xor', x4, x9], 25]],
                    ['set!', r, ['+', r, 1]]
                ],
                [store, i32, out64, 0, [trunc, i32, ['+', x0, s0]]],
                [store, i32, out64, 4, [trunc, i32, ['+', x1, s1]]],
                [store, i32, out64, 8, [trunc, i32, ['+', x2, s2]]],
                [store, i32, out64, 12, [trunc, i32, ['+', x3, s3]]],
                [store, i32, out64, 16, [trunc, i32, ['+', x4, s4]]],
                [store, i32, out64, 20, [trunc, i32, ['+', x5, s5]]],
                [store, i32, out64, 24, [trunc, i32, ['+', x6, s6]]],
                [store, i32, out64, 28, [trunc, i32, ['+', x7, s7]]],
                [store, i32, out64, 32, [trunc, i32, ['+', x8, s8]]],
                [store, i32, out64, 36, [trunc, i32, ['+', x9, s9]]],
                [store, i32, out64, 40, [trunc, i32, ['+', x10, s10]]],
                [store, i32, out64, 44, [trunc, i32, ['+', x11, s11]]],
                [store, i32, out64, 48, [trunc, i32, ['+', x12, s12]]],
                [store, i32, out64, 52, [trunc, i32, ['+', x13, s13]]],
                [store, i32, out64, 56, [trunc, i32, ['+', x14, s14]]],
                [store, i32, out64, 60, [trunc, i32, ['+', x15, s15]]]
            ]
        ],
        [
            routine,
            "rt_w1d_chacha20_xor_sw",
            [[kp, i64], [np, i64], [ctr, i64], [inp, i64], [ilen, i64], [outp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[ks, ptr, [alloca, 64]], [pos, i64, 0]],
                [
                    while,
                    ['<', pos, ilen],
                    ['call-void', "rt_w1d_chacha20_block_sw", kp, np, ctr, ks],
                    ['set!', ctr, ['and', ['+', ctr, 1], 4294967295]],
                    [
                        'let',
                        [['rem', i64, ['-', ilen, pos]]],
                        [
                            'if',
                            ['>=', 'rem', 64],
                            [
                                'let',
                                [[j, i64, 0]],
                                [
                                    while,
                                    ['<', j, 64],
                                    [
                                        store,
                                        i64,
                                        ['i64->ptr', ['+', outp, ['+', pos, j]]],
                                        0,
                                        ['xor', [load, i64, ['i64->ptr', ['+', inp, ['+', pos, j]]], 0], [load, i64, ks, j]]
                                    ],
                                    ['set!', j, ['+', j, 8]]
                                ],
                                ['set!', pos, ['+', pos, 64]]
                            ],
                            [
                                'let',
                                [[k, i64, 0]],
                                [
                                    while,
                                    ['<', k, 'rem'],
                                    [
                                        store,
                                        i8,
                                        ['i64->ptr', ['+', outp, ['+', pos, k]]],
                                        0,
                                        [
                                            trunc,
                                            i8,
                                            [
                                                'xor',
                                                [zext, i64, [load, i8, ['i64->ptr', ['+', inp, ['+', pos, k]]], 0]],
                                                [zext, i8, [load, i8, ks, k]]
                                            ]
                                        ]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                ['set!', pos, ilen]
                            ]
                        ]
                    ],
                    ['call-void', "rt_w1d_aead_zero_buf", ks, 64]
                ]
            ]
        ]
    ].

%% Fast constant-time 5x26-bit Poly1305 (Donna layout) for RFC 8439 AEAD MAC.
% local
xa_air_rt_w1d_aead_poly1305() ->
    [
        [
            routine,
            "rt_w1d_poly1305_blk",
            [[st, ptr], [bp, i64], [hibit, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', bp]],
                    [t0, i64, [zext, i64, [load, i32, p, 0]]],
                    [t1, i64, [zext, i64, [load, i32, p, 4]]],
                    [t2, i64, [zext, i64, [load, i32, p, 8]]],
                    [t3, i64, [zext, i64, [load, i32, p, 12]]],
                    [h0, i64, ['+', [load, i64, st, 0], ['and', t0, 67108863]]],
                    [h1, i64, ['+', [load, i64, st, 8], ['and', ['or', [shr, t0, 26], [shl, t1, 6]], 67108863]]],
                    [h2, i64, ['+', [load, i64, st, 16], ['and', ['or', [shr, t1, 20], [shl, t2, 12]], 67108863]]],
                    [h3, i64, ['+', [load, i64, st, 24], ['and', ['or', [shr, t2, 14], [shl, t3, 18]], 67108863]]],
                    [h4, i64, ['+', [load, i64, st, 32], ['or', [shr, t3, 8], hibit]]],
                    [r0, i64, [load, i64, st, 40]],
                    [r1, i64, [load, i64, st, 48]],
                    [r2, i64, [load, i64, st, 56]],
                    [r3, i64, [load, i64, st, 64]],
                    [r4, i64, [load, i64, st, 72]],
                    [s1, i64, [load, i64, st, 80]],
                    [s2, i64, [load, i64, st, 88]],
                    [s3, i64, [load, i64, st, 96]],
                    [s4, i64, [load, i64, st, 104]],
                    [
                        d0,
                        i64,
                        [
                            '+',
                            ['+', ['*', h0, r0], ['*', h1, s4]],
                            ['+', ['+', ['*', h2, s3], ['*', h3, s2]], ['*', h4, s1]]
                        ]
                    ],
                    [
                        d1,
                        i64,
                        [
                            '+',
                            ['+', ['*', h0, r1], ['*', h1, r0]],
                            ['+', ['+', ['*', h2, s4], ['*', h3, s3]], ['*', h4, s2]]
                        ]
                    ],
                    [
                        d2,
                        i64,
                        [
                            '+',
                            ['+', ['*', h0, r2], ['*', h1, r1]],
                            ['+', ['+', ['*', h2, r0], ['*', h3, s4]], ['*', h4, s3]]
                        ]
                    ],
                    [
                        d3,
                        i64,
                        [
                            '+',
                            ['+', ['*', h0, r3], ['*', h1, r2]],
                            ['+', ['+', ['*', h2, r1], ['*', h3, r0]], ['*', h4, s4]]
                        ]
                    ],
                    [
                        d4,
                        i64,
                        [
                            '+',
                            ['+', ['*', h0, r4], ['*', h1, r3]],
                            ['+', ['+', ['*', h2, r2], ['*', h3, r1]], ['*', h4, r0]]
                        ]
                    ],
                    [c, i64, [shr, d0, 26]]
                ],
                ['set!', h0, ['and', d0, 67108863]],
                ['set!', d1, ['+', d1, c]],
                ['set!', c, [shr, d1, 26]],
                ['set!', h1, ['and', d1, 67108863]],
                ['set!', d2, ['+', d2, c]],
                ['set!', c, [shr, d2, 26]],
                ['set!', h2, ['and', d2, 67108863]],
                ['set!', d3, ['+', d3, c]],
                ['set!', c, [shr, d3, 26]],
                ['set!', h3, ['and', d3, 67108863]],
                ['set!', d4, ['+', d4, c]],
                ['set!', c, [shr, d4, 26]],
                ['set!', h4, ['and', d4, 67108863]],
                ['set!', h0, ['+', h0, ['*', c, 5]]],
                ['set!', c, [shr, h0, 26]],
                ['set!', h0, ['and', h0, 67108863]],
                ['set!', h1, ['+', h1, c]],
                [store, i64, st, 0, h0],
                [store, i64, st, 8, h1],
                [store, i64, st, 16, h2],
                [store, i64, st, 24, h3],
                [store, i64, st, 32, h4]
            ]
        ],
        [
            routine,
            "rt_w1d_poly1305_padded",
            [[st, ptr], [bp, i64], [blen, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[pos, i64, 0], [tmp, ptr, [alloca, 16]]],
                [
                    while,
                    ['<=', ['+', pos, 16], blen],
                    ['call-void', "rt_w1d_poly1305_blk", st, ['+', bp, pos], 16777216],
                    ['set!', pos, ['+', pos, 16]]
                ],
                [
                    'if',
                    ['<', pos, blen],
                    [
                        'let',
                        [['rem', i64, ['-', blen, pos]]],
                        [store, i64, tmp, 0, 0],
                        [store, i64, tmp, 8, 0],
                        [memcpy, tmp, ['i64->ptr', ['+', bp, pos]], 'rem'],
                        ['call-void', "rt_w1d_poly1305_blk", st, ['ptr->i64', tmp], 16777216]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_poly1305_aead",
            [[otk, ptr], [ap, i64], [alen, i64], [cp, i64], [clen, i64], [tagp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [st, ptr, [alloca, 128]],
                    [lb, ptr, [alloca, 16]],
                    [t0, i64, ['and', [zext, i64, [load, i32, otk, 0]], 268435455]],
                    [t1, i64, ['and', [zext, i64, [load, i32, otk, 4]], 268435452]],
                    [t2, i64, ['and', [zext, i64, [load, i32, otk, 8]], 268435452]],
                    [t3, i64, ['and', [zext, i64, [load, i32, otk, 12]], 268435452]],
                    [r0, i64, ['and', t0, 67108863]],
                    [r1, i64, ['and', ['or', [shr, t0, 26], [shl, t1, 6]], 67108863]],
                    [r2, i64, ['and', ['or', [shr, t1, 20], [shl, t2, 12]], 67108863]],
                    [r3, i64, ['and', ['or', [shr, t2, 14], [shl, t3, 18]], 67108863]],
                    [r4, i64, [shr, t3, 8]]
                ],
                [store, i64, st, 0, 0],
                [store, i64, st, 8, 0],
                [store, i64, st, 16, 0],
                [store, i64, st, 24, 0],
                [store, i64, st, 32, 0],
                [store, i64, st, 40, r0],
                [store, i64, st, 48, r1],
                [store, i64, st, 56, r2],
                [store, i64, st, 64, r3],
                [store, i64, st, 72, r4],
                [store, i64, st, 80, ['*', r1, 5]],
                [store, i64, st, 88, ['*', r2, 5]],
                [store, i64, st, 96, ['*', r3, 5]],
                [store, i64, st, 104, ['*', r4, 5]],
                ['call-void', "rt_w1d_poly1305_padded", st, ap, alen],
                ['call-void', "rt_w1d_poly1305_padded", st, cp, clen],
                [store, i64, lb, 0, alen],
                [store, i64, lb, 8, clen],
                ['call-void', "rt_w1d_poly1305_blk", st, ['ptr->i64', lb], 16777216],
                [
                    'let*',
                    [
                        [h0, i64, [load, i64, st, 0]],
                        [h1, i64, [load, i64, st, 8]],
                        [h2, i64, [load, i64, st, 16]],
                        [h3, i64, [load, i64, st, 24]],
                        [h4, i64, [load, i64, st, 32]],
                        [c, i64, [shr, h1, 26]]
                    ],
                    ['set!', h1, ['and', h1, 67108863]],
                    ['set!', h2, ['+', h2, c]],
                    ['set!', c, [shr, h2, 26]],
                    ['set!', h2, ['and', h2, 67108863]],
                    ['set!', h3, ['+', h3, c]],
                    ['set!', c, [shr, h3, 26]],
                    ['set!', h3, ['and', h3, 67108863]],
                    ['set!', h4, ['+', h4, c]],
                    ['set!', c, [shr, h4, 26]],
                    ['set!', h4, ['and', h4, 67108863]],
                    ['set!', h0, ['+', h0, ['*', c, 5]]],
                    ['set!', c, [shr, h0, 26]],
                    ['set!', h0, ['and', h0, 67108863]],
                    ['set!', h1, ['+', h1, c]],
                    [
                        'let*',
                        [
                            [g0, i64, ['+', h0, 5]],
                            [gc, i64, [shr, g0, 26]],
                            [g1, i64, ['+', h1, gc]],
                            [gc1, i64, [shr, g1, 26]],
                            [g2, i64, ['+', h2, gc1]],
                            [gc2, i64, [shr, g2, 26]],
                            [g3, i64, ['+', h3, gc2]],
                            [gc3, i64, [shr, g3, 26]],
                            [g4, i64, ['-', ['+', h4, gc3], 67108864]],
                            [mask, i64, ['-', [shr, g4, 63], 1]],
                            [nmask, i64, ['xor', mask, -1]]
                        ],
                        ['set!', h0, ['or', ['and', h0, nmask], ['and', g0, ['and', mask, 67108863]]]],
                        ['set!', h1, ['or', ['and', h1, nmask], ['and', g1, ['and', mask, 67108863]]]],
                        ['set!', h2, ['or', ['and', h2, nmask], ['and', g2, ['and', mask, 67108863]]]],
                        ['set!', h3, ['or', ['and', h3, nmask], ['and', g3, ['and', mask, 67108863]]]],
                        ['set!', h4, ['or', ['and', h4, nmask], ['and', g4, mask]]],
                        [
                            'let*',
                            [
                                [f0, i64, ['+', ['and', ['or', h0, [shl, h1, 26]], 4294967295], [zext, i64, [load, i32, otk, 16]]]],
                                [
                                    f1,
                                    i64,
                                    [
                                        '+',
                                        ['+', ['and', ['or', [shr, h1, 6], [shl, h2, 20]], 4294967295], [zext, i64, [load, i32, otk, 20]]],
                                        [shr, f0, 32]
                                    ]
                                ],
                                [
                                    f2,
                                    i64,
                                    [
                                        '+',
                                        ['+', ['and', ['or', [shr, h2, 12], [shl, h3, 14]], 4294967295], [zext, i64, [load, i32, otk, 24]]],
                                        [shr, f1, 32]
                                    ]
                                ],
                                [
                                    f3,
                                    i64,
                                    [
                                        '+',
                                        ['+', ['and', ['or', [shr, h3, 18], [shl, h4, 8]], 4294967295], [zext, i64, [load, i32, otk, 28]]],
                                        [shr, f2, 32]
                                    ]
                                ],
                                [tp, ptr, ['i64->ptr', tagp]]
                            ],
                            [store, i32, tp, 0, [trunc, i32, f0]],
                            [store, i32, tp, 4, [trunc, i32, f1]],
                            [store, i32, tp, 8, [trunc, i32, f2]],
                            [store, i32, tp, 12, [trunc, i32, f3]]
                        ]
                    ],
                    ['call-void', "rt_w1d_aead_zero_buf", st, 128],
                    ['call-void', "rt_w1d_aead_zero_buf", lb, 16]
                ]
            ]
        ]
    ].

%% Lazy HW capability fetch, CT tag compare, GCM dispatch, and AES-128 ECB builtin entrypoint.
% local
xa_air_rt_w1d_aead_aes_dispatch() ->
    [
        [
            routine,
            "rt_w1d_aead_hw_flags",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[p, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_aead_hw_flags"]]]], [f, i64, [load, i64, p, 0]]],
                ['if', ['!=', f, 0], [ret, f]],
                ['let', [[v, i64, [call, "rt_aead_hw_probe", 0]]], [store, i64, p, 0, v], [ret, v]]
            ]
        ],
        [
            routine,
            "rt_w1d_aead_tag_eq",
            [[a, i64], [b, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [pa, ptr, ['i64->ptr', a]],
                    [pb, ptr, ['i64->ptr', b]],
                    [
                        d,
                        i64,
                        [
                            'or',
                            ['xor', [load, i64, pa, 0], [load, i64, pb, 0]],
                            ['xor', [load, i64, pa, 8], [load, i64, pb, 8]]
                        ]
                    ]
                ],
                [ret, ['if', ['==', d, 0], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_w1d_aes_gcm_dispatch",
            [[ctx, ptr], [nr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [store, i64, ctx, 72, [call, "rt_w1d_aead_hw_flags"]],
            [
                'if',
                ['!=', ['and', [load, i64, ctx, 72], 2], 0],
                [
                    'if',
                    ['==', nr, 14],
                    [ret, [call, "rt_aead_aes256_gcm_hw", ['ptr->i64', ctx]]],
                    [ret, [call, "rt_aead_aes128_gcm_hw", ['ptr->i64', ctx]]]
                ]
            ],
            [ret, [call, "rt_w1d_aes_gcm_sw", ctx, nr]]
        ],
        [
            routine,
            "rt_b_bytes_aes128_ecb_block",
            [[key, val], [blk, val]],
            '->',
            [val],
            [
                'let',
                [[wk, i64, ['val->i64', key]], [wb, i64, ['val->i64', blk]]],
                [
                    'if',
                    ['or', ['!=', ['and', wk, 7], 2], ['!=', ['and', wb, 7], 2]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', wk, 2]], 8], 16],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_key"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', wb, 2]], 8], 16],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_blk"]], [ret, [nil]]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 1]],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_str_alloc", 16]],
                        [kp, i64, ['+', ['-', ['val->i64', key], 2], 16]],
                        [bp, i64, ['+', ['-', ['val->i64', blk], 2], 16]],
                        [op, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                        [fl, i64, [call, "rt_w1d_aead_hw_flags"]]
                    ],
                    [
                        'if',
                        ['!=', ['and', fl, 2], 0],
                        [
                            'let',
                            [[ctx, ptr, [alloca, 40]]],
                            [store, i64, ctx, 0, kp],
                            [store, i64, ctx, 8, bp],
                            [store, i64, ctx, 16, op],
                            [store, i64, ctx, 24, 0],
                            [store, i64, ctx, 32, 0],
                            ['let', [[rc, i64, [call, "rt_aead_aes128_ecb_hw", ['ptr->i64', ctx]]]], ['set!', rc, rc]]
                        ],
                        [
                            'let',
                            [[rk, ptr, [alloca, 176]]],
                            ['call-void', "rt_w1d_aes128_expand_sw", kp, rk],
                            ['call-void', "rt_w1d_aes_enc_sw", rk, 10, bp, op],
                            ['call-void', "rt_w1d_aead_zero_buf", rk, 176]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% AES-128/256-GCM seal/open shared helpers and strict-12-byte plus SP 800-38D §7.1 arbitrary-IV entrypoints.
% local
xa_air_rt_w1d_aead_aes_builtins() ->
    [
        [
            routine,
            "rt_w1d_aes_gcm_seal_k",
            [[key, val], [nonce, val], [aad, val], [pt, val], [klen, i64], [anyiv, i64]],
            '->',
            [val],
            [
                'let',
                [
                    [wk, i64, ['val->i64', key]],
                    [wn, i64, ['val->i64', nonce]],
                    [wa, i64, ['val->i64', aad]],
                    [wp, i64, ['val->i64', pt]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wk, 7], 2],
                        ['or', ['!=', ['and', wn, 7], 2], ['or', ['!=', ['and', wa, 7], 2], ['!=', ['and', wp, 7], 2]]]
                    ],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', wk, 2]], 8], klen],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_key"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[nlen, i64, [load, i64, ['i64->ptr', ['-', wn, 2]], 8]]],
                    [
                        'if',
                        ['==', anyiv, 0],
                        [
                            'if',
                            ['!=', nlen, 12],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_nonce"]], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['or', ['<', nlen, 1], ['>', nlen, 268435456]],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_nonce"]], [ret, [nil]]]
                        ]
                    ],
                    [
                        'let',
                        [
                            [alen, i64, [load, i64, ['i64->ptr', ['-', wa, 2]], 8]],
                            [plen, i64, [load, i64, ['i64->ptr', ['-', wp, 2]], 8]]
                        ],
                        [
                            'if',
                            ['>', plen, 68719476704],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_too_long"]], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', nlen, ['+', alen, plen]], 4]]]
                        ],
                        [
                            'let*',
                            [
                                [out, val, [call, "rt_str_alloc", ['+', plen, 16]]],
                                [op, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                                [ctx, ptr, [alloca, 112]]
                            ],
                            [store, i64, ctx, 0, ['+', ['-', ['val->i64', key], 2], 16]],
                            [store, i64, ctx, 8, ['+', ['-', ['val->i64', nonce], 2], 16]],
                            [store, i64, ctx, 16, ['+', ['-', ['val->i64', aad], 2], 16]],
                            [store, i64, ctx, 24, alen],
                            [store, i64, ctx, 32, ['+', ['-', ['val->i64', pt], 2], 16]],
                            [store, i64, ctx, 40, plen],
                            [store, i64, ctx, 48, op],
                            [store, i64, ctx, 56, ['+', op, plen]],
                            [store, i64, ctx, 64, 0],
                            [store, i64, ctx, 80, nlen],
                            [store, i64, ctx, 88, 0],
                            [store, i64, ctx, 96, 0],
                            [store, i64, ctx, 104, 0],
                            [
                                'if',
                                ['==', [call, "rt_w1d_aes_gcm_dispatch", ctx, ['if', ['==', klen, 32], 14, 10]], 1],
                                [ret, out],
                                [ret, [nil]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_aes_gcm_open_k",
            [[key, val], [nonce, val], [aad, val], [ct, val], [klen, i64], [anyiv, i64]],
            '->',
            [val],
            [
                'let',
                [
                    [wk, i64, ['val->i64', key]],
                    [wn, i64, ['val->i64', nonce]],
                    [wa, i64, ['val->i64', aad]],
                    [wc, i64, ['val->i64', ct]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wk, 7], 2],
                        ['or', ['!=', ['and', wn, 7], 2], ['or', ['!=', ['and', wa, 7], 2], ['!=', ['and', wc, 7], 2]]]
                    ],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', wk, 2]], 8], klen],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_key"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[nlen, i64, [load, i64, ['i64->ptr', ['-', wn, 2]], 8]]],
                    [
                        'if',
                        ['==', anyiv, 0],
                        [
                            'if',
                            ['!=', nlen, 12],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_nonce"]], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['or', ['<', nlen, 1], ['>', nlen, 268435456]],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_nonce"]], [ret, [nil]]]
                        ]
                    ],
                    [
                        'let',
                        [
                            [alen, i64, [load, i64, ['i64->ptr', ['-', wa, 2]], 8]],
                            [clen0, i64, [load, i64, ['i64->ptr', ['-', wc, 2]], 8]]
                        ],
                        ['if', ['<', clen0, 16], [ret, [nil]]],
                        ['if', ['>', clen0, 68719476720], [ret, [nil]]],
                        [
                            'let',
                            [[clen, i64, ['-', clen0, 16]]],
                            [
                                'if',
                                ['==', ['tc-load', sandbox], 2],
                                ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', nlen, ['+', alen, clen]], 4]]]
                            ],
                            [
                                'let*',
                                [
                                    [out, val, [call, "rt_str_alloc", clen]],
                                    [cp, i64, ['+', ['-', ['val->i64', ct], 2], 16]],
                                    [ctx, ptr, [alloca, 112]]
                                ],
                                [store, i64, ctx, 0, ['+', ['-', ['val->i64', key], 2], 16]],
                                [store, i64, ctx, 8, ['+', ['-', ['val->i64', nonce], 2], 16]],
                                [store, i64, ctx, 16, ['+', ['-', ['val->i64', aad], 2], 16]],
                                [store, i64, ctx, 24, alen],
                                [store, i64, ctx, 32, cp],
                                [store, i64, ctx, 40, clen],
                                [store, i64, ctx, 48, ['+', ['-', ['val->i64', out], 2], 16]],
                                [store, i64, ctx, 56, ['+', cp, clen]],
                                [store, i64, ctx, 64, 1],
                                [store, i64, ctx, 80, nlen],
                                [store, i64, ctx, 88, 0],
                                [store, i64, ctx, 96, 0],
                                [store, i64, ctx, 104, 0],
                                [
                                    'if',
                                    ['==', [call, "rt_w1d_aes_gcm_dispatch", ctx, ['if', ['==', klen, 32], 14, 10]], 1],
                                    [ret, out],
                                    [ret, [nil]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_aes128_gcm_seal",
            [[key, val], [nonce, val], [aad, val], [pt, val]],
            '->',
            [val],
            [tailcall, "rt_w1d_aes_gcm_seal_k", key, nonce, aad, pt, 16, 0]
        ],
        [
            routine,
            "rt_b_bytes_aes128_gcm_open",
            [[key, val], [nonce, val], [aad, val], [ct, val]],
            '->',
            [val],
            [tailcall, "rt_w1d_aes_gcm_open_k", key, nonce, aad, ct, 16, 0]
        ],
        [
            routine,
            "rt_b_bytes_aes256_gcm_seal",
            [[key, val], [nonce, val], [aad, val], [pt, val]],
            '->',
            [val],
            [tailcall, "rt_w1d_aes_gcm_seal_k", key, nonce, aad, pt, 32, 0]
        ],
        [
            routine,
            "rt_b_bytes_aes256_gcm_open",
            [[key, val], [nonce, val], [aad, val], [ct, val]],
            '->',
            [val],
            [tailcall, "rt_w1d_aes_gcm_open_k", key, nonce, aad, ct, 32, 0]
        ],
        [
            routine,
            "rt_b_bytes_aes128_gcm_seal_iv",
            [[key, val], [nonce, val], [aad, val], [pt, val]],
            '->',
            [val],
            [tailcall, "rt_w1d_aes_gcm_seal_k", key, nonce, aad, pt, 16, 1]
        ],
        [
            routine,
            "rt_b_bytes_aes128_gcm_open_iv",
            [[key, val], [nonce, val], [aad, val], [ct, val]],
            '->',
            [val],
            [tailcall, "rt_w1d_aes_gcm_open_k", key, nonce, aad, ct, 16, 1]
        ],
        [
            routine,
            "rt_b_bytes_aes256_gcm_seal_iv",
            [[key, val], [nonce, val], [aad, val], [pt, val]],
            '->',
            [val],
            [tailcall, "rt_w1d_aes_gcm_seal_k", key, nonce, aad, pt, 32, 1]
        ],
        [
            routine,
            "rt_b_bytes_aes256_gcm_open_iv",
            [[key, val], [nonce, val], [aad, val], [ct, val]],
            '->',
            [val],
            [tailcall, "rt_w1d_aes_gcm_open_k", key, nonce, aad, ct, 32, 1]
        ]
    ].

%% ChaCha20-Poly1305 hardware-leaf adapter and seal/open builtin entrypoints.
% local
xa_air_rt_w1d_aead_cc_builtins() ->
    [
        [
            routine,
            "rt_w1d_cc_aead_hw",
            [[ctx, ptr], [inp, i64], [ilen, i64], [outp, i64], [isdec, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [store, i64, ctx, 32, inp],
            [store, i64, ctx, 40, ilen],
            [store, i64, ctx, 48, outp],
            [store, i64, ctx, 56, ['if', ['==', isdec, 0], ['+', outp, ilen], ['+', inp, ilen]]],
            [store, i64, ctx, 64, isdec],
            [store, i64, ctx, 72, 0],
            [
                'let',
                [[fl, i64, [call, "rt_w1d_aead_hw_flags"]], [rc, i64, -1]],
                [store, i64, ctx, 80, fl],
                [
                    'if',
                    ['and', ['!=', ['and', fl, 16], 0], ['>', ilen, 512]],
                    ['set!', rc, [call, "rt_aead_chacha20_avx512", ['ptr->i64', ctx]]]
                ],
                ['if', ['<', rc, 0], ['set!', rc, [call, "rt_aead_chacha20_avx2", ['ptr->i64', ctx]]]],
                [ret, rc]
            ]
        ],
        [
            routine,
            "rt_w1d_cc_ctx_init",
            [[ctx, ptr], [kp, i64], [np, i64], [ap, i64], [alen, i64]],
            '->',
            nil,
            [attrs, noguard],
            [store, i64, ctx, 0, kp],
            [store, i64, ctx, 8, np],
            [store, i64, ctx, 16, ap],
            [store, i64, ctx, 24, alen]
        ],
        [
            routine,
            "rt_b_bytes_chacha20_poly1305_seal",
            [[key, val], [nonce, val], [aad, val], [pt, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wk, i64, ['val->i64', key]],
                    [wn, i64, ['val->i64', nonce]],
                    [wa, i64, ['val->i64', aad]],
                    [wp, i64, ['val->i64', pt]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wk, 7], 2],
                        ['or', ['!=', ['and', wn, 7], 2], ['or', ['!=', ['and', wa, 7], 2], ['!=', ['and', wp, 7], 2]]]
                    ],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', wk, 2]], 8], 32],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_key"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', wn, 2]], 8], 12],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_nonce"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [
                        [alen, i64, [load, i64, ['i64->ptr', ['-', wa, 2]], 8]],
                        [plen, i64, [load, i64, ['i64->ptr', ['-', wp, 2]], 8]]
                    ],
                    [
                        'if',
                        ['>', plen, 274877906880],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_too_long"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', alen, plen], 5]]]
                    ],
                    [
                        'let*',
                        [
                            [out, val, [call, "rt_str_alloc", ['+', plen, 16]]],
                            [kp, i64, ['+', ['-', ['val->i64', key], 2], 16]],
                            [np, i64, ['+', ['-', ['val->i64', nonce], 2], 16]],
                            [ap, i64, ['+', ['-', ['val->i64', aad], 2], 16]],
                            [pp, i64, ['+', ['-', ['val->i64', pt], 2], 16]],
                            [op, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                            [otk, ptr, [alloca, 64]]
                        ],
                        [
                            'if',
                            ['!=', ['and', [call, "rt_w1d_aead_hw_flags"], 68], 0],
                            [
                                'let',
                                [[ctx, ptr, [alloca, 88]]],
                                ['call-void', "rt_w1d_cc_ctx_init", ctx, kp, np, ap, alen],
                                ['if', ['==', [call, "rt_w1d_cc_aead_hw", ctx, pp, plen, op, 0], 1], [ret, out], [ret, [nil]]]
                            ]
                        ],
                        ['call-void', "rt_w1d_chacha20_block_sw", kp, np, 0, otk],
                        ['if', ['>', plen, 0], ['call-void', "rt_w1d_chacha20_xor_sw", kp, np, 1, pp, plen, op]],
                        ['call-void', "rt_w1d_poly1305_aead", otk, ap, alen, op, plen, ['+', op, plen]],
                        ['call-void', "rt_w1d_aead_zero_buf", otk, 64],
                        [ret, out]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_chacha20_poly1305_open",
            [[key, val], [nonce, val], [aad, val], [ct, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wk, i64, ['val->i64', key]],
                    [wn, i64, ['val->i64', nonce]],
                    [wa, i64, ['val->i64', aad]],
                    [wc, i64, ['val->i64', ct]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wk, 7], 2],
                        ['or', ['!=', ['and', wn, 7], 2], ['or', ['!=', ['and', wa, 7], 2], ['!=', ['and', wc, 7], 2]]]
                    ],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', wk, 2]], 8], 32],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_key"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', wn, 2]], 8], 12],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_nonce"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [
                        [alen, i64, [load, i64, ['i64->ptr', ['-', wa, 2]], 8]],
                        [clen0, i64, [load, i64, ['i64->ptr', ['-', wc, 2]], 8]]
                    ],
                    ['if', ['<', clen0, 16], [ret, [nil]]],
                    ['if', ['>', clen0, 274877906896], [ret, [nil]]],
                    [
                        'let',
                        [[clen, i64, ['-', clen0, 16]]],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', alen, clen], 5]]]
                        ],
                        [
                            'let*',
                            [
                                [out, val, [call, "rt_str_alloc", clen]],
                                [kp, i64, ['+', ['-', ['val->i64', key], 2], 16]],
                                [np, i64, ['+', ['-', ['val->i64', nonce], 2], 16]],
                                [ap, i64, ['+', ['-', ['val->i64', aad], 2], 16]],
                                [cp, i64, ['+', ['-', ['val->i64', ct], 2], 16]],
                                [op, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                                [otk, ptr, [alloca, 64]],
                                [tag, ptr, [alloca, 16]]
                            ],
                            [
                                'if',
                                ['!=', ['and', [call, "rt_w1d_aead_hw_flags"], 68], 0],
                                [
                                    'let',
                                    [[ctx, ptr, [alloca, 88]]],
                                    ['call-void', "rt_w1d_cc_ctx_init", ctx, kp, np, ap, alen],
                                    ['if', ['==', [call, "rt_w1d_cc_aead_hw", ctx, cp, clen, op, 1], 1], [ret, out], [ret, [nil]]]
                                ]
                            ],
                            ['call-void', "rt_w1d_chacha20_block_sw", kp, np, 0, otk],
                            ['call-void', "rt_w1d_poly1305_aead", otk, ap, alen, cp, clen, ['ptr->i64', tag]],
                            ['call-void', "rt_w1d_aead_zero_buf", otk, 64],
                            [
                                'if',
                                ['!=', [call, "rt_w1d_aead_tag_eq", ['ptr->i64', tag], ['+', cp, clen]], 1],
                                [progn, ['call-void', "rt_w1d_aead_zero_buf", tag, 16], [ret, [nil]]]
                            ],
                            ['call-void', "rt_w1d_aead_zero_buf", tag, 16],
                            ['if', ['>', clen, 0], ['call-void', "rt_w1d_chacha20_xor_sw", kp, np, 1, cp, clen, op]],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% FIPS 202 iota round constants RC[0..23] as (low32 high32) halves, so Stage-0 never builds a 64-bit literal.
xa_air_rt_w1d_kk_rc_halves() ->
    [
        [1, 0],
        [32898, 0],
        [32906, 2147483648],
        [2147516416, 2147483648],
        [32907, 0],
        [2147483649, 0],
        [2147516545, 2147483648],
        [32777, 2147483648],
        [138, 0],
        [136, 0],
        [2147516425, 0],
        [2147483658, 0],
        [2147516555, 0],
        [139, 2147483648],
        [32905, 2147483648],
        [32771, 2147483648],
        [32770, 2147483648],
        [128, 2147483648],
        [32778, 0],
        [2147483658, 2147483648],
        [2147516545, 2147483648],
        [32896, 2147483648],
        [2147483649, 0],
        [2147516424, 2147483648]
    ].

%% Append the 4 little-endian bytes of the 32-bit word w to the reversed byte list acc.
xa_air_rt_w1d_kk_u32_rev(W, Acc) ->
    [((W bsr 24) band 255) | [((W bsr 16) band 255) | [((W bsr 8) band 255) | al_cons((W band 255), Acc)]]].

%% Flatten (low high) round-constant halves into the little-endian byte list of the `rt_d_keccak_rc` table.
xa_air_rt_w1d_kk_rc_bytes(Hs, Acc) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_rt_w1d_kk_rc_bytes(
                al_cdr(Hs),
                xa_air_rt_w1d_kk_u32_rev(al_nth(1, al_car(Hs)), xa_air_rt_w1d_kk_u32_rev(al_car(al_car(Hs)), Acc))
            )
    end.

%% Keccak rho rotation offsets for lane i = x + 5y.
xa_air_rt_w1d_kk_rho() ->
    [0, 1, 62, 28, 27, 36, 44, 6, 55, 20, 3, 10, 43, 25, 39, 41, 45, 15, 21, 8, 18, 2, 61, 56, 14].

%% Local variable symbol `<p><i>` of the generated permutation.
xa_air_rt_w1d_kk_v(P, I) ->
    al_sym((P ++ al_str(I))).

%% 64-bit left rotation of variable v by n (0..63) in the shl/shr/or idiom the backends fuse into one rotate.
xa_air_rt_w1d_kk_rotl(V, N) ->
    case (N == 0) of
        true -> V;
        false -> ['or', [shl, V, N], [shr, V, (64 - N)]]
    end.

%% Lane loads `(kaI i64 (load i64 st 8I))` for I in i..24, appended to the reversed list acc.
xa_air_rt_w1d_kk_loads(I, Acc) ->
    case (I >= 25) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_rt_w1d_kk_loads(
                (I + 1),
                al_cons([xa_air_rt_w1d_kk_v("ka", I), i64, [load, i64, st, (8 * I)]], Acc)
            )
    end.

%% Lane stores `(store i64 st 8I kaI)` for I in i..24.
xa_air_rt_w1d_kk_stores(I, Acc) ->
    case (I >= 25) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_rt_w1d_kk_stores(
                (I + 1),
                al_cons([store, i64, st, (8 * I), xa_air_rt_w1d_kk_v("ka", I)], Acc)
            )
    end.

%% Theta bindings: column parities kcX, then kdX = kc(X-1) ^ rotl(kc(X+1), 1), for X in x..4.
xa_air_rt_w1d_kk_theta(X, Cs, Ds) ->
    case (X >= 5) of
        true -> xa_append_fast(lists:reverse(Cs), lists:reverse(Ds));
        false ->
            Col = [
                'xor',
                xa_air_rt_w1d_kk_v("ka", X),
                xa_air_rt_w1d_kk_v("ka", (X + 5)),
                xa_air_rt_w1d_kk_v("ka", (X + 10)),
                xa_air_rt_w1d_kk_v("ka", (X + 15)),
                xa_air_rt_w1d_kk_v("ka", (X + 20))
            ],
            Dx = [
                'xor',
                xa_air_rt_w1d_kk_v("kc", al_mod((X + 4), 5)),
                xa_air_rt_w1d_kk_rotl(xa_air_rt_w1d_kk_v("kc", al_mod((X + 1), 5)), 1)
            ],
            xa_air_rt_w1d_kk_theta(
                (X + 1),
                al_cons([xa_air_rt_w1d_kk_v("kc", X), i64, Col], Cs),
                al_cons([xa_air_rt_w1d_kk_v("kd", X), i64, Dx], Ds)
            )
    end.

%% Theta-apply plus rho and pi bindings: keI = kaI ^ kdX, then kbJ = rotl(keI, rho[I]) at J = y + 5((2x + 3y) mod 5).
xa_air_rt_w1d_kk_rhopi(I, Rho, Acc) ->
    case (I >= 25) of
        true -> lists:reverse(Acc);
        false ->
            X = al_mod(I, 5),
            Y = al_wrap(al_div((I - X), 5)),
            Dst = (Y + (5 * al_mod(((2 * X) + (3 * Y)), 5))),
            E = xa_air_rt_w1d_kk_v("ke", I),
            Be = [xa_air_rt_w1d_kk_v("kb", Dst), i64, xa_air_rt_w1d_kk_rotl(E, al_car(Rho))],
            xa_air_rt_w1d_kk_rhopi(
                (I + 1),
                al_cdr(Rho),
                [Be | al_cons([E, i64, ['xor', xa_air_rt_w1d_kk_v("ka", I), xa_air_rt_w1d_kk_v("kd", X)]], Acc)]
            )
    end.

%% Chi updates `(set! kaI (xor kbI (and (xor kb(I+1) -1) kb(I+2))))` within each row of 5 lanes.
xa_air_rt_w1d_kk_chi(I, Acc) ->
    case (I >= 25) of
        true -> lists:reverse(Acc);
        false ->
            X = al_mod(I, 5),
            Row = (I - X),
            B1 = xa_air_rt_w1d_kk_v("kb", (Row + al_mod((X + 1), 5))),
            B2 = xa_air_rt_w1d_kk_v("kb", (Row + al_mod((X + 2), 5))),
            xa_air_rt_w1d_kk_chi(
                (I + 1),
                al_cons([
                    'set!',
                    xa_air_rt_w1d_kk_v("ka", I),
                    ['xor', xa_air_rt_w1d_kk_v("kb", I), ['and', ['xor', B1, -1], B2]]
                ], Acc)
            )
    end.

%% Constant-time portable `rt_w1d_keccak_f1600_sw(stp)`: 24 Keccak-f[1600] rounds in place over the 25
%% little-endian lanes at address stp, one generated round per loop iteration with iota read from `rt_d_keccak_rc`.
xa_air_rt_w1d_keccak_f1600_routine() ->
    [
        routine,
        "rt_w1d_keccak_f1600_sw",
        [[stp, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[st, ptr, ['i64->ptr', stp]]],
            [
                'let',
                xa_append_fast(
                    xa_air_rt_w1d_kk_loads(0, nil),
                    [[rcp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_keccak_rc"]]]], [r, i64, 0]]
                ),
                [
                    while,
                    ['<', r, 24],
                    ['let*' | al_cons(xa_append_fast(
                        xa_air_rt_w1d_kk_theta(0, nil, nil),
                        xa_air_rt_w1d_kk_rhopi(0, xa_air_rt_w1d_kk_rho(), nil)
                    ), xa_append_fast(
                        xa_air_rt_w1d_kk_chi(0, nil),
                        [
                            ['set!', ka0, ['xor', ka0, [load, i64, rcp, 0]]],
                            ['set!', rcp, ['ptr+', rcp, 8]],
                            ['set!', r, ['+', r, 1]]
                        ]
                    ))]
                ],
                al_cons(progn, xa_air_rt_w1d_kk_stores(0, nil))
            ]
        ]
    ].

%% Keccak sponge helpers: permutation dispatch, absorb with FIPS 202 pad10*1 plus domain byte, and squeeze.
% local
xa_air_rt_w1d_keccak_sponge_sw() ->
    [
        [
            routine,
            "rt_w1d_keccak_p",
            [[stp, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', [call, "rt_w1d_keccak_p_hw", stp], 0], ['call-void', "rt_w1d_keccak_f1600_sw", stp]]
        ],
        [
            routine,
            "rt_w1d_keccak_absorb",
            [[stp, i64], [mp, i64], [n, i64], [rate, i64], [ds, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[st, ptr, ['i64->ptr', stp]], [i, i64, 0], [pos, i64, 0]],
                [while, ['<', i, 200], [store, i64, st, i, 0], ['set!', i, ['+', i, 8]]],
                ['set!', pos, [call, "rt_w1d_keccak_absorb_hw", stp, mp, n, rate]],
                [
                    while,
                    ['<=', ['+', pos, rate], n],
                    [
                        'let',
                        [[j, i64, 0]],
                        [
                            while,
                            ['<', j, rate],
                            [
                                store,
                                i64,
                                st,
                                j,
                                ['xor', [load, i64, st, j], [load, i64, ['i64->ptr', ['+', mp, ['+', pos, j]]], 0]]
                            ],
                            ['set!', j, ['+', j, 8]]
                        ]
                    ],
                    ['call-void', "rt_w1d_keccak_p", stp],
                    ['set!', pos, ['+', pos, rate]]
                ],
                [
                    'let',
                    [['rem', i64, ['-', n, pos]], [k, i64, 0]],
                    [
                        while,
                        ['<', k, 'rem'],
                        [
                            store,
                            i8,
                            st,
                            k,
                            [
                                trunc,
                                i8,
                                [
                                    'xor',
                                    [zext, i64, [load, i8, st, k]],
                                    [zext, i64, [load, i8, ['i64->ptr', ['+', mp, ['+', pos, k]]], 0]]
                                ]
                            ]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    [store, i8, st, 'rem', [trunc, i8, ['xor', [zext, i64, [load, i8, st, 'rem']], ds]]],
                    [
                        'if',
                        ['and', ['==', 'rem', ['-', rate, 1]], ['!=', ['and', ds, 128], 0]],
                        ['call-void', "rt_w1d_keccak_p", stp]
                    ],
                    [
                        store,
                        i8,
                        st,
                        ['-', rate, 1],
                        [trunc, i8, ['xor', [zext, i64, [load, i8, st, ['-', rate, 1]]], 128]]
                    ]
                ],
                ['call-void', "rt_w1d_keccak_p", stp]
            ]
        ],
        [
            routine,
            "rt_w1d_keccak_squeeze",
            [[stp, i64], [op, i64], [outlen, i64], [rate, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[pos, i64, 0]],
                [
                    while,
                    ['<', pos, outlen],
                    [
                        'let',
                        [[k, i64, ['if', ['>', ['-', outlen, pos], rate], rate, ['-', outlen, pos]]]],
                        [memcpy, ['i64->ptr', ['+', op, pos]], ['i64->ptr', stp], k],
                        ['set!', pos, ['+', pos, k]],
                        ['if', ['<', pos, outlen], ['call-void', "rt_w1d_keccak_p", stp]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_keccak_params_ok",
            [[r, i64], [d, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['u>', ['-', r, 8], 184], ['!=', ['and', r, 7], 0]], [ret, 0]],
            ['if', ['u>', ['-', d, 1], 254], [ret, 0]],
            [ret, 1]
        ]
    ].

%% Keccak builtin entrypoints: `bytes-keccak-f1600`, `bytes-keccak-absorb` and `bytes-keccak-sponge`.
% local
xa_air_rt_w1d_keccak_builtins() ->
    [
        [
            routine,
            "rt_b_bytes_keccak_f1600",
            [[s, val]],
            '->',
            [val],
            [
                'let',
                [[ws, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', ws, 2]], 8], 200],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_keccak_bad"]], [ret, [nil]]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 4]],
                [
                    'let*',
                    [[out, val, [call, "rt_str_alloc", 200]], [op, i64, ['+', ['-', ['val->i64', out], 2], 16]]],
                    [memcpy, ['i64->ptr', op], ['i64->ptr', ['+', ['-', ['val->i64', s], 2], 16]], 200],
                    ['call-void', "rt_w1d_keccak_p", op],
                    [ret, out]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_keccak_absorb",
            [[msg, val], [rate, val], [ds, val]],
            '->',
            [val],
            [
                'let',
                [[wm, i64, ['val->i64', msg]], [wr, i64, ['val->i64', rate]], [wd, i64, ['val->i64', ds]]],
                ['if', ['!=', ['and', wm, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                ['if', ['!=', ['or', ['and', wr, 7], ['and', wd, 7]], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'let',
                    [
                        [r, i64, [sar, wr, 3]],
                        [d, i64, [sar, wd, 3]],
                        [n, i64, [load, i64, ['i64->ptr', ['-', wm, 2]], 8]]
                    ],
                    [
                        'if',
                        ['==', [call, "rt_w1d_keccak_params_ok", r, d], 0],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_keccak_bad"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['*', 4, ['+', [udiv, n, r], 2]]]
                    ],
                    [
                        'let*',
                        [[out, val, [call, "rt_str_alloc", 200]], [op, i64, ['+', ['-', ['val->i64', out], 2], 16]]],
                        ['call-void', "rt_w1d_keccak_absorb", op, ['+', ['-', ['val->i64', msg], 2], 16], n, r, d],
                        [ret, out]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_keccak_sponge",
            [[msg, val], [rate, val], [ds, val], [outlen, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wm, i64, ['val->i64', msg]],
                    [wr, i64, ['val->i64', rate]],
                    [wd, i64, ['val->i64', ds]],
                    [wo, i64, ['val->i64', outlen]]
                ],
                ['if', ['!=', ['and', wm, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'if',
                    ['!=', ['or', ['and', wr, 7], ['or', ['and', wd, 7], ['and', wo, 7]]], 0],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'let',
                    [
                        [r, i64, [sar, wr, 3]],
                        [d, i64, [sar, wd, 3]],
                        [o, i64, [sar, wo, 3]],
                        [n, i64, [load, i64, ['i64->ptr', ['-', wm, 2]], 8]]
                    ],
                    [
                        'if',
                        ['or', ['==', [call, "rt_w1d_keccak_params_ok", r, d], 0], ['u>', o, 4294967296]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_keccak_bad"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['*', 4, ['+', ['+', [udiv, n, r], 2], [udiv, o, r]]]]
                    ],
                    [
                        'let*',
                        [[out, val, [call, "rt_str_alloc", o]], [st, ptr, [alloca, 200]]],
                        [
                            'call-void',
                            "rt_w1d_keccak_absorb",
                            ['ptr->i64', st],
                            ['+', ['-', ['val->i64', msg], 2], 16],
                            n,
                            r,
                            d
                        ],
                        [
                            'call-void',
                            "rt_w1d_keccak_squeeze",
                            ['ptr->i64', st],
                            ['+', ['-', ['val->i64', out], 2], 16],
                            o,
                            r
                        ],
                        [memset, st, [trunc, i8, 0], 200],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% 4-way Keccak core over four interleaved 200-byte states (lane i of state j at byte 32 i + 8 j): the lazily probed
%% AVX2 leaf `rt_keccak4x_hw` (x86-64, unless ALIEN_NO_HW_PQC=1), else four portable scalar permutations.
% local
xa_air_rt_w1d_keccak4_sw() ->
    [
        [
            routine,
            "rt_w1d_pqc_hw_flags",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[p, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_pqc_hw_flags"]]]], [f, i64, [load, i64, p, 0]]],
                ['if', ['!=', f, 0], [ret, f]],
                ['let', [[v, i64, [call, "rt_pqc_hw_probe", 0]]], [store, i64, p, 0, v], [ret, v]]
            ]
        ],
        [
            routine,
            "rt_w1d_keccak_p4",
            [[stp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tmp, ptr, [alloca, 200]], [st, ptr, ['i64->ptr', stp]], [done, i64, 0], [j, i64, 0]],
                [
                    'if',
                    ['!=', ['and', [call, "rt_w1d_pqc_hw_flags"], 2], 0],
                    ['set!', done, [call, "rt_keccak4x_hw", stp, ['val->i64', [data, "rt_d_keccak_rc"]]]]
                ],
                [
                    'if',
                    ['==', done, 0],
                    [
                        progn,
                        [
                            while,
                            ['<', j, 4],
                            [
                                'let',
                                [[i, i64, 0], [k, i64, 0]],
                                [
                                    while,
                                    ['<', i, 25],
                                    [store, i64, tmp, [shl, i, 3], [load, i64, st, ['+', [shl, i, 5], [shl, j, 3]]]],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                ['call-void', "rt_w1d_keccak_f1600_sw", ['ptr->i64', tmp]],
                                [
                                    while,
                                    ['<', k, 25],
                                    [store, i64, st, ['+', [shl, k, 5], [shl, j, 3]], [load, i64, tmp, [shl, k, 3]]],
                                    ['set!', k, ['+', k, 1]]
                                ]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ],
                        [memset, tmp, [trunc, i8, 0], 200]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_keccak_absorb4",
            [[stp, i64], [mp, i64], [n, i64], [rate, i64], [ds, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[st, ptr, ['i64->ptr', stp]], [i, i64, 0], [pos, i64, 0], ['rem', i64, 0], [j, i64, 0]],
                [while, ['<', i, 800], [store, i64, st, i, 0], ['set!', i, ['+', i, 8]]],
                [
                    while,
                    ['<=', ['+', pos, rate], n],
                    [
                        'let',
                        [[jb, i64, 0]],
                        [
                            while,
                            ['<', jb, 4],
                            [
                                'let',
                                [[w, i64, 0], [src, i64, ['+', mp, ['+', ['*', jb, n], pos]]]],
                                [
                                    while,
                                    ['<', w, rate],
                                    [
                                        'let',
                                        [[o, i64, ['+', [shl, w, 2], [shl, jb, 3]]]],
                                        [store, i64, st, o, ['xor', [load, i64, st, o], [load, i64, ['i64->ptr', ['+', src, w]], 0]]]
                                    ],
                                    ['set!', w, ['+', w, 8]]
                                ]
                            ],
                            ['set!', jb, ['+', jb, 1]]
                        ]
                    ],
                    ['call-void', "rt_w1d_keccak_p4", stp],
                    ['set!', pos, ['+', pos, rate]]
                ],
                ['set!', 'rem', ['-', n, pos]],
                [
                    while,
                    ['<', j, 4],
                    [
                        'let',
                        [
                            [k, i64, 0],
                            [src, i64, ['+', mp, ['+', ['*', j, n], pos]]],
                            [o1, i64, ['+', ['+', [shl, [shr, 'rem', 3], 5], [shl, j, 3]], ['and', 'rem', 7]]]
                        ],
                        [
                            while,
                            ['<', k, 'rem'],
                            [
                                'let',
                                [[o, i64, ['+', ['+', [shl, [shr, k, 3], 5], [shl, j, 3]], ['and', k, 7]]]],
                                [
                                    store,
                                    i8,
                                    st,
                                    o,
                                    [
                                        trunc,
                                        i8,
                                        ['xor', [zext, i64, [load, i8, st, o]], [zext, i64, [load, i8, ['i64->ptr', ['+', src, k]], 0]]]
                                    ]
                                ]
                            ],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [store, i8, st, o1, [trunc, i8, ['xor', [zext, i64, [load, i8, st, o1]], ds]]]
                    ],
                    ['set!', j, ['+', j, 1]]
                ],
                [
                    'if',
                    ['and', ['==', 'rem', ['-', rate, 1]], ['!=', ['and', ds, 128], 0]],
                    ['call-void', "rt_w1d_keccak_p4", stp]
                ],
                ['set!', j, 0],
                [
                    while,
                    ['<', j, 4],
                    [
                        'let',
                        [[o2, i64, ['+', ['+', [shl, [shr, ['-', rate, 1], 3], 5], [shl, j, 3]], 7]]],
                        [store, i8, st, o2, [trunc, i8, ['xor', [zext, i64, [load, i8, st, o2]], 128]]]
                    ],
                    ['set!', j, ['+', j, 1]]
                ],
                ['call-void', "rt_w1d_keccak_p4", stp]
            ]
        ],
        [
            routine,
            "rt_w1d_keccak_squeeze4",
            [[stp, i64], [op, i64], [outlen, i64], [rate, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[st, ptr, ['i64->ptr', stp]], [pos, i64, 0]],
                [
                    while,
                    ['<', pos, outlen],
                    [
                        'let',
                        [[k, i64, ['if', ['>', ['-', outlen, pos], rate], rate, ['-', outlen, pos]]], [j, i64, 0]],
                        [
                            while,
                            ['<', j, 4],
                            [
                                'let',
                                [[dp, i64, ['+', op, ['+', ['*', j, outlen], pos]]], [b, i64, 0]],
                                [
                                    while,
                                    ['<=', ['+', b, 8], k],
                                    [store, i64, ['i64->ptr', ['+', dp, b]], 0, [load, i64, st, ['+', [shl, b, 2], [shl, j, 3]]]],
                                    ['set!', b, ['+', b, 8]]
                                ],
                                [
                                    while,
                                    ['<', b, k],
                                    [
                                        store,
                                        i8,
                                        ['i64->ptr', ['+', dp, b]],
                                        0,
                                        [load, i8, st, ['+', ['+', [shl, [shr, b, 3], 5], [shl, j, 3]], ['and', b, 7]]]
                                    ],
                                    ['set!', b, ['+', b, 1]]
                                ]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ],
                        ['set!', pos, ['+', pos, k]],
                        ['if', ['<', pos, outlen], ['call-void', "rt_w1d_keccak_p4", stp]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_keccak_il4",
            [[il, i64], [src, i64], [dir, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[ip, ptr, ['i64->ptr', il]], [sp, ptr, ['i64->ptr', src]], [j, i64, 0]],
                [
                    while,
                    ['<', j, 4],
                    [
                        'let',
                        [[l, i64, 0]],
                        [
                            while,
                            ['<', l, 25],
                            [
                                'if',
                                ['==', dir, 0],
                                [
                                    store,
                                    i64,
                                    ip,
                                    ['+', [shl, l, 5], [shl, j, 3]],
                                    [load, i64, sp, ['+', ['*', j, 200], [shl, l, 3]]]
                                ],
                                [
                                    store,
                                    i64,
                                    sp,
                                    ['+', ['*', j, 200], [shl, l, 3]],
                                    [load, i64, ip, ['+', [shl, l, 5], [shl, j, 3]]]
                                ]
                            ],
                            ['set!', l, ['+', l, 1]]
                        ]
                    ],
                    ['set!', j, ['+', j, 1]]
                ]
            ]
        ]
    ].

%% 4-way Keccak builtin entrypoints: `bytes-keccak-f1600-4x` and `bytes-keccak-xof4x`.
% local
xa_air_rt_w1d_keccak4_builtins() ->
    [
        [
            routine,
            "rt_b_bytes_keccak_f1600_4x",
            [[s, val]],
            '->',
            [val],
            [
                'let',
                [[ws, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', ws, 2]], 8], 800],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_keccak_bad"]], [ret, [nil]]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 16]],
                [
                    'let*',
                    [[out, val, [call, "rt_str_alloc", 800]], [st, ptr, [alloca, 800]]],
                    ['call-void', "rt_w1d_keccak_il4", ['ptr->i64', st], ['+', ['-', ['val->i64', s], 2], 16], 0],
                    ['call-void', "rt_w1d_keccak_p4", ['ptr->i64', st]],
                    ['call-void', "rt_w1d_keccak_il4", ['ptr->i64', st], ['+', ['-', ['val->i64', out], 2], 16], 1],
                    [memset, st, [trunc, i8, 0], 800],
                    [ret, out]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_keccak_xof4x",
            [[msg, val], [rate, val], [ds, val], [outlen, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wm, i64, ['val->i64', msg]],
                    [wr, i64, ['val->i64', rate]],
                    [wd, i64, ['val->i64', ds]],
                    [wo, i64, ['val->i64', outlen]]
                ],
                ['if', ['!=', ['and', wm, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'if',
                    ['!=', ['or', ['and', wr, 7], ['or', ['and', wd, 7], ['and', wo, 7]]], 0],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'let',
                    [
                        [r, i64, [sar, wr, 3]],
                        [d, i64, [sar, wd, 3]],
                        [o, i64, [sar, wo, 3]],
                        [n4, i64, [load, i64, ['i64->ptr', ['-', wm, 2]], 8]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['==', [call, "rt_w1d_keccak_params_ok", r, d], 0],
                            ['or', ['u>', o, 1073741824], ['!=', ['and', n4, 3], 0]]
                        ],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_keccak_bad"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['*', 16, ['+', ['+', [udiv, [shr, n4, 2], r], 2], [udiv, o, r]]]]
                    ],
                    [
                        'let*',
                        [
                            [out, val, [call, "rt_str_alloc", ['+', [shl, o, 2], 800]]],
                            [st, ptr, [alloca, 800]],
                            [op, i64, ['+', ['-', ['val->i64', out], 2], 16]]
                        ],
                        [
                            'call-void',
                            "rt_w1d_keccak_absorb4",
                            ['ptr->i64', st],
                            ['+', ['-', ['val->i64', msg], 2], 16],
                            [shr, n4, 2],
                            r,
                            d
                        ],
                        ['call-void', "rt_w1d_keccak_squeeze4", ['ptr->i64', st], op, o, r],
                        ['call-void', "rt_w1d_keccak_il4", ['ptr->i64', st], ['+', op, [shl, o, 2]], 1],
                        [memset, st, [trunc, i8, 0], 800],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Complete Keccak routine list merged into `xa-air-rt-w1d-aead-routines`.
xa_air_rt_w1d_keccak_routines() ->
    al_cons(xa_air_rt_w1d_keccak_f1600_routine(), xa_append_fast(
    xa_air_rt_w1d_keccak_sponge_sw(),
    xa_append_fast(
        xa_air_rt_w1d_keccak_builtins(),
        xa_append_fast(xa_air_rt_w1d_keccak4_sw(), xa_air_rt_w1d_keccak4_builtins())
    )
)).

%% FIPS 204 centered Montgomery twiddles 1753^BitRev8(i) * 2^32 mod q (index 0 unused), as in crypto_mldsa_ntt.
xa_air_rt_w1d_pq_mldsa_zetas() ->
    [
        -4186625,
        25847,
        -2608894,
        -518909,
        237124,
        -777960,
        -876248,
        466468,
        1826347,
        2353451,
        -359251,
        -2091905,
        3119733,
        -2884855,
        3111497,
        2680103,
        2725464,
        1024112,
        -1079900,
        3585928,
        -549488,
        -1119584,
        2619752,
        -2108549,
        -2118186,
        -3859737,
        -1399561,
        -3277672,
        1757237,
        -19422,
        4010497,
        280005,
        2706023,
        95776,
        3077325,
        3530437,
        -1661693,
        -3592148,
        -2537516,
        3915439,
        -3861115,
        -3043716,
        3574422,
        -2867647,
        3539968,
        -300467,
        2348700,
        -539299,
        -1699267,
        -1643818,
        3505694,
        -3821735,
        3507263,
        -2140649,
        -1600420,
        3699596,
        811944,
        531354,
        954230,
        3881043,
        3900724,
        -2556880,
        2071892,
        -2797779,
        -3930395,
        -1528703,
        -3677745,
        -3041255,
        -1452451,
        3475950,
        2176455,
        -1585221,
        -1257611,
        1939314,
        -4083598,
        -1000202,
        -3190144,
        -3157330,
        -3632928,
        126922,
        3412210,
        -983419,
        2147896,
        2715295,
        -2967645,
        -3693493,
        -411027,
        -2477047,
        -671102,
        -1228525,
        -22981,
        -1308169,
        -381987,
        1349076,
        1852771,
        -1430430,
        -3343383,
        264944,
        508951,
        3097992,
        44288,
        -1100098,
        904516,
        3958618,
        -3724342,
        -8578,
        1653064,
        -3249728,
        2389356,
        -210977,
        759969,
        -1316856,
        189548,
        -3553272,
        3159746,
        -1851402,
        -2409325,
        -177440,
        1315589,
        1341330,
        1285669,
        -1584928,
        -812732,
        -1439742,
        -3019102,
        -3881060,
        -3628969,
        3839961,
        2091667,
        3407706,
        2316500,
        3817976,
        -3342478,
        2244091,
        -2446433,
        -3562462,
        266997,
        2434439,
        -1235728,
        3513181,
        -3520352,
        -3759364,
        -1197226,
        -3193378,
        900702,
        1859098,
        909542,
        819034,
        495491,
        -1613174,
        -43260,
        -522500,
        -655327,
        -3122442,
        2031748,
        3207046,
        -3556995,
        -525098,
        -768622,
        -3595838,
        342297,
        286988,
        -2437823,
        4108315,
        3437287,
        -3342277,
        1735879,
        203044,
        2842341,
        2691481,
        -2590150,
        1265009,
        4055324,
        1247620,
        2486353,
        1595974,
        -3767016,
        1250494,
        2635921,
        -3548272,
        -2994039,
        1869119,
        1903435,
        -1050970,
        -1333058,
        1237275,
        -3318210,
        -1430225,
        -451100,
        1312455,
        3306115,
        -1962642,
        -1279661,
        1917081,
        -2546312,
        -1374803,
        1500165,
        777191,
        2235880,
        3406031,
        -542412,
        -2831860,
        -1671176,
        -1846953,
        -2584293,
        -3724270,
        594136,
        -3776993,
        -2013608,
        2432395,
        2454455,
        -164721,
        1957272,
        3369112,
        185531,
        -1207385,
        -3183426,
        162844,
        1616392,
        3014001,
        810149,
        1652634,
        -3694233,
        -1799107,
        -3038916,
        3523897,
        3866901,
        269760,
        2213111,
        -975884,
        1717735,
        472078,
        -426683,
        1723600,
        -1803090,
        1910376,
        -1667432,
        -1104333,
        -260646,
        -3833893,
        -2939036,
        -2235985,
        -420899,
        -2286327,
        183443,
        -976891,
        1612842,
        -3545687,
        -554416,
        3919660,
        -48306,
        -1362209,
        3937738,
        1400424,
        -846154,
        1976782
    ].

%% FIPS 203 centered Montgomery twiddles 17^BitRev7(i) * 2^16 mod q, as in crypto_mlkem_ntt.
xa_air_rt_w1d_pq_mlkem_zetas() ->
    [
        -1044,
        -758,
        -359,
        -1517,
        1493,
        1422,
        287,
        202,
        -171,
        622,
        1577,
        182,
        962,
        -1202,
        -1474,
        1468,
        573,
        -1325,
        264,
        383,
        -829,
        1458,
        -1602,
        -130,
        -681,
        1017,
        732,
        608,
        -1542,
        411,
        -205,
        -1571,
        1223,
        652,
        -552,
        1015,
        -1293,
        1491,
        -282,
        -1544,
        516,
        -8,
        -320,
        -666,
        -1618,
        -1162,
        126,
        1469,
        -853,
        -90,
        -271,
        830,
        107,
        -1421,
        -247,
        -951,
        -398,
        961,
        -1508,
        -725,
        448,
        -1065,
        677,
        -1275,
        -1103,
        430,
        555,
        843,
        -1251,
        871,
        1550,
        105,
        422,
        587,
        177,
        -235,
        -291,
        -460,
        1574,
        1653,
        -246,
        778,
        1159,
        -147,
        -777,
        1483,
        -602,
        1119,
        -1590,
        644,
        -872,
        349,
        418,
        329,
        -156,
        -75,
        817,
        1097,
        603,
        610,
        1322,
        -1285,
        -1465,
        384,
        -1215,
        -136,
        1218,
        -1335,
        -874,
        220,
        -1187,
        -1659,
        -1185,
        -1530,
        -1278,
        794,
        -1510,
        -854,
        -870,
        478,
        -108,
        -308,
        996,
        991,
        958,
        -1460,
        1522,
        1628
    ].

%% Little-endian i32 bytes of the signed integers xs, appended to the reversed byte list acc.
xa_air_rt_w1d_pq_i32_bytes(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_rt_w1d_pq_i32_bytes(
                al_cdr(Xs),
                xa_air_rt_w1d_kk_u32_rev(
                    case (al_car(Xs) < 0) of
                        true -> (al_car(Xs) + 4294967296);
                        false -> al_car(Xs)
                    end,
                    Acc
                )
            )
    end.

%% The four twiddles (z0, z1, z2, z3) of one AVX2 small-step vector, appended reversed to acc.
xa_air_rt_w1d_pq_aux4(Z0, Z1, Z2, Z3, Acc) ->
    [Z3 | [Z2 | [Z1 | al_cons(Z0, Acc)]]].

%% Signed twiddle s * zs[k] of the table zs.
xa_air_rt_w1d_pq_zs(Zs, K, S) ->
    (S * al_nth(K, Zs)).

%% One 32-vector AVX2 small-step twiddle table (reversed onto acc): kind 0 = step 2 forward ([k k k+1 k+1] with
%% k = 64 + 2m), 1 = step 1 forward ([k k+2 k+1 k+3], k = 128 + 4m), 2 = step 1 inverse ([k k-2 k-1 k-3], k = 255 - 4m),
%% 3 = step 2 inverse ([k k k-1 k-1], k = 127 - 2m); s is the sign applied to every twiddle.
xa_air_rt_w1d_pq_aux_tbl(Zs, Kind, S, M, Acc) ->
    case (M >= 32) of
        true -> Acc;
        false ->
            xa_air_rt_w1d_pq_aux_tbl(
                Zs,
                Kind,
                S,
                (M + 1),
                case (Kind == 0) of
                    true -> K = (64 + (2 * M)),
                    xa_air_rt_w1d_pq_aux4(
                        xa_air_rt_w1d_pq_zs(Zs, K, S),
                        xa_air_rt_w1d_pq_zs(Zs, K, S),
                        xa_air_rt_w1d_pq_zs(Zs, (K + 1), S),
                        xa_air_rt_w1d_pq_zs(Zs, (K + 1), S),
                        Acc
                    );
                    false -> case (Kind == 1) of
                        true -> K_1 = (128 + (4 * M)),
                        xa_air_rt_w1d_pq_aux4(
                            xa_air_rt_w1d_pq_zs(Zs, K_1, S),
                            xa_air_rt_w1d_pq_zs(Zs, (K_1 + 2), S),
                            xa_air_rt_w1d_pq_zs(Zs, (K_1 + 1), S),
                            xa_air_rt_w1d_pq_zs(Zs, (K_1 + 3), S),
                            Acc
                        );
                        false -> case (Kind == 2) of
                            true -> K_2 = (255 - (4 * M)),
                            xa_air_rt_w1d_pq_aux4(
                                xa_air_rt_w1d_pq_zs(Zs, K_2, S),
                                xa_air_rt_w1d_pq_zs(Zs, (K_2 - 2), S),
                                xa_air_rt_w1d_pq_zs(Zs, (K_2 - 1), S),
                                xa_air_rt_w1d_pq_zs(Zs, (K_2 - 3), S),
                                Acc
                            );
                            false -> K_3 = (127 - (2 * M)),
                            xa_air_rt_w1d_pq_aux4(
                                xa_air_rt_w1d_pq_zs(Zs, K_3, S),
                                xa_air_rt_w1d_pq_zs(Zs, K_3, S),
                                xa_air_rt_w1d_pq_zs(Zs, (K_3 - 1), S),
                                xa_air_rt_w1d_pq_zs(Zs, (K_3 - 1), S),
                                Acc
                            )
                        end
                    end
                end
            )
    end.

%% The six 512-byte AVX2 small-step twiddle tables of `rt_ntt_avx2`, as i32 values in order: ML-DSA forward step 2
%% and step 1, ML-DSA inverse step 1 and step 2 (negated twiddles), ML-KEM forward step 2 and inverse step 2.
xa_air_rt_w1d_pq_aux_vals() ->
    D = xa_air_rt_w1d_pq_mldsa_zetas(),
    K = xa_air_rt_w1d_pq_mlkem_zetas(),
    _Th1 = nil,
    _Th2 = xa_air_rt_w1d_pq_aux_tbl(D, 0, 1, 0, _Th1),
    _Th3 = xa_air_rt_w1d_pq_aux_tbl(D, 1, 1, 0, _Th2),
    _Th4 = xa_air_rt_w1d_pq_aux_tbl(D, 2, -1, 0, _Th3),
    _Th5 = xa_air_rt_w1d_pq_aux_tbl(D, 3, -1, 0, _Th4),
    _Th6 = xa_air_rt_w1d_pq_aux_tbl(K, 0, 1, 0, _Th5),
    _Th7 = xa_air_rt_w1d_pq_aux_tbl(K, 3, 1, 0, _Th6),
    lists:reverse(_Th7).

%% The AVX2 ML-KEM BaseCaseMultiply twiddles (reversed onto acc): for each 4-coefficient vector v (pairs 2v, 2v + 1)
%% the lanes [z 0 -z 0] with z = zetas[64 + v].
xa_air_rt_w1d_pq_mul_zetas(Zs, V, Acc) ->
    case (V >= 64) of
        true -> Acc;
        false ->
            xa_air_rt_w1d_pq_mul_zetas(
                Zs,
                (V + 1),
                xa_air_rt_w1d_pq_aux4(al_nth((64 + V), Zs), 0, (0 - al_nth((64 + V), Zs)), 0, Acc)
            )
    end.

%% NTT data: both twiddle tables and the AVX2 small-step tables as little-endian i32 slots, and the error string.
xa_air_rt_w1d_pq_data() ->
    [
        [data, "rt_d_mldsa_zeta", "raw", xa_air_rt_w1d_pq_i32_bytes(xa_air_rt_w1d_pq_mldsa_zetas(), nil)],
        [data, "rt_d_mlkem_zeta", "raw", xa_air_rt_w1d_pq_i32_bytes(xa_air_rt_w1d_pq_mlkem_zetas(), nil)],
        [data, "rt_d_pq_ntt_aux", "raw", xa_air_rt_w1d_pq_i32_bytes(xa_air_rt_w1d_pq_aux_vals(), nil)],
        [
            data,
            "rt_d_pq_mul_zeta",
            "raw",
            xa_air_rt_w1d_pq_i32_bytes(
                lists:reverse(xa_air_rt_w1d_pq_mul_zetas(xa_air_rt_w1d_pq_mlkem_zetas(), 0, nil)),
                nil
            )
        ],
        [data, "rt_d_pq_ntt_bad", "string", "i64-vec-ntt: invalid mode, offset or polynomial count\n"],
        [data, "rt_d_pq_mul_bad", "string", "i64-vec-pqmul: invalid spec or polynomial index\n"]
    ].

%% Portable constant-time transforms over one 256-coefficient polynomial of raw i64 lanes at vp. Every loop bound,
%% index and twiddle depends only on public layer counters; the arithmetic is the exact sequence of the matching
%% crypto_mldsa_ntt / crypto_mlkem_ntt functions, so the results are bit-identical.
% local
xa_air_rt_w1d_pq_ntt_sw() ->
    [
        [
            routine,
            "rt_w1d_mldsa_ntt",
            [[vp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [p, ptr, ['i64->ptr', vp]],
                    [zt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_mldsa_zeta"]]]],
                    [k, i64, 1],
                    [step, i64, 128]
                ],
                [
                    while,
                    ['>', step, 0],
                    [
                        'let',
                        [[start, i64, 0]],
                        [
                            while,
                            ['<', start, 256],
                            [
                                'let',
                                [[z, i64, [sext, i64, [load, i32, zt, [shl, k, 2]]]], [j, i64, start]],
                                ['set!', k, ['+', k, 1]],
                                [
                                    while,
                                    ['<', j, ['+', start, step]],
                                    [
                                        'let*',
                                        [
                                            [a, i64, [load, i64, p, [shl, j, 3]]],
                                            [x, i64, ['*', z, [load, i64, p, [shl, ['+', j, step], 3]]]],
                                            [t0, i64, [sext, i64, [trunc, i32, ['*', [sext, i64, [trunc, i32, x]], 58728449]]]],
                                            [b, i64, [sar, ['-', x, ['*', t0, 8380417]], 32]],
                                            [s, i64, ['+', a, b]],
                                            [d, i64, ['-', a, b]]
                                        ],
                                        [store, i64, p, [shl, j, 3], ['-', s, ['*', [sar, ['+', s, 4194304], 23], 8380417]]],
                                        [store, i64, p, [shl, ['+', j, step], 3], ['-', d, ['*', [sar, ['+', d, 4194304], 23], 8380417]]]
                                    ],
                                    ['set!', j, ['+', j, 1]]
                                ]
                            ],
                            ['set!', start, ['+', start, [shl, step, 1]]]
                        ]
                    ],
                    ['set!', step, [shr, step, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_mldsa_invntt",
            [[vp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [p, ptr, ['i64->ptr', vp]],
                    [zt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_mldsa_zeta"]]]],
                    [k0, i64, 255],
                    [step, i64, 1],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', step, 256],
                    [
                        'let',
                        [[start, i64, 0], [k, i64, k0]],
                        [
                            while,
                            ['<', start, 256],
                            [
                                'let',
                                [[z, i64, ['-', 0, [sext, i64, [load, i32, zt, [shl, k, 2]]]]], [j, i64, start]],
                                ['set!', k, ['-', k, 1]],
                                [
                                    while,
                                    ['<', j, ['+', start, step]],
                                    [
                                        'let*',
                                        [
                                            [a, i64, [load, i64, p, [shl, j, 3]]],
                                            [b, i64, [load, i64, p, [shl, ['+', j, step], 3]]],
                                            [s, i64, ['+', a, b]],
                                            [x, i64, ['*', z, ['-', a, b]]],
                                            [t0, i64, [sext, i64, [trunc, i32, ['*', [sext, i64, [trunc, i32, x]], 58728449]]]]
                                        ],
                                        [store, i64, p, [shl, j, 3], ['-', s, ['*', [sar, ['+', s, 4194304], 23], 8380417]]],
                                        [store, i64, p, [shl, ['+', j, step], 3], [sar, ['-', x, ['*', t0, 8380417]], 32]]
                                    ],
                                    ['set!', j, ['+', j, 1]]
                                ]
                            ],
                            ['set!', start, ['+', start, [shl, step, 1]]]
                        ]
                    ],
                    ['set!', k0, [shr, k0, 1]],
                    ['set!', step, [shl, step, 1]]
                ],
                [
                    while,
                    ['<', i, 256],
                    [
                        'let*',
                        [
                            [x, i64, ['*', [load, i64, p, [shl, i, 3]], 41978]],
                            [t0, i64, [sext, i64, [trunc, i32, ['*', [sext, i64, [trunc, i32, x]], 58728449]]]]
                        ],
                        [store, i64, p, [shl, i, 3], [sar, ['-', x, ['*', t0, 8380417]], 32]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_mlkem_ntt",
            [[vp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [p, ptr, ['i64->ptr', vp]],
                    [zt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_mlkem_zeta"]]]],
                    [k, i64, 1],
                    [step, i64, 128],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['>', step, 1],
                    [
                        'let',
                        [[start, i64, 0]],
                        [
                            while,
                            ['<', start, 256],
                            [
                                'let',
                                [[z, i64, [sext, i64, [load, i32, zt, [shl, k, 2]]]], [j, i64, start]],
                                ['set!', k, ['+', k, 1]],
                                [
                                    while,
                                    ['<', j, ['+', start, step]],
                                    [
                                        'let*',
                                        [
                                            [a, i64, [load, i64, p, [shl, j, 3]]],
                                            [x, i64, ['*', z, [load, i64, p, [shl, ['+', j, step], 3]]]],
                                            [tt, i64, [sar, ['-', x, ['*', [sext, i64, [trunc, i16, ['*', x, 62209]]], 3329]], 16]]
                                        ],
                                        [store, i64, p, [shl, j, 3], ['+', a, tt]],
                                        [store, i64, p, [shl, ['+', j, step], 3], ['-', a, tt]]
                                    ],
                                    ['set!', j, ['+', j, 1]]
                                ]
                            ],
                            ['set!', start, ['+', start, [shl, step, 1]]]
                        ]
                    ],
                    ['set!', step, [shr, step, 1]]
                ],
                [
                    while,
                    ['<', i, 256],
                    [
                        'let',
                        [[x, i64, [load, i64, p, [shl, i, 3]]]],
                        [store, i64, p, [shl, i, 3], ['-', x, ['*', [sar, ['+', ['*', x, 20159], 33554432], 26], 3329]]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_mlkem_invntt",
            [[vp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [p, ptr, ['i64->ptr', vp]],
                    [zt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_mlkem_zeta"]]]],
                    [k0, i64, 127],
                    [step, i64, 2],
                    [j, i64, 0]
                ],
                [
                    while,
                    ['<', step, 128],
                    [
                        'let',
                        [[start, i64, 0], [k, i64, k0], [red, i64, ['if', ['or', ['==', step, 8], ['==', step, 32]], 1, 0]]],
                        [
                            while,
                            ['<', start, 256],
                            [
                                'let',
                                [[z, i64, [sext, i64, [load, i32, zt, [shl, k, 2]]]], [jj, i64, start]],
                                ['set!', k, ['-', k, 1]],
                                [
                                    while,
                                    ['<', jj, ['+', start, step]],
                                    [
                                        'let*',
                                        [
                                            [a, i64, [load, i64, p, [shl, jj, 3]]],
                                            [b, i64, [load, i64, p, [shl, ['+', jj, step], 3]]],
                                            [s, i64, ['+', a, b]],
                                            [x, i64, ['*', z, ['-', b, a]]]
                                        ],
                                        [
                                            store,
                                            i64,
                                            p,
                                            [shl, jj, 3],
                                            ['if', ['==', red, 0], s, ['-', s, ['*', [sar, ['+', ['*', s, 20159], 33554432], 26], 3329]]]
                                        ],
                                        [
                                            store,
                                            i64,
                                            p,
                                            [shl, ['+', jj, step], 3],
                                            [sar, ['-', x, ['*', [sext, i64, [trunc, i16, ['*', x, 62209]]], 3329]], 16]
                                        ]
                                    ],
                                    ['set!', jj, ['+', jj, 1]]
                                ]
                            ],
                            ['set!', start, ['+', start, [shl, step, 1]]]
                        ]
                    ],
                    ['set!', k0, [shr, k0, 1]],
                    ['set!', step, [shl, step, 1]]
                ],
                [
                    while,
                    ['<', j, 128],
                    [
                        'let*',
                        [
                            [a, i64, [load, i64, p, [shl, j, 3]]],
                            [b, i64, [load, i64, p, [shl, ['+', j, 128], 3]]],
                            [x, i64, ['*', 1441, ['+', a, b]]],
                            [y, i64, ['*', 1397, ['-', b, a]]]
                        ],
                        [
                            store,
                            i64,
                            p,
                            [shl, j, 3],
                            [sar, ['-', x, ['*', [sext, i64, [trunc, i16, ['*', x, 62209]]], 3329]], 16]
                        ],
                        [
                            store,
                            i64,
                            p,
                            [shl, ['+', j, 128], 3],
                            [sar, ['-', y, ['*', [sext, i64, [trunc, i16, ['*', y, 62209]]], 3329]], 16]
                        ]
                    ],
                    ['set!', j, ['+', j, 1]]
                ]
            ]
        ]
    ].

%% AVX2 NTT dispatch: the leaf's exact 32-bit lane arithmetic matches the scalar routines bit for bit while every input
%% lane x satisfies -2^b <= x < 2^b (b = 30, 29, 15, 13 for modes 0..3; valid FIPS 203 / 204 operands always do). The
%% leaf checks that range itself (OR-accumulated over all lanes, one branch on the aggregate) and returns 0 untouched
%% otherwise; its outputs are sign-extended in-range lanes, so they need no fixnum normalization.
% local
xa_air_rt_w1d_pq_ntt_hw() ->
    [
        [
            routine,
            "rt_w1d_pq_ntt_run",
            [[vp, i64], [mode, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0], [hw, i64, ['and', [call, "rt_w1d_pqc_hw_flags"], 2]]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let',
                        [[q, i64, ['+', vp, [shl, i, 11]]], [done, i64, 0]],
                        ['if', ['!=', hw, 0], ['set!', done, [call, "rt_w1d_pq_ntt_hw", q, mode]]],
                        [
                            'if',
                            ['==', done, 0],
                            [
                                'let',
                                [[p, ptr, ['i64->ptr', q]], [j, i64, 0]],
                                ['if', ['==', mode, 0], ['call-void', "rt_w1d_mldsa_ntt", q]],
                                ['if', ['==', mode, 1], ['call-void', "rt_w1d_mldsa_invntt", q]],
                                ['if', ['==', mode, 2], ['call-void', "rt_w1d_mlkem_ntt", q]],
                                ['if', ['==', mode, 3], ['call-void', "rt_w1d_mlkem_invntt", q]],
                                [
                                    while,
                                    ['<', j, 256],
                                    [store, i64, p, [shl, j, 3], [sar, [shl, [load, i64, p, [shl, j, 3]], 3], 3]],
                                    ['set!', j, ['+', j, 1]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_pq_ntt_hw",
            [[q, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                ret,
                [
                    call,
                    "rt_ntt_avx2",
                    q,
                    mode,
                    [
                        'if',
                        ['<', mode, 2],
                        ['val->i64', [data, "rt_d_mldsa_zeta"]],
                        ['val->i64', [data, "rt_d_mlkem_zeta"]]
                    ],
                    ['val->i64', [data, "rt_d_pq_ntt_aux"]]
                ]
            ]
        ]
    ].

%% `i64-vec-ntt` entrypoints: argument checks, the copying `rt_b_` form and the in-place `rt_fbip_` form.
% local
xa_air_rt_w1d_pq_ntt_builtins() ->
    [
        [
            routine,
            "rt_w1d_pq_ntt_chk",
            [[v, val], [mode, val], [o, val], [n, val]],
            '->',
            [i64],
            [
                'let',
                [
                    [wv, i64, ['val->i64', v]],
                    [wm, i64, ['val->i64', mode]],
                    [wo, i64, ['val->i64', o]],
                    [wn, i64, ['val->i64', n]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wv, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wv], -5], 248], 136]],
                    [progn, ['call-void', "rt_err_not_i64v", wv], [ret, 0]]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', wm, ['or', wo, wn]], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, 0]]
                ],
                [
                    'let',
                    [
                        [m, i64, [sar, wm, 3]],
                        [off, i64, [sar, wo, 3]],
                        [cnt, i64, [sar, wn, 3]],
                        [len, i64, [load, i64, ['i64->ptr', wv], 3]]
                    ],
                    [
                        'if',
                        ['or', ['u>', m, 3], ['or', ['u>', off, len], ['u>', cnt, [shr, ['-', len, off], 8]]]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_pq_ntt_bad"]], [ret, 0]]
                    ],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_i64v_inplace",
            [[v, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[wv, i64, ['val->i64', v]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', sandbox], 2],
                        ['!=', ['and', wv, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', wv], -5], 248], 136]
                    ],
                    [ret, 0]
                ],
                [ret, [call, "rt_w1d_vec_writable", ['-', wv, 5]]]
            ]
        ],
        [
            routine,
            "rt_b_i64_vec_ntt",
            [[v, val], [mode, val], [o, val], [n, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_pq_ntt_chk", v, mode, o, n], 0], [ret, [nil]]],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                ['call-void', "rt_w1d_sb_charge", ['+', 1, [shl, [sar, ['val->i64', n], 3], 5]]]
            ],
            [
                'let*',
                [
                    [cnt, i64, [load, i64, ['i64->ptr', ['val->i64', v]], 3]],
                    [totb, i64, ['+', 16, [shl, cnt, 3]]],
                    [pc, i64, [call, "rt_alloc", totb]]
                ],
                [memcpy, ['i64->ptr', pc], ['i64->ptr', ['-', ['val->i64', v], 5]], totb],
                [
                    store,
                    i64,
                    ['i64->ptr', pc],
                    0,
                    ['and', [load, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], 0], -5]
                ],
                [
                    'call-void',
                    "rt_w1d_pq_ntt_run",
                    ['+', ['+', pc, 16], [shl, [sar, ['val->i64', o], 3], 3]],
                    [sar, ['val->i64', mode], 3],
                    [sar, ['val->i64', n], 3]
                ],
                [ret, ['i64->val', ['or', pc, 5]]]
            ]
        ],
        [
            routine,
            "rt_fbip_i64_vec_ntt",
            [[v, val], [mode, val], [o, val], [n, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_i64v_inplace", v], 0], [tailcall, "rt_b_i64_vec_ntt", v, mode, o, n]],
            ['if', ['==', [call, "rt_w1d_pq_ntt_chk", v, mode, o, n], 0], [ret, [nil]]],
            [
                'call-void',
                "rt_w1d_pq_ntt_run",
                ['+', ['+', ['val->i64', v], 11], [shl, [sar, ['val->i64', o], 3], 3]],
                [sar, ['val->i64', mode], 3],
                [sar, ['val->i64', n], 3]
            ],
            [ret, v]
        ]
    ].

%% NTT-domain products (`i64-vec-pqmul`): every i64 product and sum is wrapped to 61 bits (sar (shl x 3) 3) before each
%% shift, so the results equal the wrapping fixnum arithmetic of crypto_mldsa_ntt/product-at and the deferred
%% BaseCaseMultiply of crypto_mlkem_ntt/basemul-acc-at bit for bit on every input; loop bounds, offsets and twiddles
%% are public.
% local
xa_air_rt_w1d_pqmul_sw() ->
    [
        [
            routine,
            "rt_w1d_pqmul_dsa",
            [[dp, i64], [ap, i64], [bp, i64], [acc, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[d, ptr, ['i64->ptr', dp]], [a, ptr, ['i64->ptr', ap]], [b, ptr, ['i64->ptr', bp]], [i, i64, 0]],
                [
                    while,
                    ['<', i, 2048],
                    [
                        'let*',
                        [
                            [p, i64, ['*', [load, i64, a, i], [load, i64, b, i]]],
                            [s, i64, ['-', ['xor', ['and', p, 4294967295], 2147483648], 2147483648]],
                            [t0, i64, ['-', ['xor', ['and', ['*', s, 58728449], 4294967295], 2147483648], 2147483648]],
                            [m, i64, [sar, [sar, [shl, ['-', p, ['*', t0, 8380417]], 3], 3], 32]]
                        ],
                        [
                            'if',
                            ['==', acc, 0],
                            [store, i64, d, i, m],
                            [
                                'let*',
                                [[x, i64, ['+', m, [load, i64, d, i]]], [q, i64, [sar, [sar, [shl, ['+', x, 4194304], 3], 3], 23]]],
                                [store, i64, d, i, [sar, [shl, ['-', x, ['*', q, 8380417]], 3], 3]]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 8]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_pqmul_kem",
            [[dp, i64], [ap, i64], [bp, i64], [k, i64], [asb, i64], [zt, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[d, ptr, ['i64->ptr', dp]], [z, ptr, ['i64->ptr', zt]], [p, i64, 0]],
                [
                    while,
                    ['<', p, 128],
                    [
                        'let*',
                        [
                            [zz, i64, [sext, i64, [load, i32, z, [shl, ['+', 64, [shr, p, 1]], 2]]]],
                            [zv, i64, ['if', ['==', ['and', p, 1], 0], zz, ['-', 0, zz]]],
                            [off, i64, [shl, p, 4]],
                            [s00, i64, 0],
                            [s11, i64, 0],
                            [s01, i64, 0],
                            [j, i64, 0]
                        ],
                        [
                            while,
                            ['<', j, k],
                            [
                                'let*',
                                [
                                    [aj, ptr, ['i64->ptr', ['+', ap, ['+', ['*', j, asb], off]]]],
                                    [bj, ptr, ['i64->ptr', ['+', bp, ['+', [shl, j, 11], off]]]],
                                    [a0, i64, [load, i64, aj, 0]],
                                    [a1, i64, [load, i64, aj, 8]],
                                    [b0, i64, [load, i64, bj, 0]],
                                    [b1, i64, [load, i64, bj, 8]]
                                ],
                                ['set!', s00, ['+', s00, ['*', a0, b0]]],
                                ['set!', s11, ['+', s11, ['*', a1, b1]]],
                                ['set!', s01, ['+', s01, ['+', ['*', a0, b1], ['*', a1, b0]]]]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ],
                        [
                            'let*',
                            [
                                [x1, i64, [sar, [shl, s01, 3], 3]],
                                [t1, i64, ['-', ['xor', ['and', ['*', x1, 62209], 65535], 32768], 32768]],
                                [y, i64, [sar, [shl, s11, 3], 3]],
                                [ty, i64, ['-', ['xor', ['and', ['*', y, 62209], 65535], 32768], 32768]],
                                [my, i64, [sar, [sar, [shl, ['-', y, ['*', ty, 3329]], 3], 3], 16]],
                                [x0, i64, [sar, [shl, ['+', s00, ['*', my, zv]], 3], 3]],
                                [t0, i64, ['-', ['xor', ['and', ['*', x0, 62209], 65535], 32768], 32768]]
                            ],
                            [store, i64, d, off, [sar, [sar, [shl, ['-', x0, ['*', t0, 3329]], 3], 3], 16]],
                            [store, i64, d, ['+', off, 8], [sar, [sar, [shl, ['-', x1, ['*', t1, 3329]], 3], 3], 16]]
                        ]
                    ],
                    ['set!', p, ['+', p, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_pqmul_run",
            [[dl, i64], [al, i64], [bl, i64], [spec, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [mode, i64, ['and', spec, 3]],
                    [k, i64, ['and', [shr, spec, 2], 7]],
                    [asb, i64, [shl, ['and', [shr, spec, 21], 255], 11]],
                    [dp, i64, ['+', dl, [shl, ['and', [shr, spec, 5], 255], 11]]],
                    [ap, i64, ['+', al, [shl, ['and', [shr, spec, 13], 255], 11]]],
                    [bp, i64, ['+', bl, [shl, ['and', [shr, spec, 29], 255], 11]]],
                    [done, i64, 0]
                ],
                [
                    'if',
                    ['!=', ['and', [call, "rt_w1d_pqc_hw_flags"], 2], 0],
                    [
                        'set!',
                        done,
                        [
                            call,
                            "rt_pqmul_avx2",
                            dp,
                            ap,
                            bp,
                            ['if', ['<', mode, 2], mode, ['or', 2, [shl, k, 2]]],
                            asb,
                            ['val->i64', [data, "rt_d_pq_mul_zeta"]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', done, 0],
                    [
                        'if',
                        ['<', mode, 2],
                        ['call-void', "rt_w1d_pqmul_dsa", dp, ap, bp, mode],
                        ['call-void', "rt_w1d_pqmul_kem", dp, ap, bp, k, asb, ['val->i64', [data, "rt_d_mlkem_zeta"]]]
                    ]
                ]
            ]
        ]
    ].

%% `i64-vec-pqmul` entrypoints: argument checks, the copying `rt_b_` form and the in-place `rt_fbip_` form.
% local
xa_air_rt_w1d_pqmul_builtins() ->
    [
        [
            routine,
            "rt_w1d_pqmul_chk",
            [[d, val], [a, val], [b, val], [spec, val]],
            '->',
            [i64],
            [
                'let',
                [
                    [wd, i64, ['val->i64', d]],
                    [wa, i64, ['val->i64', a]],
                    [wb, i64, ['val->i64', b]],
                    [ws, i64, ['val->i64', spec]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wd, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wd], -5], 248], 136]],
                    [progn, ['call-void', "rt_err_not_i64v", wd], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wa, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wa], -5], 248], 136]],
                    [progn, ['call-void', "rt_err_not_i64v", wa], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wb, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wb], -5], 248], 136]],
                    [progn, ['call-void', "rt_err_not_i64v", wb], [ret, 0]]
                ],
                ['if', ['!=', ['and', ws, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, 0]]],
                [
                    'let*',
                    [
                        [sp, i64, [sar, ws, 3]],
                        [mode, i64, ['and', sp, 3]],
                        [k, i64, ['if', ['<', mode, 2], 1, ['and', [shr, sp, 2], 7]]],
                        [o, i64, [shl, ['and', [shr, sp, 5], 255], 8]],
                        [ao, i64, [shl, ['and', [shr, sp, 13], 255], 8]],
                        [as, i64, [shl, ['and', [shr, sp, 21], 255], 8]],
                        [bo, i64, [shl, ['and', [shr, sp, 29], 255], 8]]
                    ],
                    [
                        'if',
                        ['or', ['u>', sp, 137438953471], ['or', ['==', mode, 3], ['==', k, 0]]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_pq_mul_bad"]], [ret, 0]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['u>', ['+', o, 256], [load, i64, ['i64->ptr', wd], 3]],
                            [
                                'or',
                                ['u>', ['+', ao, ['+', ['*', ['-', k, 1], as], 256]], [load, i64, ['i64->ptr', wa], 3]],
                                ['u>', ['+', bo, [shl, k, 8]], [load, i64, ['i64->ptr', wb], 3]]
                            ]
                        ],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_pq_mul_bad"]], [ret, 0]]
                    ],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_b_i64_vec_pqmul",
            [[d, val], [a, val], [b, val], [spec, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_pqmul_chk", d, a, b, spec], 0], [ret, [nil]]],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 64]],
            [
                'let*',
                [
                    [cnt, i64, [load, i64, ['i64->ptr', ['val->i64', d]], 3]],
                    [totb, i64, ['+', 16, [shl, cnt, 3]]],
                    [pc, i64, [call, "rt_alloc", totb]]
                ],
                [memcpy, ['i64->ptr', pc], ['i64->ptr', ['-', ['val->i64', d], 5]], totb],
                [
                    store,
                    i64,
                    ['i64->ptr', pc],
                    0,
                    ['and', [load, i64, ['i64->ptr', ['-', ['val->i64', d], 5]], 0], -5]
                ],
                [
                    'call-void',
                    "rt_w1d_pqmul_run",
                    ['+', pc, 16],
                    ['+', ['val->i64', a], 11],
                    ['+', ['val->i64', b], 11],
                    [sar, ['val->i64', spec], 3]
                ],
                [ret, ['i64->val', ['or', pc, 5]]]
            ]
        ],
        [
            routine,
            "rt_fbip_i64_vec_pqmul",
            [[d, val], [a, val], [b, val], [spec, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_i64v_inplace", d], 0], [tailcall, "rt_b_i64_vec_pqmul", d, a, b, spec]],
            ['if', ['==', [call, "rt_w1d_pqmul_chk", d, a, b, spec], 0], [ret, [nil]]],
            [
                'call-void',
                "rt_w1d_pqmul_run",
                ['+', ['val->i64', d], 11],
                ['+', ['val->i64', a], 11],
                ['+', ['val->i64', b], 11],
                [sar, ['val->i64', spec], 3]
            ],
            [ret, d]
        ]
    ].

%% Complete NTT and NTT-domain product routine list merged into `xa-air-rt-w1d-aead-routines`.
xa_air_rt_w1d_pq_ntt_routines() ->
    xa_append_fast(
        xa_air_rt_w1d_pq_ntt_sw(),
        xa_append_fast(
            xa_air_rt_w1d_pq_ntt_hw(),
            xa_append_fast(
                xa_air_rt_w1d_pq_ntt_builtins(),
                xa_append_fast(xa_air_rt_w1d_pqmul_sw(), xa_air_rt_w1d_pqmul_builtins())
            )
        )
    ).

%% FIPS 180-4 SHA-512 round constants K[0..79] as (low32 high32) halves (Stage-0 never builds a 64-bit literal).
xa_air_rt_w1d_sha512_k_halves() ->
    [
        [3609767458, 1116352408],
        [602891725, 1899447441],
        [3964484399, 3049323471],
        [2173295548, 3921009573],
        [4081628472, 961987163],
        [3053834265, 1508970993],
        [2937671579, 2453635748],
        [3664609560, 2870763221],
        [2734883394, 3624381080],
        [1164996542, 310598401],
        [1323610764, 607225278],
        [3590304994, 1426881987],
        [4068182383, 1925078388],
        [991336113, 2162078206],
        [633803317, 2614888103],
        [3479774868, 3248222580],
        [2666613458, 3835390401],
        [944711139, 4022224774],
        [2341262773, 264347078],
        [2007800933, 604807628],
        [1495990901, 770255983],
        [1856431235, 1249150122],
        [3175218132, 1555081692],
        [2198950837, 1996064986],
        [3999719339, 2554220882],
        [766784016, 2821834349],
        [2566594879, 2952996808],
        [3203337956, 3210313671],
        [1034457026, 3336571891],
        [2466948901, 3584528711],
        [3758326383, 113926993],
        [168717936, 338241895],
        [1188179964, 666307205],
        [1546045734, 773529912],
        [1522805485, 1294757372],
        [2643833823, 1396182291],
        [2343527390, 1695183700],
        [1014477480, 1986661051],
        [1206759142, 2177026350],
        [344077627, 2456956037],
        [1290863460, 2730485921],
        [3158454273, 2820302411],
        [3505952657, 3259730800],
        [106217008, 3345764771],
        [3606008344, 3516065817],
        [1432725776, 3600352804],
        [1467031594, 4094571909],
        [851169720, 275423344],
        [3100823752, 430227734],
        [1363258195, 506948616],
        [3750685593, 659060556],
        [3785050280, 883997877],
        [3318307427, 958139571],
        [3812723403, 1322822218],
        [2003034995, 1537002063],
        [3602036899, 1747873779],
        [1575990012, 1955562222],
        [1125592928, 2024104815],
        [2716904306, 2227730452],
        [442776044, 2361852424],
        [593698344, 2428436474],
        [3733110249, 2756734187],
        [2999351573, 3204031479],
        [3815920427, 3329325298],
        [3928383900, 3391569614],
        [566280711, 3515267271],
        [3454069534, 3940187606],
        [4000239992, 4118630271],
        [1914138554, 116418474],
        [2731055270, 174292421],
        [3203993006, 289380356],
        [320620315, 460393269],
        [587496836, 685471733],
        [1086792851, 852142971],
        [365543100, 1017036298],
        [2618297676, 1126000580],
        [3409855158, 1288033470],
        [4234509866, 1501505948],
        [987167468, 1607167915],
        [1246189591, 1816402316]
    ].

%% SHA-512 initial hash value H(0) as (low32 high32) halves.
xa_air_rt_w1d_sha512_iv_halves() ->
    [
        [4089235720, 1779033703],
        [2227873595, 3144134277],
        [4271175723, 1013904242],
        [1595750129, 2773480762],
        [2917565137, 1359893119],
        [725511199, 2600822924],
        [4215389547, 528734635],
        [327033209, 1541459225]
    ].

%% SHA-384 initial hash value H(0) as (low32 high32) halves.
xa_air_rt_w1d_sha384_iv_halves() ->
    [
        [3238371032, 3418070365],
        [914150663, 1654270250],
        [812702999, 2438529370],
        [4144912697, 355462360],
        [4290775857, 1731405415],
        [1750603025, 2394180231],
        [1694076839, 3675008525],
        [3204075428, 1203062813]
    ].

%% SHA-512 data: round constants, both initial hash values (little-endian u64 slots) and the lazy HW flag word.
xa_air_rt_w1d_sha512_data() ->
    [
        [data, "rt_d_sha512_k", "raw", xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_sha512_k_halves(), nil)],
        [data, "rt_d_sha512_iv", "raw", xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_sha512_iv_halves(), nil)],
        [data, "rt_d_sha384_iv", "raw", xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_sha384_iv_halves(), nil)],
        [data, "rt_d_sha512_hw_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]]
    ].

%% 64-bit rotate right of the expression `x` by the constant `n`.
xa_air_rt_w1d_rotr64(X, N) ->
    ['or', [shr, X, N], [shl, X, (64 - N)]].

%% Bindings producing the message word `w0` for round position `idx` (0..15): a big-endian block load, or with
%% `is-sched` the schedule W[t] = s1(W[t-2]) + W[t-7] + s0(W[t-15]) + W[t-16] over the rolling 16-word buffer `wp`.
xa_air_rt_w1d_sha512_w(Idx, IsSched) ->
    case al_truthy(IsSched) of
        true ->
            [
                [y15, i64, [load, i64, wp, (8 * al_mod((Idx + 1), 16))]],
                [y2, i64, [load, i64, wp, (8 * al_mod((Idx + 14), 16))]],
                [
                    w0,
                    i64,
                    [
                        '+',
                        [load, i64, wp, (8 * Idx)],
                        [load, i64, wp, (8 * al_mod((Idx + 9), 16))],
                        ['xor', xa_air_rt_w1d_rotr64(y15, 1), xa_air_rt_w1d_rotr64(y15, 8), [shr, y15, 7]],
                        ['xor', xa_air_rt_w1d_rotr64(y2, 19), xa_air_rt_w1d_rotr64(y2, 61), [shr, y2, 6]]
                    ]
                ]
            ];
        false -> [[w0, i64, [bswap64, [load, i64, bp, (8 * Idx)]]]]
    end.

%% One unrolled SHA-512 round at position `idx` over the rotating state variable names `sv` (a..h).
xa_air_rt_w1d_sha512_round_form(Idx, IsSched, Sv) ->
    Va = al_nth(0, Sv),
    Vb = al_nth(1, Sv),
    Vc = al_nth(2, Sv),
    Vd = al_nth(3, Sv),
    Ve = al_nth(4, Sv),
    Vf = al_nth(5, Sv),
    Vg = al_nth(6, Sv),
    Vh = al_nth(7, Sv),
    [
        'let*',
        (xa_air_rt_w1d_sha512_w(Idx, IsSched) ++ [
            [
                t1,
                i64,
                [
                    '+',
                    Vh,
                    ['xor', xa_air_rt_w1d_rotr64(Ve, 14), xa_air_rt_w1d_rotr64(Ve, 18), xa_air_rt_w1d_rotr64(Ve, 41)]
                ]
            ]
        ]),
        [store, i64, wp, (Idx * 8), w0],
        ['set!', t1, ['+', t1, ['xor', Vg, ['and', Ve, ['xor', Vf, Vg]]], [load, i64, kp, (Idx * 8)], w0]],
        ['set!', Vd, ['+', Vd, t1]],
        [
            'set!',
            Vh,
            [
                '+',
                t1,
                ['xor', xa_air_rt_w1d_rotr64(Va, 28), xa_air_rt_w1d_rotr64(Va, 34), xa_air_rt_w1d_rotr64(Va, 39)],
                ['or', ['and', Va, Vb], ['and', Vc, ['or', Va, Vb]]]
            ]
        ]
    ].

%% 16 consecutive SHA-512 round forms from position `idx`, rotating the state variable names each round.
xa_air_rt_w1d_sha512_rounds(Idx, IsSched, Sv, Acc) ->
    case (Idx >= 16) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_rt_w1d_sha512_rounds(
                (Idx + 1),
                IsSched,
                [
                    al_nth(7, Sv),
                    al_nth(0, Sv),
                    al_nth(1, Sv),
                    al_nth(2, Sv),
                    al_nth(3, Sv),
                    al_nth(4, Sv),
                    al_nth(5, Sv),
                    al_nth(6, Sv)
                ],
                al_cons(xa_air_rt_w1d_sha512_round_form(Idx, IsSched, Sv), Acc)
            )
    end.

%% Portable `rt_w1d_sha512_block_sw(st, blk, kp)`: one 128-byte block, rounds 0..15 from the block then 4 x 16
%% scheduled rounds, with the round constants at `kp`.
xa_air_rt_w1d_sha512_block_routine() ->
    Sv = [a, b, c, d, e, f, g, h],
    [
        routine,
        "rt_w1d_sha512_block_sw",
        [[st, ptr], [blk, i64], [kp0, ptr]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [
                [wp, ptr, [alloca, 128]],
                [bp, ptr, ['i64->ptr', blk]],
                [kp, ptr, kp0],
                [a, i64, [load, i64, st, 0]],
                [b, i64, [load, i64, st, 8]],
                [c, i64, [load, i64, st, 16]],
                [d, i64, [load, i64, st, 24]],
                [e, i64, [load, i64, st, 32]],
                [f, i64, [load, i64, st, 40]],
                [g, i64, [load, i64, st, 48]],
                [h, i64, [load, i64, st, 56]],
                ['rem', i64, 4]
            ],
            al_cons(progn, xa_air_rt_w1d_sha512_rounds(0, nil, Sv, nil)),
            [
                while,
                ['>', 'rem', 0],
                [progn | al_cons(['set!', kp, ['ptr+', kp, 128]], (xa_air_rt_w1d_sha512_rounds(0, true, Sv, nil) ++ [['set!', 'rem', ['-', 'rem', 1]]]))]
            ],
            [store, i64, st, 0, ['+', [load, i64, st, 0], a]],
            [store, i64, st, 8, ['+', [load, i64, st, 8], b]],
            [store, i64, st, 16, ['+', [load, i64, st, 16], c]],
            [store, i64, st, 24, ['+', [load, i64, st, 24], d]],
            [store, i64, st, 32, ['+', [load, i64, st, 32], e]],
            [store, i64, st, 40, ['+', [load, i64, st, 40], f]],
            [store, i64, st, 48, ['+', [load, i64, st, 48], g]],
            [store, i64, st, 56, ['+', [load, i64, st, 56], h]],
            ['call-void', "rt_w1d_aead_zero_buf", wp, 128]
        ]
    ].

%% SHA-512 multi-block driver, padding/finalization and the `bytes-sha512` / `bytes-sha384` builtin entrypoints.
% local
xa_air_rt_w1d_sha512_drivers() ->
    [
        [
            routine,
            "rt_w1d_sha512_hw_flags",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[p, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha512_hw_flags"]]]], [f, i64, [load, i64, p, 0]]],
                ['if', ['!=', f, 0], [ret, f]],
                ['let', [[v, i64, [call, "rt_sha512_hw_probe", 0]]], [store, i64, p, 0, v], [ret, v]]
            ]
        ],
        [
            routine,
            "rt_w1d_sha512_blocks",
            [[st, ptr], [blk, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [kp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha512_k"]]]],
                    [fl, i64, [call, "rt_w1d_sha512_hw_flags"]],
                    [i, i64, 0]
                ],
                [
                    'if',
                    ['and', ['>', n, 0], ['!=', ['and', fl, 4], 0]],
                    [
                        'if',
                        ['==', [call, "rt_sha512_blocks_avx512", ['ptr->i64', st], blk, n, ['ptr->i64', kp]], 1],
                        ['set!', i, n]
                    ]
                ],
                [
                    'if',
                    ['and', ['<', i, n], ['!=', ['and', fl, 2], 0]],
                    [
                        'if',
                        ['==', [call, "rt_sha512_blocks_hw", ['ptr->i64', st], blk, n, ['ptr->i64', kp]], 1],
                        ['set!', i, n]
                    ]
                ],
                [
                    while,
                    ['<', i, n],
                    ['call-void', "rt_w1d_sha512_block_sw", st, ['+', blk, [shl, i, 7]], kp],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sha512_raw",
            [[mp, i64], [mlen, i64], [op, i64], [olen, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [
                        iv,
                        ptr,
                        [
                            'i64->ptr',
                            [
                                'if',
                                ['==', olen, 48],
                                ['val->i64', [data, "rt_d_sha384_iv"]],
                                ['val->i64', [data, "rt_d_sha512_iv"]]
                            ]
                        ]
                    ],
                    [scr, ptr, [alloca, 320]],
                    [st, ptr, scr],
                    [blk, ptr, ['ptr+', scr, 64]],
                    [nfull, i64, [shr, mlen, 7]],
                    ['rem', i64, ['and', mlen, 127]],
                    [i, i64, 0]
                ],
                [memcpy, st, iv, 64],
                ['call-void', "rt_w1d_sha512_blocks", st, mp, nfull],
                [memset, blk, [trunc, i8, 0], 256],
                [memcpy, blk, ['i64->ptr', ['+', mp, [shl, nfull, 7]]], 'rem'],
                [store, i8, blk, 'rem', [trunc, i8, 128]],
                [
                    'let',
                    [[nb, i64, ['if', ['>=', 'rem', 112], 2, 1]]],
                    [store, i64, blk, ['-', [shl, nb, 7], 16], [bswap64, [shr, mlen, 61]]],
                    [store, i64, blk, ['-', [shl, nb, 7], 8], [bswap64, [shl, mlen, 3]]],
                    ['call-void', "rt_w1d_sha512_blocks", st, ['ptr->i64', blk], nb]
                ],
                [
                    'let',
                    [[o, ptr, ['i64->ptr', op]]],
                    [while, ['<', i, olen], [store, i64, o, i, [bswap64, [load, i64, st, i]]], ['set!', i, ['+', i, 8]]]
                ],
                [memset, scr, [trunc, i8, 0], 320]
            ]
        ],
        [
            routine,
            "rt_w1d_sha512_str",
            [[s, val], [olen, i64]],
            '->',
            [val],
            [
                'let',
                [[ws, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, [load, i64, ['i64->ptr', ['-', ws, 2]], 8], 7]]]
                ],
                [
                    'let*',
                    [[out, val, [call, "rt_str_alloc", olen]], [os, i64, ['-', ['val->i64', s], 2]]],
                    [
                        'call-void',
                        "rt_w1d_sha512_raw",
                        ['+', os, 16],
                        [load, i64, ['i64->ptr', os], 8],
                        ['+', ['-', ['val->i64', out], 2], 16],
                        olen
                    ],
                    [ret, out]
                ]
            ]
        ],
        [routine, "rt_b_bytes_sha512", [[s, val]], '->', [val], [tailcall, "rt_w1d_sha512_str", s, 64]],
        [routine, "rt_b_bytes_sha384", [[s, val]], '->', [val], [tailcall, "rt_w1d_sha512_str", s, 48]]
    ].

%% Complete SHA-512 / SHA-384 routine list merged into `xa-air-rt-w1d-aead-routines`.
xa_air_rt_w1d_sha512_routines() ->
    al_cons(xa_air_rt_w1d_sha512_block_routine(), xa_air_rt_w1d_sha512_drivers()).

%% The cached ECC HW flag word and the field VM error string.
xa_air_rt_w1d_ecc_data() ->
    [
        [data, "rt_d_ecc_hw_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
        [data, "rt_d_ecc_bad", "string", "i64-vec-ecc: invalid instruction, lane range or code range\n"]
    ].

%% Portable 4 x 64-bit field arithmetic (part 1): 8-word schoolbook product and GF(2^255 - 19) fold/reduce.
% local
xa_air_rt_w1d_ecc_arith_lo() ->
    [
        [
            routine,
            "rt_w1d_ecc_prod",
            [[tp, i64], [ap, i64], [bp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[true, ptr, ['i64->ptr', tp]], [a, ptr, ['i64->ptr', ap]], [b, ptr, ['i64->ptr', bp]], [i, i64, 0]],
                [store, i64, true, 0, 0],
                [store, i64, true, 8, 0],
                [store, i64, true, 16, 0],
                [store, i64, true, 24, 0],
                [
                    while,
                    ['<', i, 32],
                    [
                        'let',
                        [[bi, i64, [load, i64, b, i]], [c, i64, 0], [j, i64, 0]],
                        [
                            while,
                            ['<', j, 32],
                            [
                                'let*',
                                [
                                    [aj, i64, [load, i64, a, j]],
                                    [x, i64, [load, i64, true, ['+', i, j]]],
                                    [s, i64, ['+', x, ['*', aj, bi]]],
                                    [s2, i64, ['+', s, c]]
                                ],
                                [store, i64, true, ['+', i, j], s2],
                                [
                                    'set!',
                                    c,
                                    ['+', [umulh, aj, bi], ['+', [select, ['u<', s, x], 1, 0], [select, ['u<', s2, s], 1, 0]]]
                                ]
                            ],
                            ['set!', j, ['+', j, 8]]
                        ],
                        [store, i64, true, ['+', i, 32], c]
                    ],
                    ['set!', i, ['+', i, 8]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_fold25519",
            [[dp, i64], [k, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[d, ptr, ['i64->ptr', dp]], [c, i64, k], [r, i64, 0]],
                [
                    while,
                    ['<', r, 2],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['<', i, 32],
                            [
                                'let',
                                [[s, i64, ['+', [load, i64, d, i], c]]],
                                [store, i64, d, i, s],
                                ['set!', c, [select, ['u<', s, c], 1, 0]]
                            ],
                            ['set!', i, ['+', i, 8]]
                        ]
                    ],
                    ['set!', c, ['*', c, 38]],
                    ['set!', r, ['+', r, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_unfold25519",
            [[dp, i64], [k, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[d, ptr, ['i64->ptr', dp]], [c, i64, k], [r, i64, 0]],
                [
                    while,
                    ['<', r, 2],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['<', i, 32],
                            [
                                'let',
                                [[x, i64, [load, i64, d, i]]],
                                [store, i64, d, i, ['-', x, c]],
                                ['set!', c, [select, ['u<', x, c], 1, 0]]
                            ],
                            ['set!', i, ['+', i, 8]]
                        ]
                    ],
                    ['set!', c, ['*', c, 38]],
                    ['set!', r, ['+', r, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_red25519",
            [[dp, i64], [tp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[d, ptr, ['i64->ptr', dp]], [true, ptr, ['i64->ptr', tp]], [c, i64, 0], [i, i64, 0]],
                [
                    while,
                    ['<', i, 32],
                    [
                        'let*',
                        [
                            [h, i64, [load, i64, true, ['+', i, 32]]],
                            [x, i64, [load, i64, true, i]],
                            [s, i64, ['+', x, ['*', h, 38]]],
                            [s2, i64, ['+', s, c]]
                        ],
                        [store, i64, d, i, s2],
                        [
                            'set!',
                            c,
                            ['+', [umulh, h, 38], ['+', [select, ['u<', s, x], 1, 0], [select, ['u<', s2, s], 1, 0]]]
                        ]
                    ],
                    ['set!', i, ['+', i, 8]]
                ],
                ['call-void', "rt_w1d_ecc_fold25519", dp, ['*', c, 38]]
            ]
        ]
    ].

%% Portable 4 x 64-bit field arithmetic (part 2): P-256 Montgomery reduction (m = t[i] since -p^-1 = 1 mod 2^64)
%% and portable add, sub, mul, sqr entrypoints.
% local
xa_air_rt_w1d_ecc_arith_hi() ->
    [
        [
            routine,
            "rt_w1d_ecc_pw",
            [[i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                ret,
                [
                    select,
                    ['==', i, 0],
                    -1,
                    [select, ['==', i, 1], 4294967295, [select, ['==', i, 2], 0, -4294967295]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_csubp",
            [[dp, i64], [sp, i64], [top, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [d, ptr, ['i64->ptr', dp]],
                    [s, ptr, ['i64->ptr', sp]],
                    [u, ptr, [alloca, 32]],
                    [w, i64, 0],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, 4],
                    [
                        'let*',
                        [
                            [x, i64, [load, i64, s, [shl, i, 3]]],
                            [pj, i64, [call, "rt_w1d_ecc_pw", i]],
                            [y, i64, ['-', x, pj]]
                        ],
                        [store, i64, u, [shl, i, 3], ['-', y, w]],
                        ['set!', w, ['+', [select, ['u<', x, pj], 1, 0], [select, ['u<', y, w], 1, 0]]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'let',
                    [[keep, i64, ['-', 0, [select, ['u<', top, w], 1, 0]]], [j, i64, 0]],
                    [
                        while,
                        ['<', j, 32],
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
            "rt_w1d_ecc_redp256",
            [[dp, i64], [tp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[true, ptr, ['i64->ptr', tp]], [top, i64, 0], [i, i64, 0]],
                [
                    while,
                    ['<', i, 4],
                    [
                        'let',
                        [[m, i64, [load, i64, true, [shl, i, 3]]], [c, i64, 0], [j, i64, 0]],
                        [
                            while,
                            ['<', j, 4],
                            [
                                'let*',
                                [
                                    [pj, i64, [call, "rt_w1d_ecc_pw", j]],
                                    [o, i64, [shl, ['+', i, j], 3]],
                                    [x, i64, [load, i64, true, o]],
                                    [s, i64, ['+', x, ['*', m, pj]]],
                                    [s2, i64, ['+', s, c]]
                                ],
                                [store, i64, true, o, s2],
                                [
                                    'set!',
                                    c,
                                    ['+', [umulh, m, pj], ['+', [select, ['u<', s, x], 1, 0], [select, ['u<', s2, s], 1, 0]]]
                                ]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ],
                        [
                            'let',
                            [[k, i64, [shl, ['+', i, 4], 3]]],
                            [
                                while,
                                ['<', k, 64],
                                [
                                    'let',
                                    [[s, i64, ['+', [load, i64, true, k], c]]],
                                    [store, i64, true, k, s],
                                    ['set!', c, [select, ['u<', s, c], 1, 0]]
                                ],
                                ['set!', k, ['+', k, 8]]
                            ]
                        ],
                        ['set!', top, ['+', top, c]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                ['call-void', "rt_w1d_ecc_csubp", dp, ['+', tp, 32], top]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_add",
            [[dp, i64], [ap, i64], [bp, i64], [f, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [d, ptr, ['i64->ptr', dp]],
                    [a, ptr, ['i64->ptr', ap]],
                    [b, ptr, ['i64->ptr', bp]],
                    [c, i64, 0],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, 32],
                    [
                        'let*',
                        [[x, i64, [load, i64, a, i]], [s, i64, ['+', x, [load, i64, b, i]]], [s2, i64, ['+', s, c]]],
                        [store, i64, d, i, s2],
                        ['set!', c, ['+', [select, ['u<', s, x], 1, 0], [select, ['u<', s2, s], 1, 0]]]
                    ],
                    ['set!', i, ['+', i, 8]]
                ],
                [
                    'if',
                    ['==', f, 0],
                    ['call-void', "rt_w1d_ecc_fold25519", dp, ['*', c, 38]],
                    ['call-void', "rt_w1d_ecc_csubp", dp, dp, c]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_sub",
            [[dp, i64], [ap, i64], [bp, i64], [f, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [d, ptr, ['i64->ptr', dp]],
                    [a, ptr, ['i64->ptr', ap]],
                    [b, ptr, ['i64->ptr', bp]],
                    [w, i64, 0],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, 32],
                    [
                        'let*',
                        [[x, i64, [load, i64, a, i]], [y, i64, [load, i64, b, i]], [z, i64, ['-', x, y]]],
                        [store, i64, d, i, ['-', z, w]],
                        ['set!', w, ['+', [select, ['u<', x, y], 1, 0], [select, ['u<', z, w], 1, 0]]]
                    ],
                    ['set!', i, ['+', i, 8]]
                ],
                [
                    'if',
                    ['==', f, 0],
                    ['call-void', "rt_w1d_ecc_unfold25519", dp, ['*', w, 38]],
                    [
                        'let',
                        [[m, i64, ['-', 0, w]], [c, i64, 0], [j, i64, 0]],
                        [
                            while,
                            ['<', j, 4],
                            [
                                'let*',
                                [
                                    [x, i64, [load, i64, d, [shl, j, 3]]],
                                    [s, i64, ['+', x, ['and', m, [call, "rt_w1d_ecc_pw", j]]]],
                                    [s2, i64, ['+', s, c]]
                                ],
                                [store, i64, d, [shl, j, 3], s2],
                                ['set!', c, ['+', [select, ['u<', s, x], 1, 0], [select, ['u<', s2, s], 1, 0]]]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_mul",
            [[dp, i64], [ap, i64], [bp, i64], [f, i64], [tp, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_w1d_ecc_prod", tp, ap, bp],
            [
                'if',
                ['==', f, 0],
                ['call-void', "rt_w1d_ecc_red25519", dp, tp],
                ['call-void', "rt_w1d_ecc_redp256", dp, tp]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_sqr",
            [[dp, i64], [ap, i64], [n, i64], [f, i64], [tp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[src, i64, ap], [k, i64, 0]],
                [
                    while,
                    ['<', k, n],
                    ['call-void', "rt_w1d_ecc_prod", tp, src, src],
                    [
                        'if',
                        ['==', f, 0],
                        ['call-void', "rt_w1d_ecc_red25519", dp, tp],
                        ['call-void', "rt_w1d_ecc_redp256", dp, tp]
                    ],
                    ['set!', src, dp],
                    ['set!', k, ['+', k, 1]]
                ]
            ]
        ]
    ].

%% Slot moves and conversions of the field VM: masked swap / move / table scan, limb packing and canonical unpacking.
% local
xa_air_rt_w1d_ecc_moves() ->
    [
        [
            routine,
            "rt_w1d_ecc_cswap",
            [[ap, i64], [bp, i64], [n, i64], [m, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[a, ptr, ['i64->ptr', ap]], [b, ptr, ['i64->ptr', bp]], [i, i64, 0]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let*',
                        [
                            [o, i64, [shl, i, 3]],
                            [x, i64, [load, i64, a, o]],
                            [y, i64, [load, i64, b, o]],
                            [z, i64, ['and', m, ['xor', x, y]]]
                        ],
                        [store, i64, a, o, ['xor', x, z]],
                        [store, i64, b, o, ['xor', y, z]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_cmov",
            [[dp, i64], [ap, i64], [n, i64], [m, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[d, ptr, ['i64->ptr', dp]], [a, ptr, ['i64->ptr', ap]], [i, i64, 0]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let*',
                        [[o, i64, [shl, i, 3]], [x, i64, [load, i64, d, o]]],
                        [store, i64, d, o, ['xor', x, ['and', m, ['xor', x, [load, i64, a, o]]]]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_lookup",
            [[dp, i64], [tp, i64], [n, i64], [e, i64], [k, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[d, ptr, ['i64->ptr', dp]], [j, i64, 0]],
                [while, ['<', j, n], [store, i64, d, [shl, j, 3], 0], ['set!', j, ['+', j, 1]]],
                [
                    'let',
                    [[i, i64, 0]],
                    [
                        while,
                        ['<', i, e],
                        [
                            'let*',
                            [
                                [x, i64, ['xor', i, k]],
                                [m, i64, ['-', [shr, ['or', x, ['-', 0, x]], 63], 1]],
                                [a, ptr, ['i64->ptr', ['+', tp, [shl, ['*', i, n], 3]]]],
                                [q, i64, 0]
                            ],
                            [
                                while,
                                ['<', q, n],
                                [
                                    'let*',
                                    [[o, i64, [shl, q, 3]], [v, i64, [load, i64, d, o]]],
                                    [store, i64, d, o, ['xor', v, ['and', m, ['xor', v, [load, i64, a, o]]]]]
                                ],
                                ['set!', q, ['+', q, 1]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_pack",
            [[dp, i64], [ap, i64], [f, i64], [tp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [d, ptr, ['i64->ptr', dp]],
                    [a, ptr, ['i64->ptr', ap]],
                    [w, ptr, ['i64->ptr', tp]],
                    [r, i64, ['+', 51, f]],
                    [i, i64, 0]
                ],
                [store, i64, w, 0, 0],
                [store, i64, w, 8, 0],
                [store, i64, w, 16, 0],
                [store, i64, w, 24, 0],
                [store, i64, w, 32, 0],
                [
                    while,
                    ['<', i, 5],
                    [
                        'let*',
                        [
                            [x, i64, ['and', [load, i64, a, [shl, i, 3]], 4503599627370495]],
                            [s, i64, ['*', i, r]],
                            [o, i64, ['and', s, 63]],
                            [k, i64, [shl, [shr, s, 6], 3]],
                            [lo, i64, [shl, x, o]],
                            [hi, i64, [shr, [shr, x, 1], ['-', 63, o]]],
                            [y, i64, [load, i64, w, k]],
                            [s1, i64, ['+', y, lo]],
                            [c, i64, ['+', hi, [select, ['u<', s1, y], 1, 0]]],
                            [q, i64, ['+', k, 8]]
                        ],
                        [store, i64, w, k, s1],
                        [
                            while,
                            ['<', q, 40],
                            [
                                'let',
                                [[z, i64, ['+', [load, i64, w, q], c]]],
                                [store, i64, w, q, z],
                                ['set!', c, [select, ['u<', z, c], 1, 0]]
                            ],
                            ['set!', q, ['+', q, 8]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'if',
                    ['==', f, 0],
                    [
                        'let',
                        [[h, i64, ['or', [shr, [load, i64, w, 24], 63], [shl, [load, i64, w, 32], 1]]]],
                        [store, i64, w, 24, ['and', [load, i64, w, 24], 9223372036854775807]],
                        ['call-void', "rt_w1d_ecc_fold25519", tp, ['*', h, 19]]
                    ],
                    [
                        'let',
                        [[h, i64, [load, i64, w, 32]], [c, i64, 0], [j, i64, 0]],
                        [
                            while,
                            ['<', j, 4],
                            [
                                'let*',
                                [
                                    [pj, i64, [call, "rt_w1d_ecc_pw", j]],
                                    [x, i64, [load, i64, w, [shl, j, 3]]],
                                    [lo, i64, ['*', h, pj]],
                                    [y, i64, ['-', x, lo]]
                                ],
                                [store, i64, w, [shl, j, 3], ['-', y, c]],
                                [
                                    'set!',
                                    c,
                                    ['+', [umulh, h, pj], ['+', [select, ['u<', x, lo], 1, 0], [select, ['u<', y, c], 1, 0]]]
                                ]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ],
                        ['call-void', "rt_w1d_ecc_csubp", tp, tp, ['-', h, c]]
                    ]
                ],
                [memcpy, d, w, 32],
                [store, i64, w, 32, 0]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_unpack",
            [[dp, i64], [ap, i64], [f, i64], [tp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[d, ptr, ['i64->ptr', dp]], [w, ptr, ['i64->ptr', tp]]],
                [memcpy, w, ['i64->ptr', ap], 32],
                [
                    'if',
                    ['==', f, 0],
                    [
                        'let',
                        [[h, i64, [shr, [load, i64, w, 24], 63]]],
                        [store, i64, w, 24, ['and', [load, i64, w, 24], 9223372036854775807]],
                        ['call-void', "rt_w1d_ecc_fold25519", tp, ['*', h, 19]],
                        [
                            'let*',
                            [
                                [v0, i64, [load, i64, w, 0]],
                                [v1, i64, [load, i64, w, 8]],
                                [v2, i64, [load, i64, w, 16]],
                                [v3, i64, [load, i64, w, 24]],
                                [s0, i64, ['+', v0, 19]],
                                [c0, i64, [select, ['u<', s0, v0], 1, 0]],
                                [s1, i64, ['+', v1, c0]],
                                [c1, i64, [select, ['u<', s1, v1], 1, 0]],
                                [s2, i64, ['+', v2, c1]],
                                [c2, i64, [select, ['u<', s2, v2], 1, 0]],
                                [s3, i64, ['+', v3, c2]],
                                [m, i64, ['-', 0, [shr, s3, 63]]],
                                [x0, i64, ['xor', v0, ['and', m, ['xor', v0, s0]]]],
                                [x1, i64, ['xor', v1, ['and', m, ['xor', v1, s1]]]],
                                [x2, i64, ['xor', v2, ['and', m, ['xor', v2, s2]]]],
                                [x3, i64, ['and', ['xor', v3, ['and', m, ['xor', v3, s3]]], 9223372036854775807]],
                                [k, i64, 2251799813685247]
                            ],
                            [store, i64, d, 0, ['and', x0, k]],
                            [store, i64, d, 8, ['and', ['or', [shr, x0, 51], [shl, x1, 13]], k]],
                            [store, i64, d, 16, ['and', ['or', [shr, x1, 38], [shl, x2, 26]], k]],
                            [store, i64, d, 24, ['and', ['or', [shr, x2, 25], [shl, x3, 39]], k]],
                            [store, i64, d, 32, [shr, x3, 12]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [v0, i64, [load, i64, w, 0]],
                            [v1, i64, [load, i64, w, 8]],
                            [v2, i64, [load, i64, w, 16]],
                            [v3, i64, [load, i64, w, 24]],
                            [k, i64, 4503599627370495]
                        ],
                        [store, i64, d, 0, ['and', v0, k]],
                        [store, i64, d, 8, ['and', ['or', [shr, v0, 52], [shl, v1, 12]], k]],
                        [store, i64, d, 16, ['and', ['or', [shr, v1, 40], [shl, v2, 24]], k]],
                        [store, i64, d, 24, ['and', ['or', [shr, v2, 28], [shl, v3, 36]], k]],
                        [store, i64, d, 32, [shr, v3, 16]]
                    ]
                ]
            ]
        ]
    ].

%% Field VM HW flag cache and non-arithmetic op dispatcher (ops 4..11).
% local
xa_air_rt_w1d_ecc_vm_ops() ->
    [
        [
            routine,
            "rt_w1d_ecc_hw_flags",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[p, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_ecc_hw_flags"]]]], [f, i64, [load, i64, p, 0]]],
                ['if', ['!=', f, 0], [ret, f]],
                ['let', [[v, i64, [call, "rt_ecc_hw_probe", 0]]], [store, i64, p, 0, v], [ret, v]]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_ok",
            [[w, i64], [n, i64], [cl, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [op, i64, ['and', w, 31]],
                    [d, i64, ['and', [shr, w, 6], 8191]],
                    [a, i64, ['and', [shr, w, 19], 65535]],
                    [b, i64, ['and', [shr, w, 35], 8191]],
                    [c0, i64, ['and', [shr, w, 48], 255]],
                    [e, i64, [shr, w, 56]],
                    [cn, i64, [shl, ['+', c0, [select, ['==', c0, 0], 1, 0]], 2]],
                    [
                        dn,
                        i64,
                        [
                            select,
                            ['==', op, 4],
                            1,
                            [
                                select,
                                ['==', op, 7],
                                5,
                                [select, ['or', ['==', op, 5], ['or', ['==', op, 8], ['or', ['==', op, 9], ['==', op, 10]]]], cn, 4]
                            ]
                        ]
                    ],
                    [
                        an,
                        i64,
                        [
                            select,
                            ['or', ['==', op, 4], ['or', ['==', op, 5], ['==', op, 10]]],
                            cn,
                            [select, ['==', op, 6], 5, 4]
                        ]
                    ],
                    [
                        bn,
                        i64,
                        [
                            select,
                            ['==', op, 4],
                            cn,
                            [select, ['or', ['==', op, 5], ['or', ['==', op, 9], ['==', op, 11]]], 1, 0]
                        ]
                    ],
                    [cv, i64, [shl, ['+', a, ['*', [shr, cn, 2], [select, ['==', op, 9], e, 1]]], 5]],
                    [
                        aok,
                        i64,
                        [
                            select,
                            ['or', ['==', op, 8], ['==', op, 9]],
                            [select, ['u<=', cv, cl], 1, 0],
                            [select, ['u<=', ['+', a, an], n], 1, 0]
                        ]
                    ]
                ],
                [
                    ret,
                    [
                        'and',
                        [select, ['and', ['u<', op, 12], ['u>=', op, 4]], 1, 0],
                        [
                            'and',
                            [select, ['u<=', ['+', d, dn], n], 1, 0],
                            ['and', aok, [select, ['u<=', ['+', b, bn], n], 1, 0]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Portable point-doubling and mixed-addition fallbacks for `pdbl` (op 12) and `pmadd` (op 13).
% local
xa_air_rt_w1d_ecc_pt_sw() ->
    [
        [
            routine,
            "rt_w1d_ecc_p256_dbl_sw",
            [[pp, i64], [cnt, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [st, ptr, [alloca, 288]],
                    [t0, i64, ['ptr->i64', st]],
                    [t1, i64, ['+', t0, 32]],
                    [t2, i64, ['+', t0, 64]],
                    [t3, i64, ['+', t0, 96]],
                    [t4, i64, ['+', t0, 128]],
                    [t5, i64, ['+', t0, 160]],
                    [t6, i64, ['+', t0, 192]],
                    [tp, i64, ['+', t0, 224]],
                    [px, i64, pp],
                    [py, i64, ['+', pp, 32]],
                    [pz, i64, ['+', pp, 64]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, cnt],
                    ['call-void', "rt_w1d_ecc_sqr", t0, pz, 1, 1, tp],
                    ['call-void', "rt_w1d_ecc_sqr", t1, py, 1, 1, tp],
                    ['call-void', "rt_w1d_ecc_mul", t2, px, t1, 1, tp],
                    ['call-void', "rt_w1d_ecc_sub", t3, px, t0, 1],
                    ['call-void', "rt_w1d_ecc_add", t4, px, t0, 1],
                    ['call-void', "rt_w1d_ecc_mul", t3, t3, t4, 1, tp],
                    ['call-void', "rt_w1d_ecc_add", t4, t3, t3, 1],
                    ['call-void', "rt_w1d_ecc_add", t3, t4, t3, 1],
                    ['call-void', "rt_w1d_ecc_add", t4, t2, t2, 1],
                    ['call-void', "rt_w1d_ecc_add", t4, t4, t4, 1],
                    ['call-void', "rt_w1d_ecc_add", t5, t4, t4, 1],
                    ['call-void', "rt_w1d_ecc_sqr", t6, t3, 1, 1, tp],
                    ['call-void', "rt_w1d_ecc_sub", px, t6, t5, 1],
                    ['call-void', "rt_w1d_ecc_mul", t5, py, pz, 1, tp],
                    ['call-void', "rt_w1d_ecc_add", pz, t5, t5, 1],
                    ['call-void', "rt_w1d_ecc_sub", t5, t4, px, 1],
                    ['call-void', "rt_w1d_ecc_mul", t5, t3, t5, 1, tp],
                    ['call-void', "rt_w1d_ecc_sqr", t6, t1, 1, 1, tp],
                    ['call-void', "rt_w1d_ecc_add", t6, t6, t6, 1],
                    ['call-void', "rt_w1d_ecc_add", t6, t6, t6, 1],
                    ['call-void', "rt_w1d_ecc_add", t6, t6, t6, 1],
                    ['call-void', "rt_w1d_ecc_sub", py, t5, t6, 1],
                    ['set!', i, ['+', i, 1]]
                ],
                [memset, st, 0, 288]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p256_madd_sw",
            [[pp, i64], [qp, i64], [neg, i64], [out_r, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [st, ptr, [alloca, 352]],
                    [t0, i64, ['ptr->i64', st]],
                    [t1, i64, ['+', t0, 32]],
                    [t2, i64, ['+', t0, 64]],
                    [t3, i64, ['+', t0, 96]],
                    [t4, i64, ['+', t0, 128]],
                    [t5, i64, ['+', t0, 160]],
                    [t6, i64, ['+', t0, 192]],
                    [qye, i64, ['+', t0, 224]],
                    [z0, i64, ['+', t0, 256]],
                    [tp, i64, ['+', t0, 288]],
                    [px, i64, pp],
                    [py, i64, ['+', pp, 32]],
                    [pz, i64, ['+', pp, 64]],
                    [qx, i64, qp],
                    [qy, i64, ['+', qp, 32]],
                    [m, i64, ['-', 0, ['and', neg, 1]]]
                ],
                [memset, ['i64->ptr', z0], 0, 32],
                ['call-void', "rt_w1d_ecc_sub", t0, z0, qy, 1],
                [memcpy, ['i64->ptr', qye], ['i64->ptr', qy], 32],
                ['call-void', "rt_w1d_ecc_cmov", qye, t0, 4, m],
                ['call-void', "rt_w1d_ecc_sqr", t0, pz, 1, 1, tp],
                ['call-void', "rt_w1d_ecc_mul", t1, qx, t0, 1, tp],
                ['call-void', "rt_w1d_ecc_mul", t2, pz, t0, 1, tp],
                ['call-void', "rt_w1d_ecc_mul", t2, qye, t2, 1, tp],
                ['call-void', "rt_w1d_ecc_sub", t0, t1, px, 1],
                ['call-void', "rt_w1d_ecc_sub", t1, t2, py, 1],
                [
                    'let',
                    [
                        [
                            rnz,
                            i64,
                            [
                                'or',
                                ['or', [load, i64, ['i64->ptr', t1], 0], [load, i64, ['i64->ptr', t1], 8]],
                                ['or', [load, i64, ['i64->ptr', t1], 16], [load, i64, ['i64->ptr', t1], 24]]
                            ]
                        ]
                    ],
                    ['call-void', "rt_w1d_ecc_sqr", t2, t0, 1, 1, tp],
                    ['call-void', "rt_w1d_ecc_mul", t3, t0, t2, 1, tp],
                    ['call-void', "rt_w1d_ecc_mul", t4, px, t2, 1, tp],
                    ['call-void', "rt_w1d_ecc_sqr", t5, t1, 1, 1, tp],
                    ['call-void', "rt_w1d_ecc_sub", t5, t5, t3, 1],
                    ['call-void', "rt_w1d_ecc_add", t6, t4, t4, 1],
                    ['call-void', "rt_w1d_ecc_sub", px, t5, t6, 1],
                    ['call-void', "rt_w1d_ecc_sub", t5, t4, px, 1],
                    ['call-void', "rt_w1d_ecc_mul", t5, t1, t5, 1, tp],
                    ['call-void', "rt_w1d_ecc_mul", t6, py, t3, 1, tp],
                    ['call-void', "rt_w1d_ecc_sub", py, t5, t6, 1],
                    ['call-void', "rt_w1d_ecc_mul", pz, pz, t0, 1, tp],
                    [
                        'let*',
                        [
                            [
                                znz,
                                i64,
                                [
                                    'or',
                                    ['or', [load, i64, ['i64->ptr', pz], 0], [load, i64, ['i64->ptr', pz], 8]],
                                    ['or', [load, i64, ['i64->ptr', pz], 16], [load, i64, ['i64->ptr', pz], 24]]
                                ]
                            ],
                            [zz, i64, ['xor', [shr, ['or', znz, ['-', 0, znz]], 63], 1]],
                            [rz, i64, ['xor', [shr, ['or', rnz, ['-', 0, rnz]], 63], 1]]
                        ],
                        [store, i64, ['i64->ptr', out_r], 0, ['or', zz, [shl, rz, 1]]]
                    ]
                ],
                [memset, st, 0, 352]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_ed_dbl_sw",
            [[pp, i64], [cnt, i64], [want_t, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [st, ptr, [alloca, 288]],
                    [ta, i64, ['ptr->i64', st]],
                    [tb, i64, ['+', ta, 32]],
                    [tc, i64, ['+', ta, 64]],
                    [te, i64, ['+', ta, 96]],
                    [tf, i64, ['+', ta, 128]],
                    [tg, i64, ['+', ta, 160]],
                    [th, i64, ['+', ta, 192]],
                    [tp, i64, ['+', ta, 224]],
                    [px, i64, pp],
                    [py, i64, ['+', pp, 32]],
                    [pz, i64, ['+', pp, 64]],
                    [pt, i64, ['+', pp, 96]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, cnt],
                    ['call-void', "rt_w1d_ecc_sqr", ta, px, 1, 0, tp],
                    ['call-void', "rt_w1d_ecc_sqr", tb, py, 1, 0, tp],
                    ['call-void', "rt_w1d_ecc_sqr", tc, pz, 1, 0, tp],
                    ['call-void', "rt_w1d_ecc_add", tc, tc, tc, 0],
                    ['call-void', "rt_w1d_ecc_add", th, ta, tb, 0],
                    ['call-void', "rt_w1d_ecc_add", te, px, py, 0],
                    ['call-void', "rt_w1d_ecc_sqr", te, te, 1, 0, tp],
                    ['call-void', "rt_w1d_ecc_sub", te, th, te, 0],
                    ['call-void', "rt_w1d_ecc_sub", tg, ta, tb, 0],
                    ['call-void', "rt_w1d_ecc_add", tf, tc, tg, 0],
                    ['call-void', "rt_w1d_ecc_mul", px, te, tf, 0, tp],
                    ['call-void', "rt_w1d_ecc_mul", py, tg, th, 0, tp],
                    ['call-void', "rt_w1d_ecc_mul", pz, tf, tg, 0, tp],
                    ['set!', i, ['+', i, 1]]
                ],
                ['if', ['!=', want_t, 0], ['call-void', "rt_w1d_ecc_mul", pt, te, th, 0, tp]],
                [memset, st, 0, 288]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_ed_add_sw",
            [[pp, i64], [qp, i64], [neg, i64], [flags, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [st, ptr, [alloca, 384]],
                    [ta, i64, ['ptr->i64', st]],
                    [tb, i64, ['+', ta, 32]],
                    [tc, i64, ['+', ta, 64]],
                    [td, i64, ['+', ta, 96]],
                    [te, i64, ['+', ta, 128]],
                    [tf, i64, ['+', ta, 160]],
                    [tg, i64, ['+', ta, 192]],
                    [th, i64, ['+', ta, 224]],
                    [q0, i64, ['+', ta, 256]],
                    [q1, i64, ['+', ta, 288]],
                    [tp, i64, ['+', ta, 320]],
                    [px, i64, pp],
                    [py, i64, ['+', pp, 32]],
                    [pz, i64, ['+', pp, 64]],
                    [pt, i64, ['+', pp, 96]],
                    [m, i64, ['-', 0, ['and', neg, 1]]]
                ],
                [memcpy, ['i64->ptr', q0], ['i64->ptr', qp], 32],
                [memcpy, ['i64->ptr', q1], ['i64->ptr', ['+', qp, 32]], 32],
                ['call-void', "rt_w1d_ecc_cswap", q0, q1, 4, m],
                ['call-void', "rt_w1d_ecc_sub", ta, py, px, 0],
                ['call-void', "rt_w1d_ecc_add", tb, py, px, 0],
                ['call-void', "rt_w1d_ecc_mul", ta, ta, q1, 0, tp],
                ['call-void', "rt_w1d_ecc_mul", tb, tb, q0, 0, tp],
                [
                    'if',
                    ['!=', ['and', flags, 2], 0],
                    [
                        progn,
                        ['call-void', "rt_w1d_ecc_mul", tc, pt, ['+', qp, 96], 0, tp],
                        ['call-void', "rt_w1d_ecc_mul", td, pz, ['+', qp, 64], 0, tp]
                    ],
                    [
                        progn,
                        ['call-void', "rt_w1d_ecc_mul", tc, pt, ['+', qp, 64], 0, tp],
                        ['call-void', "rt_w1d_ecc_add", td, pz, pz, 0]
                    ]
                ],
                ['call-void', "rt_w1d_ecc_sub", te, tb, ta, 0],
                ['call-void', "rt_w1d_ecc_add", th, tb, ta, 0],
                ['call-void', "rt_w1d_ecc_sub", tf, td, tc, 0],
                ['call-void', "rt_w1d_ecc_add", tg, td, tc, 0],
                ['call-void', "rt_w1d_ecc_cswap", tf, tg, 4, m],
                ['call-void', "rt_w1d_ecc_mul", px, te, tf, 0, tp],
                ['call-void', "rt_w1d_ecc_mul", py, tg, th, 0, tp],
                ['call-void', "rt_w1d_ecc_mul", pz, tf, tg, 0, tp],
                ['if', ['!=', ['and', flags, 1], 0], ['call-void', "rt_w1d_ecc_mul", pt, te, th, 0, tp]],
                [memset, st, 0, 384]
            ]
        ]
    ].

%% Constant-time safegcd scalar inversion mod P-256 group order N (op 14).
% local
xa_air_rt_w1d_ecc_inv() ->
    [
        [
            routine,
            "rt_w1d_ecc_inv_n",
            [[dp, i64], [ap, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [st, ptr, [alloca, 400]],
                    [fp, ptr, st],
                    [gp, ptr, ['ptr+', st, 80]],
                    [dv, ptr, ['ptr+', st, 160]],
                    [ev, ptr, ['ptr+', st, 240]],
                    [mp, ptr, ['ptr+', st, 320]],
                    [src, ptr, ['i64->ptr', ap]],
                    [dst, ptr, ['i64->ptr', dp]],
                    [mask, i64, 67108863],
                    [delta, i64, 1],
                    [k, i64, 0]
                ],
                [memset, st, 0, 400],
                [store, i64, mp, 0, 6497617],
                [store, i64, mp, 8, 41070783],
                [store, i64, mp, 16, 32001851],
                [store, i64, mp, 24, 45522014],
                [store, i64, mp, 32, 62711546],
                [store, i64, mp, 40, mask],
                [store, i64, mp, 48, mask],
                [store, i64, mp, 56, 1023],
                [store, i64, mp, 64, 67043328],
                [store, i64, mp, 72, 4194303],
                [memcpy, fp, mp, 80],
                [store, i64, ev, 0, 1],
                [
                    'let',
                    [[j, i64, 0]],
                    [
                        while,
                        ['<', j, 5],
                        [
                            'let',
                            [[w, i64, [load, i64, src, [shl, j, 3]]], [o, i64, [shl, j, 4]]],
                            [store, i64, gp, o, ['and', w, mask]],
                            [store, i64, gp, ['+', o, 8], ['and', [shr, w, 26], mask]]
                        ],
                        ['set!', j, ['+', j, 1]]
                    ]
                ],
                [
                    while,
                    ['<', k, 23],
                    [
                        'let',
                        [
                            [f0, i64, [load, i64, fp, 0]],
                            [g0, i64, [load, i64, gp, 0]],
                            [u, i64, 1],
                            [v, i64, 0],
                            [q, i64, 0],
                            [r, i64, 1],
                            [i, i64, 0]
                        ],
                        [
                            while,
                            ['<', i, 26],
                            [
                                'let*',
                                [
                                    [x, i64, ['and', [sar, ['-', 0, delta], 63], ['-', 0, ['and', g0, 1]]]],
                                    [nf, i64, ['xor', f0, ['and', x, ['xor', f0, g0]]]],
                                    [ng, i64, ['xor', g0, ['and', x, ['xor', g0, ['-', 0, f0]]]]],
                                    [nu, i64, ['xor', u, ['and', x, ['xor', u, q]]]],
                                    [nv, i64, ['xor', v, ['and', x, ['xor', v, r]]]],
                                    [nq, i64, ['xor', q, ['and', x, ['xor', q, ['-', 0, u]]]]],
                                    [nr, i64, ['xor', r, ['and', x, ['xor', r, ['-', 0, v]]]]],
                                    [c, i64, ['-', 0, ['and', ng, 1]]]
                                ],
                                ['set!', delta, ['+', ['xor', delta, ['and', x, ['xor', delta, ['-', 0, delta]]]], 2]],
                                ['set!', f0, nf],
                                ['set!', g0, [sar, ['+', ng, ['and', nf, c]], 1]],
                                ['set!', u, [shl, nu, 1]],
                                ['set!', v, [shl, nv, 1]],
                                ['set!', q, ['+', nq, ['and', nu, c]]],
                                ['set!', r, ['+', nr, ['and', nv, c]]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [
                            'let*',
                            [
                                [cf, i64, [sar, ['+', ['*', u, [load, i64, fp, 0]], ['*', v, [load, i64, gp, 0]]], 26]],
                                [cg, i64, [sar, ['+', ['*', q, [load, i64, fp, 0]], ['*', r, [load, i64, gp, 0]]], 26]],
                                [j, i64, 0]
                            ],
                            [
                                while,
                                ['<', j, 9],
                                [
                                    'let*',
                                    [
                                        [o, i64, [shl, j, 3]],
                                        [o1, i64, ['+', o, 8]],
                                        [fj, i64, [load, i64, fp, o1]],
                                        [gj, i64, [load, i64, gp, o1]],
                                        [af, i64, ['+', ['+', ['*', u, fj], ['*', v, gj]], cf]],
                                        [ag, i64, ['+', ['+', ['*', q, fj], ['*', r, gj]], cg]]
                                    ],
                                    [store, i64, fp, o, ['and', af, mask]],
                                    [store, i64, gp, o, ['and', ag, mask]],
                                    ['set!', cf, [sar, af, 26]],
                                    ['set!', cg, [sar, ag, 26]]
                                ],
                                ['set!', j, ['+', j, 1]]
                            ],
                            [store, i64, fp, 72, cf],
                            [store, i64, gp, 72, cg]
                        ],
                        [
                            'let*',
                            [
                                [sd, i64, [sar, [load, i64, dv, 72], 63]],
                                [se, i64, [sar, [load, i64, ev, 72], 63]],
                                [d0, i64, [load, i64, dv, 0]],
                                [e0, i64, [load, i64, ev, 0]],
                                [md0, i64, ['+', ['and', u, sd], ['and', v, se]]],
                                [me0, i64, ['+', ['and', q, sd], ['and', r, se]]],
                                [ud0, i64, ['+', ['*', u, d0], ['*', v, e0]]],
                                [qd0, i64, ['+', ['*', q, d0], ['*', r, e0]]],
                                [md, i64, ['-', md0, ['and', ['+', ['*', 33506225, ['and', ud0, mask]], md0], mask]]],
                                [me, i64, ['-', me0, ['and', ['+', ['*', 33506225, ['and', qd0, mask]], me0], mask]]],
                                [cd, i64, [sar, ['+', ud0, ['*', md, 6497617]], 26]],
                                [ce, i64, [sar, ['+', qd0, ['*', me, 6497617]], 26]],
                                [j, i64, 0]
                            ],
                            [
                                while,
                                ['<', j, 9],
                                [
                                    'let*',
                                    [
                                        [o, i64, [shl, j, 3]],
                                        [o1, i64, ['+', o, 8]],
                                        [dj, i64, [load, i64, dv, o1]],
                                        [ej, i64, [load, i64, ev, o1]],
                                        [mj, i64, [load, i64, mp, o1]],
                                        [ad, i64, ['+', ['+', ['*', u, dj], ['*', v, ej]], ['+', ['*', md, mj], cd]]],
                                        [ae, i64, ['+', ['+', ['*', q, dj], ['*', r, ej]], ['+', ['*', me, mj], ce]]]
                                    ],
                                    [store, i64, dv, o, ['and', ad, mask]],
                                    [store, i64, ev, o, ['and', ae, mask]],
                                    ['set!', cd, [sar, ad, 26]],
                                    ['set!', ce, [sar, ae, 26]]
                                ],
                                ['set!', j, ['+', j, 1]]
                            ],
                            [store, i64, dv, 72, cd],
                            [store, i64, ev, 72, ce]
                        ]
                    ],
                    ['set!', k, ['+', k, 1]]
                ],
                [
                    'let',
                    [[sf, i64, [sar, [load, i64, fp, 72], 63]], [pass, i64, 0]],
                    [
                        while,
                        ['<', pass, 3],
                        [
                            'let',
                            [[m, i64, [select, ['==', pass, 1], sf, [sar, [load, i64, dv, 72], 63]]], [c, i64, 0], [j, i64, 0]],
                            [
                                while,
                                ['<', j, 10],
                                [
                                    'let*',
                                    [
                                        [o, i64, [shl, j, 3]],
                                        [dj, i64, [load, i64, dv, o]],
                                        [
                                            tv,
                                            i64,
                                            [
                                                '+',
                                                c,
                                                [select, ['==', pass, 1], ['-', ['xor', dj, m], m], ['+', dj, ['and', [load, i64, mp, o], m]]]
                                            ]
                                        ]
                                    ],
                                    [store, i64, dv, o, [select, ['==', j, 9], tv, ['and', tv, mask]]],
                                    ['set!', c, [sar, tv, 26]]
                                ],
                                ['set!', j, ['+', j, 1]]
                            ]
                        ],
                        ['set!', pass, ['+', pass, 1]]
                    ]
                ],
                [
                    'let',
                    [[j, i64, 0]],
                    [
                        while,
                        ['<', j, 5],
                        [
                            'let',
                            [[o, i64, [shl, j, 4]]],
                            [store, i64, dst, [shl, j, 3], ['or', [load, i64, dv, o], [shl, [load, i64, dv, ['+', o, 8]], 26]]]
                        ],
                        ['set!', j, ['+', j, 1]]
                    ]
                ],
                [memset, st, 0, 400]
            ]
        ]
    ].

%% Public-data binary extended GCD mod P-256 order N (op 14, f = 0; verify only).
% local
xa_air_rt_w1d_ecc_inv_pub() ->
    [
        [
            routine,
            "rt_w1d_ecc_halve_n",
            [[p, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [x0, i64, [load, i64, p, 0]],
                    [x1, i64, [load, i64, p, 8]],
                    [x2, i64, [load, i64, p, 16]],
                    [x3, i64, [load, i64, p, 24]],
                    [odd, i64, ['and', x0, 1]],
                    [r0, i64, ['or', [shr, x0, 1], [shl, x1, 63]]],
                    [r1, i64, ['or', [shr, x1, 1], [shl, x2, 63]]],
                    [r2, i64, ['or', [shr, x2, 1], [shl, x3, 63]]],
                    [r3, i64, [shr, x3, 1]]
                ],
                [
                    'if',
                    ['!=', odd, 0],
                    [
                        'let*',
                        [
                            [t0, i64, ['+', r0, ['or', [shl, 2044519777, 32], 2117178025]]],
                            [c0, i64, [select, ['u<', t0, r0], 1, 0]],
                            [t1a, i64, ['+', r1, ['or', [shl, 3732110678, 32], 3549155138]]],
                            [t1, i64, ['+', t1a, c0]],
                            [c1, i64, ['or', [select, ['u<', t1a, r1], 1, 0], [select, ['u<', t1, c0], 1, 0]]],
                            [t2a, i64, ['+', r2, [shr, -1, 1]]],
                            [t2, i64, ['+', t2a, c1]],
                            [c2, i64, ['or', [select, ['u<', t2a, r2], 1, 0], [select, ['u<', t2, c1], 1, 0]]]
                        ],
                        ['set!', r0, t0],
                        ['set!', r1, t1],
                        ['set!', r2, t2],
                        ['set!', r3, ['+', ['+', r3, ['or', [shl, 2147483647, 32], 2147483648]], c2]]
                    ]
                ],
                [store, i64, p, 0, r0],
                [store, i64, p, 8, r1],
                [store, i64, p, 16, r2],
                [store, i64, p, 24, r3]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_sub_n",
            [[a, ptr], [b, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [a0, i64, [load, i64, a, 0]],
                    [a1, i64, [load, i64, a, 8]],
                    [a2, i64, [load, i64, a, 16]],
                    [a3, i64, [load, i64, a, 24]],
                    [b0, i64, [load, i64, b, 0]],
                    [b1, i64, [load, i64, b, 8]],
                    [b2, i64, [load, i64, b, 16]],
                    [b3, i64, [load, i64, b, 24]],
                    [e0, i64, [select, ['u<', a0, b0], 1, 0]],
                    [r0, i64, ['-', a0, b0]],
                    [r1a, i64, ['-', a1, b1]],
                    [e1, i64, ['or', [select, ['u<', a1, b1], 1, 0], [select, ['u<', r1a, e0], 1, 0]]],
                    [r1, i64, ['-', r1a, e0]],
                    [r2a, i64, ['-', a2, b2]],
                    [e2, i64, ['or', [select, ['u<', a2, b2], 1, 0], [select, ['u<', r2a, e1], 1, 0]]],
                    [r2, i64, ['-', r2a, e1]],
                    [r3a, i64, ['-', a3, b3]],
                    [e3, i64, ['or', [select, ['u<', a3, b3], 1, 0], [select, ['u<', r3a, e2], 1, 0]]],
                    [r3, i64, ['-', r3a, e2]]
                ],
                [
                    'if',
                    ['!=', e3, 0],
                    [
                        'let*',
                        [
                            [t0, i64, ['+', r0, ['or', [shl, 4089039554, 32], 4234356049]]],
                            [c0, i64, [select, ['u<', t0, r0], 1, 0]],
                            [t1a, i64, ['+', r1, ['or', [shl, 3169254061, 32], 2803342980]]],
                            [t1, i64, ['+', t1a, c0]],
                            [c1, i64, ['or', [select, ['u<', t1a, r1], 1, 0], [select, ['u<', t1, c0], 1, 0]]],
                            [t2a, i64, ['+', r2, -1]],
                            [t2, i64, ['+', t2a, c1]],
                            [c2, i64, ['or', [select, ['u<', t2a, r2], 1, 0], [select, ['u<', t2, c1], 1, 0]]]
                        ],
                        ['set!', r0, t0],
                        ['set!', r1, t1],
                        ['set!', r2, t2],
                        ['set!', r3, ['+', ['+', r3, -4294967296], c2]]
                    ]
                ],
                [store, i64, a, 0, r0],
                [store, i64, a, 8, r1],
                [store, i64, a, 16, r2],
                [store, i64, a, 24, r3]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_inv_n_pub",
            [[dp, i64], [ap, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [xy, ptr, [alloca, 64]],
                    [xp, ptr, xy],
                    [yp, ptr, ['ptr+', xy, 32]],
                    [s, ptr, ['i64->ptr', ap]],
                    [dst, ptr, ['i64->ptr', dp]],
                    [a0, i64, [load, i64, s, 0]],
                    [a1, i64, [load, i64, s, 8]],
                    [a2, i64, [load, i64, s, 16]],
                    [a3, i64, [load, i64, s, 24]],
                    [a4, i64, [load, i64, s, 32]],
                    [u0, i64, ['or', a0, [shl, a1, 52]]],
                    [u1, i64, ['or', [shr, a1, 12], [shl, a2, 40]]],
                    [u2, i64, ['or', [shr, a2, 24], [shl, a3, 28]]],
                    [u3, i64, ['or', [shr, a3, 36], [shl, a4, 16]]],
                    [v0, i64, ['or', [shl, 4089039554, 32], 4234356049]],
                    [v1, i64, ['or', [shl, 3169254061, 32], 2803342980]],
                    [v2, i64, -1],
                    [v3, i64, -4294967296]
                ],
                [memset, xy, 0, 64],
                [store, i64, xp, 0, 1],
                [
                    'if',
                    ['!=', ['or', u0, ['or', u1, ['or', u2, u3]]], 0],
                    [
                        while,
                        [
                            'and',
                            [
                                'and',
                                ['!=', ['or', u0, ['or', u1, ['or', u2, u3]]], 0],
                                ['!=', ['or', v0, ['or', v1, ['or', v2, v3]]], 0]
                            ],
                            [
                                'and',
                                ['or', ['!=', u0, 1], ['!=', ['or', u1, ['or', u2, u3]], 0]],
                                ['or', ['!=', v0, 1], ['!=', ['or', v1, ['or', v2, v3]], 0]]
                            ]
                        ],
                        [
                            while,
                            ['and', ['==', ['and', u0, 1], 0], ['!=', ['or', u0, ['or', u1, ['or', u2, u3]]], 0]],
                            ['set!', u0, ['or', [shr, u0, 1], [shl, u1, 63]]],
                            ['set!', u1, ['or', [shr, u1, 1], [shl, u2, 63]]],
                            ['set!', u2, ['or', [shr, u2, 1], [shl, u3, 63]]],
                            ['set!', u3, [shr, u3, 1]],
                            ['call-void', "rt_w1d_ecc_halve_n", xp]
                        ],
                        [
                            while,
                            ['and', ['==', ['and', v0, 1], 0], ['!=', ['or', v0, ['or', v1, ['or', v2, v3]]], 0]],
                            ['set!', v0, ['or', [shr, v0, 1], [shl, v1, 63]]],
                            ['set!', v1, ['or', [shr, v1, 1], [shl, v2, 63]]],
                            ['set!', v2, ['or', [shr, v2, 1], [shl, v3, 63]]],
                            ['set!', v3, [shr, v3, 1]],
                            ['call-void', "rt_w1d_ecc_halve_n", yp]
                        ],
                        [
                            'let',
                            [
                                [
                                    ge,
                                    i64,
                                    [
                                        select,
                                        ['!=', u3, v3],
                                        [select, ['u>', u3, v3], 1, 0],
                                        [
                                            select,
                                            ['!=', u2, v2],
                                            [select, ['u>', u2, v2], 1, 0],
                                            [select, ['!=', u1, v1], [select, ['u>', u1, v1], 1, 0], [select, ['u>=', u0, v0], 1, 0]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', ge, 0],
                                [
                                    'let*',
                                    [
                                        [b0, i64, [select, ['u<', u0, v0], 1, 0]],
                                        [d0, i64, ['-', u0, v0]],
                                        [d1a, i64, ['-', u1, v1]],
                                        [b1, i64, ['or', [select, ['u<', u1, v1], 1, 0], [select, ['u<', d1a, b0], 1, 0]]],
                                        [d1, i64, ['-', d1a, b0]],
                                        [d2a, i64, ['-', u2, v2]],
                                        [b2, i64, ['or', [select, ['u<', u2, v2], 1, 0], [select, ['u<', d2a, b1], 1, 0]]],
                                        [d2, i64, ['-', d2a, b1]]
                                    ],
                                    ['set!', u0, d0],
                                    ['set!', u1, d1],
                                    ['set!', u2, d2],
                                    ['set!', u3, ['-', ['-', u3, v3], b2]],
                                    ['call-void', "rt_w1d_ecc_sub_n", xp, yp]
                                ],
                                [
                                    'let*',
                                    [
                                        [b0, i64, [select, ['u<', v0, u0], 1, 0]],
                                        [d0, i64, ['-', v0, u0]],
                                        [d1a, i64, ['-', v1, u1]],
                                        [b1, i64, ['or', [select, ['u<', v1, u1], 1, 0], [select, ['u<', d1a, b0], 1, 0]]],
                                        [d1, i64, ['-', d1a, b0]],
                                        [d2a, i64, ['-', v2, u2]],
                                        [b2, i64, ['or', [select, ['u<', v2, u2], 1, 0], [select, ['u<', d2a, b1], 1, 0]]],
                                        [d2, i64, ['-', d2a, b1]]
                                    ],
                                    ['set!', v0, d0],
                                    ['set!', v1, d1],
                                    ['set!', v2, d2],
                                    ['set!', v3, ['-', ['-', v3, u3], b2]],
                                    ['call-void', "rt_w1d_ecc_sub_n", yp, xp]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [rp, ptr, [select, ['and', ['==', u0, 1], ['==', ['or', u1, ['or', u2, u3]], 0]], xp, yp]],
                        [r0, i64, [load, i64, rp, 0]],
                        [r1, i64, [load, i64, rp, 8]],
                        [r2, i64, [load, i64, rp, 16]],
                        [r3, i64, [load, i64, rp, 24]],
                        [m52, i64, 4503599627370495]
                    ],
                    [store, i64, dst, 0, ['and', r0, m52]],
                    [store, i64, dst, 8, ['and', ['or', [shr, r0, 52], [shl, r1, 12]], m52]],
                    [store, i64, dst, 16, ['and', ['or', [shr, r1, 40], [shl, r2, 24]], m52]],
                    [store, i64, dst, 24, ['and', ['or', [shr, r2, 28], [shl, r3, 36]], m52]],
                    [store, i64, dst, 32, [shr, r3, 16]]
                ]
            ]
        ]
    ].

%% Public-data P-256 and Ed25519 double-scalar Straus loops (op 15).
% local
xa_air_rt_w1d_ecc_straus() ->
    [
        [
            routine,
            "rt_w1d_ecc_wnaf52",
            [[out, ptr], [lp, ptr], [w, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [l0, i64, [load, i64, lp, 0]],
                    [l1, i64, [load, i64, lp, 8]],
                    [l2, i64, [load, i64, lp, 16]],
                    [l3, i64, [load, i64, lp, 24]],
                    [l4, i64, [load, i64, lp, 32]],
                    [m52, i64, 4503599627370495],
                    [full, i64, [shl, 1, w]],
                    [half, i64, [shl, 1, ['-', w, 1]]],
                    [mask, i64, ['-', [shl, 1, w], 1]],
                    [i, i64, 0]
                ],
                [memset, out, 0, 2064],
                [
                    while,
                    ['and', ['<=', i, 256], ['!=', ['or', ['or', l0, l1], ['or', l2, ['or', l3, l4]]], 0]],
                    [
                        'if',
                        ['!=', ['and', l0, 1], 0],
                        [
                            'let',
                            [[u, i64, ['and', l0, mask]]],
                            [
                                'if',
                                ['>=', u, half],
                                [
                                    'let*',
                                    [
                                        [t0, i64, ['+', l0, ['-', full, u]]],
                                        [c0, i64, [shr, t0, 52]],
                                        [t1, i64, ['+', l1, c0]],
                                        [c1, i64, [shr, t1, 52]],
                                        [t2, i64, ['+', l2, c1]],
                                        [c2, i64, [shr, t2, 52]],
                                        [t3, i64, ['+', l3, c2]],
                                        [c3, i64, [shr, t3, 52]]
                                    ],
                                    [store, i64, out, [shl, i, 3], ['-', u, full]],
                                    ['set!', l0, ['and', t0, m52]],
                                    ['set!', l1, ['and', t1, m52]],
                                    ['set!', l2, ['and', t2, m52]],
                                    ['set!', l3, ['and', t3, m52]],
                                    ['set!', l4, ['+', l4, c3]]
                                ],
                                [progn, [store, i64, out, [shl, i, 3], u], ['set!', l0, ['-', l0, u]]]
                            ]
                        ]
                    ],
                    ['set!', l0, ['or', [shr, l0, 1], [shl, ['and', l1, 1], 51]]],
                    ['set!', l1, ['or', [shr, l1, 1], [shl, ['and', l2, 1], 51]]],
                    ['set!', l2, ['or', [shr, l2, 1], [shl, ['and', l3, 1], 51]]],
                    ['set!', l3, ['or', [shr, l3, 1], [shl, ['and', l4, 1], 51]]],
                    ['set!', l4, [shr, l4, 1]],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p256_set",
            [[sb, i64], [qp, i64], [neg, i64], [z0, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [memcpy, ['i64->ptr', sb], ['i64->ptr', qp], 64],
            [
                'if',
                ['!=', neg, 0],
                [
                    'if',
                    ['!=', hw, 0],
                    ['call-void', "rt_p256_sub_hw", ['+', sb, 32], z0, ['+', sb, 32]],
                    ['call-void', "rt_w1d_ecc_sub", ['+', sb, 32], z0, ['+', sb, 32], 1]
                ]
            ],
            [memcpy, ['i64->ptr', ['+', sb, 64]], ['i64->ptr', ['+', sb, 672]], 32]
        ],
        [
            routine,
            "rt_w1d_ecc_p256_straus",
            [[sb, i64], [gp, i64], [u2p, i64], [u1p, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [wq, ptr, [alloca, 2064]],
                    [wg, ptr, [alloca, 2064]],
                    [z0, ptr, [alloca, 32]],
                    [z0i, i64, ['ptr->i64', z0]],
                    [stf, i64, ['+', sb, 320]],
                    [inf, i64, 1],
                    [drun, i64, 0],
                    [i, i64, 256]
                ],
                ['call-void', "rt_w1d_ecc_wnaf52", wq, ['i64->ptr', u2p], 5],
                ['call-void', "rt_w1d_ecc_wnaf52", wg, ['i64->ptr', u1p], 8],
                [memset, z0, 0, 32],
                [
                    while,
                    ['>=', i, 0],
                    [
                        'let',
                        [[dq, i64, [load, i64, wq, [shl, i, 3]]], [dg, i64, [load, i64, wg, [shl, i, 3]]]],
                        [
                            'if',
                            ['and', ['==', dq, 0], ['==', dg, 0]],
                            ['if', ['==', inf, 0], ['set!', drun, ['+', drun, 1]]],
                            [
                                progn,
                                [
                                    'if',
                                    ['==', inf, 0],
                                    [
                                        'let',
                                        [[dn, i64, ['+', drun, 1]]],
                                        [
                                            'if',
                                            ['!=', hw, 0],
                                            ['call-void', "rt_p256_dbl_hw", sb, dn],
                                            ['call-void', "rt_w1d_ecc_p256_dbl_sw", sb, dn]
                                        ]
                                    ]
                                ],
                                ['set!', drun, 0],
                                [
                                    'if',
                                    ['!=', dq, 0],
                                    [
                                        'let*',
                                        [
                                            [neg, i64, [select, ['<', dq, 0], 1, 0]],
                                            [idx, i64, ['and', [shr, [select, ['<', dq, 0], ['-', 0, dq], dq], 1], 7]],
                                            [qp, i64, ['+', sb, [shl, ['+', 100, ['*', 12, idx]], 3]]]
                                        ],
                                        [
                                            'if',
                                            ['!=', inf, 0],
                                            [progn, ['call-void', "rt_w1d_ecc_p256_set", sb, qp, neg, z0i, hw], ['set!', inf, 0]],
                                            [
                                                progn,
                                                [
                                                    'if',
                                                    ['!=', hw, 0],
                                                    ['call-void', "rt_p256_madd_hw", sb, qp, neg, stf],
                                                    ['call-void', "rt_w1d_ecc_p256_madd_sw", sb, qp, neg, stf]
                                                ],
                                                [
                                                    'let',
                                                    [[s, i64, [load, i64, ['i64->ptr', stf], 0]]],
                                                    [
                                                        'if',
                                                        ['!=', ['and', s, 1], 0],
                                                        [
                                                            'if',
                                                            ['==', s, 3],
                                                            [
                                                                progn,
                                                                ['call-void', "rt_w1d_ecc_p256_set", sb, qp, neg, z0i, hw],
                                                                [
                                                                    'if',
                                                                    ['!=', hw, 0],
                                                                    ['call-void', "rt_p256_dbl_hw", sb, 1],
                                                                    ['call-void', "rt_w1d_ecc_p256_dbl_sw", sb, 1]
                                                                ]
                                                            ],
                                                            ['set!', inf, 1]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', dg, 0],
                                    [
                                        'let*',
                                        [
                                            [neg, i64, [select, ['<', dg, 0], 1, 0]],
                                            [idx, i64, ['and', [shr, [select, ['<', dg, 0], ['-', 0, dg], dg], 1], 63]],
                                            [qp, i64, ['+', gp, [shl, idx, 6]]]
                                        ],
                                        [
                                            'if',
                                            ['!=', inf, 0],
                                            [progn, ['call-void', "rt_w1d_ecc_p256_set", sb, qp, neg, z0i, hw], ['set!', inf, 0]],
                                            [
                                                progn,
                                                [
                                                    'if',
                                                    ['!=', hw, 0],
                                                    ['call-void', "rt_p256_madd_hw", sb, qp, neg, stf],
                                                    ['call-void', "rt_w1d_ecc_p256_madd_sw", sb, qp, neg, stf]
                                                ],
                                                [
                                                    'let',
                                                    [[s, i64, [load, i64, ['i64->ptr', stf], 0]]],
                                                    [
                                                        'if',
                                                        ['!=', ['and', s, 1], 0],
                                                        [
                                                            'if',
                                                            ['==', s, 3],
                                                            [
                                                                progn,
                                                                ['call-void', "rt_w1d_ecc_p256_set", sb, qp, neg, z0i, hw],
                                                                [
                                                                    'if',
                                                                    ['!=', hw, 0],
                                                                    ['call-void', "rt_p256_dbl_hw", sb, 1],
                                                                    ['call-void', "rt_w1d_ecc_p256_dbl_sw", sb, 1]
                                                                ]
                                                            ],
                                                            ['set!', inf, 1]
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
                    ['set!', i, ['-', i, 1]]
                ],
                [
                    'if',
                    ['and', ['==', inf, 0], ['>', drun, 0]],
                    [
                        'if',
                        ['!=', hw, 0],
                        ['call-void', "rt_p256_dbl_hw", sb, drun],
                        ['call-void', "rt_w1d_ecc_p256_dbl_sw", sb, drun]
                    ]
                ],
                [store, i64, ['i64->ptr', sb], 2024, inf]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_ed_straus",
            [[sb, i64], [bp, i64], [nsp, i64], [nkp, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [ns, ptr, ['i64->ptr', nsp]],
                    [nk, ptr, ['i64->ptr', nkp]],
                    [first, i64, 1],
                    [drun, i64, 0],
                    [i, i64, 255]
                ],
                [
                    while,
                    ['>=', i, 0],
                    [
                        'let',
                        [[ds, i64, [load, i64, ns, [shl, i, 3]]], [dk, i64, [load, i64, nk, [shl, i, 3]]]],
                        [
                            'if',
                            ['and', ['==', ds, 0], ['==', dk, 0]],
                            ['if', ['==', first, 0], ['set!', drun, ['+', drun, 1]]],
                            [
                                progn,
                                [
                                    'if',
                                    ['==', first, 0],
                                    [
                                        'let',
                                        [[dn, i64, ['+', drun, 1]]],
                                        [
                                            'if',
                                            ['!=', hw, 0],
                                            ['call-void', "rt_fe25519_ed_dbl_hw", sb, dn, 1],
                                            ['call-void', "rt_w1d_ecc_ed_dbl_sw", sb, dn, 1]
                                        ]
                                    ]
                                ],
                                ['set!', first, 0],
                                ['set!', drun, 0],
                                [
                                    'if',
                                    ['!=', ds, 0],
                                    [
                                        'let*',
                                        [
                                            [neg, i64, [select, ['<', ds, 0], 1, 0]],
                                            [idx, i64, ['and', [shr, [select, ['<', ds, 0], ['-', 0, ds], ds], 1], 31]],
                                            [qp, i64, ['+', bp, ['*', idx, 96]]]
                                        ],
                                        [
                                            'if',
                                            ['!=', hw, 0],
                                            ['call-void', "rt_fe25519_ed_add_hw", sb, qp, neg, 1],
                                            ['call-void', "rt_w1d_ecc_ed_add_sw", sb, qp, neg, 1]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', dk, 0],
                                    [
                                        'let*',
                                        [
                                            [neg, i64, [select, ['<', dk, 0], 1, 0]],
                                            [idx, i64, ['and', [shr, [select, ['<', dk, 0], ['-', 0, dk], dk], 1], 7]],
                                            [qp, i64, ['+', sb, [shl, ['+', 120, [shl, idx, 4]], 3]]]
                                        ],
                                        [
                                            'if',
                                            ['!=', hw, 0],
                                            ['call-void', "rt_fe25519_ed_add_hw", sb, qp, neg, 2],
                                            ['call-void', "rt_w1d_ecc_ed_add_sw", sb, qp, neg, 2]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', i, ['-', i, 1]]
                ],
                [
                    'if',
                    ['and', ['==', first, 0], ['>', drun, 0]],
                    [
                        'if',
                        ['!=', hw, 0],
                        ['call-void', "rt_fe25519_ed_dbl_hw", sb, drun, 0],
                        ['call-void', "rt_w1d_ecc_ed_dbl_sw", sb, drun, 0]
                    ]
                ]
            ]
        ]
    ].

%% Field VM non-arithmetic op dispatcher (ops 4..15).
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

%% Field VM main interpreter loop and the `i64-vec-ecc` entrypoints.
% local
xa_air_rt_w1d_ecc_vm_entry() ->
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
        ],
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
                    [u_hi, i64, [sar, ['val->i64', hi], 3]],
                    [r_hi, i64, ['and', u_hi, 4095]]
                ],
                [
                    'if',
                    [
                        '==',
                        [
                            call,
                            "rt_w1d_ecc_run",
                            ['+', ws, 11],
                            n,
                            ['+', wc, 14],
                            [load, i64, ['i64->ptr', ['-', wc, 2]], 8],
                            [sar, ['val->i64', lo], 3],
                            r_hi
                        ],
                        0
                    ],
                    ['call-void', "rt_fatal_str", [data, "rt_d_ecc_bad"]]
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

%% Complete field VM routine list merged into `xa-air-rt-w1d-aead-routines`.
xa_air_rt_w1d_ecc_routines() ->
    xa_append_fast(
        xa_air_rt_w1d_ecc_arith_lo(),
        xa_append_fast(
            xa_air_rt_w1d_ecc_arith_hi(),
            xa_append_fast(
                xa_air_rt_w1d_ecc_moves(),
                xa_append_fast(
                    xa_air_rt_w1d_ecc_vm_ops(),
                    xa_append_fast(
                        xa_air_rt_w1d_ecc_pt_sw(),
                        xa_append_fast(
                            xa_air_rt_w1d_ecc_inv(),
                            xa_append_fast(
                                xa_air_rt_w1d_ecc_inv_pub(),
                                xa_append_fast(
                                    xa_air_rt_w1d_ecc_straus(),
                                    xa_append_fast(xa_air_rt_w1d_ecc_dispatch(), xa_air_rt_w1d_ecc_vm_entry())
                                )
                            )
                        )
                    )
                )
            )
        )
    ).

%% Portable stubs for the 24 x86-64 HW leaf labels on targets without hand-written leaves (Apple, WASM, Windows).
xa_air_rt_w1d_aead_nonx64_stubs() ->
    xa_append_fast(
        xa_append_fast(xa_air_rt_w1d_simd_x64_stubs(), xa_air_rt_w1d_aes_blk_stubs(nil)),
        [
            [routine, "rt_sha512_hw_probe", [[dummy, i64]], '->', [i64], [attrs, noguard], [ret, 1]],
            [
                routine,
                "rt_sha512_blocks_hw",
                [[st, i64], [blk, i64], [n, i64], [kp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [routine, "rt_aead_hw_probe", [[dummy, i64]], '->', [i64], [attrs, noguard], [ret, 1]],
            [routine, "rt_aead_aes128_ecb_hw", [[ctx, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
            [routine, "rt_aead_aes128_gcm_hw", [[ctx, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
            [routine, "rt_aead_aes256_gcm_hw", [[ctx, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
            [routine, "rt_aead_chacha20_avx2", [[ctx, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
            [routine, "rt_pqc_hw_probe", [[dummy, i64]], '->', [i64], [attrs, noguard], [ret, 1]],
            [routine, "rt_keccak4x_hw", [[stp, i64], [rcp, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
            [routine, "rt_keccak1x_hw", [[stp, i64], [rcp, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
            [
                routine,
                "rt_ntt_avx2",
                [[vp, i64], [mode, i64], [zt, i64], [aux, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_pqmul_avx2",
                [[dp, i64], [ap, i64], [bp, i64], [ctl, i64], [asb, i64], [zt, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [routine, "rt_ecc_hw_probe", [[dummy, i64]], '->', [i64], [attrs, noguard], [ret, 1]],
            [
                routine,
                "rt_fe25519_mul_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_sq_hw",
                [[dp, i64], [ap, i64], [n, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_mont_mul_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_mont_sq_hw",
                [[dp, i64], [ap, i64], [n, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_add_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_sub_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_add_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_sub_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [routine, "rt_p256_dbl_hw", [[pp, i64], [cnt, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
            [
                routine,
                "rt_p256_madd_hw",
                [[pp, i64], [qp, i64], [neg, i64], [rp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_ed_dbl_hw",
                [[pp, i64], [cnt, i64], [wt, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_ed_add_hw",
                [[pp, i64], [qp, i64], [neg, i64], [fl, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_ecc_lookup_hw",
                [[dp, i64], [tp, i64], [c, i64], [e, i64], [k, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ]
        ]
    ).

%% Linux AArch64 HW leaf stubs: the `a64-aead-hw` attribute makes the AArch64 backend replace each body with the
%% hand-written AESE/AESMC + PMULL/PMULL2, NEON ChaCha20 or SHA512H leaf from `xa_comp_aead_a64.aln` (tree-shaken
%% with the builtins that call them).
xa_air_rt_w1d_aead_a64_stubs() ->
    xa_append_fast(
        xa_append_fast(xa_air_rt_w1d_simd_x64_stubs(), xa_air_rt_w1d_aes_blk_stubs(true)),
        [
            [
                routine,
                "rt_sha512_hw_probe",
                [[dummy, i64]],
                '->',
                [i64],
                [attrs, noguard, noinline, 'a64-aead-hw'],
                [ret, 1]
            ],
            [
                routine,
                "rt_sha512_blocks_hw",
                [[st, i64], [blk, i64], [n, i64], [kp, i64]],
                '->',
                [i64],
                [attrs, noguard, noinline, 'a64-aead-hw'],
                [ret, 0]
            ],
            [
                routine,
                "rt_aead_hw_probe",
                [[dummy, i64]],
                '->',
                [i64],
                [attrs, noguard, noinline, 'a64-aead-hw'],
                [ret, 1]
            ],
            [
                routine,
                "rt_aead_aes128_ecb_hw",
                [[ctx, i64]],
                '->',
                [i64],
                [attrs, noguard, noinline, 'a64-aead-hw'],
                [ret, 0]
            ],
            [
                routine,
                "rt_aead_aes128_gcm_hw",
                [[ctx, i64]],
                '->',
                [i64],
                [attrs, noguard, noinline, 'a64-aead-hw'],
                [ret, 0]
            ],
            [
                routine,
                "rt_aead_aes256_gcm_hw",
                [[ctx, i64]],
                '->',
                [i64],
                [attrs, noguard, noinline, 'a64-aead-hw'],
                [ret, 0]
            ],
            [
                routine,
                "rt_aead_chacha20_avx2",
                [[ctx, i64]],
                '->',
                [i64],
                [attrs, noguard, noinline, 'a64-aead-hw'],
                [ret, 0]
            ],
            [
                routine,
                "rt_pqc_hw_probe",
                [[dummy, i64]],
                '->',
                [i64],
                [attrs, noguard, noinline, 'a64-aead-hw'],
                [ret, 1]
            ],
            [routine, "rt_keccak4x_hw", [[stp, i64], [rcp, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
            [
                routine,
                "rt_keccak1x_hw",
                [[stp, i64], [rcp, i64]],
                '->',
                [i64],
                [attrs, noguard, noinline, 'a64-aead-hw'],
                [ret, 0]
            ],
            [
                routine,
                "rt_ntt_avx2",
                [[vp, i64], [mode, i64], [zt, i64], [aux, i64]],
                '->',
                [i64],
                [attrs, noguard, noinline, 'a64-aead-hw'],
                [ret, 0]
            ],
            [
                routine,
                "rt_pqmul_avx2",
                [[dp, i64], [ap, i64], [bp, i64], [ctl, i64], [asb, i64], [zt, i64]],
                '->',
                [i64],
                [attrs, noguard, noinline, 'a64-aead-hw'],
                [ret, 0]
            ],
            [routine, "rt_ecc_hw_probe", [[dummy, i64]], '->', [i64], [attrs, noguard], [ret, 1]],
            [
                routine,
                "rt_fe25519_mul_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_sq_hw",
                [[dp, i64], [ap, i64], [n, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_mont_mul_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_mont_sq_hw",
                [[dp, i64], [ap, i64], [n, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_add_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_sub_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_add_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_p256_sub_hw",
                [[dp, i64], [ap, i64], [bp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [routine, "rt_p256_dbl_hw", [[pp, i64], [cnt, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
            [
                routine,
                "rt_p256_madd_hw",
                [[pp, i64], [qp, i64], [neg, i64], [rp, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_ed_dbl_hw",
                [[pp, i64], [cnt, i64], [wt, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_fe25519_ed_add_hw",
                [[pp, i64], [qp, i64], [neg, i64], [fl, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ],
            [
                routine,
                "rt_ecc_lookup_hw",
                [[dp, i64], [tp, i64], [c, i64], [e, i64], [k, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [ret, 0]
            ]
        ]
    ).

%% Complete AEAD routine list merged into `xa-air-rt-w1d-routines`.
xa_air_rt_w1d_aead_routines() ->
    xa_append_fast(
        xa_air_rt_w1d_aead_aes_sw(),
        xa_append_fast(
            xa_air_rt_w1d_aead_ghash_sw(),
            xa_append_fast(
                xa_air_rt_w1d_aead_gcm_sw(),
                xa_append_fast(
                    xa_air_rt_w1d_aead_chacha_sw(),
                    xa_append_fast(
                        xa_air_rt_w1d_aead_poly1305(),
                        xa_append_fast(
                            xa_air_rt_w1d_aead_aes_dispatch(),
                            xa_append_fast(
                                xa_air_rt_w1d_aead_aes_builtins(),
                                xa_append_fast(
                                    xa_air_rt_w1d_aead_cc_builtins(),
                                    xa_append_fast(
                                        xa_air_rt_w1d_keccak_routines(),
                                        xa_append_fast(
                                            xa_air_rt_w1d_pq_ntt_routines(),
                                            xa_append_fast(xa_air_rt_w1d_sha512_routines(), xa_air_rt_w1d_ecc_routines())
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

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

