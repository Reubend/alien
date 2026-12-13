% [Alien pure view (erlang) | 13 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_sha1_data/0, xa_air_rt_w1d_aes_blk_stubs/1, xa_air_rt_w1d_sha1_routines/0]).

%% Serialize a list of unsigned 32-bit integers into little-endian bytes for static .rodata.
% local
xa_air_rt_w1d_sha1_u32_bytes(Ws, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> lists:reverse(Acc);
        false ->
            W = al_car(Ws),
            xa_air_rt_w1d_sha1_u32_bytes(
                al_cdr(Ws),
                [((W bsr 24) band 255) | [((W bsr 16) band 255) | [((W bsr 8) band 255) | al_cons((W band 255), Acc)]]]
            )
    end.

%% Static FIPS 180-4 Section 5.3.1 SHA-1 initial hash values H0..H4 in native little-endian u32 order.
xa_air_rt_w1d_sha1_data() ->
    [
        [
            data,
            "rt_d_sha1_iv",
            "raw",
            xa_air_rt_w1d_sha1_u32_bytes([1732584193, 4023233417, 2562383102, 271733878, 3285377520], nil)
        ]
    ].

%% Emit the core state-update pair for one SHA-1 round `rnd` using current schedule word `w`.
% local
xa_air_rt_w1d_sha1_step(Rnd, Va, Vb, Vc, Vd, Ve) ->
    Fexpr = case (Rnd < 20) of
        true -> ['xor', Vd, ['and', Vb, ['xor', Vc, Vd]]];
        false -> case (Rnd < 40) of
            true -> ['xor', Vb, ['xor', Vc, Vd]];
            false -> case (Rnd < 60) of
                true -> ['or', ['and', Vb, Vc], ['and', Vd, ['or', Vb, Vc]]];
                false -> ['xor', Vb, ['xor', Vc, Vd]]
            end
        end
    end,
    Kconst = case (Rnd < 20) of
        true -> 1518500249;
        false -> case (Rnd < 40) of
            true -> 1859775393;
            false -> case (Rnd < 60) of
                true -> -1894007588;
                false -> -899497514
            end
        end
    end,
    [
        ['set!', Ve, ['+', ['+', ['+', Ve, [rotr32, Va, 27]], ['+', Fexpr, Kconst]], w]],
        ['set!', Vb, [rotr32, Vb, 2]]
    ].

%% Emit cyclic 16-word message-schedule expansion and state update for SHA-1 round `rnd` in 16..79.
% local
xa_air_rt_w1d_sha1_sched_step(Rnd, Va, Vb, Vc, Vd, Ve) ->
    S = (Rnd band 15),
    I2 = ((S + 2) band 15),
    I8 = ((S + 8) band 15),
    I13 = ((S + 13) band 15),
    Wload = [
        'set!',
        w,
        [
            rotr32,
            [
                'xor',
                ['xor', [zext, i64, [load, i32, wp, (I13 * 4)]], [zext, i64, [load, i32, wp, (I8 * 4)]]],
                ['xor', [zext, i64, [load, i32, wp, (I2 * 4)]], [zext, i64, [load, i32, wp, (S * 4)]]]
            ],
            31
        ]
    ],
    Step = xa_air_rt_w1d_sha1_step(Rnd, Va, Vb, Vc, Vd, Ve),
    case (Rnd < 77) of
        true -> [Wload | al_cons([store, i32, wp, (S * 4), [trunc, i32, w]], Step)];
        false -> al_cons(Wload, Step)
    end.

%% Flatten all 80 unrolled SHA-1 rounds while rotating the five working variable names each step.
% local
xa_air_rt_w1d_sha1_rounds(Rnd, Stvars, Acc) ->
    case (Rnd >= 80) of
        true -> Acc;
        false ->
            Va = al_nth(0, Stvars),
            Vb = al_nth(1, Stvars),
            Vc = al_nth(2, Stvars),
            Vd = al_nth(3, Stvars),
            Ve = al_nth(4, Stvars),
            Nst = [Ve, Va, Vb, Vc, Vd],
            Stmts = case (Rnd < 16) of
                true -> Step = xa_air_rt_w1d_sha1_step(Rnd, Va, Vb, Vc, Vd, Ve),
                case ((Rnd band 1) =:= 0) of
                    true -> [['set!', qw, [bswap64, [load, i64, bp, (Rnd * 4)]]] | [['set!', w, [shr, qw, 32]] | al_cons([store, i32, wp, (Rnd * 4), [trunc, i32, w]], Step)]];
                    false -> [['set!', w, qw] | al_cons([store, i32, wp, (Rnd * 4), [trunc, i32, w]], Step)]
                end;
                false -> xa_air_rt_w1d_sha1_sched_step(Rnd, Va, Vb, Vc, Vd, Ve)
            end,
            xa_air_rt_w1d_sha1_rounds((Rnd + 1), Nst, xa_append_fast(Acc, Stmts))
    end.

%% Fully unrolled constant-time 80-round FIPS 180-4 SHA-1 multi-block compressor `rt_w1d_sha1_compress`.
% local
xa_air_rt_w1d_sha1_compress_routine() ->
    Rounds = xa_air_rt_w1d_sha1_rounds(0, [a, b, c, d, e], nil),
    [
        routine,
        "rt_w1d_sha1_compress",
        [[st, ptr], [blk, i64], [nblks, i64], [wp, ptr]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[bp, ptr, ['i64->ptr', blk]], ['rem', i64, nblks], [qw, i64, 0], [w, i64, 0]],
            [
                while,
                ['>', 'rem', 0],
                [
                    'let',
                    [
                        [a, i64, [zext, i64, [load, i32, st, 0]]],
                        [b, i64, [zext, i64, [load, i32, st, 4]]],
                        [c, i64, [zext, i64, [load, i32, st, 8]]],
                        [d, i64, [zext, i64, [load, i32, st, 12]]],
                        [e, i64, [zext, i64, [load, i32, st, 16]]]
                    ],
                    al_cons(progn, Rounds),
                    [store, i32, st, 0, [trunc, i32, ['+', [zext, i64, [load, i32, st, 0]], a]]],
                    [store, i32, st, 4, [trunc, i32, ['+', [zext, i64, [load, i32, st, 4]], b]]],
                    [store, i32, st, 8, [trunc, i32, ['+', [zext, i64, [load, i32, st, 8]], c]]],
                    [store, i32, st, 12, [trunc, i32, ['+', [zext, i64, [load, i32, st, 12]], d]]],
                    [store, i32, st, 16, [trunc, i32, ['+', [zext, i64, [load, i32, st, 16]], e]]],
                    ['set!', bp, ['ptr+', bp, 64]],
                    ['set!', 'rem', ['-', 'rem', 1]]
                ]
            ]
        ]
    ].

%% SHA-1 block-zero helper, HW leaf stub, raw driver and `bytes-sha1` builtin entrypoint.
% local
xa_air_rt_w1d_sha1_hash_routines() ->
    [
        [
            routine,
            "rt_sha1_blocks_shani",
            [[st, ptr], [blk, i64], [nblks, i64]],
            '->',
            nil,
            [attrs, noguard, noinline, 'hw-sha1'],
            [ret]
        ],
        [
            routine,
            "rt_w1d_sha1_zero64",
            [[p, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [store, i64, p, 0, 0],
            [store, i64, p, 8, 0],
            [store, i64, p, 16, 0],
            [store, i64, p, 24, 0],
            [store, i64, p, 32, 0],
            [store, i64, p, 40, 0],
            [store, i64, p, 48, 0],
            [store, i64, p, 56, 0]
        ],
        [
            routine,
            "rt_w1d_sha1_raw",
            [[mp, i64], [mlen, i64], [op, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [iv, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha1_iv"]]]],
                    [shani, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0]],
                    [scr, ptr, [alloca, 224]],
                    [st, ptr, scr],
                    [wp, ptr, ['ptr+', scr, 24]],
                    [blk, ptr, ['ptr+', scr, 88]],
                    [nfull, i64, [shr, mlen, 6]],
                    ['rem', i64, ['and', mlen, 63]]
                ],
                [store, i64, st, 0, [load, i64, iv, 0]],
                [store, i64, st, 8, [load, i64, iv, 8]],
                [store, i32, st, 16, [load, i32, iv, 16]],
                [
                    'if',
                    ['>', nfull, 0],
                    [
                        'if',
                        ['==', shani, 1],
                        ['call-void', "rt_sha1_blocks_shani", st, mp, nfull],
                        ['call-void', "rt_w1d_sha1_compress", st, mp, nfull, wp]
                    ]
                ],
                ['call-void', "rt_w1d_sha1_zero64", blk],
                ['if', ['>=', 'rem', 56], ['call-void', "rt_w1d_sha1_zero64", ['ptr+', blk, 64]]],
                ['if', ['>', 'rem', 0], [memcpy, blk, ['i64->ptr', ['+', mp, [shl, nfull, 6]]], 'rem']],
                [store, i8, blk, 'rem', [trunc, i8, 128]],
                [
                    'let',
                    [[nb, i64, ['if', ['>=', 'rem', 56], 2, 1]]],
                    [store, i64, blk, ['-', [shl, nb, 6], 8], [bswap64, [shl, mlen, 3]]],
                    [
                        'if',
                        ['==', shani, 1],
                        ['call-void', "rt_sha1_blocks_shani", st, ['ptr->i64', blk], nb],
                        ['call-void', "rt_w1d_sha1_compress", st, ['ptr->i64', blk], nb, wp]
                    ]
                ],
                [
                    'let',
                    [[o, ptr, ['i64->ptr', op]]],
                    [store, i32, o, 0, [bswap32, [load, i32, st, 0]]],
                    [store, i32, o, 4, [bswap32, [load, i32, st, 4]]],
                    [store, i32, o, 8, [bswap32, [load, i32, st, 8]]],
                    [store, i32, o, 12, [bswap32, [load, i32, st, 12]]],
                    [store, i32, o, 16, [bswap32, [load, i32, st, 16]]]
                ],
                [
                    'if',
                    ['==', shani, 1],
                    [
                        progn,
                        [store, i64, st, 0, 0],
                        [store, i64, st, 8, 0],
                        [store, i64, st, 16, 0],
                        ['call-void', "rt_w1d_sha1_zero64", blk],
                        ['if', ['>=', 'rem', 56], ['call-void', "rt_w1d_sha1_zero64", ['ptr+', blk, 64]]]
                    ],
                    ['call-void', "rt_w1d_aead_zero_buf", scr, 224]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_sha1",
            [[data, val]],
            '->',
            [val],
            [
                'let',
                [[wd, i64, ['val->i64', data]]],
                ['if', ['!=', ['and', wd, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, [load, i64, ['i64->ptr', ['-', wd, 2]], 8], 6]]]
                ],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_str_alloc", 20]],
                        [od, i64, ['-', ['val->i64', data], 2]],
                        [oo, i64, ['-', ['val->i64', out], 2]]
                    ],
                    ['call-void', "rt_w1d_sha1_raw", ['+', od, 16], [load, i64, ['i64->ptr', od], 8], ['+', oo, 16]],
                    [ret, out]
                ]
            ]
        ]
    ].

%% RFC 2104 HMAC-SHA1 raw driver and `bytes-hmac-sha1` builtin entrypoint.
% local
xa_air_rt_w1d_hmac_sha1_routines() ->
    [
        [
            routine,
            "rt_w1d_hmac_sha1_raw",
            [[kp, i64], [klen, i64], [mp, i64], [mlen, i64], [op, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [iv, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha1_iv"]]]],
                    [hcp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_hmac_consts"]]]],
                    [shani, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0]],
                    [ip_c, i64, [load, i64, hcp, 0]],
                    [op_c, i64, [load, i64, hcp, 16]],
                    [scr, ptr, [alloca, 408]],
                    [st, ptr, scr],
                    [wp, ptr, ['ptr+', scr, 24]],
                    [ipad, ptr, ['ptr+', scr, 88]],
                    [blk, ptr, ['ptr+', scr, 152]],
                    [opad, ptr, ['ptr+', scr, 280]],
                    [oblk, ptr, ['ptr+', scr, 344]],
                    [nfull, i64, [shr, mlen, 6]],
                    ['rem', i64, ['and', mlen, 63]],
                    [j, i64, 0]
                ],
                ['call-void', "rt_w1d_sha1_zero64", ipad],
                [
                    'if',
                    ['>', klen, 64],
                    ['call-void', "rt_w1d_sha1_raw", kp, klen, ['ptr->i64', ipad]],
                    ['if', ['>', klen, 0], [memcpy, ipad, ['i64->ptr', kp], klen]]
                ],
                [
                    while,
                    ['<', j, 64],
                    [
                        'let',
                        [[kw, i64, [load, i64, ipad, j]]],
                        [store, i64, opad, j, ['xor', kw, op_c]],
                        [store, i64, ipad, j, ['xor', kw, ip_c]]
                    ],
                    ['set!', j, ['+', j, 8]]
                ],
                [store, i64, st, 0, [load, i64, iv, 0]],
                [store, i64, st, 8, [load, i64, iv, 8]],
                [store, i32, st, 16, [load, i32, iv, 16]],
                ['call-void', "rt_w1d_sha1_zero64", blk],
                ['if', ['>=', 'rem', 56], ['call-void', "rt_w1d_sha1_zero64", ['ptr+', blk, 64]]],
                ['if', ['>', 'rem', 0], [memcpy, blk, ['i64->ptr', ['+', mp, [shl, nfull, 6]]], 'rem']],
                [store, i8, blk, 'rem', [trunc, i8, 128]],
                [
                    'let',
                    [[nb, i64, ['if', ['>=', 'rem', 56], 2, 1]]],
                    [store, i64, blk, ['-', [shl, nb, 6], 8], [bswap64, [shl, ['+', mlen, 64], 3]]],
                    [
                        'if',
                        ['==', shani, 1],
                        [
                            'if',
                            ['==', nfull, 0],
                            ['call-void', "rt_sha1_blocks_shani", st, ['ptr->i64', ipad], ['+', nb, 1]],
                            [
                                progn,
                                ['call-void', "rt_sha1_blocks_shani", st, ['ptr->i64', ipad], 1],
                                ['call-void', "rt_sha1_blocks_shani", st, mp, nfull],
                                ['call-void', "rt_sha1_blocks_shani", st, ['ptr->i64', blk], nb]
                            ]
                        ],
                        [
                            progn,
                            ['call-void', "rt_w1d_sha1_compress", st, ['ptr->i64', ipad], 1, wp],
                            ['if', ['>', nfull, 0], ['call-void', "rt_w1d_sha1_compress", st, mp, nfull, wp]],
                            ['call-void', "rt_w1d_sha1_compress", st, ['ptr->i64', blk], nb, wp]
                        ]
                    ]
                ],
                ['call-void', "rt_w1d_sha1_zero64", oblk],
                [store, i32, oblk, 0, [bswap32, [load, i32, st, 0]]],
                [store, i32, oblk, 4, [bswap32, [load, i32, st, 4]]],
                [store, i32, oblk, 8, [bswap32, [load, i32, st, 8]]],
                [store, i32, oblk, 12, [bswap32, [load, i32, st, 12]]],
                [store, i32, oblk, 16, [bswap32, [load, i32, st, 16]]],
                [store, i8, oblk, 20, [trunc, i8, 128]],
                [store, i64, oblk, 56, [bswap64, 672]],
                [store, i64, st, 0, [load, i64, iv, 0]],
                [store, i64, st, 8, [load, i64, iv, 8]],
                [store, i32, st, 16, [load, i32, iv, 16]],
                [
                    'if',
                    ['==', shani, 1],
                    ['call-void', "rt_sha1_blocks_shani", st, ['ptr->i64', opad], 2],
                    ['call-void', "rt_w1d_sha1_compress", st, ['ptr->i64', opad], 2, wp]
                ],
                [
                    'let',
                    [[o, ptr, ['i64->ptr', op]]],
                    [store, i32, o, 0, [bswap32, [load, i32, st, 0]]],
                    [store, i32, o, 4, [bswap32, [load, i32, st, 4]]],
                    [store, i32, o, 8, [bswap32, [load, i32, st, 8]]],
                    [store, i32, o, 12, [bswap32, [load, i32, st, 12]]],
                    [store, i32, o, 16, [bswap32, [load, i32, st, 16]]]
                ],
                [
                    'if',
                    ['==', shani, 1],
                    [
                        progn,
                        [store, i64, st, 0, 0],
                        [store, i64, st, 8, 0],
                        [store, i64, st, 16, 0],
                        ['call-void', "rt_w1d_sha1_zero64", ipad],
                        ['call-void', "rt_w1d_sha1_zero64", blk],
                        ['if', ['>=', 'rem', 56], ['call-void', "rt_w1d_sha1_zero64", ['ptr+', blk, 64]]],
                        ['call-void', "rt_w1d_sha1_zero64", opad],
                        ['call-void', "rt_w1d_sha1_zero64", oblk]
                    ],
                    ['call-void', "rt_w1d_aead_zero_buf", scr, 408]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_hmac_sha1",
            [[key, val], [msg, val]],
            '->',
            [val],
            [
                'let',
                [[wk, i64, ['val->i64', key]], [wm, i64, ['val->i64', msg]]],
                [
                    'if',
                    ['or', ['!=', ['and', wk, 7], 2], ['!=', ['and', wm, 7], 2]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [
                        'let*',
                        [
                            [klen0, i64, [load, i64, ['i64->ptr', ['-', wk, 2]], 8]],
                            [mlen0, i64, [load, i64, ['i64->ptr', ['-', wm, 2]], 8]],
                            [kcost, i64, [select, ['>', klen0, 64], klen0, 0]]
                        ],
                        ['call-void', "rt_w1d_sb_charge", ['+', 2, [shr, ['+', kcost, mlen0], 6]]]
                    ]
                ],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_str_alloc", 20]],
                        [ok, i64, ['-', ['val->i64', key], 2]],
                        [om, i64, ['-', ['val->i64', msg], 2]],
                        [oo, i64, ['-', ['val->i64', out], 2]]
                    ],
                    [
                        'call-void',
                        "rt_w1d_hmac_sha1_raw",
                        ['+', ok, 16],
                        [load, i64, ['i64->ptr', ok], 8],
                        ['+', om, 16],
                        [load, i64, ['i64->ptr', om], 8],
                        ['+', oo, 16]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Portable constant-time AES-128/256 inverse block cipher, AES-128 CBC-MAC, and AES-128 CTR32BE routines.
% local
xa_air_rt_w1d_aes_blk_sw() ->
    [
        [
            routine,
            "rt_w1d_aes_inv_aff",
            [[x, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [r1, i64, [call, "rt_w1d_aes_byte_rot", x, 1, -72340172838076674]],
                    [r3, i64, [call, "rt_w1d_aes_byte_rot", x, 3, -506381209866536712]],
                    [r6, i64, [call, "rt_w1d_aes_byte_rot", x, 6, -4557430888798830400]]
                ],
                [ret, ['xor', ['xor', r1, r3], ['xor', r6, 361700864190383365]]]
            ]
        ],
        [
            routine,
            "rt_w1d_aes_inv_sub_bytes",
            [[x, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[a, i64, [call, "rt_w1d_aes_inv_aff", x]], [s, i64, [call, "rt_w1d_aes_sub_bytes", a]]],
                [ret, [call, "rt_w1d_aes_inv_aff", s]]
            ]
        ],
        [
            routine,
            "rt_w1d_aes_dec_sw",
            [[rk, ptr], [nr, i64], [inp, i64], [outp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [st, ptr, [alloca, 32]],
                    [ip, ptr, ['i64->ptr', inp]],
                    [op, ptr, ['i64->ptr', outp]],
                    [top, i64, ['*', nr, 16]]
                ],
                [store, i64, st, 0, ['xor', [load, i64, ip, 0], [load, i64, rk, top]]],
                [store, i64, st, 8, ['xor', [load, i64, ip, 8], [load, i64, rk, ['+', top, 8]]]],
                [
                    'let',
                    [[r, i64, ['-', nr, 1]]],
                    [
                        while,
                        ['>=', r, 0],
                        [
                            'let',
                            [[ro, i64, ['*', r, 16]]],
                            [store, i8, st, 16, [load, i8, st, 0]],
                            [store, i8, st, 17, [load, i8, st, 13]],
                            [store, i8, st, 18, [load, i8, st, 10]],
                            [store, i8, st, 19, [load, i8, st, 7]],
                            [store, i8, st, 20, [load, i8, st, 4]],
                            [store, i8, st, 21, [load, i8, st, 1]],
                            [store, i8, st, 22, [load, i8, st, 14]],
                            [store, i8, st, 23, [load, i8, st, 11]],
                            [store, i8, st, 24, [load, i8, st, 8]],
                            [store, i8, st, 25, [load, i8, st, 5]],
                            [store, i8, st, 26, [load, i8, st, 2]],
                            [store, i8, st, 27, [load, i8, st, 15]],
                            [store, i8, st, 28, [load, i8, st, 12]],
                            [store, i8, st, 29, [load, i8, st, 9]],
                            [store, i8, st, 30, [load, i8, st, 6]],
                            [store, i8, st, 31, [load, i8, st, 3]],
                            [
                                store,
                                i64,
                                st,
                                16,
                                ['xor', [call, "rt_w1d_aes_inv_sub_bytes", [load, i64, st, 16]], [load, i64, rk, ro]]
                            ],
                            [
                                store,
                                i64,
                                st,
                                24,
                                ['xor', [call, "rt_w1d_aes_inv_sub_bytes", [load, i64, st, 24]], [load, i64, rk, ['+', ro, 8]]]
                            ],
                            [
                                'if',
                                ['>', r, 0],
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
                                                [u, i64, [call, "rt_w1d_aes_xtime", [call, "rt_w1d_aes_xtime", ['xor', a0, a2]]]],
                                                [v, i64, [call, "rt_w1d_aes_xtime", [call, "rt_w1d_aes_xtime", ['xor', a1, a3]]]],
                                                [b0, i64, ['xor', a0, u]],
                                                [b1, i64, ['xor', a1, v]],
                                                [b2, i64, ['xor', a2, u]],
                                                [b3, i64, ['xor', a3, v]],
                                                [t0, i64, ['xor', ['xor', b0, b1], ['xor', b2, b3]]],
                                                [x0, i64, [call, "rt_w1d_aes_xtime", ['xor', b0, b1]]],
                                                [x1, i64, [call, "rt_w1d_aes_xtime", ['xor', b1, b2]]],
                                                [x2, i64, [call, "rt_w1d_aes_xtime", ['xor', b2, b3]]],
                                                [x3, i64, [call, "rt_w1d_aes_xtime", ['xor', b3, b0]]]
                                            ],
                                            [store, i8, st, c, [trunc, i8, ['xor', b0, ['xor', t0, x0]]]],
                                            [store, i8, st, ['+', c, 1], [trunc, i8, ['xor', b1, ['xor', t0, x1]]]],
                                            [store, i8, st, ['+', c, 2], [trunc, i8, ['xor', b2, ['xor', t0, x2]]]],
                                            [store, i8, st, ['+', c, 3], [trunc, i8, ['xor', b3, ['xor', t0, x3]]]]
                                        ],
                                        ['set!', c, ['+', c, 4]]
                                    ]
                                ],
                                [progn, [store, i64, op, 0, [load, i64, st, 16]], [store, i64, op, 8, [load, i64, st, 24]]]
                            ]
                        ],
                        ['set!', r, ['-', r, 1]]
                    ]
                ],
                ['call-void', "rt_w1d_aead_zero_buf", st, 32]
            ]
        ],
        [
            routine,
            "rt_w1d_aes_ecb_op",
            [[key, val], [blk, val], [klen, i64], [isdec, i64]],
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
                    ['!=', [load, i64, ['i64->ptr', ['-', wk, 2]], 8], klen],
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
                        [nr, i64, ['if', ['==', klen, 32], 14, 10]],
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
                            [store, i64, ctx, 24, nr],
                            [store, i64, ctx, 32, isdec],
                            [call, "rt_aead_aes_ecb_hw", ['ptr->i64', ctx]]
                        ],
                        [
                            'let',
                            [[rk, ptr, [alloca, 240]]],
                            [
                                'if',
                                ['==', nr, 14],
                                ['call-void', "rt_w1d_aes256_expand_sw", kp, rk],
                                ['call-void', "rt_w1d_aes128_expand_sw", kp, rk]
                            ],
                            [
                                'if',
                                ['!=', isdec, 0],
                                ['call-void', "rt_w1d_aes_dec_sw", rk, nr, bp, op],
                                ['call-void', "rt_w1d_aes_enc_sw", rk, nr, bp, op]
                            ],
                            ['call-void', "rt_w1d_aead_zero_buf", rk, 240]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_aes256_ecb_block",
            [[key, val], [blk, val]],
            '->',
            [val],
            [tailcall, "rt_w1d_aes_ecb_op", key, blk, 32, 0]
        ],
        [
            routine,
            "rt_b_bytes_aes128_ecb_decrypt_block",
            [[key, val], [blk, val]],
            '->',
            [val],
            [tailcall, "rt_w1d_aes_ecb_op", key, blk, 16, 1]
        ],
        [
            routine,
            "rt_b_bytes_aes256_ecb_decrypt_block",
            [[key, val], [blk, val]],
            '->',
            [val],
            [tailcall, "rt_w1d_aes_ecb_op", key, blk, 32, 1]
        ]
    ].

%% AES-128 CBC-MAC and AES-128 CTR32BE runtime builtins (`bytes-aes128-cbc-mac`, `bytes-aes128-ctr32be`).
% local
xa_air_rt_w1d_aes_mode_builtins() ->
    [
        [
            routine,
            "rt_b_bytes_aes128_cbc_mac",
            [[key, val], [iv, val], [blks, val]],
            '->',
            [val],
            [
                'let',
                [[wk, i64, ['val->i64', key]], [wi, i64, ['val->i64', iv]], [wb, i64, ['val->i64', blks]]],
                [
                    'if',
                    ['or', ['!=', ['and', wk, 7], 2], ['or', ['!=', ['and', wi, 7], 2], ['!=', ['and', wb, 7], 2]]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', wk, 2]], 8], 16],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_key"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [
                        [ilen, i64, [load, i64, ['i64->ptr', ['-', wi, 2]], 8]],
                        [blen, i64, [load, i64, ['i64->ptr', ['-', wb, 2]], 8]]
                    ],
                    [
                        'if',
                        ['or', ['!=', ilen, 16], ['!=', ['and', blen, 15], 0]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_blk"]], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[nblks, i64, [shr, blen, 4]]],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, nblks]]],
                        [
                            'let*',
                            [
                                [out, val, [call, "rt_str_alloc", 16]],
                                [kp, i64, ['+', ['-', ['val->i64', key], 2], 16]],
                                [ivp, i64, ['+', ['-', ['val->i64', iv], 2], 16]],
                                [bp, i64, ['+', ['-', ['val->i64', blks], 2], 16]],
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
                                    [store, i64, ctx, 8, ivp],
                                    [store, i64, ctx, 16, bp],
                                    [store, i64, ctx, 24, nblks],
                                    [store, i64, ctx, 32, op],
                                    [call, "rt_aead_aes128_cbcmac_hw", ['ptr->i64', ctx]]
                                ],
                                [
                                    'let',
                                    [[optr, ptr, ['i64->ptr', op]]],
                                    [memcpy, optr, ['i64->ptr', ivp], 16],
                                    [
                                        'if',
                                        ['>', nblks, 0],
                                        [
                                            'let',
                                            [[rk, ptr, [alloca, 176]], [tmp, ptr, [alloca, 16]], [pos, i64, 0]],
                                            ['call-void', "rt_w1d_aes128_expand_sw", kp, rk],
                                            [
                                                while,
                                                ['<', pos, blen],
                                                [
                                                    'let',
                                                    [[cur, ptr, ['i64->ptr', ['+', bp, pos]]]],
                                                    [store, i64, tmp, 0, ['xor', [load, i64, optr, 0], [load, i64, cur, 0]]],
                                                    [store, i64, tmp, 8, ['xor', [load, i64, optr, 8], [load, i64, cur, 8]]],
                                                    ['call-void', "rt_w1d_aes_enc_sw", rk, 10, ['ptr->i64', tmp], op]
                                                ],
                                                ['set!', pos, ['+', pos, 16]]
                                            ],
                                            ['call-void', "rt_w1d_aead_zero_buf", tmp, 16],
                                            ['call-void', "rt_w1d_aead_zero_buf", rk, 176]
                                        ]
                                    ]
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
            "rt_b_bytes_aes128_ctr32be",
            [[key, val], [iv, val], [data, val]],
            '->',
            [val],
            [
                'let',
                [[wk, i64, ['val->i64', key]], [wi, i64, ['val->i64', iv]], [wd, i64, ['val->i64', data]]],
                [
                    'if',
                    ['or', ['!=', ['and', wk, 7], 2], ['or', ['!=', ['and', wi, 7], 2], ['!=', ['and', wd, 7], 2]]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', wk, 2]], 8], 16],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_key"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['-', wi, 2]], 8], 16],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_bad_blk"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[dlen, i64, [load, i64, ['i64->ptr', ['-', wd, 2]], 8]]],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, dlen, 4]]]],
                    ['if', ['==', dlen, 0], [ret, [call, "rt_str_alloc", 0]]],
                    [
                        'let*',
                        [
                            [out, val, [call, "rt_str_alloc", dlen]],
                            [kp, i64, ['+', ['-', ['val->i64', key], 2], 16]],
                            [ivp, i64, ['+', ['-', ['val->i64', iv], 2], 16]],
                            [dp, i64, ['+', ['-', ['val->i64', data], 2], 16]],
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
                                [store, i64, ctx, 8, ivp],
                                [store, i64, ctx, 16, dp],
                                [store, i64, ctx, 24, dlen],
                                [store, i64, ctx, 32, op],
                                [call, "rt_aead_aes128_ctr_hw", ['ptr->i64', ctx]]
                            ],
                            [
                                'let',
                                [[rk, ptr, [alloca, 176]], [ctr, ptr, [alloca, 16]], [ks, ptr, [alloca, 16]], [pos, i64, 0]],
                                ['call-void', "rt_w1d_aes128_expand_sw", kp, rk],
                                [memcpy, ctr, ['i64->ptr', ivp], 16],
                                [
                                    while,
                                    ['<', pos, dlen],
                                    ['call-void', "rt_w1d_aes_enc_sw", rk, 10, ['ptr->i64', ctr], ['ptr->i64', ks]],
                                    [
                                        'let',
                                        [['rem', i64, ['-', dlen, pos]], [j, i64, 0]],
                                        [
                                            'if',
                                            ['>=', 'rem', 16],
                                            [
                                                'let',
                                                [[sp, ptr, ['i64->ptr', ['+', dp, pos]]], [tp, ptr, ['i64->ptr', ['+', op, pos]]]],
                                                [store, i64, tp, 0, ['xor', [load, i64, sp, 0], [load, i64, ks, 0]]],
                                                [store, i64, tp, 8, ['xor', [load, i64, sp, 8], [load, i64, ks, 8]]],
                                                ['set!', pos, ['+', pos, 16]]
                                            ],
                                            [
                                                progn,
                                                [
                                                    while,
                                                    ['<', j, 'rem'],
                                                    [
                                                        store,
                                                        i8,
                                                        ['i64->ptr', ['+', op, ['+', pos, j]]],
                                                        0,
                                                        [
                                                            trunc,
                                                            i8,
                                                            [
                                                                'xor',
                                                                [zext, i64, [load, i8, ['i64->ptr', ['+', dp, ['+', pos, j]]], 0]],
                                                                [zext, i64, [load, i8, ks, j]]
                                                            ]
                                                        ]
                                                    ],
                                                    ['set!', j, ['+', j, 1]]
                                                ],
                                                ['set!', pos, dlen]
                                            ]
                                        ]
                                    ],
                                    [
                                        store,
                                        i32,
                                        ctr,
                                        12,
                                        [bswap32, [trunc, i32, ['+', [zext, i64, [bswap32, [load, i32, ctr, 12]]], 1]]]
                                    ]
                                ],
                                ['call-void', "rt_w1d_aead_zero_buf", ctr, 16],
                                ['call-void', "rt_w1d_aead_zero_buf", ks, 16],
                                ['call-void', "rt_w1d_aead_zero_buf", rk, 176]
                            ]
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Variable-base 4-bit odd-signed-window P-256 scalar multiplication helper for `i64-vec-ecc` op 16 (e=1).
% local
xa_air_rt_w1d_ecc_vmul_routine() ->
    [
        [
            routine,
            "rt_w1d_ecc_p256_vmul",
            [[sb, i64], [kp, i64], [hw, i64]],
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
                    [qt, ptr, [alloca, 512]],
                    [qti, i64, ['ptr->i64', qt]],
                    [u, ptr, [alloca, 32]],
                    [z0, ptr, [alloca, 32]],
                    [ny, ptr, [alloca, 32]],
                    [z0i, i64, ['ptr->i64', z0]],
                    [nyi, i64, ['ptr->i64', ny]],
                    [m, i64, 0]
                ],
                [
                    while,
                    ['<', m, 8],
                    [memcpy, ['ptr+', qt, [shl, m, 6]], ['i64->ptr', ['+', ['+', sb, 800], ['*', m, 96]]], 64],
                    ['set!', m, ['+', m, 1]]
                ],
                [store, i64, u, 0, ['or', [shr, w0, 1], [shl, w1, 63]]],
                [store, i64, u, 8, ['or', [shr, w1, 1], [shl, w2, 63]]],
                [store, i64, u, 16, ['or', [shr, w2, 1], [shl, w3, 63]]],
                [store, i64, u, 24, [shr, w3, 1]],
                [memset, z0, 0, 32],
                [
                    'let',
                    [[idx63, i64, ['and', [shr, [load, i64, u, 24], 60], 7]]],
                    [
                        'if',
                        ['!=', hw, 0],
                        ['call-void', "rt_ecc_lookup_hw", sb, qti, 2, 8, idx63],
                        ['call-void', "rt_w1d_ecc_lookup", sb, qti, 8, 8, idx63]
                    ],
                    [memcpy, ['i64->ptr', ['+', sb, 64]], ['i64->ptr', ['+', sb, 672]], 32]
                ],
                [
                    'let',
                    [[j, i64, 62]],
                    [
                        while,
                        ['>=', j, 1],
                        [
                            'let*',
                            [
                                [wj, i64, [load, i64, u, [shl, [shr, j, 4], 3]]],
                                [vj, i64, ['and', [shr, wj, [shl, ['and', j, 15], 2]], 15]],
                                [neg, i64, ['xor', [shr, vj, 3], 1]],
                                [idx, i64, ['and', ['xor', vj, ['-', 0, neg]], 7]]
                            ],
                            [
                                'if',
                                ['!=', hw, 0],
                                [
                                    progn,
                                    ['call-void', "rt_p256_dbl_hw", sb, 4],
                                    ['call-void', "rt_ecc_lookup_hw", ['+', sb, 96], qti, 2, 8, idx],
                                    ['call-void', "rt_p256_madd_hw", sb, ['+', sb, 96], neg, ['+', sb, 320]]
                                ],
                                [
                                    progn,
                                    ['call-void', "rt_w1d_ecc_p256_dbl_sw", sb, 4],
                                    ['call-void', "rt_w1d_ecc_lookup", ['+', sb, 96], qti, 8, 8, idx],
                                    ['call-void', "rt_w1d_ecc_p256_madd_sw", sb, ['+', sb, 96], neg, ['+', sb, 320]]
                                ]
                            ]
                        ],
                        ['set!', j, ['-', j, 1]]
                    ]
                ],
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
                        [
                            progn,
                            ['call-void', "rt_p256_dbl_hw", sb, 4],
                            ['call-void', "rt_ecc_lookup_hw", ['+', sb, 192], qti, 2, 8, idx0],
                            ['call-void', "rt_p256_sub_hw", nyi, z0i, ['+', sb, 224]]
                        ],
                        [
                            progn,
                            ['call-void', "rt_w1d_ecc_p256_dbl_sw", sb, 4],
                            ['call-void', "rt_w1d_ecc_lookup", ['+', sb, 192], qti, 8, 8, idx0],
                            ['call-void', "rt_w1d_ecc_sub", nyi, z0i, ['+', sb, 224], 1]
                        ]
                    ],
                    ['call-void', "rt_w1d_ecc_cmov", ['+', sb, 224], nyi, 4, ['-', 0, neg0]],
                    [memcpy, ['i64->ptr', ['+', sb, 256]], ['i64->ptr', ['+', sb, 672]], 32]
                ],
                ['call-void', "rt_w1d_aead_zero_buf", qt, 512],
                ['call-void', "rt_w1d_aead_zero_buf", u, 32],
                ['call-void', "rt_w1d_aead_zero_buf", ny, 32]
            ]
        ]
    ].

%% Target stubs for the AES ECB/CBC-MAC/CTR leaves (`a64-p` selects `a64-aead-hw` replacement on Linux AArch64).
xa_air_rt_w1d_aes_blk_stubs(A64P) ->
    case al_truthy(A64P) of
        true ->
            [
                [
                    routine,
                    "rt_aead_aes_ecb_hw",
                    [[ctx, i64]],
                    '->',
                    [i64],
                    [attrs, noguard, noinline, 'a64-aead-hw'],
                    [ret, 0]
                ],
                [
                    routine,
                    "rt_aead_aes128_cbcmac_hw",
                    [[ctx, i64]],
                    '->',
                    [i64],
                    [attrs, noguard, noinline, 'a64-aead-hw'],
                    [ret, 0]
                ],
                [
                    routine,
                    "rt_aead_aes128_ctr_hw",
                    [[ctx, i64]],
                    '->',
                    [i64],
                    [attrs, noguard, noinline, 'a64-aead-hw'],
                    [ret, 0]
                ]
            ];
        false ->
            [
                [routine, "rt_aead_aes_ecb_hw", [[ctx, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
                [routine, "rt_aead_aes128_cbcmac_hw", [[ctx, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
                [routine, "rt_aead_aes128_ctr_hw", [[ctx, i64]], '->', [i64], [attrs, noguard], [ret, 0]]
            ]
    end.

%% Complete SHA-1, HMAC-SHA1, and AES block-mode routine list merged into `xa-air-rt-w1d-routines`.
xa_air_rt_w1d_sha1_routines() ->
    al_cons(xa_air_rt_w1d_sha1_compress_routine(), xa_append_fast(
    xa_air_rt_w1d_sha1_hash_routines(),
    xa_append_fast(
        xa_air_rt_w1d_hmac_sha1_routines(),
        xa_append_fast(
            xa_air_rt_w1d_aes_blk_sw(),
            xa_append_fast(xa_air_rt_w1d_aes_mode_builtins(), xa_air_rt_w1d_ecc_vmul_routine())
        )
    )
)).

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

