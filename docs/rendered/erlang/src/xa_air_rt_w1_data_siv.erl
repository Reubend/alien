% [Alien pure view (erlang) | 34 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_siv_data/0, xa_air_rt_w1d_simd_x64_stubs/0, xa_air_rt_w1d_siv_routines/0]).

%% Static data for AES-256-GCM-SIV and the lazily mapped non-moving SecretSlot table.
xa_air_rt_w1d_siv_data() ->
    [
        [
            data,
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
            data,
            "rt_d_sslot_bad",
            "string",
            "secret-slot: invalid handle, length, algorithm, or table full\n"
        ],
        [data, "rt_d_eb_wrong_thr", "string", "ext-bytes: wrong-thread\n"],
        [data, "rt_d_eb_revoked", "string", "ext-bytes: revoked\n"],
        [data, "rt_d_eb_len_max", "string", "ext-bytes: length-exceeds-max\n"],
        [data, "rt_d_eb_escape", "string", "ext-bytes: cannot escape thread-local host-mapped view\n"],
        [data, "rt_d_eb_bad_thr", "string", "ext-bytes: host registration/wrap rejected on this thread\n"]
    ].

% local
xa_air_rt_w1d_siv_core() ->
    [
        [
            routine,
            "rt_w1d_siv_rev16",
            [[src, i64], [dst, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[sp, ptr, ['i64->ptr', src]], [i, i64, 0]],
                [while, ['<', i, 16], [store, i8, dst, i, [load, i8, sp, ['-', 15, i]]], ['set!', i, ['+', i, 1]]]
            ]
        ],
        [
            routine,
            "rt_w1d_siv_mulx_ghash",
            [[h, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[lsb, i64, ['and', [zext, i64, [load, i8, h, 15]], 1]], [mask, i64, ['-', 0, lsb]], [i, i64, 15]],
                [
                    while,
                    ['>', i, 0],
                    [
                        'let',
                        [[cur, i64, [zext, i64, [load, i8, h, i]]], [prev, i64, [zext, i64, [load, i8, h, ['-', i, 1]]]]],
                        [store, i8, h, i, [trunc, i8, ['or', [shr, cur, 1], [shl, ['and', prev, 1], 7]]]]
                    ],
                    ['set!', i, ['-', i, 1]]
                ],
                [
                    'let',
                    [[b0, i64, [shr, [zext, i64, [load, i8, h, 0]], 1]]],
                    [store, i8, h, 0, [trunc, i8, ['xor', b0, ['and', 225, mask]]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_siv_pv_buf",
            [[acc, ptr], [h, ptr], [p, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[blk, ptr, [alloca, 16]], [rev, ptr, [alloca, 16]], [off, i64, 0]],
                [
                    while,
                    ['<=', ['+', off, 16], n],
                    ['call-void', "rt_w1d_siv_rev16", ['+', p, off], rev],
                    [store, i64, acc, 0, ['xor', [load, i64, acc, 0], [bswap64, [load, i64, rev, 0]]]],
                    [store, i64, acc, 8, ['xor', [load, i64, acc, 8], [bswap64, [load, i64, rev, 8]]]],
                    ['call-void', "rt_w1d_ghash_mul_sw", acc, h],
                    ['set!', off, ['+', off, 16]]
                ],
                [
                    'if',
                    ['<', off, n],
                    [
                        'let',
                        [['rem', i64, ['-', n, off]]],
                        [store, i64, blk, 0, 0],
                        [store, i64, blk, 8, 0],
                        [memcpy, blk, ['i64->ptr', ['+', p, off]], 'rem'],
                        ['call-void', "rt_w1d_siv_rev16", ['ptr->i64', blk], rev],
                        [store, i64, acc, 0, ['xor', [load, i64, acc, 0], [bswap64, [load, i64, rev, 0]]]],
                        [store, i64, acc, 8, ['xor', [load, i64, acc, 8], [bswap64, [load, i64, rev, 8]]]],
                        ['call-void', "rt_w1d_ghash_mul_sw", acc, h]
                    ]
                ],
                ['call-void', "rt_w1d_aead_zero_buf", blk, 16],
                ['call-void', "rt_w1d_aead_zero_buf", rev, 16]
            ]
        ],
        [
            routine,
            "rt_w1d_siv_ctr_sw",
            [[rk, ptr], [ctr, ptr], [ip, i64], [ilen, i64], [op, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[ks, ptr, [alloca, 16]], [off, i64, 0]],
                [
                    while,
                    ['<', off, ilen],
                    ['call-void', "rt_w1d_aes_enc_sw", rk, 14, ['ptr->i64', ctr], ['ptr->i64', ks]],
                    [
                        'let',
                        [[c32, i64, ['+', [zext, i64, [load, i32, ctr, 0]], 1]]],
                        [store, i32, ctr, 0, [trunc, i32, c32]]
                    ],
                    [
                        'let',
                        [['rem', i64, ['-', ilen, off]], [k, i64, 0]],
                        ['if', ['>', 'rem', 16], ['set!', 'rem', 16]],
                        [
                            while,
                            ['<', k, 'rem'],
                            [
                                'let',
                                [
                                    [
                                        b,
                                        i64,
                                        [
                                            'xor',
                                            [zext, i64, [load, i8, ['i64->ptr', ['+', ip, ['+', off, k]]], 0]],
                                            [zext, i64, [load, i8, ks, k]]
                                        ]
                                    ]
                                ],
                                [store, i8, ['i64->ptr', ['+', op, ['+', off, k]]], 0, [trunc, i8, b]]
                            ],
                            ['set!', k, ['+', k, 1]]
                        ]
                    ],
                    ['set!', off, ['+', off, 16]]
                ],
                ['call-void', "rt_w1d_aead_zero_buf", ks, 16]
            ]
        ],
        [
            routine,
            "rt_w1d_siv_tag_sw",
            [[h, ptr], [rk, ptr], [np, i64], [ap, i64], [alen, i64], [pp, i64], [plen, i64], [out_tag, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [acc, ptr, [alloca, 16]],
                    [accb, ptr, [alloca, 16]],
                    [lblk, ptr, [alloca, 16]],
                    [s, ptr, [alloca, 16]]
                ],
                [store, i64, acc, 0, 0],
                [store, i64, acc, 8, 0],
                ['call-void', "rt_w1d_siv_pv_buf", acc, h, ap, alen],
                ['call-void', "rt_w1d_siv_pv_buf", acc, h, pp, plen],
                [store, i64, lblk, 0, [shl, alen, 3]],
                [store, i64, lblk, 8, [shl, plen, 3]],
                ['call-void', "rt_w1d_siv_pv_buf", acc, h, ['ptr->i64', lblk], 16],
                [store, i64, accb, 0, [bswap64, [load, i64, acc, 0]]],
                [store, i64, accb, 8, [bswap64, [load, i64, acc, 8]]],
                ['call-void', "rt_w1d_siv_rev16", ['ptr->i64', accb], s],
                [store, i64, s, 0, ['xor', [load, i64, s, 0], [load, i64, ['i64->ptr', np], 0]]],
                [
                    store,
                    i32,
                    s,
                    8,
                    [trunc, i32, ['xor', [zext, i64, [load, i32, s, 8]], [zext, i64, [load, i32, ['i64->ptr', np], 8]]]]
                ],
                [store, i8, s, 15, [trunc, i8, ['and', [zext, i64, [load, i8, s, 15]], 127]]],
                ['call-void', "rt_w1d_aes_enc_sw", rk, 14, ['ptr->i64', s], ['ptr->i64', out_tag]],
                ['call-void', "rt_w1d_aead_zero_buf", acc, 16],
                ['call-void', "rt_w1d_aead_zero_buf", accb, 16],
                ['call-void', "rt_w1d_aead_zero_buf", lblk, 16],
                ['call-void', "rt_w1d_aead_zero_buf", s, 16]
            ]
        ]
    ].

% local
xa_air_rt_w1d_siv_drivers() ->
    [
        [
            routine,
            "rt_w1d_aes256_gcm_siv_sw_inner",
            [[ctx, ptr]],
            '->',
            [i64],
            [attrs, noguard, noinline],
            [
                'let*',
                [
                    [kp, i64, [load, i64, ctx, 0]],
                    [np, i64, [load, i64, ctx, 8]],
                    [ap, i64, [load, i64, ctx, 16]],
                    [alen, i64, [load, i64, ctx, 24]],
                    [ip, i64, [load, i64, ctx, 32]],
                    [ilen, i64, [load, i64, ctx, 40]],
                    [op, i64, [load, i64, ctx, 48]],
                    [tagp, i64, [load, i64, ctx, 56]],
                    [isdec, i64, [load, i64, ctx, 64]],
                    [rk, ptr, [alloca, 240]],
                    [blk, ptr, [alloca, 16]],
                    [tmp, ptr, [alloca, 16]],
                    [akey, ptr, [alloca, 16]],
                    [ekey, ptr, [alloca, 32]],
                    [h, ptr, [alloca, 16]],
                    [ctr, ptr, [alloca, 16]],
                    [etag, ptr, [alloca, 16]],
                    [bi, i64, 0],
                    [ok, i64, 1]
                ],
                ['call-void', "rt_w1d_aes256_expand_sw", kp, rk],
                [memcpy, ['ptr+', blk, 4], ['i64->ptr', np], 12],
                [
                    while,
                    ['<', bi, 6],
                    [store, i32, blk, 0, [trunc, i32, bi]],
                    ['call-void', "rt_w1d_aes_enc_sw", rk, 14, ['ptr->i64', blk], ['ptr->i64', tmp]],
                    [
                        'if',
                        ['<', bi, 2],
                        [store, i64, akey, [shl, bi, 3], [load, i64, tmp, 0]],
                        [store, i64, ekey, [shl, ['-', bi, 2], 3], [load, i64, tmp, 0]]
                    ],
                    ['set!', bi, ['+', bi, 1]]
                ],
                ['call-void', "rt_w1d_aes256_expand_sw", ['ptr->i64', ekey], rk],
                ['call-void', "rt_w1d_siv_rev16", ['ptr->i64', akey], h],
                ['call-void', "rt_w1d_siv_mulx_ghash", h],
                [store, i64, h, 0, [bswap64, [load, i64, h, 0]]],
                [store, i64, h, 8, [bswap64, [load, i64, h, 8]]],
                [
                    'if',
                    ['==', isdec, 0],
                    [
                        progn,
                        ['call-void', "rt_w1d_siv_tag_sw", h, rk, np, ap, alen, ip, ilen, etag],
                        [memcpy, ['i64->ptr', tagp], etag, 16],
                        [memcpy, ctr, etag, 16],
                        [store, i8, ctr, 15, [trunc, i8, ['or', [zext, i64, [load, i8, ctr, 15]], 128]]],
                        ['call-void', "rt_w1d_siv_ctr_sw", rk, ctr, ip, ilen, op]
                    ],
                    [
                        progn,
                        [memcpy, ctr, ['i64->ptr', tagp], 16],
                        [store, i8, ctr, 15, [trunc, i8, ['or', [zext, i64, [load, i8, ctr, 15]], 128]]],
                        ['call-void', "rt_w1d_siv_ctr_sw", rk, ctr, ip, ilen, op],
                        ['call-void', "rt_w1d_siv_tag_sw", h, rk, np, ap, alen, op, ilen, etag],
                        [
                            'if',
                            ['!=', [call, "rt_w1d_aead_tag_eq", ['ptr->i64', etag], tagp], 1],
                            [progn, ['if', ['>', ilen, 0], [memset, ['i64->ptr', op], [trunc, i8, 0], ilen]], ['set!', ok, 0]]
                        ]
                    ]
                ],
                ['call-void', "rt_w1d_aead_zero_buf", rk, 240],
                ['call-void', "rt_w1d_aead_zero_buf", blk, 16],
                ['call-void', "rt_w1d_aead_zero_buf", tmp, 16],
                ['call-void', "rt_w1d_aead_zero_buf", akey, 16],
                ['call-void', "rt_w1d_aead_zero_buf", ekey, 32],
                ['call-void', "rt_w1d_aead_zero_buf", h, 16],
                ['call-void', "rt_w1d_aead_zero_buf", ctr, 16],
                ['call-void', "rt_w1d_aead_zero_buf", etag, 16],
                [ret, ok]
            ]
        ],
        [
            routine,
            "rt_w1d_aes256_gcm_siv_sw",
            [[ctx, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ok, i64, [call, "rt_w1d_aes256_gcm_siv_sw_inner", ctx]]],
                ['call-void', "rt_w1d_aes_scrub_stack"],
                [ret, ok]
            ]
        ],
        [
            routine,
            "rt_w1d_aes256_gcm_siv_run",
            [
                [kp, i64],
                [np, i64],
                [ap, i64],
                [alen, i64],
                [ip, i64],
                [ilen, i64],
                [op, i64],
                [tagp, i64],
                [isdec, i64]
            ],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[flags, i64, [call, "rt_w1d_aead_hw_flags"]], [ctx, ptr, [alloca, 80]]],
                [store, i64, ctx, 0, kp],
                [store, i64, ctx, 8, np],
                [store, i64, ctx, 16, ap],
                [store, i64, ctx, 24, alen],
                [store, i64, ctx, 32, ip],
                [store, i64, ctx, 40, ilen],
                [store, i64, ctx, 48, op],
                [store, i64, ctx, 56, tagp],
                [store, i64, ctx, 64, isdec],
                [store, i64, ctx, 72, flags],
                [
                    'if',
                    ['!=', ['and', flags, 2], 0],
                    [
                        'let',
                        [[r, i64, [call, "rt_aead_aes256_gcm_siv_hw", ['ptr->i64', ctx]]]],
                        ['if', ['>=', r, 0], [ret, r]]
                    ]
                ],
                [ret, [call, "rt_w1d_aes256_gcm_siv_sw", ctx]]
            ]
        ],
        [
            routine,
            "rt_b_bytes_aes256_gcm_siv_seal",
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
                        ['or', ['>', plen, 68719476736], ['>', alen, 68719476736]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_too_long"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', alen, plen], 4]]]
                    ],
                    [
                        'let*',
                        [
                            [out, val, [call, "rt_str_alloc", ['+', plen, 16]]],
                            [op, i64, ['+', ['-', ['val->i64', out], 2], 16]]
                        ],
                        [
                            call,
                            "rt_w1d_aes256_gcm_siv_run",
                            ['+', ['-', ['val->i64', key], 2], 16],
                            ['+', ['-', ['val->i64', nonce], 2], 16],
                            ['+', ['-', ['val->i64', aad], 2], 16],
                            alen,
                            ['+', ['-', ['val->i64', pt], 2], 16],
                            plen,
                            op,
                            ['+', op, plen],
                            0
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_aes256_gcm_siv_open",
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
                    [
                        'let',
                        [[clen, i64, ['-', clen0, 16]]],
                        ['if', ['or', ['>', clen, 68719476736], ['>', alen, 68719476736]], [ret, [nil]]],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', alen, clen], 4]]]
                        ],
                        [
                            'let*',
                            [
                                [out, val, [call, "rt_str_alloc", clen]],
                                [cp, i64, ['+', ['-', ['val->i64', ct], 2], 16]],
                                [op, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                                [
                                    ok,
                                    i64,
                                    [
                                        call,
                                        "rt_w1d_aes256_gcm_siv_run",
                                        ['+', ['-', ['val->i64', key], 2], 16],
                                        ['+', ['-', ['val->i64', nonce], 2], 16],
                                        ['+', ['-', ['val->i64', aad], 2], 16],
                                        alen,
                                        cp,
                                        clen,
                                        op,
                                        ['+', cp, clen],
                                        1
                                    ]
                                ]
                            ],
                            ['if', ['==', ok, 1], [ret, out], [ret, [nil]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Core SecretSlot header, allocator spinlock, per-slot seqlock write helpers, and lazy table allocator.
% local
xa_air_rt_w1d_sslot_core() ->
    [
        [
            routine,
            "rt_w1d_sslot_hdr",
            nil,
            '->',
            [i64],
            [attrs, noguard, noinline],
            [ret, ['val->i64', [data, "rt_d_sslot_hdr"]]]
        ],
        [
            routine,
            "rt_w1d_sslot_lock",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [wasm32, [ret]],
                [
                    portable,
                    [
                        'let',
                        [[lp, ptr, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]]]],
                        [
                            while,
                            ['==', 1, 1],
                            ['let-mv', [[old, i64], [ok, b1]], [cas, i64, lp, 0, 0, 1], ['if', ok, [break]]],
                            ['spin-hint']
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_unlock",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [wasm32, [ret]],
                [portable, ['store-rel', i64, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]], 0, 0]]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_slot_wlock",
            [[sp, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [wasm32, [ret, 0]],
                [
                    portable,
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let',
                            [[s, i64, ['load-acq', i64, sp, 112]]],
                            [
                                'if',
                                ['==', ['and', s, 1], 0],
                                ['let-mv', [[old, i64], [ok, b1]], [cas, i64, sp, 112, s, ['+', s, 1]], ['if', ok, [ret, s]]]
                            ]
                        ],
                        ['spin-hint']
                    ],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_slot_wunlock",
            [[sp, ptr], [s, i64]],
            '->',
            nil,
            [attrs, noguard],
            [impl, [wasm32, [ret]], [portable, ['store-rel', i64, sp, 112, ['+', s, 2]]]]
        ],
        [
            routine,
            "rt_w1d_sslot_table",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[hdr, ptr, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]]], [tbl, i64, [load, i64, hdr, 8]]],
                ['if', ['!=', tbl, 0], [ret, tbl]],
                [
                    'let',
                    [[m, i64, [call, "rt_pal_mmap_anon", 524288]]],
                    ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0]],
                    [call, "rt_pal_madvise", m, 524288, 16],
                    [call, "rt_pal_madvise", m, 524288, 18],
                    [store, i64, hdr, 16, 1],
                    [store, i64, hdr, 24, 0],
                    ['store-rel', i64, hdr, 8, m],
                    [ret, m]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_alloc_copy",
            [[src, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['call-void', "rt_w1d_sslot_lock"],
            [
                'let*',
                [
                    [hdr, ptr, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]]],
                    [tbl, i64, [call, "rt_w1d_sslot_table"]],
                    [cur, i64, [load, i64, hdr, 24]],
                    [k, i64, 0],
                    [h, i64, 0]
                ],
                [
                    'if',
                    ['!=', tbl, 0],
                    [
                        while,
                        ['<', k, 4096],
                        [
                            'let*',
                            [[idx, i64, ['and', ['+', cur, k], 4095]], [sp, ptr, ['i64->ptr', ['+', tbl, [shl, idx, 7]]]]],
                            [
                                'if',
                                ['==', ['load-acq', i64, sp, 0], 0],
                                [
                                    'let',
                                    [[seq, i64, [call, "rt_w1d_sslot_slot_wlock", sp]]],
                                    [
                                        'if',
                                        ['==', [load, i64, sp, 0], 0],
                                        [
                                            'let',
                                            [[g, i64, [load, i64, hdr, 16]]],
                                            [store, i64, hdr, 16, ['+', g, 1]],
                                            [store, i64, hdr, 24, ['and', ['+', idx, 1], 4095]],
                                            [store, i64, sp, 8, n],
                                            [memcpy, ['ptr+', sp, 16], ['i64->ptr', src], n],
                                            ['store-rel', i64, sp, 0, g],
                                            ['call-void', "rt_w1d_sslot_slot_wunlock", sp, seq],
                                            ['set!', h, ['or', [shl, g, 12], idx]],
                                            ['set!', k, 4096]
                                        ],
                                        [progn, ['call-void', "rt_w1d_sslot_slot_wunlock", sp, seq], ['set!', k, ['+', k, 1]]]
                                    ]
                                ],
                                ['set!', k, ['+', k, 1]]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_w1d_sslot_unlock"],
                [ret, h]
            ]
        ]
    ].

%% Lock-free seqlock SecretSlot readers (`rt_w1d_sslot_meta_len`, `rt_w1d_sslot_read`) with zero atomic writes.
% local
xa_air_rt_w1d_sslot_read() ->
    [
        [
            routine,
            "rt_w1d_sslot_meta_len",
            [[h, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<=', h, 0], [ret, -1]],
            [
                'let',
                [[idx, i64, ['and', h, 4095]], [gen, i64, [shr, h, 12]]],
                ['if', ['or', ['>=', idx, 4096], ['<=', gen, 0]], [ret, -1]],
                [
                    'let',
                    [[tbl, i64, ['load-acq', i64, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]], 8]]],
                    ['if', ['==', tbl, 0], [ret, -1]],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', tbl, [shl, idx, 7]]]]],
                        [
                            impl,
                            [
                                wasm32,
                                [
                                    'if',
                                    ['==', [load, i64, sp, 0], gen],
                                    ['let', [[n, i64, [load, i64, sp, 8]]], ['if', ['and', ['>=', n, 1], ['<=', n, 96]], [ret, n]]]
                                ],
                                [ret, -1]
                            ],
                            [
                                portable,
                                [
                                    'if',
                                    ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0],
                                    [
                                        'if',
                                        ['==', [load, i64, sp, 0], gen],
                                        ['let', [[ln, i64, [load, i64, sp, 8]]], ['if', ['and', ['>=', ln, 1], ['<=', ln, 96]], [ret, ln]]]
                                    ],
                                    [
                                        while,
                                        ['==', 1, 1],
                                        [
                                            'let',
                                            [[s1, i64, ['load-acq', i64, sp, 112]]],
                                            ['if', ['!=', ['and', s1, 1], 0], [progn, ['spin-hint'], [continue]]],
                                            [
                                                'let',
                                                [[n, i64, -1]],
                                                [
                                                    'if',
                                                    ['==', [load, i64, sp, 0], gen],
                                                    [
                                                        'let',
                                                        [[ln, i64, [load, i64, sp, 8]]],
                                                        ['if', ['and', ['>=', ln, 1], ['<=', ln, 96]], ['set!', n, ln]]
                                                    ]
                                                ],
                                                [impl, ['x86-64', [progn]], [portable, [fence]]],
                                                ['if', ['==', ['load-acq', i64, sp, 112], s1], [ret, n]]
                                            ]
                                        ]
                                    ]
                                ],
                                [ret, -1]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_read",
            [[h, i64], [dst, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<=', h, 0], [ret, -1]],
            [
                'let',
                [[idx, i64, ['and', h, 4095]], [gen, i64, [shr, h, 12]]],
                ['if', ['or', ['>=', idx, 4096], ['<=', gen, 0]], [ret, -1]],
                [
                    'let',
                    [[tbl, i64, ['load-acq', i64, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]], 8]]],
                    ['if', ['==', tbl, 0], [ret, -1]],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', tbl, [shl, idx, 7]]]]],
                        [
                            impl,
                            [
                                wasm32,
                                [
                                    'if',
                                    ['==', [load, i64, sp, 0], gen],
                                    [
                                        'let',
                                        [[n, i64, [load, i64, sp, 8]]],
                                        ['if', ['and', ['>=', n, 1], ['<=', n, 96]], [progn, [memcpy, dst, ['ptr+', sp, 16], n], [ret, n]]]
                                    ]
                                ],
                                [ret, -1]
                            ],
                            [
                                portable,
                                [
                                    'if',
                                    ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0],
                                    [
                                        'if',
                                        ['==', [load, i64, sp, 0], gen],
                                        [
                                            'let',
                                            [[ln, i64, [load, i64, sp, 8]]],
                                            [
                                                'if',
                                                ['and', ['>=', ln, 1], ['<=', ln, 96]],
                                                [progn, [memcpy, dst, ['ptr+', sp, 16], ln], [ret, ln]]
                                            ]
                                        ]
                                    ],
                                    [
                                        while,
                                        ['==', 1, 1],
                                        [
                                            'let',
                                            [[s1, i64, ['load-acq', i64, sp, 112]]],
                                            ['if', ['!=', ['and', s1, 1], 0], [progn, ['spin-hint'], [continue]]],
                                            [
                                                'let',
                                                [[n, i64, -1]],
                                                [
                                                    'if',
                                                    ['==', [load, i64, sp, 0], gen],
                                                    [
                                                        'let',
                                                        [[ln, i64, [load, i64, sp, 8]]],
                                                        [
                                                            'if',
                                                            ['and', ['>=', ln, 1], ['<=', ln, 96]],
                                                            [progn, [memcpy, dst, ['ptr+', sp, 16], ln], ['set!', n, ln]]
                                                        ]
                                                    ]
                                                ],
                                                [impl, ['x86-64', [progn]], [portable, [fence]]],
                                                ['if', ['==', ['load-acq', i64, sp, 112], s1], [ret, n]],
                                                ['call-void', "rt_w1d_aead_zero_buf", dst, 96]
                                            ]
                                        ]
                                    ]
                                ],
                                [ret, -1]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_borrow",
            [[h, i64], [want, i64], [kbuf, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<=', h, 0], [ret, 0]],
            [
                'let',
                [[tbl, i64, ['load-acq', i64, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]], 8]], [mc, i64, 0]],
                [
                    impl,
                    [wasm32, [progn]],
                    [portable, ['set!', mc, [load, i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0]]]
                ],
                [
                    'if',
                    ['==', mc, 0],
                    [
                        progn,
                        [
                            'if',
                            ['!=', tbl, 0],
                            [
                                'let',
                                [[sp, ptr, ['i64->ptr', ['+', tbl, [shl, ['and', h, 4095], 7]]]], [gen, i64, [shr, h, 12]]],
                                [
                                    'if',
                                    ['and', ['>', gen, 0], ['==', [load, i64, sp, 0], gen], ['==', [load, i64, sp, 8], want]],
                                    [ret, ['+', ['ptr->i64', sp], 16]]
                                ]
                            ]
                        ],
                        [ret, 0]
                    ]
                ]
            ],
            ['if', ['==', [call, "rt_w1d_sslot_read", h, kbuf], want], [ret, ['ptr->i64', kbuf]]],
            ['call-void', "rt_w1d_aead_zero_buf", kbuf, 96],
            [ret, 0]
        ]
    ].

%% Raw-pointer HMAC helper for SecretSlot SHA-256/384/512 (isolated shard for Phase 0 function caps).
% local
xa_air_rt_w1d_sslot_hmac_core() ->
    [
        [
            routine,
            "rt_w1d_sslot_hmac_raw",
            [[alg, i64], [kp, i64], [klen, i64], [mp, i64], [mlen, i64], [op, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', alg, 1],
                [progn, ['call-void', "rt_hmac_sha256_raw", kp, klen, mp, mlen, op], [ret, 32]]
            ],
            [
                'let',
                [
                    [olen, i64, ['if', ['==', alg, 2], 48, 64]],
                    [kblk, ptr, [alloca, 128]],
                    [ipad, ptr, [alloca, 128]],
                    [opad, ptr, [alloca, 128]],
                    [inner, ptr, [alloca, 64]],
                    [obuf, ptr, [alloca, 192]],
                    [i, i64, 0]
                ],
                [memset, kblk, [trunc, i8, 0], 128],
                [
                    'if',
                    ['>', klen, 128],
                    ['call-void', "rt_w1d_sha512_raw", kp, klen, ['ptr->i64', kblk], olen],
                    [memcpy, kblk, ['i64->ptr', kp], klen]
                ],
                [
                    while,
                    ['<', i, 128],
                    [
                        'let',
                        [[b, i64, [zext, i64, [load, i8, kblk, i]]]],
                        [store, i8, ipad, i, [trunc, i8, ['xor', b, 54]]],
                        [store, i8, opad, i, [trunc, i8, ['xor', b, 92]]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'let*',
                    [
                        [ilen, i64, ['+', 128, mlen]],
                        [
                            ibuf,
                            i64,
                            [
                                'if',
                                ['<=', ilen, 512],
                                ['ptr->i64', [alloca, 512]],
                                [call, "rt_pal_mmap_anon", ['and', ['+', ilen, 4095], -4096]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['or', ['<=', ibuf, 0], ['u>', ibuf, -4096]],
                        [
                            progn,
                            ['call-void', "rt_w1d_aead_zero_buf", kblk, 128],
                            ['call-void', "rt_w1d_aead_zero_buf", ipad, 128],
                            ['call-void', "rt_w1d_aead_zero_buf", opad, 128],
                            [ret, 0]
                        ]
                    ],
                    [memcpy, ['i64->ptr', ibuf], ipad, 128],
                    ['if', ['>', mlen, 0], [memcpy, ['i64->ptr', ['+', ibuf, 128]], ['i64->ptr', mp], mlen]],
                    ['call-void', "rt_w1d_sha512_raw", ibuf, ilen, ['ptr->i64', inner], olen],
                    ['call-void', "rt_w1d_aead_zero_buf", ['i64->ptr', ibuf], ['and', ['+', ilen, 7], -8]],
                    ['if', ['>', ilen, 512], [call, "rt_pal_munmap", ibuf, ['and', ['+', ilen, 4095], -4096]]]
                ],
                [memcpy, obuf, opad, 128],
                [memcpy, ['ptr+', obuf, 128], inner, olen],
                ['call-void', "rt_w1d_sha512_raw", ['ptr->i64', obuf], ['+', 128, olen], op, olen],
                ['call-void', "rt_w1d_aead_zero_buf", kblk, 128],
                ['call-void', "rt_w1d_aead_zero_buf", ipad, 128],
                ['call-void', "rt_w1d_aead_zero_buf", opad, 128],
                ['call-void', "rt_w1d_aead_zero_buf", inner, 64],
                ['call-void', "rt_w1d_aead_zero_buf", obuf, 192],
                [ret, olen]
            ]
        ]
    ].

% local
xa_air_rt_w1d_sslot_builtins() ->
    [
        [
            routine,
            "rt_b_secret_slot_from_bytes",
            [[s, val]],
            '->',
            [val],
            [
                'let',
                [[ws, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [[n, i64, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]]],
                    [
                        'if',
                        ['or', ['<', n, 1], ['>', n, 96]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[h, i64, [call, "rt_w1d_sslot_alloc_copy", ['+', ['-', ws, 2], 16], n]]],
                        ['if', ['==', h, 0], [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]],
                        [ret, ['fix-word', [shl, h, 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_from_ffi",
            [[pv, val], [nv, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let*',
                [[p, i64, [call, "rt_ffi_val_to_u64", pv]], [n, i64, [call, "rt_ffi_val_to_i64", nv]]],
                [
                    'if',
                    ['==', p, 0],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', n, 1], ['>', n, 96]],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                ],
                [call, "rt_ffi_ptr_add_raw", p, n],
                [
                    'let',
                    [[h, i64, [call, "rt_w1d_sslot_alloc_copy", p, n]]],
                    ['if', ['==', h, 0], [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]],
                    [ret, ['fix-word', [shl, h, 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_random",
            [[nv, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 2],
            [
                'let',
                [[wn, i64, ['val->i64', nv]]],
                ['if', ['!=', ['and', wn, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let',
                    [[n, i64, [sar, wn, 3]]],
                    [
                        'if',
                        ['or', ['<', n, 1], ['>', n, 96]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[buf, ptr, [alloca, 96]], [off, i64, 0]],
                        [
                            while,
                            ['<', off, n],
                            [
                                'let',
                                [[got, i64, [sys, getrandom, ['+', ['ptr->i64', buf], off], ['-', n, off], 0]]],
                                ['if', ['==', got, -4], [continue]],
                                [
                                    'if',
                                    ['<=', got, 0],
                                    [
                                        progn,
                                        ['call-void', "rt_w1d_aead_zero_buf", buf, 96],
                                        ['call-void', "rt_w1s_io_err"],
                                        [ret, [nil]]
                                    ]
                                ],
                                ['set!', off, ['+', off, got]]
                            ]
                        ],
                        [
                            'let',
                            [[h, i64, [call, "rt_w1d_sslot_alloc_copy", ['ptr->i64', buf], n]]],
                            ['call-void', "rt_w1d_aead_zero_buf", buf, 96],
                            ['if', ['==', h, 0], [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]],
                            [ret, ['fix-word', [shl, h, 3]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_len",
            [[hv, val]],
            '->',
            [val],
            [
                'let',
                [[wh, i64, ['val->i64', hv]]],
                ['if', ['!=', ['and', wh, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let',
                    [[n, i64, [call, "rt_w1d_sslot_meta_len", [sar, wh, 3]]]],
                    [
                        'if',
                        ['or', ['<', n, 1], ['>', n, 96]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                    ],
                    [ret, ['fix-word', [shl, n, 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_live_p",
            [[hv, val]],
            '->',
            [val],
            [
                'let',
                [[wh, i64, ['val->i64', hv]]],
                ['if', ['!=', ['and', wh, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'if',
                    ['>', [call, "rt_w1d_sslot_meta_len", [sar, wh, 3]], 0],
                    [ret, ['$alien:sym:true']],
                    [ret, [nil]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_slice",
            [[hv, val], [offv, val], [nv, val]],
            '->',
            [val],
            [
                'let',
                [[wh, i64, ['val->i64', hv]], [wo, i64, ['val->i64', offv]], [wn, i64, ['val->i64', nv]]],
                [
                    'if',
                    ['or', ['!=', ['and', wh, 7], 0], ['or', ['!=', ['and', wo, 7], 0], ['!=', ['and', wn, 7], 0]]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [off, i64, [sar, wo, 3]],
                        [n, i64, [sar, wn, 3]],
                        [tmp, ptr, [alloca, 96]],
                        [sn, i64, [call, "rt_w1d_sslot_read", [sar, wh, 3], tmp]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', sn, 1],
                            ['or', ['<', off, 0], ['or', ['<', n, 1], ['or', ['>', off, sn], ['>', n, ['-', sn, off]]]]]
                        ],
                        [
                            progn,
                            ['call-void', "rt_w1d_aead_zero_buf", tmp, 96],
                            ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]],
                            [ret, [nil]]
                        ]
                    ],
                    [
                        'let',
                        [[nh, i64, [call, "rt_w1d_sslot_alloc_copy", ['+', ['ptr->i64', tmp], off], n]]],
                        ['call-void', "rt_w1d_aead_zero_buf", tmp, 96],
                        [
                            'if',
                            ['==', nh, 0],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                        ],
                        [ret, ['fix-word', [shl, nh, 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_concat",
            [[h1v, val], [h2v, val]],
            '->',
            [val],
            [
                'let',
                [[w1, i64, ['val->i64', h1v]], [w2, i64, ['val->i64', h2v]]],
                [
                    'if',
                    ['or', ['!=', ['and', w1, 7], 0], ['!=', ['and', w2, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [b1, ptr, [alloca, 96]],
                        [b2, ptr, [alloca, 96]],
                        [n1, i64, [call, "rt_w1d_sslot_read", [sar, w1, 3], b1]],
                        [n2, i64, [call, "rt_w1d_sslot_read", [sar, w2, 3], b2]]
                    ],
                    [
                        'if',
                        ['or', ['<', n1, 1], ['or', ['<', n2, 1], ['>', ['+', n1, n2], 96]]],
                        [
                            progn,
                            ['call-void', "rt_w1d_aead_zero_buf", b1, 96],
                            ['call-void', "rt_w1d_aead_zero_buf", b2, 96],
                            ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]],
                            [ret, [nil]]
                        ]
                    ],
                    [memcpy, ['ptr+', b1, n1], b2, n2],
                    [
                        'let',
                        [[nh, i64, [call, "rt_w1d_sslot_alloc_copy", ['ptr->i64', b1], ['+', n1, n2]]]],
                        ['call-void', "rt_w1d_aead_zero_buf", b1, 96],
                        ['call-void', "rt_w1d_aead_zero_buf", b2, 96],
                        [
                            'if',
                            ['==', nh, 0],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                        ],
                        [ret, ['fix-word', [shl, nh, 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_wipe",
            [[hv, val]],
            '->',
            [val],
            [
                'let',
                [[wh, i64, ['val->i64', hv]]],
                ['if', ['!=', ['and', wh, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [[h, i64, [sar, wh, 3]], [idx, i64, ['and', h, 4095]], [gen, i64, [shr, h, 12]], [wiped, i64, 0]],
                    [
                        'if',
                        ['and', ['>', h, 0], ['<', idx, 4096], ['>', gen, 0]],
                        [
                            'let*',
                            [[hdr, ptr, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]]], [tbl, i64, ['load-acq', i64, hdr, 8]]],
                            [
                                'if',
                                ['!=', tbl, 0],
                                [
                                    'let*',
                                    [
                                        [sp, ptr, ['i64->ptr', ['+', tbl, [shl, idx, 7]]]],
                                        [seq, i64, [call, "rt_w1d_sslot_slot_wlock", sp]]
                                    ],
                                    [
                                        'if',
                                        ['==', [load, i64, sp, 0], gen],
                                        [
                                            progn,
                                            ['call-void', "rt_w1d_aead_zero_buf", ['ptr+', sp, 16], 96],
                                            ['store-rel', i64, sp, 8, 0],
                                            ['store-rel', i64, sp, 0, 0],
                                            [fence],
                                            ['set!', wiped, 1]
                                        ]
                                    ],
                                    ['call-void', "rt_w1d_sslot_slot_wunlock", sp, seq]
                                ]
                            ],
                            [
                                'let',
                                [[ctbl, i64, ['load-acq', i64, hdr, 32]], [smask, i64, ['load-acq', i64, hdr, 40]]],
                                [
                                    'if',
                                    ['and', ['!=', ctbl, 0], ['!=', smask, 0]],
                                    [
                                        'let',
                                        [[sh, i64, 0]],
                                        [
                                            while,
                                            ['<', sh, 16],
                                            [
                                                'if',
                                                ['!=', ['and', smask, [shl, 1, sh]], 0],
                                                [
                                                    'let',
                                                    [[sbase, i64, ['+', ctbl, [shl, sh, 15]]], [k, i64, 0]],
                                                    [
                                                        while,
                                                        ['<', k, 16],
                                                        [
                                                            'let',
                                                            [[ep, ptr, ['i64->ptr', ['+', sbase, [shl, k, 11]]]]],
                                                            ['call-void', "rt_w1d_sslot_ent_lock", ep],
                                                            [
                                                                'if',
                                                                ['==', [load, i64, ep, 0], h],
                                                                [
                                                                    progn,
                                                                    ['store-rel', i64, ep, 0, 0],
                                                                    ['store-rel', i64, ep, 16, 0],
                                                                    ['if', ['==', [load, i64, ep, 32], 0], ['call-void', "rt_w1d_sslot_ent_zero", ep]]
                                                                ]
                                                            ],
                                                            ['call-void', "rt_w1d_sslot_ent_unlock", ep]
                                                        ],
                                                        ['set!', k, ['+', k, 1]]
                                                    ]
                                                ]
                                            ],
                                            ['set!', sh, ['+', sh, 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['==', wiped, 1], [ret, ['$alien:sym:true']], [ret, [nil]]]
                ]
            ]
        ]
    ].

%% Per-entry lock/zero/shard helpers for the 16-shard MADV_DONTDUMP | MADV_WIPEONFORK AES-GCM/TLS1.3 cache.
% local
xa_air_rt_w1d_sslot_gcm_sync() ->
    [
        [
            routine,
            "rt_w1d_sslot_shard",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [wasm32, [ret, 0]],
                [
                    portable,
                    ['let', [[b, i64, ['tc-load', base]]], [ret, ['and', ['+', [shr, b, 14], [shr, b, 18]], 15]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_mark_shard",
            [[sh, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[hdr, ptr, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]]], [bit, i64, [shl, 1, sh]]],
                ['if', ['!=', ['and', ['load-acq', i64, hdr, 40], bit], 0], [ret]],
                [
                    impl,
                    [wasm32, [store, i64, hdr, 40, ['or', [load, i64, hdr, 40], bit]]],
                    [
                        portable,
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'let',
                                [[cur, i64, ['load-acq', i64, hdr, 40]]],
                                ['if', ['!=', ['and', cur, bit], 0], [break]],
                                [
                                    'let-mv',
                                    [[old, i64], [ok, b1]],
                                    [cas, i64, hdr, 40, cur, ['or', cur, bit]],
                                    ['if', ok, [progn, [fence], [break]]]
                                ]
                            ],
                            ['spin-hint']
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_ent_lock",
            [[e, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [wasm32, [ret]],
                [
                    portable,
                    ['if', ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0], [ret]],
                    [
                        while,
                        ['==', 1, 1],
                        ['let-mv', [[old, i64], [ok, b1]], [cas, i64, e, 56, 0, 1], ['if', ok, [break]]],
                        ['spin-hint']
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_ent_unlock",
            [[e, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [wasm32, [ret]],
                [
                    portable,
                    ['if', ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0], [ret]],
                    ['store-rel', i64, e, 56, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_ent_zero",
            [[e, ptr]],
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_w1d_aead_zero_buf", e, 56],
            ['call-void', "rt_w1d_aead_zero_buf", ['ptr+', e, 64], 1984],
            [fence]
        ]
    ].

%% Pre-expanded 16-shard MADV_DONTDUMP | MADV_WIPEONFORK AES-GCM cache table + release + exact byte-length wipe.
% local
xa_air_rt_w1d_sslot_gcm_cache() ->
    [
        [
            routine,
            "rt_w1d_sslot_gcm_has_cache",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [impl, ['x86-64', [ret, 1]], [aarch64, [ret, 1]], [portable, [ret, 0]]]
        ],
        [
            routine,
            "rt_w1d_sslot_zero_bytes",
            [[p, ptr], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[n8, i64, ['and', n, -8]], [base, i64, ['ptr->i64', p]]],
                ['if', ['>', n8, 0], ['call-void', "rt_w1d_aead_zero_buf", p, n8]],
                [
                    'let',
                    [[i, i64, n8]],
                    [
                        while,
                        ['<', i, n],
                        ['store-rel', i8, ['i64->ptr', ['+', base, i]], 0, [trunc, i8, 0]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [fence]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_gcm_table",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[hdr, ptr, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]]], [ctbl, i64, ['load-acq', i64, hdr, 32]]],
                ['if', ['!=', ctbl, 0], [ret, ctbl]],
                ['call-void', "rt_w1d_sslot_lock"],
                [
                    'let',
                    [[c2, i64, [load, i64, hdr, 32]]],
                    ['if', ['!=', c2, 0], [progn, ['call-void', "rt_w1d_sslot_unlock"], [ret, c2]]],
                    [
                        'let',
                        [[m, i64, [call, "rt_pal_mmap_anon", 524288]]],
                        [
                            'if',
                            ['or', ['<=', m, 0], ['u>', m, -4096]],
                            [progn, ['call-void', "rt_w1d_sslot_unlock"], [ret, 0]]
                        ],
                        [call, "rt_pal_madvise", m, 524288, 16],
                        [call, "rt_pal_madvise", m, 524288, 18],
                        ['store-rel', i64, hdr, 32, m],
                        ['call-void', "rt_w1d_sslot_unlock"],
                        [ret, m]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_gcm_release",
            [[ep, i64], [mode, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', ep, 0], [ret]],
            [
                'let',
                [[e, ptr, ['i64->ptr', ep]]],
                ['call-void', "rt_w1d_sslot_ent_lock", e],
                [
                    'let',
                    [[u, i64, ['-', [load, i64, e, 32], 1]]],
                    [store, i64, e, 32, u],
                    [
                        'if',
                        ['==', [load, i64, e, 0], 0],
                        ['if', ['==', u, 0], ['call-void', "rt_w1d_sslot_ent_zero", e]],
                        ['if', ['==', mode, 1], ['store-rel', i64, e, 16, 2]]
                    ]
                ],
                ['call-void', "rt_w1d_sslot_ent_unlock", e]
            ]
        ]
    ].

%% Sharded zero-global-lock AES-GCM cache acquisition (`rt_w1d_sslot_gcm_acquire`).
% local
xa_air_rt_w1d_sslot_gcm_acq() ->
    [
        [
            routine,
            "rt_w1d_sslot_gcm_acquire",
            [[h, i64], [alg, i64], [fl, i64], [kbuf, ptr], [info, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [store, i64, info, 0, 0],
            [store, i64, info, 8, 0],
            ['if', ['<=', h, 0], [ret, -1]],
            [
                'let*',
                [
                    [wantk, i64, ['if', ['or', ['==', alg, 1], ['==', alg, 5]], 16, 32]],
                    [idx, i64, ['and', h, 4095]],
                    [gen, i64, [shr, h, 12]],
                    [hdr, ptr, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]]],
                    [tbl, i64, ['load-acq', i64, hdr, 8]],
                    [hasc, i64, 0]
                ],
                [
                    impl,
                    ['x86-64', ['set!', hasc, 1]],
                    [aarch64, ['if', ['!=', alg, 5], ['set!', hasc, 1]]],
                    [portable, ['set!', hasc, 0]]
                ],
                ['if', ['or', ['<=', gen, 0], ['==', tbl, 0]], [ret, -1]],
                [
                    'let',
                    [[sp, ptr, ['i64->ptr', ['+', tbl, [shl, idx, 7]]]]],
                    [
                        'if',
                        ['and', ['!=', hasc, 0], ['!=', ['and', fl, 2], 0]],
                        [
                            'let*',
                            [
                                [c0, i64, ['load-acq', i64, hdr, 32]],
                                [ctbl, i64, ['if', ['!=', c0, 0], c0, [call, "rt_w1d_sslot_gcm_table"]]]
                            ],
                            [
                                'if',
                                ['!=', ctbl, 0],
                                [
                                    'let',
                                    [[sh, i64, 0], [st_p, i64, 1], [k, i64, 0]],
                                    [
                                        impl,
                                        [wasm32, [progn]],
                                        [
                                            portable,
                                            ['let', [[b, i64, ['tc-load', base]]], ['set!', sh, ['and', ['+', [shr, b, 14], [shr, b, 18]], 15]]],
                                            [
                                                'if',
                                                ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0],
                                                ['set!', st_p, 0]
                                            ]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[sbase, i64, ['+', ctbl, [shl, sh, 15]]]],
                                        [
                                            while,
                                            ['<', k, 4],
                                            [
                                                'let*',
                                                [
                                                    [ep, i64, ['+', sbase, [shl, ['and', ['+', ['+', h, alg], k], 15], 11]]],
                                                    [e, ptr, ['i64->ptr', ep]]
                                                ],
                                                [
                                                    'if',
                                                    [
                                                        'and',
                                                        ['==', ['load-acq', i64, e, 0], h],
                                                        [
                                                            'and',
                                                            ['==', [load, i64, e, 8], alg],
                                                            ['and', ['==', [load, i64, e, 24], fl], ['==', ['load-acq', i64, e, 16], 2]]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['!=', st_p, 0],
                                                        [
                                                            'if',
                                                            ['==', [load, i64, sp, 0], gen],
                                                            [progn, [store, i64, info, 0, ep], [store, i64, info, 8, 2], [ret, wantk]],
                                                            [ret, -1]
                                                        ],
                                                        [
                                                            progn,
                                                            ['call-void', "rt_w1d_sslot_ent_lock", e],
                                                            [
                                                                'if',
                                                                [
                                                                    'and',
                                                                    ['==', [load, i64, e, 0], h],
                                                                    [
                                                                        'and',
                                                                        ['==', [load, i64, e, 8], alg],
                                                                        ['and', ['==', [load, i64, e, 24], fl], ['==', [load, i64, e, 16], 2]]
                                                                    ]
                                                                ],
                                                                [
                                                                    'if',
                                                                    ['==', ['load-acq', i64, sp, 0], gen],
                                                                    [
                                                                        progn,
                                                                        [store, i64, e, 32, ['+', [load, i64, e, 32], 1]],
                                                                        ['call-void', "rt_w1d_sslot_ent_unlock", e],
                                                                        [store, i64, info, 0, ep],
                                                                        [store, i64, info, 8, 2],
                                                                        [ret, wantk]
                                                                    ],
                                                                    [progn, ['call-void', "rt_w1d_sslot_ent_unlock", e], [ret, -1]]
                                                                ]
                                                            ],
                                                            ['call-void', "rt_w1d_sslot_ent_unlock", e]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            ['set!', k, ['+', k, 1]]
                                        ],
                                        ['if', ['!=', [call, "rt_w1d_sslot_meta_len", h], wantk], [ret, -1]],
                                        ['call-void', "rt_w1d_sslot_mark_shard", sh],
                                        ['set!', k, 0],
                                        [
                                            while,
                                            ['<', k, 4],
                                            [
                                                'let*',
                                                [
                                                    [ep, i64, ['+', sbase, [shl, ['and', ['+', ['+', h, alg], k], 15], 11]]],
                                                    [e, ptr, ['i64->ptr', ep]]
                                                ],
                                                [
                                                    'if',
                                                    ['==', ['load-acq', i64, e, 32], 0],
                                                    [
                                                        progn,
                                                        ['call-void', "rt_w1d_sslot_ent_lock", e],
                                                        [
                                                            'if',
                                                            ['==', [load, i64, e, 32], 0],
                                                            [
                                                                'let',
                                                                [[got, i64, [call, "rt_w1d_sslot_read", h, kbuf]]],
                                                                [
                                                                    'if',
                                                                    ['and', ['==', got, wantk], ['==', ['load-acq', i64, sp, 0], gen]],
                                                                    [
                                                                        progn,
                                                                        ['if', ['!=', [load, i64, e, 16], 0], ['call-void', "rt_w1d_sslot_ent_zero", e]],
                                                                        [store, i64, e, 8, alg],
                                                                        [store, i64, e, 24, fl],
                                                                        [store, i64, e, 32, 1],
                                                                        ['store-rel', i64, e, 16, 1],
                                                                        ['store-rel', i64, e, 0, h],
                                                                        ['call-void', "rt_w1d_sslot_ent_unlock", e],
                                                                        [store, i64, info, 0, ep],
                                                                        [store, i64, info, 8, 1],
                                                                        [ret, wantk]
                                                                    ],
                                                                    [
                                                                        progn,
                                                                        ['call-void', "rt_w1d_aead_zero_buf", kbuf, 96],
                                                                        ['call-void', "rt_w1d_sslot_ent_unlock", e],
                                                                        [ret, -1]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        ['call-void', "rt_w1d_sslot_ent_unlock", e]
                                                    ]
                                                ]
                                            ],
                                            ['set!', k, ['+', k, 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[got, i64, [call, "rt_w1d_sslot_read", h, kbuf]]],
                        [
                            'if',
                            ['==', got, wantk],
                            [ret, wantk],
                            [progn, ['call-void', "rt_w1d_aead_zero_buf", kbuf, 96], [ret, -1]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Shared zero-GC AEAD executor for SecretSlot (algs 1..4) and both str-returning and FBIP u8-vec-into entrypoints.
% local
xa_air_rt_w1d_sslot_aead() ->
    [
        [
            routine,
            "rt_w1d_sslot_aead_exec",
            [
                [alg, i64],
                [h, i64],
                [np, i64],
                [ap, i64],
                [alen, i64],
                [ip, i64],
                [plen, i64],
                [op, i64],
                [tagp, i64],
                [isdec, i64]
            ],
            '->',
            [i64],
            [attrs, noguard, noinline],
            [
                'let',
                [[kbuf, ptr, [alloca, 96]]],
                [
                    'if',
                    ['or', ['==', alg, 1], ['==', alg, 2]],
                    [
                        'let*',
                        [
                            [fl, i64, [call, "rt_w1d_aead_hw_flags"]],
                            [info, ptr, [alloca, 16]],
                            [klen, i64, [call, "rt_w1d_sslot_gcm_acquire", h, alg, fl, kbuf, info]]
                        ],
                        ['if', ['<', klen, 0], [ret, -1]],
                        [
                            'let*',
                            [[cep, i64, [load, i64, info, 0]], [cmode, i64, [load, i64, info, 8]], [ctx, ptr, [alloca, 112]]],
                            [store, i64, ctx, 0, ['ptr->i64', kbuf]],
                            [store, i64, ctx, 8, np],
                            [store, i64, ctx, 16, ap],
                            [store, i64, ctx, 24, alen],
                            [store, i64, ctx, 32, ip],
                            [store, i64, ctx, 40, plen],
                            [store, i64, ctx, 48, op],
                            [store, i64, ctx, 56, tagp],
                            [store, i64, ctx, 64, isdec],
                            [store, i64, ctx, 72, fl],
                            [store, i64, ctx, 80, 12],
                            [store, i64, ctx, 88, cep],
                            [store, i64, ctx, 96, cmode],
                            [store, i64, ctx, 104, 0],
                            [
                                'let',
                                [
                                    [
                                        ok,
                                        i64,
                                        [
                                            'if',
                                            ['!=', ['and', fl, 2], 0],
                                            [
                                                'if',
                                                ['==', alg, 1],
                                                [call, "rt_aead_aes128_gcm_hw", ['ptr->i64', ctx]],
                                                [call, "rt_aead_aes256_gcm_hw", ['ptr->i64', ctx]]
                                            ],
                                            [call, "rt_w1d_aes_gcm_sw", ctx, ['if', ['==', alg, 1], 10, 14]]
                                        ]
                                    ],
                                    [mc, i64, 0]
                                ],
                                [
                                    impl,
                                    [wasm32, [progn]],
                                    [portable, ['set!', mc, [load, i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0]]]
                                ],
                                [
                                    'if',
                                    ['and', ['!=', cep, 0], ['or', ['!=', cmode, 2], ['!=', mc, 0]]],
                                    ['call-void', "rt_w1d_sslot_gcm_release", cep, cmode]
                                ],
                                ['if', ['!=', cmode, 2], ['call-void', "rt_w1d_aead_zero_buf", kbuf, 32]],
                                [ret, ok]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[kp, i64, [call, "rt_w1d_sslot_borrow", h, 32, kbuf]], [ok, i64, 0]],
                    ['if', ['==', kp, 0], [ret, -1]],
                    [
                        'if',
                        ['==', alg, 3],
                        [
                            'let',
                            [[otk, ptr, [alloca, 64]], [tried, i64, 0]],
                            [
                                'if',
                                ['!=', ['and', [call, "rt_w1d_aead_hw_flags"], 68], 0],
                                [
                                    'let',
                                    [[ctx, ptr, [alloca, 88]]],
                                    ['call-void', "rt_w1d_cc_ctx_init", ctx, kp, np, ap, alen],
                                    ['set!', ok, [call, "rt_w1d_cc_aead_hw", ctx, ip, plen, op, isdec]],
                                    ['set!', tried, 1]
                                ]
                            ],
                            ['if', ['==', tried, 0], ['call-void', "rt_w1d_chacha20_block_sw", kp, np, 0, otk]],
                            [
                                'if',
                                ['==', tried, 0],
                                [
                                    'if',
                                    ['==', isdec, 0],
                                    [
                                        progn,
                                        ['if', ['>', plen, 0], ['call-void', "rt_w1d_chacha20_xor_sw", kp, np, 1, ip, plen, op]],
                                        ['call-void', "rt_w1d_poly1305_aead", otk, ap, alen, op, plen, tagp],
                                        ['set!', ok, 1]
                                    ],
                                    [
                                        'let',
                                        [[tag, ptr, [alloca, 16]]],
                                        ['call-void', "rt_w1d_poly1305_aead", otk, ap, alen, ip, plen, ['ptr->i64', tag]],
                                        [
                                            'if',
                                            ['==', [call, "rt_w1d_aead_tag_eq", ['ptr->i64', tag], tagp], 1],
                                            [
                                                progn,
                                                ['if', ['>', plen, 0], ['call-void', "rt_w1d_chacha20_xor_sw", kp, np, 1, ip, plen, op]],
                                                ['set!', ok, 1]
                                            ]
                                        ],
                                        ['call-void', "rt_w1d_aead_zero_buf", tag, 16]
                                    ]
                                ]
                            ],
                            ['if', ['==', tried, 0], ['call-void', "rt_w1d_aead_zero_buf", otk, 64]]
                        ],
                        ['set!', ok, [call, "rt_w1d_aes256_gcm_siv_run", kp, np, ap, alen, ip, plen, op, tagp, isdec]]
                    ],
                    ['if', ['==', kp, ['ptr->i64', kbuf]], ['call-void', "rt_w1d_aead_zero_buf", kbuf, 32]],
                    [ret, ok]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_aead_seal",
            [[algv, val], [hv, val], [nonce, val], [aad, val], [pt, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wa0, i64, ['val->i64', algv]],
                    [wh, i64, ['val->i64', hv]],
                    [wn, i64, ['val->i64', nonce]],
                    [wa, i64, ['val->i64', aad]],
                    [wp, i64, ['val->i64', pt]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wa0, 7], 0], ['!=', ['and', wh, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wn, 7], 2], ['or', ['!=', ['and', wa, 7], 2], ['!=', ['and', wp, 7], 2]]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'let',
                    [[alg, i64, [sar, wa0, 3]], [h, i64, [sar, wh, 3]]],
                    [
                        'if',
                        ['or', ['<', alg, 1], ['>', alg, 4]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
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
                            ['or', ['>', plen, 68719476704], ['>', alen, 68719476736]],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_too_long"]], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', alen, plen], 4]]]
                        ],
                        [
                            'let*',
                            [
                                [out, val, [call, "rt_str_alloc", ['+', plen, 16]]],
                                [op, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                                [
                                    rc,
                                    i64,
                                    [
                                        call,
                                        "rt_w1d_sslot_aead_exec",
                                        alg,
                                        h,
                                        ['+', ['-', ['val->i64', nonce], 2], 16],
                                        ['+', ['-', ['val->i64', aad], 2], 16],
                                        alen,
                                        ['+', ['-', ['val->i64', pt], 2], 16],
                                        plen,
                                        op,
                                        ['+', op, plen],
                                        0
                                    ]
                                ]
                            ],
                            ['if', ['<', rc, 0], [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_aead_open",
            [[algv, val], [hv, val], [nonce, val], [aad, val], [ct, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wa0, i64, ['val->i64', algv]],
                    [wh, i64, ['val->i64', hv]],
                    [wn, i64, ['val->i64', nonce]],
                    [wa, i64, ['val->i64', aad]],
                    [wc, i64, ['val->i64', ct]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wa0, 7], 0], ['!=', ['and', wh, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wn, 7], 2], ['or', ['!=', ['and', wa, 7], 2], ['!=', ['and', wc, 7], 2]]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'let',
                    [[alg, i64, [sar, wa0, 3]], [h, i64, [sar, wh, 3]]],
                    [
                        'if',
                        ['or', ['<', alg, 1], ['>', alg, 4]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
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
                        [
                            'if',
                            ['or', ['<', clen0, 16], ['>', alen, 68719476736], ['>', ['-', clen0, 16], 68719476704]],
                            [ret, [nil]]
                        ],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', alen, ['-', clen0, 16]], 4]]]
                        ],
                        [
                            'let*',
                            [
                                [clen, i64, ['-', clen0, 16]],
                                [out, val, [call, "rt_str_alloc", clen]],
                                [cp, i64, ['+', ['-', ['val->i64', ct], 2], 16]],
                                [op, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                                [
                                    rc,
                                    i64,
                                    [
                                        call,
                                        "rt_w1d_sslot_aead_exec",
                                        alg,
                                        h,
                                        ['+', ['-', ['val->i64', nonce], 2], 16],
                                        ['+', ['-', ['val->i64', aad], 2], 16],
                                        alen,
                                        cp,
                                        clen,
                                        op,
                                        ['+', cp, clen],
                                        1
                                    ]
                                ]
                            ],
                            ['if', ['<', rc, 0], [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]],
                            ['if', ['==', rc, 1], [ret, out], [ret, [nil]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Pure FBIP `!u8-vec` in-place AEAD builtins (`secret-slot-aead-seal-into` and `secret-slot-aead-open-into`).
% local
xa_air_rt_w1d_sslot_aead_into() ->
    [
        [
            routine,
            "rt_w1d_sslot_aead_into",
            [
                [affine, i64],
                [isdec, i64],
                [dst, val],
                [algv, val],
                [hv, val],
                [nonce, val],
                [aad, val],
                [src, val],
                [slenv, val]
            ],
            '->',
            [val],
            [
                'let',
                [
                    [dw, i64, ['val->i64', dst]],
                    [sw, i64, ['val->i64', src]],
                    [wa0, i64, ['val->i64', algv]],
                    [wh, i64, ['val->i64', hv]],
                    [wsl, i64, ['val->i64', slenv]],
                    [wn, i64, ['val->i64', nonce]],
                    [wa, i64, ['val->i64', aad]]
                ],
                ['if', ['!=', ['and', dw, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", dw]],
                [
                    'if',
                    ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248],
                    [tailcall, "rt_w1d_err_not_u8v_val", dw]
                ],
                ['if', ['!=', ['and', sw, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", sw]],
                [
                    'if',
                    ['!=', ['and', [load, i64, ['i64->ptr', sw], -5], 248], 248],
                    [tailcall, "rt_w1d_err_not_u8v_val", sw]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', ['or', wa0, wh], wsl], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wn, 7], 2], ['!=', ['and', wa, 7], 2]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'let',
                    [
                        [alg, i64, [sar, wa0, 3]],
                        [h, i64, [sar, wh, 3]],
                        [slen, i64, [sar, wsl, 3]],
                        [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                        [srclen, i64, [load, i64, ['i64->ptr', sw], 3]],
                        [alen, i64, [load, i64, ['i64->ptr', ['-', wa, 2]], 8]]
                    ],
                    [
                        'if',
                        ['or', ['<', alg, 1], ['>', alg, 4]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['!=', [load, i64, ['i64->ptr', ['-', wn, 2]], 8], 12],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_nonce"]], [ret, [nil]]]
                    ],
                    ['if', ['or', ['<', slen, 0], ['>', slen, srclen]], [tailcall, "rt_prim_oob_val"]],
                    ['if', ['and', ['==', isdec, 1], ['<', slen, 16]], [ret, [nil]]],
                    [
                        'let',
                        [[plen, i64, ['if', ['==', isdec, 0], slen, ['-', slen, 16]]]],
                        [
                            'if',
                            ['or', ['>', plen, 68719476704], ['>', alen, 68719476736]],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_too_long"]], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['==', isdec, 0],
                            ['if', ['>', ['+', plen, 16], dlen], [tailcall, "rt_prim_oob_val"]],
                            ['if', ['>', plen, dlen], [tailcall, "rt_prim_oob_val"]]
                        ],
                        [
                            'let',
                            [
                                [sb, i64, ['tc-load', sandbox]],
                                [reuse, i64, 0],
                                [obj, i64, 0],
                                [dobj, i64, ['-', ['val->i64', dst], 5]]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', affine, 0],
                                    ['!=', sb, 2],
                                    [
                                        'or',
                                        [
                                            'and',
                                            ['==', ['tc-load', 'arena-base'], 0],
                                            ['and', ['u>=', dobj, ['tc-load', 'nursery-start']], ['u<', dobj, ['tc-load', 'nursery-end']]]
                                        ],
                                        ['==', [call, "rt_w1d_vec_writable", dobj], 1]
                                    ]
                                ],
                                ['set!', reuse, 1]
                            ],
                            [
                                'if',
                                ['==', sb, 2],
                                [
                                    'call-void',
                                    "rt_w1d_sb_charge",
                                    [
                                        '+',
                                        ['+', 1, [shr, ['+', alen, plen], 4]],
                                        ['if', ['==', reuse, 0], [shr, ['and', ['+', dlen, 23], -8], 6], 0]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['==', reuse, 1],
                                ['set!', obj, ['-', ['val->i64', dst], 5]],
                                [
                                    'let',
                                    [[total, i64, ['and', ['+', dlen, 23], -8]]],
                                    ['set!', obj, [call, "rt_alloc", total]],
                                    [
                                        'let',
                                        [[dsrc, i64, ['-', ['val->i64', dst], 5]]],
                                        [memcpy, ['i64->ptr', ['+', obj, 8]], ['i64->ptr', ['+', dsrc, 8]], ['-', total, 8]],
                                        [store, i64, ['i64->ptr', obj], 0, ['and', [load, i64, ['i64->ptr', dsrc], 0], -5]]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [res, val, ['i64->val', ['or', obj, 5]]],
                                    [ip, i64, ['+', ['val->i64', src], 11]],
                                    [op, i64, ['+', ['val->i64', res], 11]],
                                    [tagp, i64, ['if', ['==', isdec, 0], ['+', op, plen], ['+', ip, plen]]],
                                    [
                                        rc,
                                        i64,
                                        [
                                            call,
                                            "rt_w1d_sslot_aead_exec",
                                            alg,
                                            h,
                                            ['+', ['-', ['val->i64', nonce], 2], 16],
                                            ['+', ['-', ['val->i64', aad], 2], 16],
                                            alen,
                                            ip,
                                            plen,
                                            op,
                                            tagp,
                                            isdec
                                        ]
                                    ]
                                ],
                                ['if', ['<', rc, 0], [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]],
                                ['if', ['==', isdec, 0], [ret, res]],
                                ['if', ['==', rc, 1], [ret, res]],
                                [
                                    'if',
                                    ['and', ['>', plen, 0], ['!=', alg, 3]],
                                    ['call-void', "rt_w1d_sslot_zero_bytes", ['i64->ptr', op], plen]
                                ],
                                [ret, [nil]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_aead_seal_into",
            [[dst, val], [alg, val], [h, val], [nonce, val], [aad, val], [src, val], [slen, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_sslot_aead_into", 0, 0, dst, alg, h, nonce, aad, src, slen]
        ],
        [
            routine,
            "rt_fbip_secret_slot_aead_seal_into",
            [[dst, val], [alg, val], [h, val], [nonce, val], [aad, val], [src, val], [slen, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_sslot_aead_into", 1, 0, dst, alg, h, nonce, aad, src, slen]
        ],
        [
            routine,
            "rt_b_secret_slot_aead_open_into",
            [[dst, val], [alg, val], [h, val], [nonce, val], [aad, val], [src, val], [slen, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_sslot_aead_into", 0, 1, dst, alg, h, nonce, aad, src, slen]
        ],
        [
            routine,
            "rt_fbip_secret_slot_aead_open_into",
            [[dst, val], [alg, val], [h, val], [nonce, val], [aad, val], [src, val], [slen, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_sslot_aead_into", 1, 1, dst, alg, h, nonce, aad, src, slen]
        ]
    ].

%% Cached RFC 8446 TLS 1.3 record key derivation and MADV_DONTDUMP cache acquisition helpers.
% local
xa_air_rt_w1d_sslot_tls13_core() ->
    [
        [
            routine,
            "rt_w1d_sslot_tls13_kdf",
            [[halg, i64], [sec, ptr], [hl, i64], [kl, i64], [kout, ptr], [ivout, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[mbuf, ptr, [alloca, 16]], [obuf, ptr, [alloca, 64]]],
                [store, i8, mbuf, 0, [trunc, i8, 0]],
                [store, i8, mbuf, 1, [trunc, i8, kl]],
                [store, i8, mbuf, 2, [trunc, i8, 9]],
                [store, i8, mbuf, 3, [trunc, i8, 116]],
                [store, i8, mbuf, 4, [trunc, i8, 108]],
                [store, i8, mbuf, 5, [trunc, i8, 115]],
                [store, i8, mbuf, 6, [trunc, i8, 49]],
                [store, i8, mbuf, 7, [trunc, i8, 51]],
                [store, i8, mbuf, 8, [trunc, i8, 32]],
                [store, i8, mbuf, 9, [trunc, i8, 107]],
                [store, i8, mbuf, 10, [trunc, i8, 101]],
                [store, i8, mbuf, 11, [trunc, i8, 121]],
                [store, i8, mbuf, 12, [trunc, i8, 0]],
                [store, i8, mbuf, 13, [trunc, i8, 1]],
                [
                    call,
                    "rt_w1d_sslot_hmac_raw",
                    halg,
                    ['ptr->i64', sec],
                    hl,
                    ['ptr->i64', mbuf],
                    14,
                    ['ptr->i64', obuf]
                ],
                [memcpy, kout, obuf, kl],
                [store, i8, mbuf, 1, [trunc, i8, 12]],
                [store, i8, mbuf, 2, [trunc, i8, 8]],
                [store, i8, mbuf, 9, [trunc, i8, 105]],
                [store, i8, mbuf, 10, [trunc, i8, 118]],
                [store, i8, mbuf, 11, [trunc, i8, 0]],
                [store, i8, mbuf, 12, [trunc, i8, 1]],
                [
                    call,
                    "rt_w1d_sslot_hmac_raw",
                    halg,
                    ['ptr->i64', sec],
                    hl,
                    ['ptr->i64', mbuf],
                    13,
                    ['ptr->i64', obuf]
                ],
                [memcpy, ivout, obuf, 12],
                ['call-void', "rt_w1d_aead_zero_buf", mbuf, 16],
                ['call-void', "rt_w1d_aead_zero_buf", obuf, 64]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_tls13_acquire",
            [[h, i64], [suite, i64], [dir, i64], [fl, i64], [sbuf, ptr], [ivout, ptr], [kbuf, ptr], [info, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [store, i64, info, 0, 0],
            [store, i64, info, 8, 0],
            [
                'let*',
                [
                    [hl, i64, ['if', ['==', suite, 2], 48, 32]],
                    [wantp, i64, [shl, hl, 1]],
                    [kl, i64, ['if', ['==', suite, 1], 16, 32]],
                    [calg, i64, ['+', ['if', ['==', dir, 0], 10, 20], suite]],
                    [soff, i64, ['if', ['==', dir, 0], 0, hl]],
                    [
                        gcm_hw,
                        i64,
                        [
                            'if',
                            [
                                'and',
                                ['or', ['==', suite, 1], ['==', suite, 2]],
                                ['and', ['!=', [call, "rt_w1d_sslot_gcm_has_cache"], 0], ['!=', ['and', fl, 2], 0]]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                ['if', ['!=', [call, "rt_w1d_sslot_meta_len", h], wantp], [ret, -1]],
                [
                    'let*',
                    [
                        [idx, i64, ['and', h, 4095]],
                        [gen, i64, [shr, h, 12]],
                        [hdr, ptr, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]]],
                        [tbl, i64, ['load-acq', i64, hdr, 8]]
                    ],
                    ['if', ['==', tbl, 0], [ret, -1]],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', tbl, [shl, idx, 7]]]], [ctbl, i64, [call, "rt_w1d_sslot_gcm_table"]]],
                        [
                            'if',
                            ['!=', ctbl, 0],
                            [
                                'let*',
                                [[sh, i64, [call, "rt_w1d_sslot_shard"]], [sbase, i64, ['+', ctbl, [shl, sh, 15]]], [k, i64, 0]],
                                [
                                    while,
                                    ['<', k, 4],
                                    [
                                        'let*',
                                        [[ep, i64, ['+', sbase, [shl, ['and', ['+', h, k], 15], 11]]], [e, ptr, ['i64->ptr', ep]]],
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['==', ['load-acq', i64, e, 0], h],
                                                [
                                                    'and',
                                                    ['==', [load, i64, e, 8], calg],
                                                    ['and', ['==', [load, i64, e, 24], fl], ['==', ['load-acq', i64, e, 16], 2]]
                                                ]
                                            ],
                                            [
                                                progn,
                                                ['call-void', "rt_w1d_sslot_ent_lock", e],
                                                [
                                                    'if',
                                                    [
                                                        'and',
                                                        ['==', [load, i64, e, 0], h],
                                                        [
                                                            'and',
                                                            ['==', [load, i64, e, 8], calg],
                                                            ['and', ['==', [load, i64, e, 24], fl], ['==', [load, i64, e, 16], 2]]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['==', ['load-acq', i64, sp, 0], gen],
                                                        [
                                                            progn,
                                                            [store, i64, e, 32, ['+', [load, i64, e, 32], 1]],
                                                            [memcpy, ivout, ['ptr+', e, 40], 12],
                                                            ['if', ['==', gcm_hw, 0], [memcpy, kbuf, ['ptr+', e, 64], kl]],
                                                            ['call-void', "rt_w1d_sslot_ent_unlock", e],
                                                            [store, i64, info, 0, ep],
                                                            [store, i64, info, 8, 2],
                                                            [ret, hl]
                                                        ],
                                                        [progn, ['call-void', "rt_w1d_sslot_ent_unlock", e], [ret, -1]]
                                                    ]
                                                ],
                                                ['call-void', "rt_w1d_sslot_ent_unlock", e]
                                            ]
                                        ]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                ['call-void', "rt_w1d_sslot_mark_shard", sh],
                                [
                                    'let',
                                    [[pass, i64, 0], [full, ptr, [alloca, 96]]],
                                    [
                                        while,
                                        ['<', pass, 2],
                                        ['set!', k, 0],
                                        [
                                            while,
                                            ['<', k, 4],
                                            [
                                                'let*',
                                                [
                                                    [ep, i64, ['+', sbase, [shl, ['and', ['+', h, k], 15], 11]]],
                                                    [e, ptr, ['i64->ptr', ep]],
                                                    [eh0, i64, ['load-acq', i64, e, 0]]
                                                ],
                                                [
                                                    'if',
                                                    [
                                                        'and',
                                                        ['==', ['load-acq', i64, e, 32], 0],
                                                        ['or', ['!=', pass, 0], ['or', ['==', eh0, 0], ['!=', eh0, h]]]
                                                    ],
                                                    [
                                                        progn,
                                                        ['call-void', "rt_w1d_sslot_ent_lock", e],
                                                        [
                                                            'if',
                                                            ['==', [load, i64, e, 32], 0],
                                                            [
                                                                'let',
                                                                [[got, i64, [call, "rt_w1d_sslot_read", h, full]]],
                                                                [
                                                                    'if',
                                                                    ['and', ['==', got, wantp], ['==', ['load-acq', i64, sp, 0], gen]],
                                                                    [
                                                                        progn,
                                                                        ['if', ['!=', [load, i64, e, 16], 0], ['call-void', "rt_w1d_sslot_ent_zero", e]],
                                                                        [store, i64, e, 8, calg],
                                                                        [store, i64, e, 24, fl],
                                                                        [store, i64, e, 32, 1],
                                                                        ['store-rel', i64, e, 16, 1],
                                                                        ['store-rel', i64, e, 0, h],
                                                                        [memcpy, sbuf, ['ptr+', full, soff], hl],
                                                                        ['call-void', "rt_w1d_aead_zero_buf", full, 96],
                                                                        ['call-void', "rt_w1d_sslot_ent_unlock", e],
                                                                        [store, i64, info, 0, ep],
                                                                        [store, i64, info, 8, 1],
                                                                        [ret, hl]
                                                                    ],
                                                                    [
                                                                        progn,
                                                                        ['call-void', "rt_w1d_aead_zero_buf", full, 96],
                                                                        ['call-void', "rt_w1d_sslot_ent_unlock", e],
                                                                        [ret, -1]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        ['call-void', "rt_w1d_sslot_ent_unlock", e]
                                                    ]
                                                ]
                                            ],
                                            ['set!', k, ['+', k, 1]]
                                        ],
                                        ['set!', pass, ['+', pass, 1]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [[full, ptr, [alloca, 96]], [got, i64, [call, "rt_w1d_sslot_read", h, full]]],
                            [
                                'if',
                                ['==', got, wantp],
                                [
                                    progn,
                                    [memcpy, sbuf, ['ptr+', full, soff], hl],
                                    ['call-void', "rt_w1d_aead_zero_buf", full, 96],
                                    [ret, hl]
                                ],
                                [progn, ['call-void', "rt_w1d_aead_zero_buf", full, 96], [ret, -1]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Cached RFC 8446 TLS 1.3 record AEAD executor and `secret-slot-tls13-{seal,open}` builtin entrypoints.
% local
xa_air_rt_w1d_sslot_tls13_ops() ->
    [
        [
            routine,
            "rt_w1d_sslot_tls13_exec",
            [
                [suite, i64],
                [h, i64],
                [dir, i64],
                [seq, i64],
                [ap, i64],
                [alen, i64],
                [ip, i64],
                [plen, i64],
                [op, i64],
                [tagp, i64],
                [isdec, i64],
                [tail_ict, i64]
            ],
            '->',
            [i64],
            [attrs, noguard, noinline],
            [
                'let*',
                [
                    [hl, i64, ['if', ['==', suite, 2], 48, 32]],
                    [halg, i64, ['if', ['==', suite, 2], 2, 1]],
                    [kl, i64, ['if', ['==', suite, 1], 16, 32]],
                    [fl, i64, [call, "rt_w1d_aead_hw_flags"]],
                    [
                        gcm_hw,
                        i64,
                        [
                            'if',
                            [
                                'and',
                                ['or', ['==', suite, 1], ['==', suite, 2]],
                                ['and', ['!=', [call, "rt_w1d_sslot_gcm_has_cache"], 0], ['!=', ['and', fl, 2], 0]]
                            ],
                            1,
                            0
                        ]
                    ],
                    [sbuf, ptr, [alloca, 48]],
                    [ivbuf, ptr, [alloca, 16]],
                    [kbuf, ptr, [alloca, 32]],
                    [nonce, ptr, [alloca, 16]],
                    [info, ptr, [alloca, 16]],
                    [rc, i64, [call, "rt_w1d_sslot_tls13_acquire", h, suite, dir, fl, sbuf, ivbuf, kbuf, info]]
                ],
                ['if', ['<', rc, 0], [ret, -1]],
                [
                    'let',
                    [[cep, i64, [load, i64, info, 0]], [cmode, i64, [load, i64, info, 8]], [ok, i64, 0]],
                    [
                        'if',
                        ['!=', cmode, 2],
                        [
                            progn,
                            ['call-void', "rt_w1d_sslot_tls13_kdf", halg, sbuf, hl, kl, kbuf, ivbuf],
                            ['call-void', "rt_w1d_aead_zero_buf", sbuf, 48],
                            [
                                'if',
                                ['==', cmode, 1],
                                [
                                    'let',
                                    [[ce, ptr, ['i64->ptr', cep]]],
                                    [memcpy, ['ptr+', ce, 40], ivbuf, 12],
                                    ['if', ['==', gcm_hw, 0], [memcpy, ['ptr+', ce, 64], kbuf, kl]]
                                ]
                            ]
                        ]
                    ],
                    [store, i32, nonce, 0, [load, i32, ivbuf, 0]],
                    [
                        store,
                        i32,
                        nonce,
                        4,
                        [
                            trunc,
                            i32,
                            ['xor', [zext, i64, [load, i32, ivbuf, 4]], [zext, i64, [bswap32, [trunc, i32, [shr, seq, 32]]]]]
                        ]
                    ],
                    [
                        store,
                        i32,
                        nonce,
                        8,
                        [trunc, i32, ['xor', [zext, i64, [load, i32, ivbuf, 8]], [zext, i64, [bswap32, [trunc, i32, seq]]]]]
                    ],
                    [
                        'let',
                        [[e_ip, i64, ip], [e_plen, i64, plen], [e_tail, i64, 0]],
                        [
                            'if',
                            ['!=', tail_ict, 0],
                            [
                                'if',
                                ['==', gcm_hw, 1],
                                ['set!', e_tail, tail_ict],
                                [
                                    progn,
                                    ['if', ['>', plen, 0], [memcpy, ['i64->ptr', op], ['i64->ptr', ip], plen]],
                                    [store, i8, ['i64->ptr', ['+', op, plen]], 0, [trunc, i8, ['and', tail_ict, 255]]],
                                    ['set!', e_ip, op],
                                    ['set!', e_plen, ['+', plen, 1]]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['==', suite, 1], ['==', suite, 2]],
                            [
                                'let',
                                [[ctx, ptr, [alloca, 112]]],
                                [store, i64, ctx, 0, ['ptr->i64', kbuf]],
                                [store, i64, ctx, 8, ['ptr->i64', nonce]],
                                [store, i64, ctx, 16, ap],
                                [store, i64, ctx, 24, alen],
                                [store, i64, ctx, 32, e_ip],
                                [store, i64, ctx, 40, e_plen],
                                [store, i64, ctx, 48, op],
                                [store, i64, ctx, 56, tagp],
                                [store, i64, ctx, 64, isdec],
                                [store, i64, ctx, 72, fl],
                                [store, i64, ctx, 80, 12],
                                [store, i64, ctx, 88, ['if', ['==', gcm_hw, 1], cep, 0]],
                                [store, i64, ctx, 96, ['if', ['==', gcm_hw, 1], cmode, 0]],
                                [store, i64, ctx, 104, e_tail],
                                ['set!', ok, [call, "rt_w1d_aes_gcm_dispatch", ctx, ['if', ['==', suite, 1], 10, 14]]]
                            ],
                            [
                                'let',
                                [
                                    [kp, i64, ['ptr->i64', kbuf]],
                                    [np, i64, ['ptr->i64', nonce]],
                                    [otk, ptr, [alloca, 64]],
                                    [tried, i64, 0]
                                ],
                                [
                                    'if',
                                    ['!=', ['and', fl, 68], 0],
                                    [
                                        'let',
                                        [[ctx, ptr, [alloca, 88]]],
                                        ['call-void', "rt_w1d_cc_ctx_init", ctx, kp, np, ap, alen],
                                        ['set!', ok, [call, "rt_w1d_cc_aead_hw", ctx, e_ip, e_plen, op, isdec]],
                                        ['set!', tried, 1]
                                    ]
                                ],
                                ['if', ['==', tried, 0], ['call-void', "rt_w1d_chacha20_block_sw", kp, np, 0, otk]],
                                [
                                    'if',
                                    ['==', tried, 0],
                                    [
                                        'if',
                                        ['==', isdec, 0],
                                        [
                                            progn,
                                            ['if', ['>', e_plen, 0], ['call-void', "rt_w1d_chacha20_xor_sw", kp, np, 1, e_ip, e_plen, op]],
                                            ['call-void', "rt_w1d_poly1305_aead", otk, ap, alen, op, e_plen, tagp],
                                            ['set!', ok, 1]
                                        ],
                                        [
                                            'let',
                                            [[tag, ptr, [alloca, 16]]],
                                            ['call-void', "rt_w1d_poly1305_aead", otk, ap, alen, e_ip, e_plen, ['ptr->i64', tag]],
                                            [
                                                'if',
                                                ['==', [call, "rt_w1d_aead_tag_eq", ['ptr->i64', tag], tagp], 1],
                                                [
                                                    progn,
                                                    ['if', ['>', e_plen, 0], ['call-void', "rt_w1d_chacha20_xor_sw", kp, np, 1, e_ip, e_plen, op]],
                                                    ['set!', ok, 1]
                                                ]
                                            ],
                                            ['call-void', "rt_w1d_aead_zero_buf", tag, 16]
                                        ]
                                    ]
                                ],
                                ['if', ['==', tried, 0], ['call-void', "rt_w1d_aead_zero_buf", otk, 64]]
                            ]
                        ]
                    ],
                    ['if', ['!=', cep, 0], ['call-void', "rt_w1d_sslot_gcm_release", cep, cmode]],
                    ['if', ['or', ['!=', cmode, 2], ['==', gcm_hw, 0]], ['call-void', "rt_w1d_aead_zero_buf", kbuf, 32]],
                    ['call-void', "rt_w1d_aead_zero_buf", ivbuf, 16],
                    ['call-void', "rt_w1d_aead_zero_buf", nonce, 16],
                    [ret, ok]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_tls13_seal",
            [[sv, val], [hv, val], [seqv, val], [ictv, val], [body, val]],
            '->',
            [val],
            [
                'let',
                [
                    [ws, i64, ['val->i64', sv]],
                    [wh, i64, ['val->i64', hv]],
                    [wq, i64, ['val->i64', seqv]],
                    [wi, i64, ['val->i64', ictv]],
                    [wb, i64, ['val->i64', body]]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', ['or', ws, wh], ['or', wq, wi]], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                ['if', ['!=', ['and', wb, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [
                        [suite, i64, [sar, ws, 3]],
                        [h, i64, [sar, wh, 3]],
                        [seq, i64, [sar, wq, 3]],
                        [ict, i64, [sar, wi, 3]],
                        [plen, i64, [load, i64, ['i64->ptr', ['-', wb, 2]], 8]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', suite, 1],
                            ['>', suite, 3],
                            ['<', seq, 0],
                            ['<', ict, 0],
                            ['>', ict, 255],
                            ['>', plen, 16384]
                        ],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', plen, 6], 4]]]
                    ],
                    [
                        'let*',
                        [
                            [out, val, [call, "rt_str_alloc", ['+', plen, 22]]],
                            [bp, i64, ['+', ['-', ['val->i64', body], 2], 16]],
                            [op, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                            [wlen, i64, ['+', plen, 17]]
                        ],
                        [store, i8, ['i64->ptr', op], 0, [trunc, i8, 23]],
                        [store, i8, ['i64->ptr', op], 1, [trunc, i8, 3]],
                        [store, i8, ['i64->ptr', op], 2, [trunc, i8, 3]],
                        [store, i8, ['i64->ptr', op], 3, [trunc, i8, [shr, wlen, 8]]],
                        [store, i8, ['i64->ptr', op], 4, [trunc, i8, ['and', wlen, 255]]],
                        [
                            'let',
                            [
                                [
                                    rc,
                                    i64,
                                    [
                                        call,
                                        "rt_w1d_sslot_tls13_exec",
                                        suite,
                                        h,
                                        0,
                                        seq,
                                        op,
                                        5,
                                        bp,
                                        plen,
                                        ['+', op, 5],
                                        ['+', op, ['+', 6, plen]],
                                        0,
                                        ['+', 256, ict]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', rc, 1],
                                [
                                    progn,
                                    ['call-void', "rt_w1d_sslot_zero_bytes", ['i64->ptr', op], ['+', plen, 22]],
                                    ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]],
                                    [ret, [nil]]
                                ]
                            ],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_tls13_open",
            [[sv, val], [hv, val], [seqv, val], [rec, val]],
            '->',
            [val],
            [
                'let',
                [
                    [ws, i64, ['val->i64', sv]],
                    [wh, i64, ['val->i64', hv]],
                    [wq, i64, ['val->i64', seqv]],
                    [wr, i64, ['val->i64', rec]]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', ['or', ws, wh], wq], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                ['if', ['!=', ['and', wr, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [
                        [suite, i64, [sar, ws, 3]],
                        [h, i64, [sar, wh, 3]],
                        [seq, i64, [sar, wq, 3]],
                        [rlen, i64, [load, i64, ['i64->ptr', ['-', wr, 2]], 8]]
                    ],
                    [
                        'if',
                        ['or', ['<', suite, 1], ['>', suite, 3], ['<', seq, 0]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                    ],
                    ['if', ['or', ['<', rlen, 22], ['>', rlen, 16645]], [ret, [nil]]],
                    [
                        'let',
                        [[clen, i64, ['-', rlen, 21]]],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', 5, clen], 4]]]
                        ],
                        [
                            'let*',
                            [
                                [out, val, [call, "rt_str_alloc", clen]],
                                [rp, i64, ['+', ['-', ['val->i64', rec], 2], 16]],
                                [rpp, ptr, ['i64->ptr', rp]],
                                [op, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                                [b0, i64, [zext, i64, [load, i8, rpp, 0]]],
                                [b1, i64, [zext, i64, [load, i8, rpp, 1]]],
                                [b2, i64, [zext, i64, [load, i8, rpp, 2]]],
                                [wlen, i64, ['or', [shl, [zext, i64, [load, i8, rpp, 3]], 8], [zext, i64, [load, i8, rpp, 4]]]],
                                [
                                    hbad,
                                    i64,
                                    [
                                        'or',
                                        ['or', ['xor', b0, 23], ['xor', b1, 3]],
                                        ['or', ['xor', b2, 3], ['xor', wlen, ['-', rlen, 5]]]
                                    ]
                                ],
                                [
                                    rc,
                                    i64,
                                    [
                                        call,
                                        "rt_w1d_sslot_tls13_exec",
                                        suite,
                                        h,
                                        1,
                                        seq,
                                        rp,
                                        5,
                                        ['+', rp, 5],
                                        clen,
                                        op,
                                        ['+', rp, ['+', 5, clen]],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            ['if', ['<', rc, 0], [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]],
                            [
                                'if',
                                ['and', ['==', rc, 1], ['==', hbad, 0]],
                                [
                                    'let',
                                    [[i, i64, ['-', clen, 1]]],
                                    [
                                        while,
                                        ['and', ['>=', i, 0], ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', op, i]], 0]], 0]],
                                        ['set!', i, ['-', i, 1]]
                                    ],
                                    [
                                        'if',
                                        ['<', i, 0],
                                        [
                                            progn,
                                            ['call-void', "rt_w1d_sslot_zero_bytes", ['i64->ptr', op], clen],
                                            [tailcall, "rt_b_cons", ['fix-word', 0], [data, "rt_d_empty"]]
                                        ],
                                        [
                                            'let',
                                            [[ict, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', op, i]], 0]]], [j, i64, i]],
                                            [
                                                while,
                                                ['<', j, clen],
                                                [store, i8, ['i64->ptr', ['+', op, j]], 0, [trunc, i8, 0]],
                                                ['set!', j, ['+', j, 1]]
                                            ],
                                            [
                                                'if',
                                                ['==', i, 0],
                                                [tailcall, "rt_b_cons", ['fix-word', [shl, ict, 3]], [data, "rt_d_empty"]],
                                                [
                                                    progn,
                                                    [store, i64, ['i64->ptr', ['-', ['val->i64', out], 2]], 8, i],
                                                    [tailcall, "rt_b_cons", ['fix-word', [shl, ict, 3]], out]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['if', ['>', clen, 0], ['call-void', "rt_w1d_sslot_zero_bytes", ['i64->ptr', op], clen]],
                            [ret, [nil]]
                        ]
                    ]
                ]
            ]
        ]
    ].

% local
xa_air_rt_w1d_sslot_kdf() ->
    [
        [
            routine,
            "rt_b_secret_slot_hmac_into",
            [[algv, val], [hv, val], [msg, val]],
            '->',
            [val],
            [
                'let',
                [[wa0, i64, ['val->i64', algv]], [wh, i64, ['val->i64', hv]], [wm, i64, ['val->i64', msg]]],
                [
                    'if',
                    ['or', ['!=', ['and', wa0, 7], 0], ['!=', ['and', wh, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                ['if', ['!=', ['and', wm, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [[alg, i64, [sar, wa0, 3]], [mlen, i64, [load, i64, ['i64->ptr', ['-', wm, 2]], 8]]],
                    [
                        'if',
                        ['or', ['<', alg, 1], ['>', alg, 3]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                    ],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, mlen, 6]]]],
                    [
                        'let*',
                        [
                            [kbuf, ptr, [alloca, 96]],
                            [obuf, ptr, [alloca, 64]],
                            [klen, i64, [call, "rt_w1d_sslot_read", [sar, wh, 3], kbuf]]
                        ],
                        [
                            'if',
                            ['<', klen, 1],
                            [
                                progn,
                                ['call-void', "rt_w1d_aead_zero_buf", kbuf, 96],
                                ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [
                                    olen,
                                    i64,
                                    [
                                        call,
                                        "rt_w1d_sslot_hmac_raw",
                                        alg,
                                        ['ptr->i64', kbuf],
                                        klen,
                                        ['+', ['-', ['val->i64', msg], 2], 16],
                                        mlen,
                                        ['ptr->i64', obuf]
                                    ]
                                ],
                                [nh, i64, ['if', ['>', olen, 0], [call, "rt_w1d_sslot_alloc_copy", ['ptr->i64', obuf], olen], 0]]
                            ],
                            ['call-void', "rt_w1d_aead_zero_buf", kbuf, 96],
                            ['call-void', "rt_w1d_aead_zero_buf", obuf, 64],
                            [
                                'if',
                                ['==', nh, 0],
                                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                            ],
                            [ret, ['fix-word', [shl, nh, 3]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_hkdf_expand",
            [[algv, val], [hv, val], [info, val], [olenv, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wa0, i64, ['val->i64', algv]],
                    [wh, i64, ['val->i64', hv]],
                    [wi, i64, ['val->i64', info]],
                    [wo, i64, ['val->i64', olenv]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wa0, 7], 0], ['or', ['!=', ['and', wh, 7], 0], ['!=', ['and', wo, 7], 0]]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                ['if', ['!=', ['and', wi, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [
                        [alg, i64, [sar, wa0, 3]],
                        [olen, i64, [sar, wo, 3]],
                        [ilen, i64, [load, i64, ['i64->ptr', ['-', wi, 2]], 8]]
                    ],
                    [
                        'if',
                        ['or', ['<', alg, 1], ['>', alg, 3], ['<', olen, 1], ['>', olen, 96], ['>', ilen, 400]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                    ],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 16]],
                    [
                        'let*',
                        [[kbuf, ptr, [alloca, 96]], [klen, i64, [call, "rt_w1d_sslot_read", [sar, wh, 3], kbuf]]],
                        [
                            'if',
                            ['<', klen, 1],
                            [
                                progn,
                                ['call-void', "rt_w1d_aead_zero_buf", kbuf, 96],
                                ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'let',
                            [
                                [hlen, i64, ['if', ['==', alg, 1], 32, ['if', ['==', alg, 2], 48, 64]]],
                                [tprev, ptr, [alloca, 64]],
                                [mbuf, ptr, [alloca, 512]],
                                [okm, ptr, [alloca, 128]],
                                [pos, i64, 0],
                                [ctr, i64, 1]
                            ],
                            [
                                while,
                                ['<', pos, olen],
                                [
                                    'let',
                                    [[ml, i64, 0]],
                                    ['if', ['>', ctr, 1], [progn, [memcpy, mbuf, tprev, hlen], ['set!', ml, hlen]]],
                                    [
                                        'if',
                                        ['>', ilen, 0],
                                        [
                                            progn,
                                            [memcpy, ['ptr+', mbuf, ml], ['i64->ptr', ['+', ['-', ['val->i64', info], 2], 16]], ilen],
                                            ['set!', ml, ['+', ml, ilen]]
                                        ]
                                    ],
                                    [store, i8, mbuf, ml, [trunc, i8, ctr]],
                                    ['set!', ml, ['+', ml, 1]],
                                    [
                                        call,
                                        "rt_w1d_sslot_hmac_raw",
                                        alg,
                                        ['ptr->i64', kbuf],
                                        klen,
                                        ['ptr->i64', mbuf],
                                        ml,
                                        ['ptr->i64', tprev]
                                    ],
                                    [
                                        'let',
                                        [[take, i64, ['-', olen, pos]]],
                                        ['if', ['>', take, hlen], ['set!', take, hlen]],
                                        [memcpy, ['ptr+', okm, pos], tprev, take],
                                        ['set!', pos, ['+', pos, take]]
                                    ],
                                    ['set!', ctr, ['+', ctr, 1]]
                                ]
                            ],
                            [
                                'let',
                                [[nh, i64, [call, "rt_w1d_sslot_alloc_copy", ['ptr->i64', okm], olen]]],
                                ['call-void', "rt_w1d_aead_zero_buf", kbuf, 96],
                                ['call-void', "rt_w1d_aead_zero_buf", tprev, 64],
                                ['call-void', "rt_w1d_aead_zero_buf", mbuf, 512],
                                ['call-void', "rt_w1d_aead_zero_buf", okm, 128],
                                [
                                    'if',
                                    ['==', nh, 0],
                                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                                ],
                                [ret, ['fix-word', [shl, nh, 3]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_hkdf_iv12",
            [[algv, val], [hv, val], [info, val]],
            '->',
            [val],
            [
                'let',
                [[wa0, i64, ['val->i64', algv]], [wh, i64, ['val->i64', hv]], [wi, i64, ['val->i64', info]]],
                [
                    'if',
                    ['or', ['!=', ['and', wa0, 7], 0], ['!=', ['and', wh, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                ['if', ['!=', ['and', wi, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [
                        [alg, i64, [sar, wa0, 3]],
                        [h, i64, [sar, wh, 3]],
                        [ilen, i64, [load, i64, ['i64->ptr', ['-', wi, 2]], 8]]
                    ],
                    [
                        'if',
                        ['or', ['<', alg, 1], ['>', alg, 3], ['>', ilen, 400]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                    ],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 8]],
                    [
                        'let*',
                        [
                            [out, val, [call, "rt_str_alloc", 12]],
                            [kbuf, ptr, [alloca, 96]],
                            [mbuf, ptr, [alloca, 448]],
                            [obuf, ptr, [alloca, 64]],
                            [klen, i64, [call, "rt_w1d_sslot_read", h, kbuf]]
                        ],
                        [
                            'if',
                            ['<', klen, 1],
                            [
                                progn,
                                ['call-void', "rt_w1d_aead_zero_buf", kbuf, 96],
                                ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]],
                                [ret, [nil]]
                            ]
                        ],
                        ['if', ['>', ilen, 0], [memcpy, mbuf, ['i64->ptr', ['+', ['-', ['val->i64', info], 2], 16]], ilen]],
                        [store, i8, mbuf, ilen, [trunc, i8, 1]],
                        [
                            call,
                            "rt_w1d_sslot_hmac_raw",
                            alg,
                            ['ptr->i64', kbuf],
                            klen,
                            ['ptr->i64', mbuf],
                            ['+', ilen, 1],
                            ['ptr->i64', obuf]
                        ],
                        [memcpy, ['i64->ptr', ['+', ['-', ['val->i64', out], 2], 16]], obuf, 12],
                        ['call-void', "rt_w1d_aead_zero_buf", kbuf, 96],
                        ['call-void', "rt_w1d_aead_zero_buf", mbuf, 448],
                        ['call-void', "rt_w1d_aead_zero_buf", obuf, 64],
                        [ret, out]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_aes128_ecb",
            [[hv, val], [blk, val]],
            '->',
            [val],
            [
                'let',
                [[wh, i64, ['val->i64', hv]], [wb, i64, ['val->i64', blk]]],
                ['if', ['!=', ['and', wh, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                ['if', ['!=', ['and', wb, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', wb, 2]], 8], 16],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 4]],
                [
                    'let*',
                    [
                        [h, i64, [sar, wh, 3]],
                        [out, val, [call, "rt_str_alloc", 16]],
                        [op, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                        [bp, i64, ['+', ['-', ['val->i64', blk], 2], 16]],
                        [fl, i64, [call, "rt_w1d_aead_hw_flags"]],
                        [kbuf, ptr, [alloca, 96]],
                        [info, ptr, [alloca, 16]],
                        [c5, i64, 0]
                    ],
                    [impl, ['x86-64', ['set!', c5, 1]], [portable, ['set!', c5, 0]]],
                    [
                        'if',
                        ['and', ['!=', ['and', fl, 2], 0], ['!=', c5, 0]],
                        [
                            'let',
                            [[klen, i64, [call, "rt_w1d_sslot_gcm_acquire", h, 5, fl, kbuf, info]]],
                            [
                                'if',
                                ['!=', klen, 16],
                                [
                                    progn,
                                    ['call-void', "rt_w1d_aead_zero_buf", kbuf, 96],
                                    ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]],
                                    [ret, [nil]]
                                ]
                            ],
                            [
                                'let',
                                [
                                    [cep, i64, [load, i64, info, 0]],
                                    [cmode, i64, [load, i64, info, 8]],
                                    [ctx, ptr, [alloca, 40]],
                                    [mc, i64, 0]
                                ],
                                [store, i64, ctx, 0, ['ptr->i64', kbuf]],
                                [store, i64, ctx, 8, bp],
                                [store, i64, ctx, 16, op],
                                [store, i64, ctx, 24, cep],
                                [store, i64, ctx, 32, cmode],
                                [call, "rt_aead_aes128_ecb_hw", ['ptr->i64', ctx]],
                                [
                                    impl,
                                    [wasm32, [progn]],
                                    [portable, ['set!', mc, [load, i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0]]]
                                ],
                                [
                                    'if',
                                    ['and', ['!=', cep, 0], ['or', ['!=', cmode, 2], ['!=', mc, 0]]],
                                    ['call-void', "rt_w1d_sslot_gcm_release", cep, cmode]
                                ],
                                ['if', ['!=', cmode, 2], ['call-void', "rt_w1d_aead_zero_buf", kbuf, 16]],
                                [ret, out]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[kp, i64, [call, "rt_w1d_sslot_borrow", h, 16, kbuf]]],
                        [
                            'if',
                            ['==', kp, 0],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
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
                                [call, "rt_aead_aes128_ecb_hw", ['ptr->i64', ctx]]
                            ],
                            [
                                progn,
                                ['call-void', "rt_w1d_aes_ecb_enc_sw_run", kp, 10, bp, op],
                                ['call-void', "rt_w1d_aes_scrub_stack"]
                            ]
                        ],
                        ['if', ['==', kp, ['ptr->i64', kbuf]], ['call-void', "rt_w1d_aead_zero_buf", kbuf, 16]],
                        [ret, out]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_ct_eq",
            [[h1v, val], [h2v, val]],
            '->',
            [val],
            [
                'let',
                [[w1, i64, ['val->i64', h1v]], [w2, i64, ['val->i64', h2v]]],
                [
                    'if',
                    ['or', ['!=', ['and', w1, 7], 0], ['!=', ['and', w2, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [b1, ptr, [alloca, 96]],
                        [b2, ptr, [alloca, 96]],
                        [n1, i64, [call, "rt_w1d_sslot_read", [sar, w1, 3], b1]],
                        [n2, i64, [call, "rt_w1d_sslot_read", [sar, w2, 3], b2]]
                    ],
                    [
                        'if',
                        ['or', ['<', n1, 0], ['<', n2, 0]],
                        [
                            progn,
                            ['call-void', "rt_w1d_aead_zero_buf", b1, 96],
                            ['call-void', "rt_w1d_aead_zero_buf", b2, 96],
                            ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]],
                            [ret, [nil]]
                        ]
                    ],
                    [
                        'let',
                        [[diff, i64, ['xor', n1, n2]], [i, i64, 0]],
                        [
                            'if',
                            ['==', n1, n2],
                            [
                                while,
                                ['<', i, n1],
                                [
                                    'set!',
                                    diff,
                                    ['or', diff, ['xor', [zext, i64, [load, i8, b1, i]], [zext, i64, [load, i8, b2, i]]]]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        ['call-void', "rt_w1d_aead_zero_buf", b1, 96],
                        ['call-void', "rt_w1d_aead_zero_buf", b2, 96],
                        ['if', ['==', diff, 0], [ret, ['$alien:sym:true']], [ret, [nil]]]
                    ]
                ]
            ]
        ]
    ].

%% AVX-512VL Keccak-f[1600] dispatch helpers (kept here to preserve the file-size cap on `xa_air_rt_w1_data_aead.aln`).
% local
xa_air_rt_w1d_keccak_avx512() ->
    [
        [
            routine,
            "rt_w1d_keccak_p_hw",
            [[stp, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[fl, i64, [call, "rt_w1d_pqc_hw_flags"]], [rcp, i64, ['val->i64', [data, "rt_d_keccak_rc"]]]],
                [
                    'if',
                    ['!=', ['and', fl, 8], 0],
                    ['if', ['==', [call, "rt_keccak1x_avx512", stp, rcp], 1], [ret, 1]]
                ],
                ['if', ['!=', ['and', fl, 4], 0], [ret, [call, "rt_keccak1x_hw", stp, rcp]]],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w1d_keccak_absorb_hw",
            [[stp, i64], [mp, i64], [n, i64], [rate, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['<', n, rate], ['==', ['and', [call, "rt_w1d_pqc_hw_flags"], 8], 0]], [ret, 0]],
            [
                'let',
                [[nblk, i64, [udiv, n, rate]]],
                [
                    'if',
                    [
                        '==',
                        [call, "rt_keccak1x_absorb_avx512", stp, mp, nblk, rate, ['val->i64', [data, "rt_d_keccak_rc"]]],
                        1
                    ],
                    [ret, ['*', nblk, rate]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w1d_ecc_p256_comb",
            [[sb, i64], [tp, i64], [kp, i64], [hw, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [k, ptr, ['i64->ptr', kp]],
                    [k0, i64, [load, i64, k, 0]],
                    [k1, i64, [load, i64, k, 8]],
                    [k2, i64, [load, i64, k, 16]],
                    [k3, i64, [load, i64, k, 24]],
                    [k4, i64, [load, i64, k, 32]],
                    [w0, i64, ['or', k0, [shl, k1, 52]]],
                    [w1, i64, ['or', [shr, k1, 12], [shl, k2, 40]]],
                    [w2, i64, ['or', [shr, k2, 24], [shl, k3, 28]]],
                    [w3, i64, ['or', [shr, k3, 36], [shl, k4, 16]]],
                    [u, ptr, [alloca, 32]],
                    [z0, ptr, [alloca, 32]],
                    [ny, ptr, [alloca, 32]],
                    [z0i, i64, ['ptr->i64', z0]],
                    [nyi, i64, ['ptr->i64', ny]]
                ],
                [store, i64, u, 0, ['or', [shr, w0, 1], [shl, w1, 63]]],
                [store, i64, u, 8, ['or', [shr, w1, 1], [shl, w2, 63]]],
                [store, i64, u, 16, ['or', [shr, w2, 1], [shl, w3, 63]]],
                [store, i64, u, 24, [shr, w3, 1]],
                [memset, z0, 0, 32],
                [
                    'let*',
                    [
                        [v0, i64, ['and', [load, i64, u, 0], 15]],
                        [neg0, i64, ['xor', [shr, v0, 3], 1]],
                        [idx0, i64, ['and', ['xor', v0, ['-', 0, neg0]], 7]]
                    ],
                    [
                        'if',
                        ['!=', hw, 0],
                        ['call-void', "rt_ecc_lookup_hw", sb, tp, 2, 8, idx0],
                        ['call-void', "rt_w1d_ecc_lookup", sb, tp, 8, 8, idx0]
                    ],
                    [
                        'if',
                        ['!=', hw, 0],
                        ['call-void', "rt_p256_sub_hw", nyi, z0i, ['+', sb, 32]],
                        ['call-void', "rt_w1d_ecc_sub", nyi, z0i, ['+', sb, 32], 1]
                    ],
                    ['call-void', "rt_w1d_ecc_cmov", ['+', sb, 32], nyi, 4, ['-', 0, neg0]],
                    [memcpy, ['i64->ptr', ['+', sb, 64]], ['i64->ptr', ['+', sb, 672]], 32]
                ],
                [
                    'let',
                    [[j, i64, 1]],
                    [
                        while,
                        ['<', j, 63],
                        [
                            'let*',
                            [
                                [wj, i64, [load, i64, u, [shl, [shr, j, 4], 3]]],
                                [vj, i64, ['and', [shr, wj, [shl, ['and', j, 15], 2]], 15]],
                                [neg, i64, ['xor', [shr, vj, 3], 1]],
                                [idx, i64, ['and', ['xor', vj, ['-', 0, neg]], 7]],
                                [tj, i64, ['+', tp, [shl, j, 9]]]
                            ],
                            [
                                'if',
                                ['!=', hw, 0],
                                [
                                    progn,
                                    ['call-void', "rt_ecc_lookup_hw", ['+', sb, 96], tj, 2, 8, idx],
                                    ['call-void', "rt_p256_madd_hw", sb, ['+', sb, 96], neg, ['+', sb, 320]]
                                ],
                                [
                                    progn,
                                    ['call-void', "rt_w1d_ecc_lookup", ['+', sb, 96], tj, 8, 8, idx],
                                    ['call-void', "rt_w1d_ecc_p256_madd_sw", sb, ['+', sb, 96], neg, ['+', sb, 320]]
                                ]
                            ]
                        ],
                        ['set!', j, ['+', j, 1]]
                    ]
                ],
                [
                    'let',
                    [[idx63, i64, ['and', [shr, [load, i64, u, 24], 60], 7]]],
                    [
                        'if',
                        ['!=', hw, 0],
                        ['call-void', "rt_ecc_lookup_hw", ['+', sb, 192], ['+', tp, 32256], 2, 8, idx63],
                        ['call-void', "rt_w1d_ecc_lookup", ['+', sb, 192], ['+', tp, 32256], 8, 8, idx63]
                    ],
                    [memcpy, ['i64->ptr', ['+', sb, 256]], ['i64->ptr', ['+', sb, 672]], 32]
                ],
                ['call-void', "rt_w1d_aead_zero_buf", u, 32],
                ['call-void', "rt_w1d_aead_zero_buf", ny, 32]
            ]
        ]
    ].

%% Portable fallback stubs for the seven x86-64 SIMD leaves (return -1 / 0 -> callers take AVX2/A64/SW paths).
xa_air_rt_w1d_simd_x64_stubs() ->
    [
        [
            routine,
            "rt_aead_chacha20_avx512",
            [[ctx, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [ret, -1]
        ],
        [
            routine,
            "rt_sha512_blocks_avx512",
            [[st, i64], [blk, i64], [n, i64], [kp, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [ret, 0]
        ],
        [
            routine,
            "rt_aead_aes256_gcm_siv_hw",
            [[ctx, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [ret, -1]
        ],
        [
            routine,
            "rt_keccak1x_avx512",
            [[stp, i64], [rcp, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [ret, 0]
        ],
        [
            routine,
            "rt_keccak1x_absorb_avx512",
            [[stp, i64], [mp, i64], [nblk, i64], [rate, i64], [rcp, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [ret, 0]
        ],
        [
            routine,
            "rt_argon2_fill_block_avx512",
            [[dstp, i64], [prevp, i64], [refp, i64], [xorp, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [ret, 0]
        ],
        [
            routine,
            "rt_argon2_fill_block_avx2",
            [[dstp, i64], [prevp, i64], [refp, i64], [xorp, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [ret, 0]
        ]
    ].

%% R2 ext-bytes core resolver, predicate, constructors, and scalar/word accessors.
% local
xa_air_rt_w1d_ext_bytes_core() ->
    [
        [
            routine,
            "rt_ext_bytes_resolve",
            [[v, val]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [progn, ['call-void', "rt_err_type"], [ret, 0, 0]]],
                [
                    'let*',
                    [[op, ptr, ['i64->ptr', ['-', w, 5]]], [sub, i64, ['and', [load, i64, op, 0], 248]]],
                    ['if', ['!=', sub, 64], [progn, ['call-void', "rt_err_type"], [ret, 0, 0]]],
                    [
                        'let',
                        [[bk, i64, [load, i64, op, 8]], [bo, i64, [load, i64, op, 16]], [blen, i64, [load, i64, op, 24]]],
                        ['if', ['!=', bk, 7], [ret, ['+', ['+', ['-', bk, 2], 16], bo], blen]],
                        [
                            impl,
                            [wasm32, [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_revoked"]], [ret, 0, 0]]],
                            [
                                portable,
                                [
                                    'let',
                                    [[oid, i64, [load, i64, op, 40]], [tc_oid, i64, ['tc-load', 'ext-bytes-owner-id']]],
                                    [
                                        'if',
                                        ['!=', oid, tc_oid],
                                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_wrong_thr"]], [ret, 0, 0]]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [sg, i64, [load, i64, op, 32]],
                                            [sidx, i64, ['and', sg, 4095]],
                                            [egen, i64, [shr, sg, 12]],
                                            [tptr, i64, ['tc-load', 'ext-bytes-tab-ptr']],
                                            [tcap, i64, ['tc-load', 'ext-bytes-tab-cap']]
                                        ],
                                        [
                                            'if',
                                            ['or', ['==', tptr, 0], ['u>=', sidx, tcap]],
                                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_revoked"]], [ret, 0, 0]]
                                        ],
                                        [
                                            'if',
                                            ['!=', [load, i64, ['i64->ptr', ['+', tptr, [shl, sidx, 6]]], 0], ['or', [shl, egen, 8], 1]],
                                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_revoked"]], [ret, 0, 0]]
                                        ],
                                        [ret, bo, blen]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_p",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                [
                    'if',
                    [
                        'and',
                        ['==', ['and', w, 7], 5],
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 64]
                    ],
                    [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0]],
                    [ret, [nil]]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_from_str",
            [[s, val]],
            '->',
            [val],
            [
                'let',
                [[sw, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', sw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', ['-', sw, 2]], 8]]],
                    [
                        'if',
                        ['u>', slen, 1073741824],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_len_max"]], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [[p, i64, [call, "rt_alloc", 48]], [pp, ptr, ['i64->ptr', p]]],
                        [store, i64, pp, 0, 12352],
                        [store, i64, pp, 8, 7],
                        [store, i64, pp, 16, 0],
                        [store, i64, pp, 24, slen],
                        [store, i64, pp, 32, 0],
                        [store, i64, pp, 40, 0],
                        ['call-void', "rt_rem_slot", ['+', p, 8], ['val->i64', s]],
                        [ret, ['i64->val', ['or', p, 5]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_len",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let-mv',
                [[base, i64], [blen, i64]],
                [call, "rt_ext_bytes_resolve", v],
                [ret, ['i64->val', [shl, blen, 3]]]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_u8_at",
            [[v, val], [off_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]]],
                ['if', ['!=', ['and', ow, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', blen, 1], ['u>', off, ['-', blen, 1]]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [ret, ['i64->val', [shl, [zext, i64, [load, i8, ['i64->ptr', ['+', base, off]], 0]], 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_u16_at",
            [[v, val], [off_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]]],
                ['if', ['!=', ['and', ow, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', blen, 2], ['u>', off, ['-', blen, 2]]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [ret, ['i64->val', [shl, [zext, i64, [load, i16, ['i64->ptr', ['+', base, off]], 0]], 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_u32_at",
            [[v, val], [off_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]]],
                ['if', ['!=', ['and', ow, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', blen, 4], ['u>', off, ['-', blen, 4]]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [ret, ['i64->val', [shl, [zext, i64, [load, i32, ['i64->ptr', ['+', base, off]], 0]], 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_i64_at",
            [[v, val], [off_v, val]],
            '->',
            [val],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]]],
                ['if', ['!=', ['and', ow, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', blen, 8], ['u>', off, ['-', blen, 8]]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [
                            'let',
                            [[raw, i64, [load, i64, ['i64->ptr', ['+', base, off]], 0]]],
                            [tailcall, "rt_w1d_i64_to_val", raw]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_u64_at",
            [[v, val], [off_v, val]],
            '->',
            [val],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]]],
                ['if', ['!=', ['and', ow, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', blen, 8], ['u>', off, ['-', blen, 8]]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [
                            'let',
                            [[raw, i64, [load, i64, ['i64->ptr', ['+', base, off]], 0]]],
                            ['if', ['u<', raw, 1152921504606846976], [ret, ['i64->val', [shl, raw, 3]]]],
                            [tailcall, "rt_w1d_u64_to_val", raw]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% R2 ext-bytes slice, materialize, crc32c, comparison, and !ffi wrap leaves.
% local
xa_air_rt_w1d_ext_bytes_ops() ->
    [
        [
            routine,
            "rt_ext_bytes_slice",
            [[v, val], [off_v, val], [n_v, val]],
            '->',
            [val],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]], [nw, i64, ['val->i64', n_v]]],
                [
                    'if',
                    ['or', ['!=', ['and', ow, 7], 0], ['!=', ['and', nw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]], [n, i64, [sar, nw, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', n, 0], ['u>', n, blen], ['u>', off, ['-', blen, n]]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [
                            'let*',
                            [
                                [p, i64, [call, "rt_alloc", 48]],
                                [pp, ptr, ['i64->ptr', p]],
                                [vp, ptr, ['i64->ptr', ['-', ['val->i64', v], 5]]],
                                [bk, i64, [load, i64, vp, 8]],
                                [bo, i64, [load, i64, vp, 16]],
                                [sg, i64, [load, i64, vp, 32]],
                                [oid, i64, [load, i64, vp, 40]]
                            ],
                            [store, i64, pp, 0, 12352],
                            [store, i64, pp, 8, 7],
                            [store, i64, pp, 16, ['+', bo, off]],
                            [store, i64, pp, 24, n],
                            [store, i64, pp, 32, sg],
                            [store, i64, pp, 40, oid],
                            ['if', ['!=', bk, 7], ['call-void', "rt_rem_slot", ['+', p, 8], bk]],
                            [ret, ['i64->val', ['or', p, 5]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_to_str",
            [[v, val], [off_v, val], [n_v, val]],
            '->',
            [val],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]], [nw, i64, ['val->i64', n_v]]],
                [
                    'if',
                    ['or', ['!=', ['and', ow, 7], 0], ['!=', ['and', nw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]], [n, i64, [sar, nw, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', n, 0], ['u>', n, blen], ['u>', off, ['-', blen, n]]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 12], 1]]],
                        ['if', ['==', n, 0], [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_val_empty_str"]], 0]]],
                        [
                            'let*',
                            [
                                [out, val, [call, "rt_str_alloc", n]],
                                [vp, ptr, ['i64->ptr', ['-', ['val->i64', v], 5]]],
                                [bk, i64, [load, i64, vp, 8]],
                                [bo, i64, [load, i64, vp, 16]],
                                [src, i64, ['if', ['==', bk, 7], ['+', bo, off], ['+', ['+', ['-', bk, 2], 16], ['+', bo, off]]]]
                            ],
                            [memcpy, ['i64->ptr', ['+', ['-', ['val->i64', out], 2], 16]], ['i64->ptr', src], n],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_crc32c",
            [[seed_v, val], [v, val], [off_v, val], [n_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[sw, i64, ['val->i64', seed_v]], [ow, i64, ['val->i64', off_v]], [nw, i64, ['val->i64', n_v]]],
                [
                    'if',
                    ['or', ['!=', ['and', sw, 7], 0], ['!=', ['and', ow, 7], 0], ['!=', ['and', nw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]], [n, i64, [sar, nw, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', n, 0], ['u>', n, blen], ['u>', off, ['-', blen, n]]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 12], 1]]],
                        [
                            'let',
                            [[c, i64, [call, "rt_crc32c_raw", ['and', [sar, sw, 3], 4294967295], ['+', base, off], n]]],
                            [ret, ['i64->val', [shl, ['and', c, 4294967295], 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% R2 ext-bytes comparison and !ffi wrap leaves.
% local
xa_air_rt_w1d_ext_bytes_ops_b() ->
    [
        [
            routine,
            "rt_ext_bytes_eq",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[aw, i64, ['val->i64', a]], [bw, i64, ['val->i64', b]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', aw, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', aw, 5]], 0], 248], 64],
                        ['!=', ['and', bw, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', bw, 5]], 0], 248], 64]
                    ],
                    [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                ],
                [
                    'let-mv',
                    [[ba, i64], [la, i64]],
                    [call, "rt_ext_bytes_resolve", a],
                    [
                        'let-mv',
                        [[bb, i64], [lb, i64]],
                        [call, "rt_ext_bytes_resolve", b],
                        ['if', ['!=', la, lb], [ret, [nil]]],
                        ['if', ['==', la, 0], [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0]]],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, la, 12], 1]]],
                        [
                            'if',
                            ['!=', [call, "rt_w1d_eq_bytes_raw", ba, la, bb, lb], 0],
                            [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0]],
                            [ret, [nil]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_eq_str_at",
            [[v, val], [off_v, val], [s, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]], [sw, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', ow, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                ['if', ['!=', ['and', sw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]], [slen, i64, [load, i64, ['i64->ptr', ['-', sw, 2]], 8]]],
                        ['if', ['<', off, 0], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                        ['if', ['or', ['u>', off, blen], ['u>', slen, ['-', blen, off]]], [ret, [nil]]],
                        ['if', ['==', slen, 0], [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0]]],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            ['call-void', "rt_w1d_sb_charge", ['+', [shr, slen, 12], 1]]
                        ],
                        [
                            'if',
                            ['!=', [call, "rt_w1d_eq_bytes_raw", ['+', base, off], slen, ['+', ['-', sw, 2], 16], slen], 0],
                            [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0]],
                            [ret, [nil]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_cmp_str_range",
            [[v, val], [off_v, val], [n_v, val], [key, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]], [nw, i64, ['val->i64', n_v]], [kw, i64, ['val->i64', key]]],
                [
                    'if',
                    ['or', ['!=', ['and', ow, 7], 0], ['!=', ['and', nw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                ['if', ['!=', ['and', kw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]], [n, i64, [sar, nw, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', n, 0], ['u>', n, blen], ['u>', off, ['-', blen, n]]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [
                            'let*',
                            [
                                [klen, i64, [load, i64, ['i64->ptr', ['-', kw, 2]], 8]],
                                [mlen, i64, ['if', ['<', n, klen], n, klen]]
                            ],
                            [
                                'if',
                                ['==', ['tc-load', sandbox], 2],
                                ['call-void', "rt_w1d_sb_charge", ['+', [shr, mlen, 12], 1]]
                            ],
                            [
                                'let',
                                [
                                    [p1, ptr, ['i64->ptr', ['+', base, off]]],
                                    [p2, ptr, ['i64->ptr', ['+', ['-', ['val->i64', key], 2], 16]]],
                                    [i, i64, 0]
                                ],
                                [
                                    while,
                                    ['<', i, mlen],
                                    [
                                        'let',
                                        [[b1, i64, [zext, i64, [loadx, i8, p1, i, 1, 0]]], [b2, i64, [zext, i64, [loadx, i8, p2, i, 1, 0]]]],
                                        ['if', ['<', b1, b2], [ret, ['i64->val', -8]]],
                                        ['if', ['>', b1, b2], [ret, ['i64->val', 8]]]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                ['if', ['<', n, klen], [ret, ['i64->val', -8]]],
                                ['if', ['>', n, klen], [ret, ['i64->val', 8]]],
                                [ret, ['i64->val', 0]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_ext_bytes_wrap",
            [[tok_v, val]],
            '->',
            [val],
            [
                impl,
                [wasm32, [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_bad_thr"]], [ret, [nil]]]],
                [
                    portable,
                    [
                        'let',
                        [[tc, i64, ['tc-load', base]], [tw, i64, ['val->i64', tok_v]]],
                        [
                            'if',
                            [
                                'or',
                                ['==', ['tc-load', sandbox], 2],
                                ['==', ['tc-load', 'non-main'], 2],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 70072]], 0], 0]
                            ],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_bad_thr"]], [ret, [nil]]]
                        ],
                        ['if', ['!=', ['and', tw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                        [
                            'let*',
                            [
                                [tok, i64, [sar, tw, 3]],
                                [sidx, i64, ['and', tok, 4095]],
                                [gen, i64, [shr, tok, 12]],
                                [oid, i64, ['tc-load', 'ext-bytes-owner-id']],
                                [tptr, i64, ['tc-load', 'ext-bytes-tab-ptr']],
                                [tcap, i64, ['tc-load', 'ext-bytes-tab-cap']]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['<=', tok, 0],
                                    ['==', gen, 0],
                                    ['u>=', gen, 281474976710656],
                                    ['==', oid, 0],
                                    ['==', tptr, 0],
                                    ['u>=', sidx, tcap]
                                ],
                                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_revoked"]], [ret, [nil]]]
                            ],
                            [
                                'let',
                                [[sp, ptr, ['i64->ptr', ['+', tptr, [shl, sidx, 6]]]]],
                                [
                                    'if',
                                    ['!=', [load, i64, sp, 0], ['or', [shl, gen, 8], 1]],
                                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_revoked"]], [ret, [nil]]]
                                ],
                                [
                                    'let*',
                                    [
                                        [bptr, i64, [load, i64, sp, 8]],
                                        [mlen, i64, [load, i64, sp, 16]],
                                        [p, i64, [call, "rt_alloc", 48]],
                                        [pp, ptr, ['i64->ptr', p]]
                                    ],
                                    [store, i64, pp, 0, 12352],
                                    [store, i64, pp, 8, 7],
                                    [store, i64, pp, 16, bptr],
                                    [store, i64, pp, 24, mlen],
                                    [store, i64, pp, 32, tok],
                                    [store, i64, pp, 40, oid],
                                    [ret, ['i64->val', ['or', p, 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% R2 sticky-gated deep transitive pre-scan (off-heap worklist + off-heap visited hash set, zero header writes).
% local
xa_air_rt_w1d_ext_bytes_prescan() ->
    [
        [
            routine,
            "rt_w1d_eb_vis_add",
            [[obj, i64], [vp_slot, i64], [vc_slot, i64], [vn_slot, i64], [vm_slot, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [wasm32, [ret, 0]],
                [
                    portable,
                    [
                        'let*',
                        [
                            [vptr, i64, [load, i64, ['i64->ptr', vp_slot], 0]],
                            [vcap, i64, [load, i64, ['i64->ptr', vc_slot], 0]],
                            [vcnt, i64, [load, i64, ['i64->ptr', vn_slot], 0]],
                            [mask, i64, ['-', vcap, 1]],
                            [j, i64, ['and', [shr, ['*', [shr, obj, 3], -7046029254386353131], 32], mask]],
                            [k, i64, [loadx, i64, ['i64->ptr', vptr], j, 8, 0]]
                        ],
                        [
                            while,
                            ['and', ['!=', k, 0], ['!=', k, obj]],
                            ['set!', j, ['and', ['+', j, 1], mask]],
                            ['set!', k, [loadx, i64, ['i64->ptr', vptr], j, 8, 0]]
                        ],
                        ['if', ['==', k, obj], [ret, 1]],
                        [
                            'if',
                            ['u>=', [shl, ['+', vcnt, 1], 1], vcap],
                            [
                                'let*',
                                [[ncap, i64, [shl, vcap, 1]], [nbuf, i64, [call, "rt_pal_mmap_anon", [shl, ncap, 3]]]],
                                ['if', ['or', ['<=', nbuf, 0], ['u>', nbuf, -4096]], [ret, -1]],
                                [
                                    'let',
                                    [[nmask, i64, ['-', ncap, 1]], [i, i64, 0]],
                                    [
                                        while,
                                        ['<', i, vcap],
                                        [
                                            'let',
                                            [[ok, i64, [loadx, i64, ['i64->ptr', vptr], i, 8, 0]]],
                                            [
                                                'if',
                                                ['!=', ok, 0],
                                                [
                                                    'let',
                                                    [[nj, i64, ['and', [shr, ['*', [shr, ok, 3], -7046029254386353131], 32], nmask]]],
                                                    [
                                                        while,
                                                        ['!=', [loadx, i64, ['i64->ptr', nbuf], nj, 8, 0], 0],
                                                        ['set!', nj, ['and', ['+', nj, 1], nmask]]
                                                    ],
                                                    [storex, i64, ['i64->ptr', nbuf], nj, 8, 0, ok]
                                                ]
                                            ]
                                        ],
                                        ['set!', i, ['+', i, 1]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', [load, i64, ['i64->ptr', vm_slot], 0], 0],
                                    ['let', [['_u', i64, [call, "rt_pal_munmap", vptr, [shl, vcap, 3]]]], [progn]]
                                ],
                                [store, i64, ['i64->ptr', vp_slot], 0, nbuf],
                                [store, i64, ['i64->ptr', vc_slot], 0, ncap],
                                [store, i64, ['i64->ptr', vm_slot], 0, 1],
                                ['set!', vptr, nbuf],
                                ['set!', mask, ['-', ncap, 1]],
                                ['set!', j, ['and', [shr, ['*', [shr, obj, 3], -7046029254386353131], 32], mask]],
                                [
                                    while,
                                    ['!=', [loadx, i64, ['i64->ptr', vptr], j, 8, 0], 0],
                                    ['set!', j, ['and', ['+', j, 1], mask]]
                                ]
                            ]
                        ],
                        [storex, i64, ['i64->ptr', vptr], j, 8, 0, obj],
                        [store, i64, ['i64->ptr', vn_slot], 0, ['+', vcnt, 1]],
                        [ret, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_prescan_no_host_chk",
            [[root_i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [wasm32, [ret, 0]],
                [
                    portable,
                    [
                        'if',
                        ['==', ['and', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_state"]], 0], 2], 0],
                        [ret, 0]
                    ],
                    [
                        'let',
                        [[rtg, i64, ['and', root_i, 7]]],
                        ['if', ['or', ['==', rtg, 0], ['==', root_i, 7], ['==', rtg, 3]], [ret, 0]]
                    ],
                    [
                        'let*',
                        [
                            [wl_stk, ptr, [alloca, 512]],
                            [vis_stk, ptr, [alloca, 1024]],
                            [vp_slot, ptr, [alloca, 8]],
                            [vc_slot, ptr, [alloca, 8]],
                            [vn_slot, ptr, [alloca, 8]],
                            [vm_slot, ptr, [alloca, 8]],
                            [wl_ptr, i64, ['ptr->i64', wl_stk]],
                            [wl_cap, i64, 64],
                            [wl_len, i64, 1],
                            [wl_mmap, i64, 0],
                            [found, i64, 0]
                        ],
                        [memset, vis_stk, [trunc, i8, 0], 1024],
                        [store, i64, vp_slot, 0, ['ptr->i64', vis_stk]],
                        [store, i64, vc_slot, 0, 128],
                        [store, i64, vn_slot, 0, 0],
                        [store, i64, vm_slot, 0, 0],
                        [store, i64, wl_stk, 0, root_i],
                        [
                            while,
                            ['and', ['==', found, 0], ['>', wl_len, 0]],
                            ['set!', wl_len, ['-', wl_len, 1]],
                            [
                                'let*',
                                [[w, i64, [loadx, i64, ['i64->ptr', wl_ptr], wl_len, 8, 0]], [tg, i64, ['and', w, 7]]],
                                ['if', ['or', ['==', tg, 0], ['==', w, 7], ['==', tg, 3]], [continue]],
                                [
                                    'let*',
                                    [
                                        [obj, i64, ['-', w, tg]],
                                        [
                                            seen,
                                            i64,
                                            [
                                                call,
                                                "rt_w1d_eb_vis_add",
                                                obj,
                                                ['ptr->i64', vp_slot],
                                                ['ptr->i64', vc_slot],
                                                ['ptr->i64', vn_slot],
                                                ['ptr->i64', vm_slot]
                                            ]
                                        ]
                                    ],
                                    ['if', ['<', seen, 0], [progn, ['set!', found, 1], [break]]],
                                    ['if', ['!=', seen, 0], [continue]],
                                    [
                                        'let*',
                                        [
                                            [hdr, i64, [load, i64, ['i64->ptr', obj], 0]],
                                            [sub, i64, ['and', hdr, 248]],
                                            [totb, i64, [shr, hdr, 8]],
                                            [sb, i64, 0],
                                            [se, i64, 0]
                                        ],
                                        [
                                            'if',
                                            ['or', ['==', sub, 96], ['and', ['==', sub, 64], ['==', [load, i64, ['i64->ptr', obj], 8], 7]]],
                                            [progn, ['set!', found, 1], [break]]
                                        ],
                                        [
                                            'if',
                                            ['==', sub, 8],
                                            [progn, ['set!', sb, ['+', obj, 8]], ['set!', se, ['+', obj, 24]]],
                                            [
                                                'if',
                                                [
                                                    'or',
                                                    ['==', sub, 24],
                                                    ['==', sub, 40],
                                                    ['==', sub, 64],
                                                    ['==', sub, 120],
                                                    ['==', sub, 152],
                                                    ['==', sub, 176],
                                                    ['==', sub, 200]
                                                ],
                                                [progn, ['set!', sb, ['+', obj, 8]], ['set!', se, ['+', obj, 16]]],
                                                [
                                                    'if',
                                                    ['==', sub, 168],
                                                    [progn, ['set!', sb, ['+', obj, 16]], ['set!', se, ['+', obj, 24]]],
                                                    [
                                                        'if',
                                                        ['==', sub, 32],
                                                        [progn, ['set!', sb, ['+', obj, 32]], ['set!', se, ['+', obj, totb]]],
                                                        [
                                                            'if',
                                                            ['==', sub, 104],
                                                            [
                                                                progn,
                                                                ['set!', sb, ['+', obj, 16]],
                                                                ['set!', se, ['+', ['+', obj, 16], [shl, [load, i64, ['i64->ptr', obj], 8], 3]]]
                                                            ],
                                                            ['if', ['==', sub, 232], [progn, ['set!', sb, ['+', obj, 16]], ['set!', se, ['+', obj, totb]]]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            while,
                                            ['u<', sb, se],
                                            [
                                                'let*',
                                                [[cw, i64, [load, i64, ['i64->ptr', sb], 0]], [ctg, i64, ['and', cw, 7]]],
                                                [
                                                    'if',
                                                    ['and', ['!=', ctg, 0], ['!=', cw, 7], ['!=', ctg, 3]],
                                                    [
                                                        progn,
                                                        [
                                                            'if',
                                                            ['>=', wl_len, wl_cap],
                                                            [
                                                                'let*',
                                                                [[ncap, i64, [shl, wl_cap, 1]], [nbuf, i64, [call, "rt_pal_mmap_anon", [shl, ncap, 3]]]],
                                                                ['if', ['or', ['<=', nbuf, 0], ['u>', nbuf, -4096]], [progn, ['set!', found, 1], [break]]],
                                                                [memcpy, ['i64->ptr', nbuf], ['i64->ptr', wl_ptr], [shl, wl_len, 3]],
                                                                [
                                                                    'if',
                                                                    ['!=', wl_mmap, 0],
                                                                    ['let', [['_u1', i64, [call, "rt_pal_munmap", wl_ptr, [shl, wl_cap, 3]]]], [progn]]
                                                                ],
                                                                ['set!', wl_ptr, nbuf],
                                                                ['set!', wl_cap, ncap],
                                                                ['set!', wl_mmap, 1]
                                                            ]
                                                        ],
                                                        [storex, i64, ['i64->ptr', wl_ptr], wl_len, 8, 0, cw],
                                                        ['set!', wl_len, ['+', wl_len, 1]]
                                                    ]
                                                ]
                                            ],
                                            ['set!', sb, ['+', sb, 8]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', wl_mmap, 0],
                            ['let', [['_u2', i64, [call, "rt_pal_munmap", wl_ptr, [shl, wl_cap, 3]]]], [progn]]
                        ],
                        [
                            'if',
                            ['!=', [load, i64, vm_slot, 0], 0],
                            [
                                'let',
                                [['_u3', i64, [call, "rt_pal_munmap", [load, i64, vp_slot, 0], [shl, [load, i64, vc_slot, 0], 3]]]],
                                [progn]
                            ]
                        ],
                        [ret, found]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_prescan_no_host",
            [[root_i, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [wasm32, [ret]],
                [
                    portable,
                    [
                        'if',
                        ['==', ['and', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_state"]], 0], 2], 0],
                        [ret]
                    ],
                    [
                        'if',
                        ['!=', [call, "rt_ext_bytes_prescan_no_host_chk", root_i], 0],
                        ['call-void', "rt_fatal_str", [data, "rt_d_eb_escape"]]
                    ],
                    [ret]
                ]
            ]
        ]
    ].

%% Windows x64 2-accumulator AVX2+FMA arm of `rt_w1x_f32_dot_ext_simd` (stays within Win64's 6 volatile xmm0..xmm5).
% local
xa_air_rt_w1d_ext_bytes_f32_dot_win() ->
    [
        windows,
        [
            'let',
            [[pa, ptr, ['i64->ptr', pa_i]], [pb, ptr, ['i64->ptr', pb_i]], [k, i64, 0], [acc, f64, [f, 0.0]]],
            [
                'if',
                ['and', ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0], ['>=', dim, 8]],
                [
                    'let',
                    [
                        [y0, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                        [y1, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                        [lim16, i64, ['and', dim, -16]]
                    ],
                    [
                        while,
                        ['<', k, lim16],
                        ['set!', y0, [vfma, [vload, [vec, f32, 8], pa, 0], [vload, [vec, f32, 8], pb, 0], y0]],
                        ['set!', y1, [vfma, [vload, [vec, f32, 8], pa, 32], [vload, [vec, f32, 8], pb, 32], y1]],
                        ['set!', pa, ['ptr+', pa, 64]],
                        ['set!', pb, ['ptr+', pb, 64]],
                        ['set!', k, ['+', k, 16]]
                    ],
                    [
                        'if',
                        ['<=', ['+', k, 8], dim],
                        [
                            progn,
                            ['set!', y0, [vfma, [vload, [vec, f32, 8], pa, 0], [vload, [vec, f32, 8], pb, 0], y0]],
                            ['set!', pa, ['ptr+', pa, 32]],
                            ['set!', pb, ['ptr+', pb, 32]],
                            ['set!', k, ['+', k, 8]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [sv, [vec, f32, 8], [vadd, y0, y1]],
                            [
                                wv,
                                [vec, f64, 4],
                                [
                                    vadd,
                                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 0]],
                                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 1]]
                                ]
                            ],
                            [hv, [vec, f64, 2], [vadd, [vget, [vec, f64, 2], wv, 0], [vget, [vec, f64, 2], wv, 1]]]
                        ],
                        [vzeroupper],
                        ['set!', acc, [fadd, [vget, f64, hv, 0], [vget, f64, hv, 1]]]
                    ]
                ]
            ],
            [
                while,
                ['<', k, dim],
                [
                    'set!',
                    acc,
                    [fadd, acc, [fmul, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]]]
                ],
                ['set!', pa, ['ptr+', pa, 4]],
                ['set!', pb, ['ptr+', pb, 4]],
                ['set!', k, ['+', k, 1]]
            ],
            [ret, acc]
        ]
    ].

%% Wave P2-1b SIMD f32 dot kernel over unaligned raw byte pointer `pa` (`ext-bytes`) and `pb` (`f32-vec`).
% local
xa_air_rt_w1d_ext_bytes_f32_dot_simd() ->
    [
        [
            routine,
            "rt_w1x_f32_dot_ext_simd",
            [[pa_i, i64], [pb_i, i64], [dim, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                impl,
                xa_air_rt_w1d_ext_bytes_f32_dot_win(),
                [
                    'x86-64',
                    [
                        'let',
                        [[pa, ptr, ['i64->ptr', pa_i]], [pb, ptr, ['i64->ptr', pb_i]], [k, i64, 0], [acc, f64, [f, 0.0]]],
                        [
                            'if',
                            ['and', ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0], ['>=', dim, 8]],
                            [
                                'let',
                                [
                                    [y0, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                                    [y1, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                                    [y2, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                                    [y3, [vec, f32, 8], [vzero, [vec, f32, 8]]]
                                ],
                                [
                                    'let',
                                    [[lim64, i64, ['and', dim, -64]]],
                                    [
                                        while,
                                        ['<', k, lim64],
                                        ['set!', y0, [vfma, [vload, [vec, f32, 8], pa, 0], [vload, [vec, f32, 8], pb, 0], y0]],
                                        ['set!', y1, [vfma, [vload, [vec, f32, 8], pa, 32], [vload, [vec, f32, 8], pb, 32], y1]],
                                        ['set!', y2, [vfma, [vload, [vec, f32, 8], pa, 64], [vload, [vec, f32, 8], pb, 64], y2]],
                                        ['set!', y3, [vfma, [vload, [vec, f32, 8], pa, 96], [vload, [vec, f32, 8], pb, 96], y3]],
                                        ['set!', y0, [vfma, [vload, [vec, f32, 8], pa, 128], [vload, [vec, f32, 8], pb, 128], y0]],
                                        ['set!', y1, [vfma, [vload, [vec, f32, 8], pa, 160], [vload, [vec, f32, 8], pb, 160], y1]],
                                        ['set!', y2, [vfma, [vload, [vec, f32, 8], pa, 192], [vload, [vec, f32, 8], pb, 192], y2]],
                                        ['set!', y3, [vfma, [vload, [vec, f32, 8], pa, 224], [vload, [vec, f32, 8], pb, 224], y3]],
                                        ['set!', pa, ['ptr+', pa, 256]],
                                        ['set!', pb, ['ptr+', pb, 256]],
                                        ['set!', k, ['+', k, 64]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['<=', ['+', k, 32], dim],
                                    [
                                        progn,
                                        ['set!', y0, [vfma, [vload, [vec, f32, 8], pa, 0], [vload, [vec, f32, 8], pb, 0], y0]],
                                        ['set!', y1, [vfma, [vload, [vec, f32, 8], pa, 32], [vload, [vec, f32, 8], pb, 32], y1]],
                                        ['set!', y2, [vfma, [vload, [vec, f32, 8], pa, 64], [vload, [vec, f32, 8], pb, 64], y2]],
                                        ['set!', y3, [vfma, [vload, [vec, f32, 8], pa, 96], [vload, [vec, f32, 8], pb, 96], y3]],
                                        ['set!', pa, ['ptr+', pa, 128]],
                                        ['set!', pb, ['ptr+', pb, 128]],
                                        ['set!', k, ['+', k, 32]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['<=', ['+', k, 16], dim],
                                    [
                                        progn,
                                        ['set!', y0, [vfma, [vload, [vec, f32, 8], pa, 0], [vload, [vec, f32, 8], pb, 0], y0]],
                                        ['set!', y1, [vfma, [vload, [vec, f32, 8], pa, 32], [vload, [vec, f32, 8], pb, 32], y1]],
                                        ['set!', pa, ['ptr+', pa, 64]],
                                        ['set!', pb, ['ptr+', pb, 64]],
                                        ['set!', k, ['+', k, 16]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['<=', ['+', k, 8], dim],
                                    [
                                        progn,
                                        ['set!', y0, [vfma, [vload, [vec, f32, 8], pa, 0], [vload, [vec, f32, 8], pb, 0], y0]],
                                        ['set!', pa, ['ptr+', pa, 32]],
                                        ['set!', pb, ['ptr+', pb, 32]],
                                        ['set!', k, ['+', k, 8]]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [sv, [vec, f32, 8], [vadd, [vadd, y0, y2], [vadd, y1, y3]]],
                                        [
                                            wv,
                                            [vec, f64, 4],
                                            [
                                                vadd,
                                                [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 0]],
                                                [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 1]]
                                            ]
                                        ],
                                        [hv, [vec, f64, 2], [vadd, [vget, [vec, f64, 2], wv, 0], [vget, [vec, f64, 2], wv, 1]]]
                                    ],
                                    [vzeroupper],
                                    ['set!', acc, [fadd, [vget, f64, hv, 0], [vget, f64, hv, 1]]]
                                ]
                            ]
                        ],
                        [
                            while,
                            ['<', k, dim],
                            [
                                'set!',
                                acc,
                                [fadd, acc, [fmul, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]]]
                            ],
                            ['set!', pa, ['ptr+', pa, 4]],
                            ['set!', pb, ['ptr+', pb, 4]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, acc]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [pa, ptr, ['i64->ptr', pa_i]],
                            [pb, ptr, ['i64->ptr', pb_i]],
                            [n0, [vec, f32, 4], [vzero, [vec, f32, 4]]],
                            [n1, [vec, f32, 4], [vzero, [vec, f32, 4]]],
                            [n2, [vec, f32, 4], [vzero, [vec, f32, 4]]],
                            [n3, [vec, f32, 4], [vzero, [vec, f32, 4]]],
                            [lim16, i64, ['and', dim, -16]],
                            [k, i64, 0],
                            [acc, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim16],
                            ['set!', n0, [vfma, [vload, [vec, f32, 4], pa, 0], [vload, [vec, f32, 4], pb, 0], n0]],
                            ['set!', n1, [vfma, [vload, [vec, f32, 4], pa, 16], [vload, [vec, f32, 4], pb, 16], n1]],
                            ['set!', n2, [vfma, [vload, [vec, f32, 4], pa, 32], [vload, [vec, f32, 4], pb, 32], n2]],
                            ['set!', n3, [vfma, [vload, [vec, f32, 4], pa, 48], [vload, [vec, f32, 4], pb, 48], n3]],
                            ['set!', pa, ['ptr+', pa, 64]],
                            ['set!', pb, ['ptr+', pb, 64]],
                            ['set!', k, ['+', k, 16]]
                        ],
                        [
                            'if',
                            ['<=', ['+', k, 8], dim],
                            [
                                progn,
                                ['set!', n0, [vfma, [vload, [vec, f32, 4], pa, 0], [vload, [vec, f32, 4], pb, 0], n0]],
                                ['set!', n1, [vfma, [vload, [vec, f32, 4], pa, 16], [vload, [vec, f32, 4], pb, 16], n1]],
                                ['set!', pa, ['ptr+', pa, 32]],
                                ['set!', pb, ['ptr+', pb, 32]],
                                ['set!', k, ['+', k, 8]]
                            ]
                        ],
                        [
                            'if',
                            ['<=', ['+', k, 4], dim],
                            [
                                progn,
                                ['set!', n0, [vfma, [vload, [vec, f32, 4], pa, 0], [vload, [vec, f32, 4], pb, 0], n0]],
                                ['set!', pa, ['ptr+', pa, 16]],
                                ['set!', pb, ['ptr+', pb, 16]],
                                ['set!', k, ['+', k, 4]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [lo, [vec, f32, 4], [vadd, n0, n2]],
                                [hi, [vec, f32, 4], [vadd, n1, n3]],
                                [
                                    w01,
                                    [vec, f64, 2],
                                    [
                                        vadd,
                                        [vwiden, [vec, f64, 2], [vget, [vec, f32, 2], lo, 0]],
                                        [vwiden, [vec, f64, 2], [vget, [vec, f32, 2], hi, 0]]
                                    ]
                                ],
                                [
                                    w23,
                                    [vec, f64, 2],
                                    [
                                        vadd,
                                        [vwiden, [vec, f64, 2], [vget, [vec, f32, 2], lo, 1]],
                                        [vwiden, [vec, f64, 2], [vget, [vec, f32, 2], hi, 1]]
                                    ]
                                ],
                                [h, [vec, f64, 2], [vadd, w01, w23]]
                            ],
                            ['set!', acc, [fadd, [vget, f64, h, 0], [vget, f64, h, 1]]]
                        ],
                        [
                            while,
                            ['<', k, dim],
                            [
                                'set!',
                                acc,
                                [fadd, acc, [fmul, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]]]
                            ],
                            ['set!', pa, ['ptr+', pa, 4]],
                            ['set!', pb, ['ptr+', pb, 4]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, acc]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[pa, ptr, ['i64->ptr', pa_i]], [pb, ptr, ['i64->ptr', pb_i]], [k, i64, 0], [acc, f64, [f, 0.0]]],
                        [
                            while,
                            ['<', k, dim],
                            [
                                'set!',
                                acc,
                                [fadd, acc, [fmul, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]]]
                            ],
                            ['set!', pa, ['ptr+', pa, 4]],
                            ['set!', pb, ['ptr+', pb, 4]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, acc]
                    ]
                ]
            ]
        ]
    ].

%% Windows x64 2-accumulator AVX2+FMA arm of `rt_w1x_f32_l2_ext_simd` (peak 5 YMMs, fits Win64 xmm0..xmm5).
% local
xa_air_rt_w1d_ext_bytes_f32_l2_win() ->
    [
        windows,
        [
            'let',
            [[pa, ptr, ['i64->ptr', pa_i]], [pb, ptr, ['i64->ptr', pb_i]], [k, i64, 0], [acc, f64, [f, 0.0]]],
            [
                'if',
                ['and', ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0], ['>=', dim, 8]],
                [
                    'let',
                    [
                        [y0, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                        [y1, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                        [neg1, [vec, f32, 8], [vbcast, [vec, f32, 8], ['f64->f32', [f, -1.0]]]],
                        [lim16, i64, ['and', dim, -16]]
                    ],
                    [
                        while,
                        ['<', k, lim16],
                        [
                            'let',
                            [[d0, [vec, f32, 8], [vfma, neg1, [vload, [vec, f32, 8], pb, 0], [vload, [vec, f32, 8], pa, 0]]]],
                            ['set!', y0, [vfma, d0, d0, y0]]
                        ],
                        [
                            'let',
                            [[d1, [vec, f32, 8], [vfma, neg1, [vload, [vec, f32, 8], pb, 32], [vload, [vec, f32, 8], pa, 32]]]],
                            ['set!', y1, [vfma, d1, d1, y1]]
                        ],
                        ['set!', pa, ['ptr+', pa, 64]],
                        ['set!', pb, ['ptr+', pb, 64]],
                        ['set!', k, ['+', k, 16]]
                    ],
                    [
                        'if',
                        ['<=', ['+', k, 8], dim],
                        [
                            progn,
                            [
                                'let',
                                [[d0, [vec, f32, 8], [vfma, neg1, [vload, [vec, f32, 8], pb, 0], [vload, [vec, f32, 8], pa, 0]]]],
                                ['set!', y0, [vfma, d0, d0, y0]]
                            ],
                            ['set!', pa, ['ptr+', pa, 32]],
                            ['set!', pb, ['ptr+', pb, 32]],
                            ['set!', k, ['+', k, 8]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [sv, [vec, f32, 8], [vadd, y0, y1]],
                            [
                                wv,
                                [vec, f64, 4],
                                [
                                    vadd,
                                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 0]],
                                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 1]]
                                ]
                            ],
                            [hv, [vec, f64, 2], [vadd, [vget, [vec, f64, 2], wv, 0], [vget, [vec, f64, 2], wv, 1]]]
                        ],
                        [vzeroupper],
                        ['set!', acc, [fadd, [vget, f64, hv, 0], [vget, f64, hv, 1]]]
                    ]
                ]
            ],
            [
                while,
                ['<', k, dim],
                [
                    'let',
                    [[df, f64, [fsub, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]]]],
                    ['set!', acc, [fadd, acc, [fmul, df, df]]]
                ],
                ['set!', pa, ['ptr+', pa, 4]],
                ['set!', pb, ['ptr+', pb, 4]],
                ['set!', k, ['+', k, 1]]
            ],
            [ret, acc]
        ]
    ].

%% Wave P2-1b SIMD f32 squared L2 kernel over unaligned raw byte pointer `pa` (`ext-bytes`) and `pb` (`f32-vec`).
% local
xa_air_rt_w1d_ext_bytes_f32_l2_simd() ->
    [
        [
            routine,
            "rt_w1x_f32_l2_ext_simd",
            [[pa_i, i64], [pb_i, i64], [dim, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                impl,
                xa_air_rt_w1d_ext_bytes_f32_l2_win(),
                [
                    'x86-64',
                    [
                        'let',
                        [[pa, ptr, ['i64->ptr', pa_i]], [pb, ptr, ['i64->ptr', pb_i]], [k, i64, 0], [acc, f64, [f, 0.0]]],
                        [
                            'if',
                            ['and', ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0], ['>=', dim, 8]],
                            [
                                'let',
                                [
                                    [y0, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                                    [y1, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                                    [y2, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                                    [y3, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                                    [neg1, [vec, f32, 8], [vbcast, [vec, f32, 8], ['f64->f32', [f, -1.0]]]],
                                    [lim32, i64, ['and', dim, -32]]
                                ],
                                [
                                    while,
                                    ['<', k, lim32],
                                    [
                                        'let',
                                        [
                                            [d0, [vec, f32, 8], [vfma, neg1, [vload, [vec, f32, 8], pb, 0], [vload, [vec, f32, 8], pa, 0]]],
                                            [d1, [vec, f32, 8], [vfma, neg1, [vload, [vec, f32, 8], pb, 32], [vload, [vec, f32, 8], pa, 32]]],
                                            [d2, [vec, f32, 8], [vfma, neg1, [vload, [vec, f32, 8], pb, 64], [vload, [vec, f32, 8], pa, 64]]],
                                            [d3, [vec, f32, 8], [vfma, neg1, [vload, [vec, f32, 8], pb, 96], [vload, [vec, f32, 8], pa, 96]]]
                                        ],
                                        ['set!', y0, [vfma, d0, d0, y0]],
                                        ['set!', y1, [vfma, d1, d1, y1]],
                                        ['set!', y2, [vfma, d2, d2, y2]],
                                        ['set!', y3, [vfma, d3, d3, y3]]
                                    ],
                                    ['set!', pa, ['ptr+', pa, 128]],
                                    ['set!', pb, ['ptr+', pb, 128]],
                                    ['set!', k, ['+', k, 32]]
                                ],
                                [
                                    'if',
                                    ['<=', ['+', k, 16], dim],
                                    [
                                        'let',
                                        [
                                            [d0, [vec, f32, 8], [vfma, neg1, [vload, [vec, f32, 8], pb, 0], [vload, [vec, f32, 8], pa, 0]]],
                                            [d1, [vec, f32, 8], [vfma, neg1, [vload, [vec, f32, 8], pb, 32], [vload, [vec, f32, 8], pa, 32]]]
                                        ],
                                        ['set!', y0, [vfma, d0, d0, y0]],
                                        ['set!', y1, [vfma, d1, d1, y1]],
                                        ['set!', pa, ['ptr+', pa, 64]],
                                        ['set!', pb, ['ptr+', pb, 64]],
                                        ['set!', k, ['+', k, 16]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['<=', ['+', k, 8], dim],
                                    [
                                        'let',
                                        [[d0, [vec, f32, 8], [vfma, neg1, [vload, [vec, f32, 8], pb, 0], [vload, [vec, f32, 8], pa, 0]]]],
                                        ['set!', y0, [vfma, d0, d0, y0]],
                                        ['set!', pa, ['ptr+', pa, 32]],
                                        ['set!', pb, ['ptr+', pb, 32]],
                                        ['set!', k, ['+', k, 8]]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [sv, [vec, f32, 8], [vadd, [vadd, y0, y2], [vadd, y1, y3]]],
                                        [
                                            wv,
                                            [vec, f64, 4],
                                            [
                                                vadd,
                                                [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 0]],
                                                [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 1]]
                                            ]
                                        ],
                                        [hv, [vec, f64, 2], [vadd, [vget, [vec, f64, 2], wv, 0], [vget, [vec, f64, 2], wv, 1]]]
                                    ],
                                    [vzeroupper],
                                    ['set!', acc, [fadd, [vget, f64, hv, 0], [vget, f64, hv, 1]]]
                                ]
                            ]
                        ],
                        [
                            while,
                            ['<', k, dim],
                            [
                                'let',
                                [[df, f64, [fsub, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]]]],
                                ['set!', acc, [fadd, acc, [fmul, df, df]]]
                            ],
                            ['set!', pa, ['ptr+', pa, 4]],
                            ['set!', pb, ['ptr+', pb, 4]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, acc]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [pa, ptr, ['i64->ptr', pa_i]],
                            [pb, ptr, ['i64->ptr', pb_i]],
                            [n0, [vec, f32, 4], [vzero, [vec, f32, 4]]],
                            [n1, [vec, f32, 4], [vzero, [vec, f32, 4]]],
                            [n2, [vec, f32, 4], [vzero, [vec, f32, 4]]],
                            [n3, [vec, f32, 4], [vzero, [vec, f32, 4]]],
                            [neg1, [vec, f32, 4], [vbcast, [vec, f32, 4], ['f64->f32', [f, -1.0]]]],
                            [lim16, i64, ['and', dim, -16]],
                            [k, i64, 0],
                            [acc, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim16],
                            [
                                'let',
                                [
                                    [d0, [vec, f32, 4], [vfma, neg1, [vload, [vec, f32, 4], pb, 0], [vload, [vec, f32, 4], pa, 0]]],
                                    [d1, [vec, f32, 4], [vfma, neg1, [vload, [vec, f32, 4], pb, 16], [vload, [vec, f32, 4], pa, 16]]],
                                    [d2, [vec, f32, 4], [vfma, neg1, [vload, [vec, f32, 4], pb, 32], [vload, [vec, f32, 4], pa, 32]]],
                                    [d3, [vec, f32, 4], [vfma, neg1, [vload, [vec, f32, 4], pb, 48], [vload, [vec, f32, 4], pa, 48]]]
                                ],
                                ['set!', n0, [vfma, d0, d0, n0]],
                                ['set!', n1, [vfma, d1, d1, n1]],
                                ['set!', n2, [vfma, d2, d2, n2]],
                                ['set!', n3, [vfma, d3, d3, n3]]
                            ],
                            ['set!', pa, ['ptr+', pa, 64]],
                            ['set!', pb, ['ptr+', pb, 64]],
                            ['set!', k, ['+', k, 16]]
                        ],
                        [
                            'if',
                            ['<=', ['+', k, 8], dim],
                            [
                                'let',
                                [
                                    [d0, [vec, f32, 4], [vfma, neg1, [vload, [vec, f32, 4], pb, 0], [vload, [vec, f32, 4], pa, 0]]],
                                    [d1, [vec, f32, 4], [vfma, neg1, [vload, [vec, f32, 4], pb, 16], [vload, [vec, f32, 4], pa, 16]]]
                                ],
                                ['set!', n0, [vfma, d0, d0, n0]],
                                ['set!', n1, [vfma, d1, d1, n1]],
                                ['set!', pa, ['ptr+', pa, 32]],
                                ['set!', pb, ['ptr+', pb, 32]],
                                ['set!', k, ['+', k, 8]]
                            ]
                        ],
                        [
                            'if',
                            ['<=', ['+', k, 4], dim],
                            [
                                'let',
                                [[d0, [vec, f32, 4], [vfma, neg1, [vload, [vec, f32, 4], pb, 0], [vload, [vec, f32, 4], pa, 0]]]],
                                ['set!', n0, [vfma, d0, d0, n0]],
                                ['set!', pa, ['ptr+', pa, 16]],
                                ['set!', pb, ['ptr+', pb, 16]],
                                ['set!', k, ['+', k, 4]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [lo, [vec, f32, 4], [vadd, n0, n2]],
                                [hi, [vec, f32, 4], [vadd, n1, n3]],
                                [
                                    w01,
                                    [vec, f64, 2],
                                    [
                                        vadd,
                                        [vwiden, [vec, f64, 2], [vget, [vec, f32, 2], lo, 0]],
                                        [vwiden, [vec, f64, 2], [vget, [vec, f32, 2], hi, 0]]
                                    ]
                                ],
                                [
                                    w23,
                                    [vec, f64, 2],
                                    [
                                        vadd,
                                        [vwiden, [vec, f64, 2], [vget, [vec, f32, 2], lo, 1]],
                                        [vwiden, [vec, f64, 2], [vget, [vec, f32, 2], hi, 1]]
                                    ]
                                ],
                                [h, [vec, f64, 2], [vadd, w01, w23]]
                            ],
                            ['set!', acc, [fadd, [vget, f64, h, 0], [vget, f64, h, 1]]]
                        ],
                        [
                            while,
                            ['<', k, dim],
                            [
                                'let',
                                [[df, f64, [fsub, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]]]],
                                ['set!', acc, [fadd, acc, [fmul, df, df]]]
                            ],
                            ['set!', pa, ['ptr+', pa, 4]],
                            ['set!', pb, ['ptr+', pb, 4]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, acc]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[pa, ptr, ['i64->ptr', pa_i]], [pb, ptr, ['i64->ptr', pb_i]], [k, i64, 0], [acc, f64, [f, 0.0]]],
                        [
                            while,
                            ['<', k, dim],
                            [
                                'let',
                                [[df, f64, [fsub, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]]]],
                                ['set!', acc, [fadd, acc, [fmul, df, df]]]
                            ],
                            ['set!', pa, ['ptr+', pa, 4]],
                            ['set!', pb, ['ptr+', pb, 4]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, acc]
                    ]
                ]
            ]
        ]
    ].

%% Wave P2-1b `ext-bytes-f32-{dot,l2}-at` boxed and unboxed (`nogc`) entry points.
% local
xa_air_rt_w1d_ext_bytes_f32_api() ->
    [
        [
            routine,
            "rt_ext_bytes_f32_dot_at_u",
            [[v, val], [off_v, val], [q, val], [dim_v, val]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let',
                [
                    [vw, i64, ['val->i64', v]],
                    [ow, i64, ['val->i64', off_v]],
                    [qw, i64, ['val->i64', q]],
                    [dw, i64, ['val->i64', dim_v]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', vw, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', vw, 5]], 0], 248], 64]
                    ],
                    [progn, ['call-void', "rt_err_type"], [ret, [f, 0.0]]]
                ],
                ['if', ['!=', ['and', ow, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [f, 0.0]]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', qw, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', qw, 5]], 0], 248], 88]
                    ],
                    [progn, ['call-void', "rt_err_type"], [ret, [f, 0.0]]]
                ],
                ['if', ['!=', ['and', dw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [f, 0.0]]]],
                [
                    'let*',
                    [
                        [op, ptr, ['i64->ptr', ['-', vw, 5]]],
                        [bk, i64, [load, i64, op, 8]],
                        [bo, i64, [load, i64, op, 16]],
                        [blen, i64, [load, i64, op, 24]],
                        [base, i64, ['+', ['+', ['-', bk, 2], 16], bo]]
                    ],
                    [
                        'if',
                        ['==', bk, 7],
                        [
                            impl,
                            [wasm32, [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_revoked"]], [ret, [f, 0.0]]]],
                            [
                                portable,
                                [
                                    'let*',
                                    [
                                        [oid, i64, [load, i64, op, 40]],
                                        [sg, i64, [load, i64, op, 32]],
                                        [sidx, i64, ['and', sg, 4095]],
                                        [egen, i64, [shr, sg, 12]],
                                        [tptr, i64, ['tc-load', 'ext-bytes-tab-ptr']],
                                        [tcap, i64, ['tc-load', 'ext-bytes-tab-cap']]
                                    ],
                                    [
                                        'if',
                                        ['!=', oid, ['tc-load', 'ext-bytes-owner-id']],
                                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_wrong_thr"]], [ret, [f, 0.0]]]
                                    ],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['==', tptr, 0],
                                            ['u>=', sidx, tcap],
                                            ['!=', [load, i64, ['i64->ptr', ['+', tptr, [shl, sidx, 6]]], 0], ['or', [shl, egen, 8], 1]]
                                        ],
                                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_revoked"]], [ret, [f, 0.0]]]
                                    ],
                                    ['set!', base, bo]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [off, i64, [sar, ow, 3]],
                            [dim, i64, [sar, dw, 3]],
                            [qlen, i64, [load, i64, ['i64->ptr', ['-', qw, 5]], 8]]
                        ],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', dim, 0], ['>', dim, qlen], ['>', dim, 268435456]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [f, 0.0]]]
                        ],
                        [
                            'let',
                            [[nbytes, i64, [shl, dim, 2]]],
                            [
                                'if',
                                ['or', ['u>', nbytes, blen], ['u>', off, ['-', blen, nbytes]]],
                                [progn, ['call-void', "rt_prim_oob"], [ret, [f, 0.0]]]
                            ]
                        ],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, dim, 8], 1]]],
                        ['if', ['==', dim, 0], [ret, [f, 0.0]]],
                        [tailcall, "rt_w1x_f32_dot_ext_simd", ['+', base, off], ['+', qw, 11], dim]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_f32_l2_at_u",
            [[v, val], [off_v, val], [q, val], [dim_v, val]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let',
                [
                    [vw, i64, ['val->i64', v]],
                    [ow, i64, ['val->i64', off_v]],
                    [qw, i64, ['val->i64', q]],
                    [dw, i64, ['val->i64', dim_v]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', vw, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', vw, 5]], 0], 248], 64]
                    ],
                    [progn, ['call-void', "rt_err_type"], [ret, [f, 0.0]]]
                ],
                ['if', ['!=', ['and', ow, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [f, 0.0]]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', qw, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', qw, 5]], 0], 248], 88]
                    ],
                    [progn, ['call-void', "rt_err_type"], [ret, [f, 0.0]]]
                ],
                ['if', ['!=', ['and', dw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [f, 0.0]]]],
                [
                    'let*',
                    [
                        [op, ptr, ['i64->ptr', ['-', vw, 5]]],
                        [bk, i64, [load, i64, op, 8]],
                        [bo, i64, [load, i64, op, 16]],
                        [blen, i64, [load, i64, op, 24]],
                        [base, i64, ['+', ['+', ['-', bk, 2], 16], bo]]
                    ],
                    [
                        'if',
                        ['==', bk, 7],
                        [
                            impl,
                            [wasm32, [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_revoked"]], [ret, [f, 0.0]]]],
                            [
                                portable,
                                [
                                    'let*',
                                    [
                                        [oid, i64, [load, i64, op, 40]],
                                        [sg, i64, [load, i64, op, 32]],
                                        [sidx, i64, ['and', sg, 4095]],
                                        [egen, i64, [shr, sg, 12]],
                                        [tptr, i64, ['tc-load', 'ext-bytes-tab-ptr']],
                                        [tcap, i64, ['tc-load', 'ext-bytes-tab-cap']]
                                    ],
                                    [
                                        'if',
                                        ['!=', oid, ['tc-load', 'ext-bytes-owner-id']],
                                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_wrong_thr"]], [ret, [f, 0.0]]]
                                    ],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['==', tptr, 0],
                                            ['u>=', sidx, tcap],
                                            ['!=', [load, i64, ['i64->ptr', ['+', tptr, [shl, sidx, 6]]], 0], ['or', [shl, egen, 8], 1]]
                                        ],
                                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_eb_revoked"]], [ret, [f, 0.0]]]
                                    ],
                                    ['set!', base, bo]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [off, i64, [sar, ow, 3]],
                            [dim, i64, [sar, dw, 3]],
                            [qlen, i64, [load, i64, ['i64->ptr', ['-', qw, 5]], 8]]
                        ],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', dim, 0], ['>', dim, qlen], ['>', dim, 268435456]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [f, 0.0]]]
                        ],
                        [
                            'let',
                            [[nbytes, i64, [shl, dim, 2]]],
                            [
                                'if',
                                ['or', ['u>', nbytes, blen], ['u>', off, ['-', blen, nbytes]]],
                                [progn, ['call-void', "rt_prim_oob"], [ret, [f, 0.0]]]
                            ]
                        ],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, dim, 8], 1]]],
                        ['if', ['==', dim, 0], [ret, [f, 0.0]]],
                        [tailcall, "rt_w1x_f32_l2_ext_simd", ['+', base, off], ['+', qw, 11], dim]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_f32_dot_at",
            [[v, val], [off_v, val], [q, val], [dim_v, val]],
            '->',
            [val],
            [
                'let',
                [[s, f64, [call, "rt_ext_bytes_f32_dot_at_u", v, off_v, q, dim_v]]],
                [tailcall, "rt_f64_box", s]
            ]
        ],
        [
            routine,
            "rt_ext_bytes_f32_l2_at",
            [[v, val], [off_v, val], [q, val], [dim_v, val]],
            '->',
            [val],
            [
                'let',
                [[s, f64, [call, "rt_ext_bytes_f32_l2_at_u", v, off_v, q, dim_v]]],
                [tailcall, "rt_f64_box", s]
            ]
        ]
    ].

%% Wave P2-1b batched gather-dot API (`ext-bytes-f32-dot-batch`) reusing 4-row AVX2+FMA / NEON `rt_w1d_f32_dots`.
% local
xa_air_rt_w1d_ext_bytes_f32_batch_api() ->
    [
        [
            routine,
            "rt_w1d_eb_f32_dots_chk",
            [
                [q, val],
                [eb, val],
                [bo_v, val],
                [dim_v, val],
                [rs_v, val],
                [ids, val],
                [off_v, val],
                [cnt_v, val],
                [out, val]
            ],
            '->',
            [i64],
            [
                'let',
                [
                    [wq, i64, ['val->i64', q]],
                    [we, i64, ['val->i64', eb]],
                    [wb, i64, ['val->i64', bo_v]],
                    [wd, i64, ['val->i64', dim_v]],
                    [wr, i64, ['val->i64', rs_v]],
                    [wi, i64, ['val->i64', ids]],
                    [wo, i64, ['val->i64', off_v]],
                    [wc, i64, ['val->i64', cnt_v]],
                    [wt, i64, ['val->i64', out]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wq, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wq], -5], 248], 88]],
                    [progn, ['call-void', "rt_err_not_f32v", wq], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', we, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', we], -5], 248], 64]],
                    [progn, ['call-void', "rt_err_type"], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wi, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wi], -5], 248], 184]],
                    [progn, ['call-void', "rt_err_not_i32v", wi], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wt, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wt], -5], 248], 56]],
                    [progn, ['call-void', "rt_err_not_f64v", wt], [ret, 0]]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', wb, ['or', wd, ['or', wr, ['or', wo, wc]]]], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, 0]]
                ],
                [
                    'let-mv',
                    [['_base', i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", eb],
                    [
                        'let',
                        [
                            [bo, i64, [sar, wb, 3]],
                            [dim, i64, [sar, wd, 3]],
                            [rs, i64, [sar, wr, 3]],
                            [off, i64, [sar, wo, 3]],
                            [cnt, i64, [sar, wc, 3]],
                            [qlen, i64, [load, i64, ['i64->ptr', wq], 3]],
                            [ilen, i64, [load, i64, ['i64->ptr', wi], 3]],
                            [olen, i64, [load, i64, ['i64->ptr', wt], 3]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['<', bo, 0],
                                ['>', bo, blen],
                                ['<', dim, 0],
                                ['>', dim, qlen],
                                ['>', dim, 268435456],
                                ['<', rs, 0],
                                ['>', rs, 268435456],
                                ['<', cnt, 0],
                                ['>', cnt, olen],
                                ['<', off, 0],
                                ['>', off, ilen],
                                ['>', cnt, ['-', ilen, off]]
                            ],
                            [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                        ],
                        [
                            'if',
                            ['>', cnt, 0],
                            [
                                'let',
                                [[avail, i64, ['-', blen, bo]], [dbytes, i64, [shl, dim, 2]]],
                                ['if', ['>', dbytes, avail], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
                                [
                                    'let*',
                                    [
                                        [max_off, i64, ['-', avail, dbytes]],
                                        [sbytes, i64, [shl, rs, 2]],
                                        [max_id, i64, ['if', ['==', sbytes, 0], 2147483647, [udiv, max_off, sbytes]]],
                                        [ip, ptr, ['i64->ptr', ['+', wi, 11]]],
                                        [i, i64, 0]
                                    ],
                                    [
                                        while,
                                        ['<', i, cnt],
                                        [
                                            'let',
                                            [[id, i64, [sext, i64, [loadx, i32, ip, ['+', off, i], 4, 0]]]],
                                            ['if', ['or', ['<', id, 0], ['>', id, max_id]], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]]
                                        ],
                                        ['set!', i, ['+', i, 1]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            ['call-void', "rt_w1d_sb_charge", ['+', 1, ['*', cnt, ['+', [shr, dim, 4], 1]]]]
                        ],
                        [ret, 1]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_ext_bytes_f32_dot_batch",
            [
                [q, val],
                [eb, val],
                [bo_v, val],
                [dim_v, val],
                [rs_v, val],
                [ids, val],
                [off_v, val],
                [cnt_v, val],
                [out, val]
            ],
            '->',
            [val],
            [
                'if',
                ['==', [call, "rt_w1d_eb_f32_dots_chk", q, eb, bo_v, dim_v, rs_v, ids, off_v, cnt_v, out], 0],
                [ret, [nil]]
            ],
            [
                'let*',
                [
                    [n, i64, [load, i64, ['i64->ptr', ['val->i64', out]], 3]],
                    [totb, i64, ['+', 16, [shl, n, 3]]],
                    [p, i64, [call, "rt_alloc", totb]]
                ],
                [memcpy, ['i64->ptr', p], ['i64->ptr', ['-', ['val->i64', out], 5]], totb],
                [store, i64, ['i64->ptr', p], 0, ['and', [load, i64, ['i64->ptr', p], 0], -5]],
                [
                    'let-mv',
                    [[base, i64], ['_blen', i64]],
                    [call, "rt_ext_bytes_resolve", eb],
                    [
                        'call-void',
                        "rt_w1d_f32_dots",
                        ['+', ['val->i64', q], 11],
                        ['+', base, [sar, ['val->i64', bo_v], 3]],
                        [sar, ['val->i64', dim_v], 3],
                        [sar, ['val->i64', rs_v], 3],
                        ['+', ['+', ['val->i64', ids], 11], [shl, [sar, ['val->i64', off_v], 3], 2]],
                        0,
                        [sar, ['val->i64', cnt_v], 3],
                        ['+', p, 16]
                    ]
                ],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_fbip_ext_bytes_f32_dot_batch",
            [
                [q, val],
                [eb, val],
                [bo_v, val],
                [dim_v, val],
                [rs_v, val],
                [ids, val],
                [off_v, val],
                [cnt_v, val],
                [out, val]
            ],
            '->',
            [val],
            [
                'if',
                ['==', [call, "rt_w1d_f64v_inplace", out], 0],
                [tailcall, "rt_b_ext_bytes_f32_dot_batch", q, eb, bo_v, dim_v, rs_v, ids, off_v, cnt_v, out]
            ],
            [
                'if',
                ['==', [call, "rt_w1d_eb_f32_dots_chk", q, eb, bo_v, dim_v, rs_v, ids, off_v, cnt_v, out], 0],
                [ret, [nil]]
            ],
            [
                'let-mv',
                [[base, i64], ['_blen', i64]],
                [call, "rt_ext_bytes_resolve", eb],
                [
                    'call-void',
                    "rt_w1d_f32_dots",
                    ['+', ['val->i64', q], 11],
                    ['+', base, [sar, ['val->i64', bo_v], 3]],
                    [sar, ['val->i64', dim_v], 3],
                    [sar, ['val->i64', rs_v], 3],
                    ['+', ['+', ['val->i64', ids], 11], [shl, [sar, ['val->i64', off_v], 3], 2]],
                    0,
                    [sar, ['val->i64', cnt_v], 3],
                    ['+', ['val->i64', out], 11]
                ]
            ],
            [ret, out]
        ]
    ].

%% Contiguous 1-row sequential AVX2+FMA driver for `rt_w1d_f32_dots` (`idp == 0`): processes rows strictly one-by-one
%% to saturate L3/DRAM hardware stream prefetchers while batching 4 sequential rows per `vzeroupper` (zero AVX-SSE
%% transitions, 4x fewer `vzeroupper`s, incremental pointer stride, and 100% canonical 16-lane reduction order).
% local
xa_air_rt_w1d_f32_dots_seq_x64() ->
    [
        [
            routine,
            "rt_w1d_f32_dots_seq_x64",
            [[qp, i64], [fp, i64], [dim, i64], [rb4, i64], [cnt, i64], [op, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [windows, [ret]],
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [lim16, i64, ['and', dim, -16]],
                            [lim8, i64, ['and', dim, -8]],
                            ['rem', i64, ['-', dim, ['and', dim, -8]]],
                            [i, i64, 0],
                            [rowp, i64, fp]
                        ],
                        [
                            while,
                            ['<=', ['+', i, 4], cnt],
                            [
                                'let',
                                [
                                    [pa0, ptr, ['i64->ptr', rowp]],
                                    [pa1, ptr, ['i64->ptr', ['+', rowp, rb4]]],
                                    [pa2, ptr, ['i64->ptr', ['+', rowp, [shl, rb4, 1]]]],
                                    [pa3, ptr, ['i64->ptr', ['+', rowp, ['*', 3, rb4]]]],
                                    [l0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                                    [h0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                                    [l1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                                    [h1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                                    [l2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                                    [h2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                                    [l3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                                    [h3, [vec, f64, 2], [vzero, [vec, f64, 2]]]
                                ],
                                [
                                    'let',
                                    [[r, i64, 0]],
                                    [
                                        while,
                                        ['<', r, 4],
                                        [
                                            'let',
                                            [
                                                [pa, ptr, ['i64->ptr', ['+', rowp, ['*', r, rb4]]]],
                                                [pq, ptr, ['i64->ptr', qp]],
                                                [a0, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                                                [a1, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                                                [k, i64, 0]
                                            ],
                                            [
                                                while,
                                                ['<', k, lim16],
                                                ['set!', a0, [vfma, [vload, [vec, f32, 8], pa, 0], [vload, [vec, f32, 8], pq, 0], a0]],
                                                ['set!', a1, [vfma, [vload, [vec, f32, 8], pa, 32], [vload, [vec, f32, 8], pq, 32], a1]],
                                                ['set!', pq, ['ptr+', pq, 64]],
                                                ['set!', pa, ['ptr+', pa, 64]],
                                                ['set!', k, ['+', k, 16]]
                                            ],
                                            [
                                                'if',
                                                ['<', k, lim8],
                                                ['set!', a0, [vfma, [vload, [vec, f32, 8], pa, 0], [vload, [vec, f32, 8], pq, 0], a0]]
                                            ],
                                            [
                                                'let*',
                                                [
                                                    [sv, [vec, f32, 8], [vadd, a0, a1]],
                                                    [
                                                        wv,
                                                        [vec, f64, 4],
                                                        [
                                                            vadd,
                                                            [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 0]],
                                                            [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 1]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    ['==', r, 0],
                                                    [progn, ['set!', l0, [vget, [vec, f64, 2], wv, 0]], ['set!', h0, [vget, [vec, f64, 2], wv, 1]]],
                                                    [
                                                        'if',
                                                        ['==', r, 1],
                                                        [progn, ['set!', l1, [vget, [vec, f64, 2], wv, 0]], ['set!', h1, [vget, [vec, f64, 2], wv, 1]]],
                                                        [
                                                            'if',
                                                            ['==', r, 2],
                                                            [progn, ['set!', l2, [vget, [vec, f64, 2], wv, 0]], ['set!', h2, [vget, [vec, f64, 2], wv, 1]]],
                                                            [progn, ['set!', l3, [vget, [vec, f64, 2], wv, 0]], ['set!', h3, [vget, [vec, f64, 2], wv, 1]]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        ['set!', r, ['+', r, 1]]
                                    ]
                                ],
                                [vzeroupper],
                                [
                                    'let*',
                                    [
                                        [s0, [vec, f64, 2], [vadd, l0, h0]],
                                        [d0, f64, [fadd, [vget, f64, s0, 0], [vget, f64, s0, 1]]],
                                        [s1, [vec, f64, 2], [vadd, l1, h1]],
                                        [d1, f64, [fadd, [vget, f64, s1, 0], [vget, f64, s1, 1]]],
                                        [s2, [vec, f64, 2], [vadd, l2, h2]],
                                        [d2, f64, [fadd, [vget, f64, s2, 0], [vget, f64, s2, 1]]],
                                        [s3, [vec, f64, 2], [vadd, l3, h3]],
                                        [d3, f64, [fadd, [vget, f64, s3, 0], [vget, f64, s3, 1]]]
                                    ],
                                    [
                                        'if',
                                        ['!=', 'rem', 0],
                                        [
                                            'let',
                                            [
                                                [k, i64, lim8],
                                                [pq, ptr, ['i64->ptr', ['+', qp, [shl, lim8, 2]]]],
                                                [t0, ptr, ['ptr+', pa0, [shl, lim8, 2]]],
                                                [t1, ptr, ['ptr+', pa1, [shl, lim8, 2]]],
                                                [t2, ptr, ['ptr+', pa2, [shl, lim8, 2]]],
                                                [t3, ptr, ['ptr+', pa3, [shl, lim8, 2]]]
                                            ],
                                            [
                                                while,
                                                ['<', k, dim],
                                                [
                                                    'let',
                                                    [[qv, f64, ['f32->f64', [load, f32, pq, 0]]]],
                                                    ['set!', d0, [fadd, d0, [fmul, qv, ['f32->f64', [load, f32, t0, 0]]]]],
                                                    ['set!', d1, [fadd, d1, [fmul, qv, ['f32->f64', [load, f32, t1, 0]]]]],
                                                    ['set!', d2, [fadd, d2, [fmul, qv, ['f32->f64', [load, f32, t2, 0]]]]],
                                                    ['set!', d3, [fadd, d3, [fmul, qv, ['f32->f64', [load, f32, t3, 0]]]]]
                                                ],
                                                ['set!', pq, ['ptr+', pq, 4]],
                                                ['set!', t0, ['ptr+', t0, 4]],
                                                ['set!', t1, ['ptr+', t1, 4]],
                                                ['set!', t2, ['ptr+', t2, 4]],
                                                ['set!', t3, ['ptr+', t3, 4]],
                                                ['set!', k, ['+', k, 1]]
                                            ]
                                        ]
                                    ],
                                    [storex, f64, ['i64->ptr', op], i, 8, 0, d0],
                                    [storex, f64, ['i64->ptr', op], ['+', i, 1], 8, 0, d1],
                                    [storex, f64, ['i64->ptr', op], ['+', i, 2], 8, 0, d2],
                                    [storex, f64, ['i64->ptr', op], ['+', i, 3], 8, 0, d3]
                                ]
                            ],
                            ['set!', rowp, ['+', rowp, [shl, rb4, 2]]],
                            ['set!', i, ['+', i, 4]]
                        ],
                        [
                            while,
                            ['<', i, cnt],
                            [
                                'let',
                                [
                                    [pa, ptr, ['i64->ptr', rowp]],
                                    [pq, ptr, ['i64->ptr', qp]],
                                    [a0, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                                    [a1, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                                    [k, i64, 0],
                                    [da, f64, [f, 0.0]]
                                ],
                                [
                                    while,
                                    ['<', k, lim16],
                                    ['set!', a0, [vfma, [vload, [vec, f32, 8], pa, 0], [vload, [vec, f32, 8], pq, 0], a0]],
                                    ['set!', a1, [vfma, [vload, [vec, f32, 8], pa, 32], [vload, [vec, f32, 8], pq, 32], a1]],
                                    ['set!', pq, ['ptr+', pq, 64]],
                                    ['set!', pa, ['ptr+', pa, 64]],
                                    ['set!', k, ['+', k, 16]]
                                ],
                                [
                                    'if',
                                    ['<', k, lim8],
                                    [
                                        progn,
                                        ['set!', a0, [vfma, [vload, [vec, f32, 8], pa, 0], [vload, [vec, f32, 8], pq, 0], a0]],
                                        ['set!', pq, ['ptr+', pq, 32]],
                                        ['set!', pa, ['ptr+', pa, 32]],
                                        ['set!', k, ['+', k, 8]]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [sv, [vec, f32, 8], [vadd, a0, a1]],
                                        [
                                            wv,
                                            [vec, f64, 4],
                                            [
                                                vadd,
                                                [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 0]],
                                                [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 1]]
                                            ]
                                        ],
                                        [lo2, [vec, f64, 2], [vget, [vec, f64, 2], wv, 0]],
                                        [hi2, [vec, f64, 2], [vget, [vec, f64, 2], wv, 1]]
                                    ],
                                    [vzeroupper],
                                    [
                                        'let',
                                        [[hv, [vec, f64, 2], [vadd, lo2, hi2]]],
                                        ['set!', da, [fadd, [vget, f64, hv, 0], [vget, f64, hv, 1]]]
                                    ]
                                ],
                                [
                                    while,
                                    ['<', k, dim],
                                    ['set!', da, [fadd, da, [fmul, ['f32->f64', [load, f32, pq, 0]], ['f32->f64', [load, f32, pa, 0]]]]],
                                    ['set!', pq, ['ptr+', pq, 4]],
                                    ['set!', pa, ['ptr+', pa, 4]],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                [storex, f64, ['i64->ptr', op], i, 8, 0, da]
                            ],
                            ['set!', rowp, ['+', rowp, rb4]],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret]
                    ]
                ],
                [portable, [ret]]
            ]
        ]
    ].

%% Portable scalar + exact norm2 helpers for `ext-bytes-f32-certify-slab`.
% local
xa_air_rt_w1d_ext_bytes_f32_certify_sc() ->
    [
        [
            routine,
            "rt_w1d_f32_row_norm2_exact",
            [[pr, i64], [dim, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let',
                [[p, ptr, ['i64->ptr', pr]], [k, i64, 0], [acc, f64, [f, 0.0]]],
                [
                    while,
                    ['<', k, dim],
                    [
                        'let',
                        [[x, f64, ['f32->f64', [loadx, f32, p, k, 4, 0]]]],
                        ['set!', acc, [fadd, acc, [fmul, x, x]]]
                    ],
                    ['set!', k, ['+', k, 1]]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_w1d_f32_certify_slab_sc",
            [[fp, i64], [n, i64], [dim, i64], [chk_cos, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[rbytes, i64, [shl, dim, 2]], [u, i64, 0]],
                [
                    while,
                    ['<', u, n],
                    [
                        'let',
                        [[p, ptr, ['i64->ptr', ['+', fp, ['*', u, rbytes]]]], [k, i64, 0], [n2, f64, [f, 0.0]]],
                        [
                            while,
                            ['<', k, dim],
                            [
                                'let*',
                                [[b, i64, [zext, i64, [loadx, i32, p, k, 4, 0]]], [ab, i64, ['and', b, 2147483647]]],
                                ['if', ['or', ['>', ab, 1317011456], ['==', b, 2147483648]], [ret, 0]],
                                [
                                    'if',
                                    ['!=', chk_cos, 0],
                                    ['let', [[x, f64, ['f32->f64', [loadx, f32, p, k, 4, 0]]]], ['set!', n2, [fadd, n2, [fmul, x, x]]]]
                                ]
                            ],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [
                            'if',
                            ['!=', chk_cos, 0],
                            [
                                'if',
                                ['==', dim, 1],
                                ['if', ['f!=', n2, [f, 1.0]], [ret, 0]],
                                ['if', ['or', ['f!=', n2, n2], ['f<', n2, [f, 0.999999]], ['f>', n2, [f, 1.000001]]], [ret, 0]]
                            ]
                        ]
                    ],
                    ['set!', u, ['+', u, 1]]
                ],
                [ret, 1]
            ]
        ]
    ].

%% Target-dispatched SIMD f32 vector-slab certifier (`rt_w1d_f32_certify_slab`, AVX2+FMA / NEON / scalar).
% local
xa_air_rt_w1d_ext_bytes_f32_certify_simd() ->
    [
        [
            routine,
            "rt_w1d_f32_certify_slab",
            [[fp, i64], [n, i64], [dim, i64], [chk_cos, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [windows, [tailcall, "rt_w1d_f32_certify_slab_sc", fp, n, dim, chk_cos]],
                [
                    'x86-64',
                    [
                        'let',
                        [[has, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]]],
                        [
                            'if',
                            ['or', ['==', has, 0], ['<', dim, 8]],
                            [tailcall, "rt_w1d_f32_certify_slab_sc", fp, n, dim, chk_cos]
                        ],
                        [
                            'let',
                            [[rbytes, i64, [shl, dim, 2]], [lim8, i64, ['and', dim, -8]], [u, i64, 0]],
                            [
                                while,
                                ['<', u, n],
                                [
                                    'let',
                                    [
                                        [row_addr, i64, ['+', fp, ['*', u, rbytes]]],
                                        [p, ptr, ['i64->ptr', ['+', fp, ['*', u, rbytes]]]],
                                        [pos_lim, [vec, i32, 8], [vbcast, [vec, i32, 8], 1317011456]],
                                        [sign_bit, [vec, i32, 8], [vbcast, [vec, i32, 8], -2147483648]],
                                        [min_p1, [vec, i32, 8], [vbcast, [vec, i32, 8], -2147483647]],
                                        [bad, [vec, i32, 8], [vzero, [vec, i32, 8]]],
                                        [a0, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                                        [a1, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                                        [k, i64, 0],
                                        [n2, f64, [f, 0.0]]
                                    ],
                                    [
                                        while,
                                        ['<', k, lim8],
                                        [
                                            'let',
                                            [[vi, [vec, i32, 8], [vload, [vec, i32, 8], p, 0]]],
                                            [
                                                'set!',
                                                bad,
                                                [
                                                    vor,
                                                    bad,
                                                    [vor, [vor, [vgt, vi, pos_lim], [vgt, [vxor, vi, sign_bit], pos_lim]], [vgt, min_p1, vi]]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['!=', chk_cos, 0],
                                                [
                                                    'let',
                                                    [
                                                        [vf0, [vec, f64, 4], [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], p, 0]]],
                                                        [vf1, [vec, f64, 4], [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], p, 16]]]
                                                    ],
                                                    ['set!', a0, [vfma, vf0, vf0, a0]],
                                                    ['set!', a1, [vfma, vf1, vf1, a1]]
                                                ]
                                            ]
                                        ],
                                        ['set!', p, ['ptr+', p, 32]],
                                        ['set!', k, ['+', k, 8]]
                                    ],
                                    ['if', ['!=', [vmask, bad], 0], [progn, [vzeroupper], [ret, 0]]],
                                    [
                                        'if',
                                        ['!=', chk_cos, 0],
                                        [
                                            'let*',
                                            [
                                                [wv, [vec, f64, 4], [vadd, a0, a1]],
                                                [lo2, [vec, f64, 2], [vget, [vec, f64, 2], wv, 0]],
                                                [hi2, [vec, f64, 2], [vget, [vec, f64, 2], wv, 1]]
                                            ],
                                            [vzeroupper],
                                            [
                                                'let',
                                                [[hv, [vec, f64, 2], [vadd, lo2, hi2]]],
                                                ['set!', n2, [fadd, [vget, f64, hv, 0], [vget, f64, hv, 1]]]
                                            ]
                                        ],
                                        [vzeroupper]
                                    ],
                                    [
                                        while,
                                        ['<', k, dim],
                                        [
                                            'let*',
                                            [[b, i64, [zext, i64, [load, i32, p, 0]]], [ab, i64, ['and', b, 2147483647]]],
                                            ['if', ['or', ['>', ab, 1317011456], ['==', b, 2147483648]], [ret, 0]],
                                            [
                                                'if',
                                                ['!=', chk_cos, 0],
                                                ['let', [[x, f64, ['f32->f64', [load, f32, p, 0]]]], ['set!', n2, [fadd, n2, [fmul, x, x]]]]
                                            ]
                                        ],
                                        ['set!', p, ['ptr+', p, 4]],
                                        ['set!', k, ['+', k, 1]]
                                    ],
                                    [
                                        'if',
                                        ['!=', chk_cos, 0],
                                        [
                                            'let',
                                            [[eps, f64, [fadd, [f, 1.0e-9], [fmul, ['i64->f64', dim], [f, 1.0e-13]]]]],
                                            [
                                                'if',
                                                [
                                                    'or',
                                                    ['f!=', n2, n2],
                                                    ['f<', n2, [fsub, [f, 0.999999], eps]],
                                                    ['f>', n2, [fadd, [f, 1.000001], eps]]
                                                ],
                                                [ret, 0]
                                            ],
                                            [
                                                'if',
                                                ['or', ['f<', n2, [fadd, [f, 0.999999], eps]], ['f>', n2, [fsub, [f, 1.000001], eps]]],
                                                [
                                                    'let',
                                                    [[en2, f64, [call, "rt_w1d_f32_row_norm2_exact", row_addr, dim]]],
                                                    ['if', ['or', ['f!=', en2, en2], ['f<', en2, [f, 0.999999]], ['f>', en2, [f, 1.000001]]], [ret, 0]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                ['set!', u, ['+', u, 1]]
                            ],
                            [ret, 1]
                        ]
                    ]
                ],
                [
                    aarch64,
                    ['if', ['<', dim, 4], [tailcall, "rt_w1d_f32_certify_slab_sc", fp, n, dim, chk_cos]],
                    [
                        'let',
                        [[rbytes, i64, [shl, dim, 2]], [lim4, i64, ['and', dim, -4]], [u, i64, 0]],
                        [
                            while,
                            ['<', u, n],
                            [
                                'let',
                                [
                                    [row_addr, i64, ['+', fp, ['*', u, rbytes]]],
                                    [p, ptr, ['i64->ptr', ['+', fp, ['*', u, rbytes]]]],
                                    [pos_lim, [vec, i32, 4], [vbcast, [vec, i32, 4], 1317011456]],
                                    [sign_bit, [vec, i32, 4], [vbcast, [vec, i32, 4], -2147483648]],
                                    [min_p1, [vec, i32, 4], [vbcast, [vec, i32, 4], -2147483647]],
                                    [bad, [vec, i32, 4], [vzero, [vec, i32, 4]]],
                                    [a0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                                    [a1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                                    [k, i64, 0],
                                    [n2, f64, [f, 0.0]]
                                ],
                                [
                                    while,
                                    ['<', k, lim4],
                                    [
                                        'let',
                                        [[vi, [vec, i32, 4], [vload, [vec, i32, 4], p, 0]]],
                                        [
                                            'set!',
                                            bad,
                                            [
                                                vor,
                                                bad,
                                                [vor, [vor, [vgt, vi, pos_lim], [vgt, [vxor, vi, sign_bit], pos_lim]], [vgt, min_p1, vi]]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['!=', chk_cos, 0],
                                            [
                                                'let',
                                                [
                                                    [vf0, [vec, f64, 2], [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], p, 0]]],
                                                    [vf1, [vec, f64, 2], [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], p, 8]]]
                                                ],
                                                ['set!', a0, [vfma, vf0, vf0, a0]],
                                                ['set!', a1, [vfma, vf1, vf1, a1]]
                                            ]
                                        ]
                                    ],
                                    ['set!', p, ['ptr+', p, 16]],
                                    ['set!', k, ['+', k, 4]]
                                ],
                                ['if', ['!=', [zext, i64, [vred, 'or', bad]], 0], [ret, 0]],
                                [
                                    'if',
                                    ['!=', chk_cos, 0],
                                    [
                                        'let',
                                        [[hv, [vec, f64, 2], [vadd, a0, a1]]],
                                        ['set!', n2, [fadd, [vget, f64, hv, 0], [vget, f64, hv, 1]]]
                                    ]
                                ],
                                [
                                    while,
                                    ['<', k, dim],
                                    [
                                        'let*',
                                        [[b, i64, [zext, i64, [load, i32, p, 0]]], [ab, i64, ['and', b, 2147483647]]],
                                        ['if', ['or', ['>', ab, 1317011456], ['==', b, 2147483648]], [ret, 0]],
                                        [
                                            'if',
                                            ['!=', chk_cos, 0],
                                            ['let', [[x, f64, ['f32->f64', [load, f32, p, 0]]]], ['set!', n2, [fadd, n2, [fmul, x, x]]]]
                                        ]
                                    ],
                                    ['set!', p, ['ptr+', p, 4]],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                [
                                    'if',
                                    ['!=', chk_cos, 0],
                                    [
                                        'let',
                                        [[eps, f64, [fadd, [f, 1.0e-9], [fmul, ['i64->f64', dim], [f, 1.0e-13]]]]],
                                        [
                                            'if',
                                            [
                                                'or',
                                                ['f!=', n2, n2],
                                                ['f<', n2, [fsub, [f, 0.999999], eps]],
                                                ['f>', n2, [fadd, [f, 1.000001], eps]]
                                            ],
                                            [ret, 0]
                                        ],
                                        [
                                            'if',
                                            ['or', ['f<', n2, [fadd, [f, 0.999999], eps]], ['f>', n2, [fsub, [f, 1.000001], eps]]],
                                            [
                                                'let',
                                                [[en2, f64, [call, "rt_w1d_f32_row_norm2_exact", row_addr, dim]]],
                                                ['if', ['or', ['f!=', en2, en2], ['f<', en2, [f, 0.999999]], ['f>', en2, [f, 1.000001]]], [ret, 0]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', u, ['+', u, 1]]
                        ],
                        [ret, 1]
                    ]
                ],
                [portable, [tailcall, "rt_w1d_f32_certify_slab_sc", fp, n, dim, chk_cos]]
            ]
        ]
    ].

%% Pure 5-arg builtin entrypoint `(ext-bytes-f32-certify-slab eb byte-off n-nodes dim check-cosine) -> bool`.
% local
xa_air_rt_w1d_ext_bytes_f32_certify_api() ->
    [
        [
            routine,
            "rt_b_ext_bytes_f32_certify_slab",
            [[eb, val], [bo_v, val], [n_v, val], [dim_v, val], [cos_v, val]],
            '->',
            [val],
            [
                'let',
                [
                    [we, i64, ['val->i64', eb]],
                    [wb, i64, ['val->i64', bo_v]],
                    [wn, i64, ['val->i64', n_v]],
                    [wd, i64, ['val->i64', dim_v]],
                    [wc, i64, ['val->i64', cos_v]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', we, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', we], -5], 248], 64]],
                    [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', wb, ['or', wn, ['or', wd, wc]]], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", eb],
                    [
                        'let',
                        [
                            [bo, i64, [sar, wb, 3]],
                            [n, i64, [sar, wn, 3]],
                            [dim, i64, [sar, wd, 3]],
                            [chk_cos, i64, [sar, wc, 3]]
                        ],
                        [
                            'if',
                            ['or', ['<', bo, 0], ['>', bo, blen], ['<', n, 0], ['<', dim, 0], ['>', dim, 268435456]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['and', ['>', n, 0], ['>', dim, 0]],
                            [
                                'let',
                                [[avail, i64, ['-', blen, bo]], [rbytes, i64, [shl, dim, 2]]],
                                ['if', ['>', n, [udiv, avail, rbytes]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]]
                            ]
                        ],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            ['call-void', "rt_w1d_sb_charge", ['+', 1, ['*', n, ['+', [shr, dim, 3], 1]]]]
                        ],
                        ['if', ['==', n, 0], [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0]]],
                        [
                            'if',
                            ['==', dim, 0],
                            [ret, ['if', ['!=', chk_cos, 0], [nil], [load, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0]]]
                        ],
                        [
                            'if',
                            ['!=', [call, "rt_w1d_f32_certify_slab", ['+', base, bo], n, dim, chk_cos], 0],
                            [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0]],
                            [ret, [nil]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Heap sift helpers for native zero-alloc `ext-bytes-f32-beam-search` (deterministic `(dist ASC, pk ASC)` order).
% local
xa_air_rt_w1d_ext_bytes_f32_beam_heaps() ->
    [
        [
            routine,
            "rt_w1d_eb_res_up",
            [[rp, i64], [pkb, i64], [j0, i64], [d, f64], [u, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', rp]],
                    [pkp, ptr, ['i64->ptr', pkb]],
                    [upk, i64, [load, i64, pkp, ['*', u, 24]]],
                    [j, i64, j0],
                    [go, i64, 1]
                ],
                [
                    while,
                    ['and', ['!=', go, 0], ['>', j, 0]],
                    [
                        'let*',
                        [
                            [par, i64, [shr, ['-', j, 1], 1]],
                            [pd, f64, [loadx, f64, p, par, 16, 0]],
                            [pu, i64, ['f64->i64', [loadx, f64, p, par, 16, 8]]]
                        ],
                        [
                            'if',
                            ['or', ['f>', d, pd], ['and', ['f==', d, pd], ['>', upk, [load, i64, pkp, ['*', pu, 24]]]]],
                            [
                                progn,
                                [storex, f64, p, j, 16, 0, pd],
                                [storex, f64, p, j, 16, 8, ['i64->f64', pu]],
                                ['set!', j, par]
                            ],
                            ['set!', go, 0]
                        ]
                    ]
                ],
                [storex, f64, p, j, 16, 0, d],
                [storex, f64, p, j, 16, 8, ['i64->f64', u]],
                [ret]
            ]
        ],
        [
            routine,
            "rt_w1d_eb_res_down",
            [[rp, i64], [pkb, i64], [rn, i64], [j0, i64], [d, f64], [u, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', rp]],
                    [pkp, ptr, ['i64->ptr', pkb]],
                    [upk, i64, [load, i64, pkp, ['*', u, 24]]],
                    [j, i64, j0],
                    [go, i64, 1]
                ],
                [
                    while,
                    ['!=', go, 0],
                    [
                        'let',
                        [[l, i64, ['+', [shl, j, 1], 1]]],
                        [
                            'if',
                            ['>=', l, rn],
                            ['set!', go, 0],
                            [
                                'let*',
                                [
                                    [r, i64, ['+', l, 1]],
                                    [bd, f64, [loadx, f64, p, l, 16, 0]],
                                    [bu, i64, ['f64->i64', [loadx, f64, p, l, 16, 8]]],
                                    [bpk, i64, [load, i64, pkp, ['*', bu, 24]]],
                                    [bi, i64, l]
                                ],
                                [
                                    'if',
                                    ['<', r, rn],
                                    [
                                        'let*',
                                        [
                                            [rd, f64, [loadx, f64, p, r, 16, 0]],
                                            [ru, i64, ['f64->i64', [loadx, f64, p, r, 16, 8]]],
                                            [rpk, i64, [load, i64, pkp, ['*', ru, 24]]]
                                        ],
                                        [
                                            'if',
                                            ['or', ['f>', rd, bd], ['and', ['f==', rd, bd], ['>', rpk, bpk]]],
                                            [progn, ['set!', bd, rd], ['set!', bu, ru], ['set!', bpk, rpk], ['set!', bi, r]]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['or', ['f>', bd, d], ['and', ['f==', bd, d], ['>', bpk, upk]]],
                                    [
                                        progn,
                                        [storex, f64, p, j, 16, 0, bd],
                                        [storex, f64, p, j, 16, 8, ['i64->f64', bu]],
                                        ['set!', j, bi]
                                    ],
                                    ['set!', go, 0]
                                ]
                            ]
                        ]
                    ]
                ],
                [storex, f64, p, j, 16, 0, d],
                [storex, f64, p, j, 16, 8, ['i64->f64', u]],
                [ret]
            ]
        ],
        [
            routine,
            "rt_w1d_eb_cand_up",
            [[cp, i64], [pkb, i64], [j0, i64], [d, f64], [u, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', cp]],
                    [pkp, ptr, ['i64->ptr', pkb]],
                    [upk, i64, [load, i64, pkp, ['*', u, 24]]],
                    [j, i64, j0],
                    [go, i64, 1]
                ],
                [
                    while,
                    ['and', ['!=', go, 0], ['>', j, 0]],
                    [
                        'let*',
                        [
                            [par, i64, [shr, ['-', j, 1], 1]],
                            [pd, f64, [loadx, f64, p, par, 16, 0]],
                            [pu, i64, ['f64->i64', [loadx, f64, p, par, 16, 8]]]
                        ],
                        [
                            'if',
                            ['or', ['f<', d, pd], ['and', ['f==', d, pd], ['<', upk, [load, i64, pkp, ['*', pu, 24]]]]],
                            [
                                progn,
                                [storex, f64, p, j, 16, 0, pd],
                                [storex, f64, p, j, 16, 8, ['i64->f64', pu]],
                                ['set!', j, par]
                            ],
                            ['set!', go, 0]
                        ]
                    ]
                ],
                [storex, f64, p, j, 16, 0, d],
                [storex, f64, p, j, 16, 8, ['i64->f64', u]],
                [ret]
            ]
        ],
        [
            routine,
            "rt_w1d_eb_cand_down",
            [[cp, i64], [pkb, i64], [cn, i64], [j0, i64], [d, f64], [u, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', cp]],
                    [pkp, ptr, ['i64->ptr', pkb]],
                    [upk, i64, [load, i64, pkp, ['*', u, 24]]],
                    [j, i64, j0],
                    [go, i64, 1]
                ],
                [
                    while,
                    ['!=', go, 0],
                    [
                        'let',
                        [[l, i64, ['+', [shl, j, 1], 1]]],
                        [
                            'if',
                            ['>=', l, cn],
                            ['set!', go, 0],
                            [
                                'let*',
                                [
                                    [r, i64, ['+', l, 1]],
                                    [bd, f64, [loadx, f64, p, l, 16, 0]],
                                    [bu, i64, ['f64->i64', [loadx, f64, p, l, 16, 8]]],
                                    [bpk, i64, [load, i64, pkp, ['*', bu, 24]]],
                                    [bi, i64, l]
                                ],
                                [
                                    'if',
                                    ['<', r, cn],
                                    [
                                        'let*',
                                        [
                                            [rd, f64, [loadx, f64, p, r, 16, 0]],
                                            [ru, i64, ['f64->i64', [loadx, f64, p, r, 16, 8]]],
                                            [rpk, i64, [load, i64, pkp, ['*', ru, 24]]]
                                        ],
                                        [
                                            'if',
                                            ['or', ['f<', rd, bd], ['and', ['f==', rd, bd], ['<', rpk, bpk]]],
                                            [progn, ['set!', bd, rd], ['set!', bu, ru], ['set!', bpk, rpk], ['set!', bi, r]]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['or', ['f<', bd, d], ['and', ['f==', bd, d], ['<', bpk, upk]]],
                                    [
                                        progn,
                                        [storex, f64, p, j, 16, 0, bd],
                                        [storex, f64, p, j, 16, 8, ['i64->f64', bu]],
                                        ['set!', j, bi]
                                    ],
                                    ['set!', go, 0]
                                ]
                            ]
                        ]
                    ]
                ],
                [storex, f64, p, j, 16, 0, d],
                [storex, f64, p, j, 16, 8, ['i64->f64', u]],
                [ret]
            ]
        ]
    ].

%% Native zero-alloc layer-0 CSR beam driver for `ext-bytes-f32-beam-search` (reusing `rt_w1d_f32_dots`).
% local
xa_air_rt_w1d_ext_bytes_f32_beam_run() ->
    [
        [
            routine,
            "rt_w1d_eb_beam_stamp",
            [[nbrp, i64], [cnt, i64], [visp, i64], [idp, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [np, ptr, ['i64->ptr', nbrp]],
                    [vp, ptr, ['i64->ptr', visp]],
                    [ip, ptr, ['i64->ptr', idp]],
                    [w, i64, 0],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let',
                        [[v, i64, [sext, i64, [loadx, i32, np, i, 4, 0]]]],
                        ['if', ['or', ['<', v, 0], ['>=', v, n]], [ret, -1]],
                        [
                            'let*',
                            [
                                [wi, i64, [shr, v, 6]],
                                [bit, i64, [shl, 1, ['and', v, 63]]],
                                [old, i64, [loadx, i64, vp, wi, 8, 0]]
                            ],
                            [
                                'if',
                                ['==', ['and', old, bit], 0],
                                [
                                    progn,
                                    [storex, i64, vp, wi, 8, 0, ['or', old, bit]],
                                    [storex, i32, ip, w, 4, 0, [trunc, i32, v]],
                                    ['set!', w, ['+', w, 1]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, w]
            ]
        ],
        [
            routine,
            "rt_w1d_eb_beam_merge",
            [
                [rp, i64],
                [cp, i64],
                [pkb, i64],
                [ef, i64],
                [ccap, i64],
                [rn0, i64],
                [cn0, i64],
                [bp, i64],
                [idp, i64],
                [w, i64]
            ],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[rn, i64, rn0], [cn, i64, cn0], [i, i64, 0]],
                [
                    while,
                    ['<', i, w],
                    [
                        'let*',
                        [
                            [dv, f64, [loadx, f64, ['i64->ptr', bp], i, 8, 0]],
                            [v, i64, [sext, i64, [loadx, i32, ['i64->ptr', idp], i, 4, 0]]],
                            [wd, f64, ['if', ['>', rn, 0], [load, f64, ['i64->ptr', rp], 0], [f, 1.0e+300]]]
                        ],
                        [
                            'if',
                            ['and', ['f==', dv, dv], ['or', ['<', rn, ef], ['f<=', dv, wd]]],
                            [
                                progn,
                                [
                                    'if',
                                    ['<', cn, ccap],
                                    [progn, ['call-void', "rt_w1d_eb_cand_up", cp, pkb, cn, dv, v], ['set!', cn, ['+', cn, 1]]]
                                ],
                                [
                                    'if',
                                    ['<', rn, ef],
                                    [progn, ['call-void', "rt_w1d_eb_res_up", rp, pkb, rn, dv, v], ['set!', rn, ['+', rn, 1]]],
                                    [
                                        'let*',
                                        [
                                            [wu, i64, ['f64->i64', [load, f64, ['i64->ptr', rp], 8]]],
                                            [wpk, i64, [load, i64, ['i64->ptr', pkb], ['*', wu, 24]]],
                                            [vpk, i64, [load, i64, ['i64->ptr', pkb], ['*', v, 24]]]
                                        ],
                                        [
                                            'if',
                                            ['or', ['f<', dv, wd], ['and', ['f==', dv, wd], ['<', vpk, wpk]]],
                                            ['call-void', "rt_w1d_eb_res_down", rp, pkb, rn, 0, dv, v]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, ['or', [shl, rn, 32], cn]]
            ]
        ],
        [
            routine,
            "rt_w1d_eb_beam_run",
            [[wq, i64], [base, i64], [wm, i64], [ws, i64]],
            '->',
            [i64],
            [
                'let*',
                [
                    [buf, i64, ['ptr->i64', [alloca, 4096]]],
                    [ids, i64, ['ptr->i64', [alloca, 2048]]],
                    [ma, i64, ['+', wm, 11]],
                    [sa, i64, ['+', ws, 11]],
                    [vecb, i64, ['+', base, [load, i64, ['i64->ptr', ma], 0]]],
                    [dim, i64, [load, i64, ['i64->ptr', ma], 8]],
                    [n, i64, [load, i64, ['i64->ptr', ma], 16]],
                    [opos, i64, ['+', base, [load, i64, ['i64->ptr', ma], 24]]],
                    [npos, i64, ['+', base, [load, i64, ['i64->ptr', ma], 32]]],
                    [e0, i64, [load, i64, ['i64->ptr', ma], 40]],
                    [pkb, i64, ['+', base, [load, i64, ['i64->ptr', ma], 48]]],
                    [su, i64, [load, i64, ['i64->ptr', ma], 56]],
                    [ef, i64, [load, i64, ['i64->ptr', ma], 64]],
                    [ccap, i64, ['f64->i64', [load, f64, ['i64->ptr', sa], 16]]],
                    [rp, i64, ['+', sa, 32]],
                    [cp, i64, ['+', rp, [shl, ef, 4]]],
                    [vp, i64, ['+', cp, [shl, ccap, 4]]],
                    [vw, i64, [shr, ['+', n, 63], 6]],
                    [sb, i64, ['tc-load', sandbox]],
                    [z, i64, 0],
                    [rn, i64, 1],
                    [cn, i64, 1],
                    [go, i64, 1]
                ],
                [
                    'if',
                    ['==', sb, 2],
                    ['call-void', "rt_w1d_sb_charge", ['+', 1, ['+', vw, ['+', [shr, dim, 4], 1]]]]
                ],
                [while, ['<', z, vw], [storex, i64, ['i64->ptr', vp], z, 8, 0, 0], ['set!', z, ['+', z, 1]]],
                [storex, i64, ['i64->ptr', vp], [shr, su, 6], 8, 0, [shl, 1, ['and', su, 63]]],
                [store, i32, ['i64->ptr', ids], 0, [trunc, i32, su]],
                ['call-void', "rt_w1d_f32_dots", ['+', wq, 11], vecb, dim, dim, ids, 0, 1, buf],
                [
                    'let',
                    [[sd, f64, [load, f64, ['i64->ptr', buf], 0]]],
                    [store, f64, ['i64->ptr', rp], 0, sd],
                    [store, f64, ['i64->ptr', rp], 8, ['i64->f64', su]],
                    [store, f64, ['i64->ptr', cp], 0, sd],
                    [store, f64, ['i64->ptr', cp], 8, ['i64->f64', su]]
                ],
                [
                    while,
                    ['and', ['!=', go, 0], ['>', cn, 0]],
                    [
                        'let',
                        [
                            [cd, f64, [load, f64, ['i64->ptr', cp], 0]],
                            [cu, i64, ['f64->i64', [load, f64, ['i64->ptr', cp], 8]]]
                        ],
                        [
                            'if',
                            ['and', ['>=', rn, ef], ['f>', cd, [load, f64, ['i64->ptr', rp], 0]]],
                            ['set!', go, 0],
                            [
                                progn,
                                ['set!', cn, ['-', cn, 1]],
                                [
                                    'if',
                                    ['>', cn, 0],
                                    [
                                        'call-void',
                                        "rt_w1d_eb_cand_down",
                                        cp,
                                        pkb,
                                        cn,
                                        0,
                                        [loadx, f64, ['i64->ptr', cp], cn, 16, 0],
                                        ['f64->i64', [loadx, f64, ['i64->ptr', cp], cn, 16, 8]]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [o0, i64, [zext, i64, [loadx, i32, ['i64->ptr', opos], cu, 4, 0]]],
                                        [o1, i64, [zext, i64, [loadx, i32, ['i64->ptr', opos], ['+', cu, 1], 4, 0]]],
                                        [pos, i64, o0]
                                    ],
                                    ['if', ['or', ['>', o0, o1], ['>', o1, e0]], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
                                    [
                                        while,
                                        ['<', pos, o1],
                                        [
                                            'let*',
                                            [
                                                ['rem', i64, ['-', o1, pos]],
                                                [ck, i64, [select, ['>', 'rem', 512], 512, 'rem']],
                                                [w, i64, [call, "rt_w1d_eb_beam_stamp", ['+', npos, [shl, pos, 2]], ck, vp, ids, n]]
                                            ],
                                            ['if', ['<', w, 0], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
                                            [
                                                'if',
                                                ['==', sb, 2],
                                                ['call-void', "rt_w1d_sb_charge", ['+', 1, ['*', ck, ['+', [shr, dim, 4], 1]]]]
                                            ],
                                            [
                                                'if',
                                                ['>', w, 0],
                                                [
                                                    'let',
                                                    [[rc, i64, 0]],
                                                    ['call-void', "rt_w1d_f32_dots", ['+', wq, 11], vecb, dim, dim, ids, 0, w, buf],
                                                    ['set!', rc, [call, "rt_w1d_eb_beam_merge", rp, cp, pkb, ef, ccap, rn, cn, buf, ids, w]],
                                                    ['set!', rn, [shr, rc, 32]],
                                                    ['set!', cn, ['and', rc, 4294967295]]
                                                ]
                                            ]
                                        ],
                                        ['set!', pos, ['+', pos, 512]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[m, i64, ['-', rn, 1]]],
                    [
                        while,
                        ['>', m, 0],
                        [
                            'let',
                            [
                                [td, f64, [load, f64, ['i64->ptr', rp], 0]],
                                [tu, f64, [load, f64, ['i64->ptr', rp], 8]],
                                [md, f64, [loadx, f64, ['i64->ptr', rp], m, 16, 0]],
                                [mu, i64, ['f64->i64', [loadx, f64, ['i64->ptr', rp], m, 16, 8]]]
                            ],
                            [storex, f64, ['i64->ptr', rp], m, 16, 0, td],
                            [storex, f64, ['i64->ptr', rp], m, 16, 8, tu],
                            ['call-void', "rt_w1d_eb_res_down", rp, pkb, m, 0, md, mu]
                        ],
                        ['set!', m, ['-', m, 1]]
                    ]
                ],
                [store, f64, ['i64->ptr', sa], 0, ['i64->f64', rn]],
                [store, f64, ['i64->ptr', sa], 8, [f, 0.0]],
                [ret, 1]
            ]
        ]
    ].

%% Complete routine list merged into `xa-air-rt-w1d-routines`.
xa_air_rt_w1d_siv_routines() ->
    xa_air_rt_flatten_data(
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
        nil
    ).

