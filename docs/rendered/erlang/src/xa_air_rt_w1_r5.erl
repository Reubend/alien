% [Alien pure view (erlang) | 60 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1r5_qrecip_bytes/0, xa_air_rt_w1r5_routines/0]).

%% Map natural 8x8 index (0..63) to JPEG zigzag index (0..63) for the read-only FDCT table.
% local
xa_air_rt_w1r5_n2z_one(Nat) ->
    R = (Nat bsr 3),
    C = (Nat band 7),
    S = al_wrap((R + C)),
    case (S =< 7) of
        true ->
            Tri = (al_wrap((S * al_wrap((S + 1)))) bsr 1),
            case ((S band 1) =:= 0) of
                true -> al_wrap((Tri + C));
                false -> al_wrap((Tri + R))
            end;
        false ->
            S2 = al_wrap((14 - S)),
            Tri_1 = al_wrap((64 - (al_wrap((al_wrap((S2 + 1)) * al_wrap((S2 + 2)))) bsr 1))),
            case ((S band 1) =:= 0) of
                true -> al_wrap((Tri_1 + al_wrap((C - al_wrap((S - 7))))));
                false -> al_wrap((Tri_1 + al_wrap((R - al_wrap((S - 7))))))
            end
    end.

%% Append 64-byte nat->zz table onto reversed accumulator acc (occupies bytes 1024..1087 of rt_d_w1r5_qrecip).
% local
xa_air_rt_w1r5_n2z_loop(I, Acc) ->
    case (I >= 64) of
        true -> lists:reverse(Acc);
        false -> xa_air_rt_w1r5_n2z_loop(al_wrap((I + 1)), al_cons(xa_air_rt_w1r5_n2z_one(I), Acc))
    end.

%% Build 256-entry LE u32 table of exact 24-bit reciprocals ((1 << 24) + q - 1) / q for q=1..255 (entry 0 = 0),
%% followed by 64-byte nat->zz lookup table at byte offset 1024.
% local
xa_air_rt_w1r5_qrecip_loop(Q, Acc) ->
    case (Q >= 256) of
        true -> xa_air_rt_w1r5_n2z_loop(0, Acc);
        false ->
            R = case (Q =:= 0) of
                true -> 0;
                false -> al_div(al_wrap((16777215 + Q)), Q)
            end,
            xa_air_rt_w1r5_qrecip_loop(al_wrap((Q + 1)), xa_macho_push_u32(R, Acc))
    end.

%% Returns the 1088-byte read-only FDCT table (1024B 24-bit reciprocals + 64B nat->zz at offset 1024).
xa_air_rt_w1r5_qrecip_bytes() ->
    xa_air_rt_w1r5_qrecip_loop(0, nil).

%% Clone an i64-vec (charging sandbox copy fuel when sb == 2) keeping dst GC-rooted across rt_alloc.
% local
xa_air_rt_w1r5_clone_i64v_routine() ->
    [
        routine,
        "rt_w1f_clone_i64v",
        [[dst, val], [dlen, i64], [sb, i64]],
        '->',
        [val],
        [
            'let',
            [[total, i64, ['and', ['+', [shl, dlen, 3], 23], -8]]],
            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", [shr, total, 6]]],
            [
                'let*',
                [[obj, i64, [call, "rt_alloc", total]], [dsrc, i64, ['-', ['val->i64', dst], 5]]],
                [memcpy, ['i64->ptr', ['+', obj, 8]], ['i64->ptr', ['+', dsrc, 8]], ['-', total, 8]],
                [store, i64, ['i64->ptr', obj], 0, ['or', [shl, total, 8], 136]],
                [ret, ['i64->val', ['or', obj, 5]]]
            ]
        ]
    ].

%% Hardware leaf stubs for all 5 R5 codec builtins (return 0 when not overridden by target SIMD leaf).
% local
xa_air_rt_w1r5_hw_stubs() ->
    [
        [
            routine,
            "rt_r5_png_unfilter_hw",
            [[fbm, i64], [dp, i64], [rp, i64], [pp, i64], [rb, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r5_media_ext_hw",
            [[fbm, i64], [dp, i64], [rp, i64], [pp, i64], [rb, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r5_inflate_hw",
            [[fbm, i64], [dp, i64], [rp, i64], [pp, i64], [rb, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r5_color_hw",
            [[fbm, i64], [dp, i64], [rp, i64], [pp, i64], [rb, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r5_jdec_hw",
            [[fbm, i64], [dp, i64], [rp, i64], [pp, i64], [rb, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r5_jenc_hw",
            [[fbm, i64], [dp, i64], [rp, i64], [pp, i64], [rb, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r5_vp8l_xform_hw",
            [[opm, i64], [dp, i64], [pp, i64], [px, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r5_idct8x8_hw",
            [[dp, i64], [stride4, i64], [cp, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r5_fdct8x8_hw",
            [[wsp, i64], [coff, i64], [sp, i64], [stride, i64], [qp, i64], [rtab, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r5_vp8_lpf_hw",
            [[mcm, i64], [dp, i64], [stride, i64], [blh, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
            [ret, 0]
        ]
    ].

%% Portable exact scalar PNG row unfilter starting at byte index `start` (filter 0/1/5/6 never touch pp).
% local
xa_air_rt_w1r5_png_sw_routine() ->
    [
        routine,
        "rt_w1r5_png_unfilter_sw",
        [[flt, i64], [bpp, i64], [dp, i64], [rp, i64], [pp, i64], [rb, i64], [start, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[i, i64, start]],
            [
                while,
                ['<', i, rb],
                [
                    'let*',
                    [[x, i64, [zext, i64, [load, i8, ['i64->ptr', rp], i]]], [r, i64, x]],
                    [
                        'if',
                        ['or', ['==', flt, 1], ['==', flt, 6]],
                        [
                            'if',
                            ['>=', i, bpp],
                            ['set!', r, ['+', x, [zext, i64, [load, i8, ['i64->ptr', dp], ['-', i, bpp]]]]]
                        ],
                        [
                            'if',
                            ['==', flt, 2],
                            ['set!', r, ['+', x, [zext, i64, [load, i8, ['i64->ptr', pp], i]]]],
                            [
                                'if',
                                ['==', flt, 3],
                                [
                                    'let',
                                    [
                                        [lf, i64, ['if', ['>=', i, bpp], [zext, i64, [load, i8, ['i64->ptr', dp], ['-', i, bpp]]], 0]],
                                        [up, i64, [zext, i64, [load, i8, ['i64->ptr', pp], i]]]
                                    ],
                                    ['set!', r, ['+', x, [shr, ['+', lf, up], 1]]]
                                ],
                                [
                                    'if',
                                    ['==', flt, 5],
                                    [
                                        'if',
                                        ['>=', i, bpp],
                                        ['set!', r, ['+', x, [shr, [zext, i64, [load, i8, ['i64->ptr', dp], ['-', i, bpp]]], 1]]]
                                    ],
                                    [
                                        'if',
                                        ['==', flt, 4],
                                        [
                                            'let*',
                                            [
                                                [lf, i64, ['if', ['>=', i, bpp], [zext, i64, [load, i8, ['i64->ptr', dp], ['-', i, bpp]]], 0]],
                                                [up, i64, [zext, i64, [load, i8, ['i64->ptr', pp], i]]],
                                                [ul, i64, ['if', ['>=', i, bpp], [zext, i64, [load, i8, ['i64->ptr', pp], ['-', i, bpp]]], 0]],
                                                [p, i64, ['-', ['+', lf, up], ul]],
                                                [da, i64, ['-', p, lf]],
                                                [pa, i64, ['if', ['<', da, 0], ['-', 0, da], da]],
                                                [db, i64, ['-', p, up]],
                                                [pb, i64, ['if', ['<', db, 0], ['-', 0, db], db]],
                                                [dc, i64, ['-', p, ul]],
                                                [pc, i64, ['if', ['<', dc, 0], ['-', 0, dc], dc]],
                                                [pr, i64, ['if', ['and', ['<=', pa, pb], ['<=', pa, pc]], lf, ['if', ['<=', pb, pc], up, ul]]]
                                            ],
                                            ['set!', r, ['+', x, pr]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [store, i8, ['i64->ptr', dp], i, [trunc, i8, r]]
                ],
                ['set!', i, ['+', i, 1]]
            ]
        ]
    ].

%% Portable fallback for extended media ops flt 7..8 (pal8 RGB/RGBA LUT expand) and flt 12 (i32-vec -> u8-vec pack).
%% Returns 0 on success or -1 if flt 7 encountered a negative (out-of-range) LUT entry.
% local
xa_air_rt_w1r5_media_ext_sw_routine() ->
    [
        routine,
        "rt_w1r5_media_ext_sw",
        [[flt, i64], [bpp, i64], [dp, i64], [rp, i64], [pp, i64], [rb, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [[i, i64, 0], [bad, i64, 0]],
            [
                'if',
                ['==', flt, 7],
                [
                    while,
                    ['<', i, rb],
                    [
                        'let*',
                        [
                            [idx, i64, [zext, i64, [load, i8, ['i64->ptr', rp], i]]],
                            [v, i64, [sext, i64, [load, i32, ['i64->ptr', pp], [shl, idx, 2]]]],
                            [o, i64, ['*', i, 3]]
                        ],
                        ['set!', bad, ['or', bad, v]],
                        [store, i8, ['i64->ptr', dp], o, [trunc, i8, v]],
                        [store, i8, ['i64->ptr', dp], ['+', o, 1], [trunc, i8, [shr, v, 8]]],
                        [store, i8, ['i64->ptr', dp], ['+', o, 2], [trunc, i8, [shr, v, 16]]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [
                    'if',
                    ['==', flt, 8],
                    [
                        while,
                        ['<', i, rb],
                        [
                            'let*',
                            [
                                [idx, i64, [zext, i64, [load, i8, ['i64->ptr', rp], i]]],
                                [v, i32, [load, i32, ['i64->ptr', pp], [shl, idx, 2]]]
                            ],
                            [store, i32, ['i64->ptr', dp], [shl, i, 2], v],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [
                        'if',
                        ['==', flt, 12],
                        [
                            'if',
                            ['or', ['==', bpp, 0], ['==', bpp, 3]],
                            [
                                progn,
                                [memcpy, ['i64->ptr', dp], ['i64->ptr', rp], [shl, rb, 2]],
                                [
                                    'if',
                                    ['==', bpp, 3],
                                    [
                                        'let',
                                        [[j, i64, 2047]],
                                        [
                                            while,
                                            ['>=', j, 0],
                                            [
                                                'let',
                                                [[e0, i64, [zext, i64, [load, i32, ['i64->ptr', dp], [shl, j, 2]]]]],
                                                [
                                                    'if',
                                                    ['and', ['>=', e0, 16777216], ['<', e0, 33554432]],
                                                    [
                                                        'let',
                                                        [[l0, i64, ['and', e0, 15]]],
                                                        [
                                                            'if',
                                                            ['<=', l0, 10],
                                                            [
                                                                'let',
                                                                [[e1, i64, [zext, i64, [load, i32, ['i64->ptr', dp], [shl, [shr, j, l0], 2]]]]],
                                                                [
                                                                    'if',
                                                                    ['and', ['>=', e1, 16777216], ['<', e1, 33554432]],
                                                                    [
                                                                        'let',
                                                                        [[tot, i64, ['+', l0, ['and', e1, 15]]]],
                                                                        [
                                                                            'if',
                                                                            ['<=', tot, 11],
                                                                            [
                                                                                'let',
                                                                                [[v, i64, ['or', 33554432, ['or', [shl, ['and', e1, 65280], 8], ['or', ['and', e0, 65280], tot]]]]],
                                                                                [store, i32, ['i64->ptr', dp], [shl, j, 2], [trunc, i32, v]]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            ['set!', j, ['-', j, 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                while,
                                ['<', i, rb],
                                [
                                    'let*',
                                    [
                                        [w, i64, [zext, i64, [load, i32, ['i64->ptr', rp], [shl, i, 2]]]],
                                        [b0, i64, ['and', w, 255]],
                                        [g0, i64, ['and', [shr, w, 8], 255]],
                                        [r0, i64, ['and', [shr, w, 16], 255]],
                                        [a0, i64, ['and', [shr, w, 24], 255]],
                                        [b1, i64, ['if', ['==', bpp, 2], ['and', ['+', b0, g0], 255], b0]],
                                        [r1, i64, ['if', ['==', bpp, 2], ['and', ['+', r0, g0], 255], r0]],
                                        [px, i64, ['or', r1, ['or', [shl, g0, 8], ['or', [shl, b1, 16], [shl, a0, 24]]]]]
                                    ],
                                    [store, i32, ['i64->ptr', dp], [shl, i, 2], [trunc, i32, px]],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [ret, ['if', ['<', bad, 0], -1, 0]]
        ]
    ].

%% Checked extended media-pack dispatcher (flt 7=pal8 RGB24, 8=pal8 RGBA32, 12=i32-vec->u8-vec copy/swizzle/green).
%% Multi-row ft==0 pal8 RGB24 expander (flt=7 bpp=11): expands nrows rows in ONE call (replaces 630 Alien calls!).
% local
xa_air_rt_w1r5_pal8_rows_routine() ->
    [
        routine,
        "rt_w1r5_pal8_rows",
        [
            [dst, val],
            [doff, i64],
            [raw, val],
            [roff, i64],
            [prev, val],
            [nrows, i64],
            [rb, i64],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', rw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]],
                [tailcall, "rt_err_type_val"]
            ],
            [
                'let*',
                [
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [rlen, i64, [load, i64, ['i64->ptr', rw], 3]],
                    [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                    [sb, i64, ['tc-load', sandbox]],
                    [rstep, i64, ['+', rb, 1]],
                    [dstep, i64, ['*', rb, 3]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', rb, 1],
                        ['u>', rb, 65536],
                        ['<', nrows, 0],
                        ['u>', nrows, 65536],
                        ['<', plen, 1024],
                        ['u>', doff, dlen],
                        ['u>', ['*', nrows, dstep], ['-', dlen, doff]],
                        ['u>', roff, rlen],
                        ['u>', ['*', nrows, rstep], ['-', rlen, roff]]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', nrows, 0], [ret, dst]],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['*', nrows, rb], 4]]]],
                [
                    'let*',
                    [
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', affine, 0],
                                    ['!=', sb, 2],
                                    ['!=', dw, rw],
                                    ['!=', dw, pw],
                                    ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                        [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                        [rp, i64, ['+', ['+', ['val->i64', raw], 11], roff]],
                        [pp, i64, ['+', ['val->i64', prev], 11]],
                        [use_hw, i64, 0],
                        [r, i64, 0],
                        [ok, i64, 1]
                    ],
                    [
                        impl,
                        [wasm32, [progn]],
                        [windows, [progn]],
                        [aarch64, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_hw, 1]]],
                        [portable, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 12], 0], ['set!', use_hw, 1]]]
                    ],
                    [
                        'if',
                        ['and', ['==', use_hw, 1], ['<=', nrows, 65535]],
                        [
                            'let',
                            [[hd, i64, 0]],
                            [
                                impl,
                                [wasm32, [progn]],
                                [windows, [progn]],
                                [aarch64, ['set!', hd, [call, "rt_r5_media_ext_hw", ['or', 55, [shl, nrows, 12]], dp, rp, pp, rb]]],
                                [
                                    portable,
                                    ['set!', hd, [call, "rt_r5_png_unfilter_hw", ['or', 55, [shl, nrows, 12]], dp, rp, pp, rb]]
                                ]
                            ],
                            [
                                'if',
                                ['==', hd, rb],
                                [ret, out],
                                [ret, [call, "rt_b_u8_vec_make", ['i64->val', 0], ['i64->val', 0]]]
                            ]
                        ]
                    ],
                    [
                        while,
                        ['and', ['<', r, nrows], ['==', ok, 1]],
                        [
                            'if',
                            ['!=', [zext, i64, [load, i8, ['i64->ptr', rp], 0]], 0],
                            ['set!', ok, 0],
                            ['if', ['<', [call, "rt_w1r5_media_ext_sw", 7, 3, dp, ['+', rp, 1], pp, rb], 0], ['set!', ok, 0]]
                        ],
                        ['set!', dp, ['+', dp, dstep]],
                        ['set!', rp, ['+', rp, rstep]],
                        ['set!', r, ['+', r, 1]]
                    ],
                    [
                        'if',
                        ['==', ok, 0],
                        [ret, [call, "rt_b_u8_vec_make", ['i64->val', 0], ['i64->val', 0]]],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Direct checked entrypoint for flt=7 bpp=11 multi-row pal8 expansion (tree-shakes independent of media_row).
% local
xa_air_rt_w1r5_pal8_rows_ext_routine() ->
    [
        routine,
        "rt_w1r5_pal8_rows_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", pw]
            ],
            [
                'if',
                ['!=', ['and', ['or', ['val->i64', flt_v], ['val->i64', bpp_v]], 7], 0],
                [tailcall, "rt_w1d_err_not_num_val"]
            ],
            [
                'if',
                [
                    '!=',
                    [
                        'and',
                        [
                            'or',
                            ['val->i64', doff_v],
                            ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                        ],
                        7
                    ],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'if',
                ['or', ['!=', [sar, ['val->i64', flt_v], 3], 7], ['!=', [sar, ['val->i64', bpp_v], 3], 11]],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                tailcall,
                "rt_w1r5_pal8_rows",
                dst,
                [sar, ['val->i64', doff_v], 3],
                raw,
                [sar, ['val->i64', roff_v], 3],
                prev,
                [sar, ['val->i64', poff_v], 3],
                [sar, ['val->i64', rb_v], 3],
                affine
            ]
        ]
    ].

%% Direct checked alpha-splice entrypoint for flt=12 bpp=4 (tree-shakes free of rt_r5_media_ext_hw on WebP-only builds).
% local
xa_air_rt_w1r5_alpha_splice_ext_routine() ->
    [
        routine,
        "rt_w1r5_alpha_splice_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", pw]
            ],
            [
                'if',
                ['!=', ['and', ['or', ['val->i64', flt_v], ['val->i64', bpp_v]], 7], 0],
                [tailcall, "rt_w1d_err_not_num_val"]
            ],
            [
                'if',
                [
                    '!=',
                    [
                        'and',
                        [
                            'or',
                            ['val->i64', doff_v],
                            ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                        ],
                        7
                    ],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [flt, i64, [sar, ['val->i64', flt_v], 3]],
                    [bpp, i64, [sar, ['val->i64', bpp_v], 3]],
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [roff, i64, [sar, ['val->i64', roff_v], 3]],
                    [rb, i64, [sar, ['val->i64', rb_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    ['or', ['!=', flt, 12], ['!=', bpp, 4], ['u>', doff, dlen], ['<', rb, 0]],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', rw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]],
                    [tailcall, "rt_err_type_val"]
                ],
                [
                    'let',
                    [[rlen, i64, [load, i64, ['i64->ptr', rw], 3]]],
                    [
                        'if',
                        ['or', ['u>', roff, rlen], ['u>', rb, ['-', rlen, roff]], ['u>', rb, [shr, ['-', dlen, doff], 2]]],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    ['if', ['==', rb, 0], [ret, dst]],
                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, rb, 4]]]],
                    [
                        'let*',
                        [
                            [dbytes, i64, [shl, rb, 2]],
                            [
                                r_ov,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['==', dw, rw],
                                        [
                                            'or',
                                            ['and', ['u<', roff, doff], ['u<', ['-', doff, roff], rb]],
                                            ['and', ['u<=', doff, roff], ['u<', ['-', roff, doff], dbytes]]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                in_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', affine, 0],
                                        ['!=', sb, 2],
                                        ['==', r_ov, 0],
                                        ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                            [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                            [rp, i64, ['+', ['+', ['val->i64', raw], 11], roff]],
                            [i, i64, 0]
                        ],
                        [
                            while,
                            ['<', i, rb],
                            [store, i8, ['i64->ptr', dp], ['+', [shl, i, 2], 3], [load, i8, ['i64->ptr', rp], i]],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Contract for flt 7: LUT entries are 32-bit LE RGB24 with bit 31 = 1 (negative s32) as OOB sentinel; on any OOB
%% entry both HW and SW return an empty 0-byte u8-vec sentinel (pure callers check len==0 without requiring !try).
%% Single-row media-pack core (flt 7/8/12, excluding flt=7 bpp=11 pal8_rows so JPEG/WebP drop pal8_rows).
% local
xa_air_rt_w1r5_media_row_ext_routine() ->
    [
        routine,
        "rt_w1r5_media_row_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'if',
            ['and', ['==', ['val->i64', flt_v], 96], ['==', ['val->i64', bpp_v], 32]],
            [
                tailcall,
                "rt_w1r5_alpha_splice_ext",
                flt_v,
                bpp_v,
                dst,
                doff_v,
                raw,
                roff_v,
                prev,
                poff_v,
                rb_v,
                affine
            ]
        ],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", pw]
            ],
            [
                'if',
                ['!=', ['and', ['or', ['val->i64', flt_v], ['val->i64', bpp_v]], 7], 0],
                [tailcall, "rt_w1d_err_not_num_val"]
            ],
            [
                'if',
                [
                    '!=',
                    [
                        'and',
                        [
                            'or',
                            ['val->i64', doff_v],
                            ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                        ],
                        7
                    ],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [flt, i64, [sar, ['val->i64', flt_v], 3]],
                    [bpp, i64, [sar, ['val->i64', bpp_v], 3]],
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [roff, i64, [sar, ['val->i64', roff_v], 3]],
                    [poff, i64, [sar, ['val->i64', poff_v], 3]],
                    [rb, i64, [sar, ['val->i64', rb_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                    [rtg, i64, ['and', rw, 7]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    ['or', ['and', ['!=', flt, 7], ['!=', flt, 8], ['!=', flt, 12]], ['u>', doff, dlen], ['<', rb, 0]],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let',
                    [[rlen, i64, 0], [rbase, i64, 11], [rsh, i64, 0], [dbpp, i64, 4], [use_p, i64, 0]],
                    [
                        'if',
                        ['==', flt, 12],
                        [
                            progn,
                            [
                                'if',
                                [
                                    'or',
                                    ['!=', rtg, 5],
                                    [
                                        'and',
                                        ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 184],
                                        ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]
                                    ]
                                ],
                                [tailcall, "rt_err_type_val"]
                            ],
                            [
                                'if',
                                ['or', ['u>', bpp, 3], ['and', ['==', bpp, 3], ['<', rb, 2048]]],
                                [tailcall, "rt_prim_oob_val"]
                            ],
                            [
                                'if',
                                ['==', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248],
                                ['set!', rlen, [shr, [load, i64, ['i64->ptr', rw], 3], 2]],
                                ['set!', rlen, [load, i64, ['i64->ptr', rw], 3]]
                            ],
                            ['set!', rsh, 2],
                            ['set!', dbpp, 4]
                        ],
                        [
                            progn,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', rtg, 2],
                                    ['or', ['!=', rtg, 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]]
                                ],
                                [tailcall, "rt_err_type_val"]
                            ],
                            [
                                'if',
                                ['or', ['and', ['==', flt, 7], ['!=', bpp, 3]], ['and', ['==', flt, 8], ['!=', bpp, 4]]],
                                [tailcall, "rt_prim_oob_val"]
                            ],
                            [
                                'set!',
                                rlen,
                                ['if', ['==', rtg, 2], [load, i64, ['i64->ptr', rw], 6], [load, i64, ['i64->ptr', rw], 3]]
                            ],
                            ['set!', rbase, ['if', ['==', rtg, 2], 14, 11]],
                            ['set!', dbpp, bpp],
                            ['set!', use_p, 1]
                        ]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['u>', roff, rlen],
                            ['u>', rb, ['-', rlen, roff]],
                            ['u>', rb, [udiv, ['-', dlen, doff], dbpp]],
                            ['and', ['!=', use_p, 0], ['or', ['u>', poff, plen], ['<', ['-', plen, poff], 1024]]]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    ['if', ['==', rb, 0], [ret, dst]],
                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, rb, 4]]]],
                    [
                        'let*',
                        [
                            [dbytes, i64, ['*', rb, dbpp]],
                            [rboff, i64, [shl, roff, rsh]],
                            [rbytes, i64, [shl, rb, rsh]],
                            [
                                p_ov,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', use_p, 0],
                                        ['==', dw, pw],
                                        [
                                            'or',
                                            ['and', ['u<', poff, doff], ['u<', ['-', doff, poff], 1024]],
                                            ['and', ['u<=', doff, poff], ['u<', ['-', poff, doff], dbytes]]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                r_ov,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['==', rtg, 5],
                                        ['==', dw, rw],
                                        [
                                            'or',
                                            ['and', ['u<', rboff, doff], ['u<', ['-', doff, rboff], rbytes]],
                                            ['and', ['u<=', doff, rboff], ['u<', ['-', rboff, doff], dbytes]]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                in_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', affine, 0],
                                        ['!=', sb, 2],
                                        ['==', p_ov, 0],
                                        ['==', r_ov, 0],
                                        ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                            [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                            [rp, i64, ['+', ['+', ['val->i64', raw], rbase], [shl, roff, rsh]]],
                            [pp, i64, ['+', ['+', ['val->i64', prev], 11], poff]],
                            [done, i64, 0]
                        ],
                        [
                            impl,
                            [wasm32, [progn]],
                            [windows, [progn]],
                            [
                                aarch64,
                                [
                                    'if',
                                    ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0],
                                    [
                                        'let*',
                                        [
                                            [fbm, i64, ['or', flt, [shl, bpp, 4]]],
                                            [hd, i64, [call, "rt_r5_media_ext_hw", fbm, dp, rp, pp, rb]]
                                        ],
                                        ['if', ['<', hd, 0], [tailcall, "rt_b_u8_vec_make", ['i64->val', 0], ['i64->val', 0]]],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ]
                            ],
                            [
                                portable,
                                [
                                    'let',
                                    [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                    [
                                        'if',
                                        ['!=', ['and', fl, 12], 0],
                                        [
                                            'let*',
                                            [
                                                [hm, i64, ['if', ['!=', ['and', fl, 4], 0], 2, 1]],
                                                [fbm, i64, ['or', flt, ['or', [shl, bpp, 4], [shl, hm, 8]]]],
                                                [hd, i64, [call, "rt_r5_png_unfilter_hw", fbm, dp, rp, pp, rb]]
                                            ],
                                            ['if', ['<', hd, 0], [tailcall, "rt_b_u8_vec_make", ['i64->val', 0], ['i64->val', 0]]],
                                            ['if', ['>', hd, 0], ['set!', done, hd]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['==', done, 0],
                            [
                                'if',
                                ['<', [call, "rt_w1r5_media_ext_sw", flt, bpp, dp, rp, pp, rb], 0],
                                [tailcall, "rt_b_u8_vec_make", ['i64->val', 0], ['i64->val', 0]]
                            ]
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% General media-ext dispatcher (routes flt=7 bpp=11 to pal8_rows_ext, else media_row_ext).
% local
xa_air_rt_w1r5_media_ext_routine() ->
    [
        routine,
        "rt_w1r5_media_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [attrs, noguard],
        [
            'if',
            ['and', ['==', ['val->i64', flt_v], 56], ['==', ['val->i64', bpp_v], 88]],
            [
                tailcall,
                "rt_w1r5_pal8_rows_ext",
                flt_v,
                bpp_v,
                dst,
                doff_v,
                raw,
                roff_v,
                prev,
                poff_v,
                rb_v,
                affine
            ]
        ],
        [
            tailcall,
            "rt_w1r5_media_row_ext",
            flt_v,
            bpp_v,
            dst,
            doff_v,
            raw,
            roff_v,
            prev,
            poff_v,
            rb_v,
            affine
        ]
    ].

%% Portable exact scalar YCbCr<->RGB/RGBA fallback for flt 9 (4:4:4 IJG/VP8), flt 10 (4:2:0 fancy h2v2 IJG),
%% and flt 11 (RGB24 pair -> Y0, Y1, h2v2 Cb, h2v2 Cr). Runs on [x0..x1) so AVX2 handles interior and SW handles edges.
% local
xa_air_rt_w1r5_color_sw_routine() ->
    [
        routine,
        "rt_w1r5_color_sw",
        [[flt, i64], [bpp, i64], [dp, i64], [rp, i64], [pp, i64], [rb, i64], [x0, i64], [x1, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[x, i64, x0]],
            [
                'if',
                ['==', flt, 9],
                [
                    while,
                    ['<', x, x1],
                    [
                        'let*',
                        [
                            [y, i64, [zext, i64, [load, i8, ['i64->ptr', rp], x]]],
                            [u, i64, [zext, i64, [load, i8, ['i64->ptr', pp], x]]],
                            [v, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', rb, x]]]],
                            [r, i64, 0],
                            [g, i64, 0],
                            [b, i64, 0]
                        ],
                        [
                            'if',
                            ['==', bpp, 5],
                            [
                                'let',
                                [[ym, i64, [shr, ['*', 19077, y], 8]]],
                                [
                                    'set!',
                                    r,
                                    [call, "rt_w1r5_clamp255", [sar, ['-', ['+', ym, [shr, ['*', 26149, v], 8]], 14234], 6]]
                                ],
                                [
                                    'set!',
                                    g,
                                    [
                                        call,
                                        "rt_w1r5_clamp255",
                                        [sar, ['+', ['-', ['-', ym, [shr, ['*', 6419, u], 8]], [shr, ['*', 13320, v], 8]], 8708], 6]
                                    ]
                                ],
                                [
                                    'set!',
                                    b,
                                    [call, "rt_w1r5_clamp255", [sar, ['-', ['+', ym, [shr, ['*', 33050, u], 8]], 17685], 6]]
                                ]
                            ],
                            [
                                'let',
                                [[du, i64, ['-', u, 128]], [dv, i64, ['-', v, 128]]],
                                ['set!', r, [call, "rt_w1r5_clamp255", ['+', y, [sar, ['+', ['*', 91881, dv], 32768], 16]]]],
                                [
                                    'set!',
                                    g,
                                    [
                                        call,
                                        "rt_w1r5_clamp255",
                                        ['+', y, [sar, ['+', ['+', ['*', -22554, du], ['*', -46802, dv]], 32768], 16]]
                                    ]
                                ],
                                ['set!', b, [call, "rt_w1r5_clamp255", ['+', y, [sar, ['+', ['*', 116130, du], 32768], 16]]]]
                            ]
                        ],
                        [
                            'if',
                            ['==', bpp, 3],
                            [
                                'let',
                                [[o, i64, ['*', x, 3]]],
                                [store, i8, ['i64->ptr', dp], o, [trunc, i8, r]],
                                [store, i8, ['i64->ptr', dp], ['+', o, 1], [trunc, i8, g]],
                                [store, i8, ['i64->ptr', dp], ['+', o, 2], [trunc, i8, b]]
                            ],
                            [
                                store,
                                i32,
                                ['i64->ptr', dp],
                                [shl, x, 2],
                                [trunc, i32, ['or', r, ['or', [shl, g, 8], ['or', [shl, b, 16], -16777216]]]]
                            ]
                        ],
                        ['set!', x, ['+', x, 1]]
                    ]
                ],
                [
                    'if',
                    ['==', flt, 10],
                    [
                        'let',
                        [[cw, i64, [shr, ['+', rb, 1], 1]]],
                        [
                            while,
                            ['<', x, x1],
                            [
                                'let*',
                                [
                                    [y, i64, [zext, i64, [load, i8, ['i64->ptr', rp], x]]],
                                    [cx, i64, [shr, x, 1]],
                                    [odd, i64, ['and', x, 1]],
                                    [
                                        nx,
                                        i64,
                                        [
                                            'if',
                                            ['==', odd, 0],
                                            ['if', ['>', cx, 0], ['-', cx, 1], 0],
                                            ['if', ['<', ['+', cx, 1], cw], ['+', cx, 1], cx]
                                        ]
                                    ],
                                    [cb0, i64, [zext, i64, [load, i8, ['i64->ptr', pp], cx]]],
                                    [cb1, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', cw, cx]]]],
                                    [cbn0, i64, [zext, i64, [load, i8, ['i64->ptr', pp], nx]]],
                                    [cbn1, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', cw, nx]]]],
                                    [bias, i64, ['if', ['==', bpp, 5], 8, ['if', ['==', odd, 0], 8, 7]]],
                                    [
                                        u,
                                        i64,
                                        [shr, ['+', ['+', ['*', 3, ['+', ['*', 3, cb0], cb1]], ['+', ['*', 3, cbn0], cbn1]], bias], 4]
                                    ],
                                    [cr0, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', [shl, cw, 1], cx]]]],
                                    [cr1, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', ['*', 3, cw], cx]]]],
                                    [crn0, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', [shl, cw, 1], nx]]]],
                                    [crn1, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', ['*', 3, cw], nx]]]],
                                    [
                                        v,
                                        i64,
                                        [shr, ['+', ['+', ['*', 3, ['+', ['*', 3, cr0], cr1]], ['+', ['*', 3, crn0], crn1]], bias], 4]
                                    ],
                                    [du, i64, ['-', u, 128]],
                                    [dv, i64, ['-', v, 128]],
                                    [r, i64, 0],
                                    [g, i64, 0],
                                    [b, i64, 0]
                                ],
                                [
                                    'if',
                                    ['==', bpp, 5],
                                    [
                                        'let',
                                        [[y0, i64, [shr, ['*', y, 19077], 8]]],
                                        [
                                            'set!',
                                            r,
                                            [call, "rt_w1r5_clamp255", [sar, ['+', ['+', y0, [shr, ['*', v, 26149], 8]], -14234], 6]]
                                        ],
                                        [
                                            'set!',
                                            g,
                                            [
                                                call,
                                                "rt_w1r5_clamp255",
                                                [sar, ['+', ['-', ['-', y0, [shr, ['*', u, 6419], 8]], [shr, ['*', v, 13320], 8]], 8708], 6]
                                            ]
                                        ],
                                        [
                                            'set!',
                                            b,
                                            [call, "rt_w1r5_clamp255", [sar, ['+', ['+', y0, [shr, ['*', u, 33050], 8]], -17685], 6]]
                                        ]
                                    ],
                                    [
                                        progn,
                                        ['set!', r, [call, "rt_w1r5_clamp255", ['+', y, [sar, ['+', ['*', 91881, dv], 32768], 16]]]],
                                        [
                                            'set!',
                                            g,
                                            [
                                                call,
                                                "rt_w1r5_clamp255",
                                                ['+', y, [sar, ['+', ['+', ['*', -22554, du], ['*', -46802, dv]], 32768], 16]]
                                            ]
                                        ],
                                        ['set!', b, [call, "rt_w1r5_clamp255", ['+', y, [sar, ['+', ['*', 116130, du], 32768], 16]]]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', bpp, 3],
                                    [
                                        'let',
                                        [[o, i64, ['*', x, 3]]],
                                        [store, i8, ['i64->ptr', dp], o, [trunc, i8, r]],
                                        [store, i8, ['i64->ptr', dp], ['+', o, 1], [trunc, i8, g]],
                                        [store, i8, ['i64->ptr', dp], ['+', o, 2], [trunc, i8, b]]
                                    ],
                                    [
                                        store,
                                        i32,
                                        ['i64->ptr', dp],
                                        [shl, x, 2],
                                        [trunc, i32, ['or', r, ['or', [shl, g, 8], ['or', [shl, b, 16], -16777216]]]]
                                    ]
                                ],
                                ['set!', x, ['+', x, 1]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', flt, 11],
                        [
                            'let*',
                            [[w2, i64, [shr, rb, 1]], [cx, i64, [shr, x0, 1]]],
                            [
                                while,
                                ['<', cx, w2],
                                [
                                    'let*',
                                    [
                                        [px, i64, [shl, cx, 1]],
                                        [p0, i64, ['*', px, 3]],
                                        [r00, i64, [zext, i64, [load, i8, ['i64->ptr', rp], p0]]],
                                        [g00, i64, [zext, i64, [load, i8, ['i64->ptr', rp], ['+', p0, 1]]]],
                                        [b00, i64, [zext, i64, [load, i8, ['i64->ptr', rp], ['+', p0, 2]]]],
                                        [r01, i64, [zext, i64, [load, i8, ['i64->ptr', rp], ['+', p0, 3]]]],
                                        [g01, i64, [zext, i64, [load, i8, ['i64->ptr', rp], ['+', p0, 4]]]],
                                        [b01, i64, [zext, i64, [load, i8, ['i64->ptr', rp], ['+', p0, 5]]]],
                                        [r10, i64, [zext, i64, [load, i8, ['i64->ptr', pp], p0]]],
                                        [g10, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', p0, 1]]]],
                                        [b10, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', p0, 2]]]],
                                        [r11, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', p0, 3]]]],
                                        [g11, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', p0, 4]]]],
                                        [b11, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', p0, 5]]]],
                                        [
                                            cb00,
                                            i64,
                                            [shr, ['+', ['+', ['+', ['*', -11059, r00], ['*', -21709, g00]], [shl, b00, 15]], 8421375], 16]
                                        ],
                                        [
                                            cb01,
                                            i64,
                                            [shr, ['+', ['+', ['+', ['*', -11059, r01], ['*', -21709, g01]], [shl, b01, 15]], 8421375], 16]
                                        ],
                                        [
                                            cb10,
                                            i64,
                                            [shr, ['+', ['+', ['+', ['*', -11059, r10], ['*', -21709, g10]], [shl, b10, 15]], 8421375], 16]
                                        ],
                                        [
                                            cb11,
                                            i64,
                                            [shr, ['+', ['+', ['+', ['*', -11059, r11], ['*', -21709, g11]], [shl, b11, 15]], 8421375], 16]
                                        ],
                                        [
                                            cr00,
                                            i64,
                                            [shr, ['+', ['+', ['+', [shl, r00, 15], ['*', -27439, g00]], ['*', -5329, b00]], 8421375], 16]
                                        ],
                                        [
                                            cr01,
                                            i64,
                                            [shr, ['+', ['+', ['+', [shl, r01, 15], ['*', -27439, g01]], ['*', -5329, b01]], 8421375], 16]
                                        ],
                                        [
                                            cr10,
                                            i64,
                                            [shr, ['+', ['+', ['+', [shl, r10, 15], ['*', -27439, g10]], ['*', -5329, b10]], 8421375], 16]
                                        ],
                                        [
                                            cr11,
                                            i64,
                                            [shr, ['+', ['+', ['+', [shl, r11, 15], ['*', -27439, g11]], ['*', -5329, b11]], 8421375], 16]
                                        ],
                                        [bias, i64, ['+', 1, ['and', cx, 1]]]
                                    ],
                                    [
                                        store,
                                        i8,
                                        ['i64->ptr', dp],
                                        px,
                                        [
                                            trunc,
                                            i8,
                                            [shr, ['+', ['+', ['+', ['*', 19595, r00], ['*', 38470, g00]], ['*', 7471, b00]], 32768], 16]
                                        ]
                                    ],
                                    [
                                        store,
                                        i8,
                                        ['i64->ptr', dp],
                                        ['+', px, 1],
                                        [
                                            trunc,
                                            i8,
                                            [shr, ['+', ['+', ['+', ['*', 19595, r01], ['*', 38470, g01]], ['*', 7471, b01]], 32768], 16]
                                        ]
                                    ],
                                    [
                                        store,
                                        i8,
                                        ['i64->ptr', dp],
                                        ['+', rb, px],
                                        [
                                            trunc,
                                            i8,
                                            [shr, ['+', ['+', ['+', ['*', 19595, r10], ['*', 38470, g10]], ['*', 7471, b10]], 32768], 16]
                                        ]
                                    ],
                                    [
                                        store,
                                        i8,
                                        ['i64->ptr', dp],
                                        ['+', ['+', rb, px], 1],
                                        [
                                            trunc,
                                            i8,
                                            [shr, ['+', ['+', ['+', ['*', 19595, r11], ['*', 38470, g11]], ['*', 7471, b11]], 32768], 16]
                                        ]
                                    ],
                                    [
                                        store,
                                        i8,
                                        ['i64->ptr', dp],
                                        ['+', [shl, rb, 1], cx],
                                        [trunc, i8, [shr, ['+', ['+', ['+', cb00, cb01], ['+', cb10, cb11]], bias], 2]]
                                    ],
                                    [
                                        store,
                                        i8,
                                        ['i64->ptr', dp],
                                        ['+', ['+', [shl, rb, 1], w2], cx],
                                        [trunc, i8, [shr, ['+', ['+', ['+', cr00, cr01], ['+', cr10, cr11]], bias], 2]]
                                    ],
                                    ['set!', cx, ['+', cx, 1]]
                                ]
                            ],
                            [
                                'if',
                                ['==', ['and', rb, 1], 1],
                                [
                                    'let*',
                                    [
                                        [lx, i64, ['-', rb, 1]],
                                        [p0, i64, ['*', lx, 3]],
                                        [r0, i64, [zext, i64, [load, i8, ['i64->ptr', rp], p0]]],
                                        [g0, i64, [zext, i64, [load, i8, ['i64->ptr', rp], ['+', p0, 1]]]],
                                        [b0, i64, [zext, i64, [load, i8, ['i64->ptr', rp], ['+', p0, 2]]]],
                                        [r1, i64, [zext, i64, [load, i8, ['i64->ptr', pp], p0]]],
                                        [g1, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', p0, 1]]]],
                                        [b1, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', p0, 2]]]]
                                    ],
                                    [
                                        store,
                                        i8,
                                        ['i64->ptr', dp],
                                        lx,
                                        [
                                            trunc,
                                            i8,
                                            [shr, ['+', ['+', ['+', ['*', 19595, r0], ['*', 38470, g0]], ['*', 7471, b0]], 32768], 16]
                                        ]
                                    ],
                                    [
                                        store,
                                        i8,
                                        ['i64->ptr', dp],
                                        ['+', rb, lx],
                                        [
                                            trunc,
                                            i8,
                                            [shr, ['+', ['+', ['+', ['*', 19595, r1], ['*', 38470, g1]], ['*', 7471, b1]], 32768], 16]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Portable 4:2:0 fancy RGB24 fallback for direct-strip pointers (cb0, cb1, cr0, cr1) over x in [x0 .. x1).
% local
xa_air_rt_w1r5_color420_dir_sw_routine() ->
    [
        routine,
        "rt_w1r5_color420_dir_sw",
        [
            [dp, i64],
            [yp, i64],
            [cb0p, i64],
            [cb1p, i64],
            [cr0p, i64],
            [cr1p, i64],
            [rb, i64],
            [x0, i64],
            [x1, i64]
        ],
        '->',
        nil,
        [
            'let',
            [[cw, i64, [shr, ['+', rb, 1], 1]], [x, i64, x0]],
            [
                while,
                ['<', x, x1],
                [
                    'let*',
                    [
                        [y, i64, [zext, i64, [load, i8, ['i64->ptr', yp], x]]],
                        [cx, i64, [shr, x, 1]],
                        [
                            nx,
                            i64,
                            [
                                'if',
                                ['==', ['and', x, 1], 0],
                                ['if', ['>', cx, 0], ['-', cx, 1], 0],
                                ['if', ['<', ['+', cx, 1], cw], ['+', cx, 1], ['-', cw, 1]]
                            ]
                        ],
                        [bias, i64, ['if', ['==', ['and', x, 1], 0], 8, 7]],
                        [
                            cb_c,
                            i64,
                            [
                                '+',
                                ['*', [zext, i64, [load, i8, ['i64->ptr', cb0p], cx]], 3],
                                [zext, i64, [load, i8, ['i64->ptr', cb1p], cx]]
                            ]
                        ],
                        [
                            cb_n,
                            i64,
                            [
                                '+',
                                ['*', [zext, i64, [load, i8, ['i64->ptr', cb0p], nx]], 3],
                                [zext, i64, [load, i8, ['i64->ptr', cb1p], nx]]
                            ]
                        ],
                        [cb, i64, ['-', [shr, ['+', ['+', ['*', cb_c, 3], cb_n], bias], 4], 128]],
                        [
                            cr_c,
                            i64,
                            [
                                '+',
                                ['*', [zext, i64, [load, i8, ['i64->ptr', cr0p], cx]], 3],
                                [zext, i64, [load, i8, ['i64->ptr', cr1p], cx]]
                            ]
                        ],
                        [
                            cr_n,
                            i64,
                            [
                                '+',
                                ['*', [zext, i64, [load, i8, ['i64->ptr', cr0p], nx]], 3],
                                [zext, i64, [load, i8, ['i64->ptr', cr1p], nx]]
                            ]
                        ],
                        [cr, i64, ['-', [shr, ['+', ['+', ['*', cr_c, 3], cr_n], bias], 4], 128]],
                        [r, i64, [call, "rt_w1r5_clamp255", ['+', y, [sar, ['+', ['*', 91881, cr], 32768], 16]]]],
                        [
                            g,
                            i64,
                            [
                                call,
                                "rt_w1r5_clamp255",
                                ['+', y, [sar, ['+', ['+', ['*', -22554, cb], ['*', -46802, cr]], 32768], 16]]
                            ]
                        ],
                        [b, i64, [call, "rt_w1r5_clamp255", ['+', y, [sar, ['+', ['*', 116130, cb], 32768], 16]]]],
                        [do, i64, ['*', x, 3]]
                    ],
                    [store, i8, ['i64->ptr', dp], do, [trunc, i8, r]],
                    [store, i8, ['i64->ptr', dp], ['+', do, 1], [trunc, i8, g]],
                    [store, i8, ['i64->ptr', dp], ['+', do, 2], [trunc, i8, b]],
                    ['set!', x, ['+', x, 1]]
                ]
            ]
        ],
        [ret]
    ].

%% Portable SW helper for direct-strip VP8 fancy/nearest YUV420->RGBA8 (edge pixels x=0..1 and x=d2+2..rb-1, or full row on SW).
% local
xa_air_rt_w1r5_vp8_fancy_dir_sw_routine() ->
    [
        routine,
        "rt_w1r5_vp8_fancy_dir_sw",
        [
            [dp, i64],
            [yp, i64],
            [u0p, i64],
            [u1p, i64],
            [v0p, i64],
            [v1p, i64],
            [rb, i64],
            [x0, i64],
            [x1, i64],
            [nf, i64]
        ],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[cw, i64, [shr, ['+', rb, 1], 1]], [x, i64, x0]],
            [
                while,
                ['<', x, x1],
                [
                    'let*',
                    [
                        [y, i64, [zext, i64, [load, i8, ['i64->ptr', yp], x]]],
                        [cx, i64, [shr, x, 1]],
                        [u0, i64, [zext, i64, [load, i8, ['i64->ptr', u0p], cx]]],
                        [v0, i64, [zext, i64, [load, i8, ['i64->ptr', v0p], cx]]],
                        [u, i64, u0],
                        [v, i64, v0]
                    ],
                    [
                        'if',
                        ['==', nf, 0],
                        [
                            'let*',
                            [
                                [odd, i64, ['and', x, 1]],
                                [
                                    nx,
                                    i64,
                                    [
                                        'if',
                                        ['==', odd, 0],
                                        ['if', ['>', cx, 0], ['-', cx, 1], 0],
                                        ['if', ['<', ['+', cx, 1], cw], ['+', cx, 1], cx]
                                    ]
                                ],
                                [u1, i64, [zext, i64, [load, i8, ['i64->ptr', u1p], cx]]],
                                [un0, i64, [zext, i64, [load, i8, ['i64->ptr', u0p], nx]]],
                                [un1, i64, [zext, i64, [load, i8, ['i64->ptr', u1p], nx]]],
                                [v1, i64, [zext, i64, [load, i8, ['i64->ptr', v1p], cx]]],
                                [vn0, i64, [zext, i64, [load, i8, ['i64->ptr', v0p], nx]]],
                                [vn1, i64, [zext, i64, [load, i8, ['i64->ptr', v1p], nx]]]
                            ],
                            ['set!', u, [shr, ['+', ['+', ['*', 3, ['+', ['*', 3, u0], u1]], ['+', ['*', 3, un0], un1]], 8], 4]],
                            ['set!', v, [shr, ['+', ['+', ['*', 3, ['+', ['*', 3, v0], v1]], ['+', ['*', 3, vn0], vn1]], 8], 4]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [ym, i64, [shr, ['*', y, 19077], 8]],
                            [r, i64, [call, "rt_w1r5_clamp255", [sar, ['+', ['+', ym, [shr, ['*', v, 26149], 8]], -14234], 6]]],
                            [
                                g,
                                i64,
                                [
                                    call,
                                    "rt_w1r5_clamp255",
                                    [sar, ['+', ['-', ['-', ym, [shr, ['*', u, 6419], 8]], [shr, ['*', v, 13320], 8]], 8708], 6]
                                ]
                            ],
                            [b, i64, [call, "rt_w1r5_clamp255", [sar, ['+', ['+', ym, [shr, ['*', u, 33050], 8]], -17685], 6]]],
                            [do, i64, [shl, x, 2]]
                        ],
                        [store, i8, ['i64->ptr', dp], do, [trunc, i8, r]],
                        [store, i8, ['i64->ptr', dp], ['+', do, 1], [trunc, i8, g]],
                        [store, i8, ['i64->ptr', dp], ['+', do, 2], [trunc, i8, b]],
                        [store, i8, ['i64->ptr', dp], ['+', do, 3], [trunc, i8, 255]]
                    ],
                    ['set!', x, ['+', x, 1]]
                ]
            ]
        ],
        [ret]
    ].

%% Direct 16-row VP8 fancy/nearest YUV420->RGBA8 strip helper (flt=10 bpp=15): 68 calls vs 5,400 calls/frame!
%% roff = (y_st << 24) | (no_fancy << 18) | (has_top << 17) | (has_next << 16) | (rend << 8) | slot_idx; prev = 20*uv_st; poff = uv_st.
% local
xa_air_rt_w1r5_vp8_fancy_strip_routine() ->
    [
        routine,
        "rt_w1r5_vp8_fancy_strip",
        [
            [dst, val],
            [doff, i64],
            [raw, val],
            [roff, i64],
            [prev, val],
            [poff, i64],
            [rb, i64],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let*',
            [
                [dw, i64, ['val->i64', dst]],
                [rw, i64, ['val->i64', raw]],
                [pw, i64, ['val->i64', prev]],
                [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                [rlen, i64, [load, i64, ['i64->ptr', rw], 3]],
                [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                [sb, i64, ['tc-load', sandbox]],
                [slot, i64, ['and', roff, 255]],
                [rend, i64, ['and', [shr, roff, 8], 255]],
                [hnext, i64, ['and', [shr, roff, 16], 1]],
                [htop, i64, ['and', [shr, roff, 17], 1]],
                [nf, i64, ['and', [shr, roff, 18], 1]],
                [yst, i64, [shr, roff, 24]],
                [uvst, i64, poff]
            ],
            [
                'if',
                [
                    'or',
                    ['<', rb, 1],
                    ['>', rb, 16384],
                    ['<', yst, rb],
                    ['>', yst, 32768],
                    ['<', uvst, [shr, ['+', rb, 1], 1]],
                    ['>', uvst, 16384],
                    ['<', slot, 0],
                    ['>', slot, 1],
                    ['<', rend, 1],
                    ['>', rend, 16],
                    ['u>', doff, dlen],
                    ['u>', ['*', rend, [shl, rb, 2]], ['-', dlen, doff]],
                    ['u>', ['*', ['+', [shl, slot, 4], rend], yst], rlen],
                    ['u>', ['*', 20, uvst], plen]
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['*', rend, rb], 4]]]],
            [
                'let*',
                [
                    [
                        in_p,
                        i64,
                        [
                            'if',
                            [
                                'and',
                                ['!=', affine, 0],
                                ['!=', sb, 2],
                                ['!=', dw, rw],
                                ['!=', dw, pw],
                                ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                            ],
                            1,
                            0
                        ]
                    ],
                    [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                    [dp_b, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                    [yp_b, i64, ['+', ['+', ['val->i64', raw], 11], ['*', [shl, slot, 4], yst]]],
                    [uv_b, i64, ['+', ['val->i64', prev], 11]],
                    [v_off, i64, ['*', 10, uvst]],
                    [use_avx, i64, 0],
                    [r, i64, 0]
                ],
                [
                    impl,
                    [wasm32, [progn]],
                    [windows, [progn]],
                    [aarch64, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_avx, 1]]],
                    [portable, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_avx, 1]]]
                ],
                [
                    while,
                    ['<', r, rend],
                    [
                        'let*',
                        [
                            [dp_r, i64, ['+', dp_b, ['*', r, [shl, rb, 2]]]],
                            [yp_r, i64, ['+', yp_b, ['*', r, yst]]],
                            [cy, i64, [shr, r, 1]],
                            [u0p, i64, ['+', uv_b, ['*', ['+', 1, cy], uvst]]],
                            [
                                dmode,
                                i64,
                                [
                                    'if',
                                    ['!=', nf, 0],
                                    3,
                                    [
                                        'if',
                                        ['==', ['and', r, 1], 0],
                                        ['if', ['or', ['>', r, 0], ['!=', htop, 0]], 2, 0],
                                        ['if', ['or', ['<', ['+', r, 1], rend], ['!=', hnext, 0]], 1, 0]
                                    ]
                                ]
                            ],
                            [
                                u1p,
                                i64,
                                ['if', ['==', dmode, 1], ['+', u0p, uvst], ['if', ['==', dmode, 2], ['-', u0p, uvst], u0p]]
                            ],
                            [v0p, i64, ['+', u0p, v_off]],
                            [v1p, i64, ['+', u1p, v_off]],
                            [done, i64, 0]
                        ],
                        [
                            'if',
                            ['==', use_avx, 1],
                            [
                                impl,
                                [wasm32, [progn]],
                                [windows, [progn]],
                                [
                                    aarch64,
                                    [
                                        'let*',
                                        [
                                            [fbm, i64, ['or', 10, ['or', [shl, 15, 4], ['or', 512, ['or', [shl, dmode, 12], [shl, uvst, 16]]]]]],
                                            [hd, i64, [call, "rt_r5_color_hw", fbm, dp_r, yp_r, u0p, rb]]
                                        ],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ],
                                [
                                    portable,
                                    [
                                        'let*',
                                        [
                                            [fbm, i64, ['or', 10, ['or', [shl, 15, 4], ['or', 512, ['or', [shl, dmode, 12], [shl, uvst, 16]]]]]],
                                            [hd, i64, [call, "rt_r5_png_unfilter_hw", fbm, dp_r, yp_r, u0p, rb]]
                                        ],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['>', done, 0],
                            [
                                'let',
                                [[d2, i64, ['if', ['>', ['+', done, 2], rb], ['-', rb, 2], done]]],
                                ['call-void', "rt_w1r5_vp8_fancy_dir_sw", dp_r, yp_r, u0p, u1p, v0p, v1p, rb, 0, 2, nf],
                                [
                                    'if',
                                    ['<', ['+', d2, 2], rb],
                                    ['call-void', "rt_w1r5_vp8_fancy_dir_sw", dp_r, yp_r, u0p, u1p, v0p, v1p, rb, ['+', d2, 2], rb, nf]
                                ]
                            ],
                            ['call-void', "rt_w1r5_vp8_fancy_dir_sw", dp_r, yp_r, u0p, u1p, v0p, v1p, rb, 0, rb, nf]
                        ]
                    ],
                    ['set!', r, ['+', r, 1]]
                ],
                [ret, out]
            ]
        ]
    ].

%% Direct 16-row 4:2:0 strip YCbCr->RGB24 helper (flt=10 bpp=11): ZERO pack-420-cpack copy!
% local
xa_air_rt_w1r5_color_strip420_routine() ->
    [
        routine,
        "rt_w1r5_color_strip420",
        [
            [dst, val],
            [doff, i64],
            [raw, val],
            [roff, i64],
            [prev, val],
            [poff, i64],
            [rb, i64],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let*',
            [
                [dw, i64, ['val->i64', dst]],
                [rw, i64, ['val->i64', raw]],
                [pw, i64, ['val->i64', prev]],
                [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                [rlen, i64, [load, i64, ['i64->ptr', rw], 3]],
                [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                [sb, i64, ['tc-load', sandbox]],
                [r0, i64, ['and', roff, 255]],
                [r1, i64, ['and', [shr, roff, 8], 255]],
                [hprev, i64, ['and', [shr, roff, 16], 1]],
                [pw_s, i64, [shr, roff, 24]],
                [cw_s, i64, poff],
                [nr, i64, ['-', r1, r0]]
            ],
            [
                'if',
                [
                    'or',
                    ['<', rb, 1],
                    ['>', rb, 65536],
                    ['<', pw_s, rb],
                    ['>', pw_s, 65536],
                    ['<', cw_s, [shr, ['+', rb, 1], 1]],
                    ['>', cw_s, 32768],
                    ['<', r0, 0],
                    ['>', r1, 16],
                    ['<', nr, 0],
                    ['u>', doff, dlen],
                    ['u>', ['*', nr, ['*', rb, 3]], ['-', dlen, doff]],
                    ['u>', ['+', [shl, pw_s, 4], [shl, cw_s, 4]], rlen],
                    ['and', ['!=', hprev, 0], ['u>', ['+', pw_s, [shl, cw_s, 1]], plen]]
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            ['if', ['==', nr, 0], [ret, dst]],
            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['*', nr, rb], 4]]]],
            [
                'let*',
                [
                    [
                        in_p,
                        i64,
                        [
                            'if',
                            [
                                'and',
                                ['!=', affine, 0],
                                ['!=', sb, 2],
                                ['!=', dw, rw],
                                ['!=', dw, pw],
                                ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                            ],
                            1,
                            0
                        ]
                    ],
                    [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                    [dp_b, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                    [rp_b, i64, ['+', ['val->i64', raw], 11]],
                    [cb_b, i64, ['+', rp_b, [shl, pw_s, 4]]],
                    [cr_b, i64, ['+', cb_b, [shl, cw_s, 3]]],
                    [pp_b, i64, ['+', ['val->i64', prev], 11]],
                    [use_avx, i64, 0],
                    [r, i64, r0]
                ],
                [
                    impl,
                    [wasm32, [progn]],
                    [windows, [progn]],
                    [aarch64, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_avx, 1]]],
                    [portable, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_avx, 1]]]
                ],
                [
                    while,
                    ['<', r, r1],
                    [
                        'let*',
                        [
                            [dp_r, i64, ['+', dp_b, ['*', ['-', r, r0], ['*', rb, 3]]]],
                            [yp_r, i64, ['+', rp_b, ['*', r, pw_s]]],
                            [cy, i64, [shr, r, 1]],
                            [cb0p, i64, ['+', cb_b, ['*', cy, cw_s]]],
                            [cr0p, i64, ['+', cr_b, ['*', cy, cw_s]]],
                            [is_r0p, i64, ['if', ['and', ['==', r, 0], ['!=', hprev, 0]], 1, 0]],
                            [
                                dmode,
                                i64,
                                [
                                    'if',
                                    ['!=', is_r0p, 0],
                                    3,
                                    ['if', ['==', ['and', r, 1], 0], ['if', ['>', r, 0], 2, 0], ['if', ['<', ['+', r, 1], r1], 1, 0]]
                                ]
                            ],
                            [
                                cb1p,
                                i64,
                                [
                                    'if',
                                    ['==', is_r0p, 1],
                                    ['+', pp_b, pw_s],
                                    ['if', ['==', dmode, 1], ['+', cb0p, cw_s], ['if', ['==', dmode, 2], ['-', cb0p, cw_s], cb0p]]
                                ]
                            ],
                            [
                                cr1p,
                                i64,
                                [
                                    'if',
                                    ['==', is_r0p, 1],
                                    ['+', ['+', pp_b, pw_s], cw_s],
                                    ['if', ['==', dmode, 1], ['+', cr0p, cw_s], ['if', ['==', dmode, 2], ['-', cr0p, cw_s], cr0p]]
                                ]
                            ],
                            [done, i64, 0]
                        ],
                        [
                            'if',
                            ['and', ['==', use_avx, 1], ['<', dmode, 3]],
                            [
                                impl,
                                [wasm32, [progn]],
                                [windows, [progn]],
                                [
                                    aarch64,
                                    [
                                        'let*',
                                        [
                                            [fbm, i64, ['or', 10, ['or', [shl, 11, 4], ['or', 512, ['or', [shl, dmode, 12], [shl, cw_s, 16]]]]]],
                                            [hd, i64, [call, "rt_r5_color_hw", fbm, dp_r, yp_r, cb0p, rb]]
                                        ],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ],
                                [
                                    portable,
                                    [
                                        'let*',
                                        [
                                            [fbm, i64, ['or', 10, ['or', [shl, 11, 4], ['or', 512, ['or', [shl, dmode, 12], [shl, cw_s, 16]]]]]],
                                            [hd, i64, [call, "rt_r5_png_unfilter_hw", fbm, dp_r, yp_r, cb0p, rb]]
                                        ],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['>', done, 0],
                            [
                                'let',
                                [[d2, i64, ['if', ['>', ['+', done, 2], rb], ['-', rb, 2], done]]],
                                ['call-void', "rt_w1r5_color420_dir_sw", dp_r, yp_r, cb0p, cb1p, cr0p, cr1p, rb, 0, 2],
                                [
                                    'if',
                                    ['<', ['+', d2, 2], rb],
                                    ['call-void', "rt_w1r5_color420_dir_sw", dp_r, yp_r, cb0p, cb1p, cr0p, cr1p, rb, ['+', d2, 2], rb]
                                ]
                            ],
                            ['call-void', "rt_w1r5_color420_dir_sw", dp_r, yp_r, cb0p, cb1p, cr0p, cr1p, rb, 0, rb]
                        ]
                    ],
                    ['set!', r, ['+', r, 1]]
                ],
                [ret, out]
            ]
        ]
    ].

%% Direct 16-row RGB24->Y420 strip helper (flt=11 bpp=11): ZERO temp alloc, ZERO u8-vec-copy!
% local
xa_air_rt_w1r5_color_strip_rgb420_routine() ->
    [
        routine,
        "rt_w1r5_color_strip_rgb420",
        [[dst, val], [pw_s, i64], [raw, val], [roff, i64], [row_b, i64], [rb, i64], [affine, i64]],
        '->',
        [val],
        [
            'let*',
            [
                [dw, i64, ['val->i64', dst]],
                [rw, i64, ['val->i64', raw]],
                [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                [rlen, i64, [load, i64, ['i64->ptr', rw], 3]],
                [sb, i64, ['tc-load', sandbox]]
            ],
            [
                'if',
                [
                    'or',
                    ['<', rb, 8],
                    ['>', rb, 65536],
                    ['!=', ['and', rb, 7], 0],
                    ['!=', pw_s, rb],
                    ['<', row_b, ['*', rb, 3]],
                    ['>', row_b, 262144],
                    ['u>', ['*', pw_s, 24], dlen],
                    ['u>', roff, rlen],
                    ['u>', ['*', 16, row_b], ['-', rlen, roff]]
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['*', 16, rb], 4]]]],
            [
                'let*',
                [
                    [
                        in_p,
                        i64,
                        [
                            'if',
                            [
                                'and',
                                ['!=', affine, 0],
                                ['!=', sb, 2],
                                ['!=', dw, rw],
                                ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                            ],
                            1,
                            0
                        ]
                    ],
                    [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                    [dp_b, i64, ['+', ['val->i64', out], 11]],
                    [rp_b, i64, ['+', ['+', ['val->i64', raw], 11], roff]],
                    [cw_s, i64, [shr, pw_s, 1]],
                    [use_avx, i64, 0],
                    [cr, i64, 0]
                ],
                [
                    impl,
                    [wasm32, [progn]],
                    [windows, [progn]],
                    [aarch64, [progn]],
                    [portable, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_avx, 1]]]
                ],
                [
                    while,
                    ['<', cr, 8],
                    [
                        'let*',
                        [
                            [y0p, i64, ['+', dp_b, ['*', [shl, cr, 1], pw_s]]],
                            [s0p, i64, ['+', rp_b, ['*', [shl, cr, 1], row_b]]],
                            [s1p, i64, ['+', s0p, row_b]],
                            [done, i64, 0]
                        ],
                        [
                            'if',
                            ['==', use_avx, 1],
                            [
                                impl,
                                [wasm32, [progn]],
                                [windows, [progn]],
                                [aarch64, [progn]],
                                [
                                    portable,
                                    [
                                        'let*',
                                        [
                                            [fbm, i64, ['or', 11, ['or', [shl, 11, 4], ['or', 512, ['or', [shl, cr, 12], [shl, pw_s, 16]]]]]],
                                            [hd, i64, [call, "rt_r5_png_unfilter_hw", fbm, y0p, s0p, s1p, rb]]
                                        ],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['<', done, rb],
                            [
                                'let*',
                                [
                                    [y1p, i64, ['+', y0p, pw_s]],
                                    [cbp, i64, ['+', ['+', dp_b, [shl, pw_s, 4]], ['*', cr, cw_s]]],
                                    [crp, i64, ['+', cbp, [shl, pw_s, 2]]],
                                    [x, i64, done]
                                ],
                                [
                                    while,
                                    ['<', x, rb],
                                    [
                                        'let*',
                                        [
                                            [so0, i64, ['*', x, 3]],
                                            [so1, i64, ['+', so0, 3]],
                                            [r00, i64, [zext, i64, [load, i8, ['i64->ptr', s0p], so0]]],
                                            [g00, i64, [zext, i64, [load, i8, ['i64->ptr', s0p], ['+', so0, 1]]]],
                                            [b00, i64, [zext, i64, [load, i8, ['i64->ptr', s0p], ['+', so0, 2]]]],
                                            [r01, i64, [zext, i64, [load, i8, ['i64->ptr', s0p], so1]]],
                                            [g01, i64, [zext, i64, [load, i8, ['i64->ptr', s0p], ['+', so1, 1]]]],
                                            [b01, i64, [zext, i64, [load, i8, ['i64->ptr', s0p], ['+', so1, 2]]]],
                                            [r10, i64, [zext, i64, [load, i8, ['i64->ptr', s1p], so0]]],
                                            [g10, i64, [zext, i64, [load, i8, ['i64->ptr', s1p], ['+', so0, 1]]]],
                                            [b10, i64, [zext, i64, [load, i8, ['i64->ptr', s1p], ['+', so0, 2]]]],
                                            [r11, i64, [zext, i64, [load, i8, ['i64->ptr', s1p], so1]]],
                                            [g11, i64, [zext, i64, [load, i8, ['i64->ptr', s1p], ['+', so1, 1]]]],
                                            [b11, i64, [zext, i64, [load, i8, ['i64->ptr', s1p], ['+', so1, 2]]]],
                                            [
                                                cb00,
                                                i64,
                                                [shr, ['+', ['+', ['+', ['*', -11059, r00], ['*', -21709, g00]], [shl, b00, 15]], 8421375], 16]
                                            ],
                                            [
                                                cb01,
                                                i64,
                                                [shr, ['+', ['+', ['+', ['*', -11059, r01], ['*', -21709, g01]], [shl, b01, 15]], 8421375], 16]
                                            ],
                                            [
                                                cb10,
                                                i64,
                                                [shr, ['+', ['+', ['+', ['*', -11059, r10], ['*', -21709, g10]], [shl, b10, 15]], 8421375], 16]
                                            ],
                                            [
                                                cb11,
                                                i64,
                                                [shr, ['+', ['+', ['+', ['*', -11059, r11], ['*', -21709, g11]], [shl, b11, 15]], 8421375], 16]
                                            ],
                                            [
                                                cr00,
                                                i64,
                                                [shr, ['+', ['+', ['+', [shl, r00, 15], ['*', -27439, g00]], ['*', -5329, b00]], 8421375], 16]
                                            ],
                                            [
                                                cr01,
                                                i64,
                                                [shr, ['+', ['+', ['+', [shl, r01, 15], ['*', -27439, g01]], ['*', -5329, b01]], 8421375], 16]
                                            ],
                                            [
                                                cr10,
                                                i64,
                                                [shr, ['+', ['+', ['+', [shl, r10, 15], ['*', -27439, g10]], ['*', -5329, b10]], 8421375], 16]
                                            ],
                                            [
                                                cr11,
                                                i64,
                                                [shr, ['+', ['+', ['+', [shl, r11, 15], ['*', -27439, g11]], ['*', -5329, b11]], 8421375], 16]
                                            ],
                                            [cx, i64, [shr, x, 1]],
                                            [bias, i64, ['+', 1, ['and', cx, 1]]]
                                        ],
                                        [
                                            store,
                                            i8,
                                            ['i64->ptr', y0p],
                                            x,
                                            [
                                                trunc,
                                                i8,
                                                [shr, ['+', ['+', ['+', ['*', 19595, r00], ['*', 38470, g00]], ['*', 7471, b00]], 32768], 16]
                                            ]
                                        ],
                                        [
                                            store,
                                            i8,
                                            ['i64->ptr', y0p],
                                            ['+', x, 1],
                                            [
                                                trunc,
                                                i8,
                                                [shr, ['+', ['+', ['+', ['*', 19595, r01], ['*', 38470, g01]], ['*', 7471, b01]], 32768], 16]
                                            ]
                                        ],
                                        [
                                            store,
                                            i8,
                                            ['i64->ptr', y1p],
                                            x,
                                            [
                                                trunc,
                                                i8,
                                                [shr, ['+', ['+', ['+', ['*', 19595, r10], ['*', 38470, g10]], ['*', 7471, b10]], 32768], 16]
                                            ]
                                        ],
                                        [
                                            store,
                                            i8,
                                            ['i64->ptr', y1p],
                                            ['+', x, 1],
                                            [
                                                trunc,
                                                i8,
                                                [shr, ['+', ['+', ['+', ['*', 19595, r11], ['*', 38470, g11]], ['*', 7471, b11]], 32768], 16]
                                            ]
                                        ],
                                        [
                                            store,
                                            i8,
                                            ['i64->ptr', cbp],
                                            cx,
                                            [trunc, i8, [shr, ['+', ['+', ['+', ['+', cb00, cb01], cb10], cb11], bias], 2]]
                                        ],
                                        [
                                            store,
                                            i8,
                                            ['i64->ptr', crp],
                                            cx,
                                            [trunc, i8, [shr, ['+', ['+', ['+', ['+', cr00, cr01], cr10], cr11], bias], 2]]
                                        ],
                                        ['set!', x, ['+', x, 2]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', cr, ['+', cr, 1]]
                ],
                [ret, out]
            ]
        ]
    ].

%% Direct checked strip color entrypoints (each tree-shakes independently per codec).
% local
xa_air_rt_w1r5_color_strip_ext_routine(Rname, Target, WantFlt, WantBpp, PassPrevP) ->
    [routine, Rname, [[flt_v, val], [bpp_v, val], [dst, val], [doff_v, val], [raw, val], [roff_v, val], [prev, val], [poff_v, val], [rb_v, val], [affine, i64]], '->', [val], ['let', [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]], ['if', ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]], [tailcall, "rt_w1d_err_not_u8v_val", dw]], ['if', ['or', ['!=', ['and', rw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]], [tailcall, "rt_w1d_err_not_u8v_val", rw]], ['if', ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 248]], [tailcall, "rt_w1d_err_not_u8v_val", pw]], ['if', ['!=', ['and', ['or', ['val->i64', flt_v], ['val->i64', bpp_v]], 7], 0], [tailcall, "rt_w1d_err_not_num_val"]], ['if', ['!=', ['and', ['or', ['val->i64', doff_v], ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]], 7], 0], [tailcall, "rt_prim_oob_val"]], ['if', ['or', ['!=', [sar, ['val->i64', flt_v], 3], WantFlt], ['!=', [sar, ['val->i64', bpp_v], 3], WantBpp]], [tailcall, "rt_prim_oob_val"]], case al_truthy(PassPrevP) of
    true -> [tailcall, Target, dst, [sar, ['val->i64', doff_v], 3], raw, [sar, ['val->i64', roff_v], 3], prev, [sar, ['val->i64', poff_v], 3], [sar, ['val->i64', rb_v], 3], affine];
    false -> [tailcall, Target, dst, [sar, ['val->i64', doff_v], 3], raw, [sar, ['val->i64', roff_v], 3], [sar, ['val->i64', poff_v], 3], [sar, ['val->i64', rb_v], 3], affine]
end]].

%% Checked row-only extended color kernel (flt 9/10/11, bpp 3/4/5; zero references to strip420/vp8_fancy/rgb420).
% local
xa_air_rt_w1r5_color_row_ext_routine() ->
    [
        routine,
        "rt_w1r5_color_row_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', rw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", rw]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", pw]
            ],
            [
                'if',
                ['!=', ['and', ['or', ['val->i64', flt_v], ['val->i64', bpp_v]], 7], 0],
                [tailcall, "rt_w1d_err_not_num_val"]
            ],
            [
                'if',
                [
                    '!=',
                    [
                        'and',
                        [
                            'or',
                            ['val->i64', doff_v],
                            ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                        ],
                        7
                    ],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [flt, i64, [sar, ['val->i64', flt_v], 3]],
                    [bpp, i64, [sar, ['val->i64', bpp_v], 3]],
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [roff, i64, [sar, ['val->i64', roff_v], 3]],
                    [poff, i64, [sar, ['val->i64', poff_v], 3]],
                    [rb, i64, [sar, ['val->i64', rb_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [rlen, i64, [load, i64, ['i64->ptr', rw], 3]],
                    [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    ['or', ['<', rb, 0], ['u>', doff, dlen], ['u>', roff, rlen], ['u>', poff, plen]],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let',
                    [[dreq, i64, 0], [rreq, i64, 0], [preq, i64, 0]],
                    [
                        'if',
                        ['==', flt, 9],
                        [
                            progn,
                            ['if', ['and', ['!=', bpp, 3], ['!=', bpp, 4], ['!=', bpp, 5]], [tailcall, "rt_prim_oob_val"]],
                            [
                                'let',
                                [[db, i64, ['if', ['==', bpp, 3], 3, 4]]],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['u>', rb, [udiv, ['-', dlen, doff], db]],
                                        ['u>', rb, ['-', rlen, roff]],
                                        ['u>', rb, [shr, ['-', plen, poff], 1]]
                                    ],
                                    [tailcall, "rt_prim_oob_val"]
                                ],
                                ['set!', dreq, ['*', rb, db]],
                                ['set!', rreq, rb],
                                ['set!', preq, [shl, rb, 1]]
                            ]
                        ],
                        [
                            'if',
                            ['==', flt, 10],
                            [
                                progn,
                                ['if', ['and', ['!=', bpp, 3], ['!=', bpp, 4], ['!=', bpp, 5]], [tailcall, "rt_prim_oob_val"]],
                                [
                                    'let',
                                    [[cw, i64, [shr, ['+', rb, 1], 1]], [db, i64, ['if', ['==', bpp, 3], 3, 4]]],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['u>', rb, [udiv, ['-', dlen, doff], db]],
                                            ['u>', rb, ['-', rlen, roff]],
                                            ['u>', cw, [shr, ['-', plen, poff], 2]]
                                        ],
                                        [tailcall, "rt_prim_oob_val"]
                                    ],
                                    ['set!', dreq, ['*', rb, db]],
                                    ['set!', rreq, rb],
                                    ['set!', preq, [shl, cw, 2]]
                                ]
                            ],
                            [
                                'if',
                                ['==', flt, 11],
                                [
                                    progn,
                                    ['if', ['!=', bpp, 3], [tailcall, "rt_prim_oob_val"]],
                                    [
                                        'let',
                                        [[w2, i64, [shr, rb, 1]]],
                                        [
                                            'if',
                                            [
                                                'or',
                                                ['u>', rb, [udiv, ['-', rlen, roff], 3]],
                                                ['u>', rb, [udiv, ['-', plen, poff], 3]],
                                                ['u>', ['+', [shl, rb, 1], [shl, w2, 1]], ['-', dlen, doff]]
                                            ],
                                            [tailcall, "rt_prim_oob_val"]
                                        ],
                                        ['set!', dreq, ['+', [shl, rb, 1], [shl, w2, 1]]],
                                        ['set!', rreq, ['*', rb, 3]],
                                        ['set!', preq, ['*', rb, 3]]
                                    ]
                                ],
                                [tailcall, "rt_prim_oob_val"]
                            ]
                        ]
                    ],
                    ['if', ['==', rb, 0], [ret, dst]],
                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, rb, 4]]]],
                    [
                        'let*',
                        [
                            [
                                r_ov,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['==', dw, rw],
                                        [
                                            'or',
                                            ['and', ['u<', roff, doff], ['u<', ['-', doff, roff], rreq]],
                                            ['and', ['u<=', doff, roff], ['u<', ['-', roff, doff], dreq]]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                p_ov,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['==', dw, pw],
                                        [
                                            'or',
                                            ['and', ['u<', poff, doff], ['u<', ['-', doff, poff], preq]],
                                            ['and', ['u<=', doff, poff], ['u<', ['-', poff, doff], dreq]]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                in_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', affine, 0],
                                        ['!=', sb, 2],
                                        ['==', r_ov, 0],
                                        ['==', p_ov, 0],
                                        ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                            [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                            [rp, i64, ['+', ['+', ['val->i64', raw], 11], roff]],
                            [pp, i64, ['+', ['+', ['val->i64', prev], 11], poff]],
                            [done, i64, 0]
                        ],
                        [
                            impl,
                            [wasm32, [progn]],
                            [windows, [progn]],
                            [aarch64, [progn]],
                            [
                                portable,
                                [
                                    'let',
                                    [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                    [
                                        'if',
                                        ['!=', ['and', fl, 4], 0],
                                        [
                                            'let*',
                                            [
                                                [fbm, i64, ['or', flt, ['or', [shl, bpp, 4], 512]]],
                                                [hd, i64, [call, "rt_r5_png_unfilter_hw", fbm, dp, rp, pp, rb]]
                                            ],
                                            ['if', ['>', hd, 0], ['set!', done, hd]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['and', ['==', flt, 10], ['>', done, 0]],
                            [
                                'let',
                                [[d2, i64, ['if', ['>', ['+', done, 2], rb], ['-', rb, 2], done]]],
                                ['call-void', "rt_w1r5_color_sw", flt, bpp, dp, rp, pp, rb, 0, 2],
                                [
                                    'if',
                                    ['<', ['+', d2, 2], rb],
                                    ['call-void', "rt_w1r5_color_sw", flt, bpp, dp, rp, pp, rb, ['+', d2, 2], rb]
                                ]
                            ],
                            ['if', ['<', done, rb], ['call-void', "rt_w1r5_color_sw", flt, bpp, dp, rp, pp, rb, done, rb]]
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% General color dispatcher (routes strip modes to their specialized *_ext routines, else color_row_ext).
% local
xa_air_rt_w1r5_color_ext_routine() ->
    [
        routine,
        "rt_w1r5_color_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [attrs, noguard],
        [
            'if',
            ['and', ['==', ['val->i64', flt_v], 80], ['==', ['val->i64', bpp_v], 88]],
            [
                tailcall,
                "rt_w1r5_color_strip420_ext",
                flt_v,
                bpp_v,
                dst,
                doff_v,
                raw,
                roff_v,
                prev,
                poff_v,
                rb_v,
                affine
            ]
        ],
        [
            'if',
            ['and', ['==', ['val->i64', flt_v], 80], ['==', ['val->i64', bpp_v], 120]],
            [
                tailcall,
                "rt_w1r5_vp8_fancy_strip_ext",
                flt_v,
                bpp_v,
                dst,
                doff_v,
                raw,
                roff_v,
                prev,
                poff_v,
                rb_v,
                affine
            ]
        ],
        [
            'if',
            ['and', ['==', ['val->i64', flt_v], 88], ['==', ['val->i64', bpp_v], 88]],
            [
                tailcall,
                "rt_w1r5_color_strip_rgb420_ext",
                flt_v,
                bpp_v,
                dst,
                doff_v,
                raw,
                roff_v,
                prev,
                poff_v,
                rb_v,
                affine
            ]
        ],
        [
            tailcall,
            "rt_w1r5_color_row_ext",
            flt_v,
            bpp_v,
            dst,
            doff_v,
            raw,
            roff_v,
            prev,
            poff_v,
            rb_v,
            affine
        ]
    ].

%% Checked DEFLATE fast-inflate entrypoint (flt 13): validates bounds/aliasing, clamps lim_bits/olen_lim, and calls HW.
%% State layout at dst[out_cap..out_cap+40): five i64 words [bp, olen, lim_bits, olen_lim, ran_hw].
% local
xa_air_rt_w1r5_inflate_ext_routine() ->
    [
        routine,
        "rt_w1r5_inflate_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", pw]
            ],
            [
                'let',
                [[rtg, i64, ['and', rw, 7]]],
                [
                    'if',
                    [
                        'and',
                        ['!=', rtg, 2],
                        ['or', ['!=', rtg, 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]]
                    ],
                    [tailcall, "rt_err_type_val"]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', ['val->i64', flt_v], ['val->i64', bpp_v]], 7], 0],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'if',
                    [
                        '!=',
                        [
                            'and',
                            [
                                'or',
                                ['val->i64', doff_v],
                                ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                            ],
                            7
                        ],
                        0
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let*',
                    [
                        [bpp, i64, [sar, ['val->i64', bpp_v], 3]],
                        [ocap, i64, [sar, ['val->i64', doff_v], 3]],
                        [send, i64, [sar, ['val->i64', roff_v], 3]],
                        [poff, i64, [sar, ['val->i64', poff_v], 3]],
                        [rb, i64, [sar, ['val->i64', rb_v], 3]],
                        [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                        [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                        [
                            rlen,
                            i64,
                            ['if', ['==', rtg, 2], [load, i64, ['i64->ptr', rw], 6], [load, i64, ['i64->ptr', rw], 3]]
                        ],
                        [sb, i64, ['tc-load', sandbox]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', bpp, 0],
                            ['!=', rb, 0],
                            ['u>', ocap, dlen],
                            ['u<', ['-', dlen, ocap], 40],
                            ['u>', send, rlen],
                            ['u>', poff, plen],
                            ['u<', ['-', plen, poff], 16384]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ocap, 5]]]],
                    [
                        'let*',
                        [
                            [
                                in_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', affine, 0],
                                        ['!=', sb, 2],
                                        ['!=', dw, pw],
                                        ['or', ['!=', rtg, 5], ['!=', dw, rw]],
                                        ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                            [dp, i64, ['+', ['val->i64', out], 11]],
                            [rp, i64, ['+', ['val->i64', raw], ['if', ['==', rtg, 2], 14, 11]]],
                            [pp, i64, ['+', ['+', ['val->i64', prev], 11], poff]]
                        ],
                        [store, i64, ['i64->ptr', dp], ['+', ocap, 32], 0],
                        [
                            'if',
                            ['and', ['>=', send, 8], ['>=', ocap, 288]],
                            [
                                'let*',
                                [
                                    [bp, i64, [load, i64, ['i64->ptr', dp], ocap]],
                                    [olen, i64, [load, i64, ['i64->ptr', dp], ['+', ocap, 8]]],
                                    [lb0, i64, [load, i64, ['i64->ptr', dp], ['+', ocap, 16]]],
                                    [ol0, i64, [load, i64, ['i64->ptr', dp], ['+', ocap, 24]]],
                                    [mlb, i64, [shl, ['-', send, 8], 3]],
                                    [mol, i64, ['-', ocap, 288]],
                                    [lb, i64, ['if', ['>', lb0, mlb], mlb, lb0]],
                                    [ol, i64, ['if', ['>', ol0, mol], mol, ol0]]
                                ],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['>=', bp, 0],
                                        ['>=', olen, 0],
                                        ['>=', lb, 0],
                                        ['>=', ol, 0],
                                        ['<=', bp, lb],
                                        ['<=', olen, ol]
                                    ],
                                    [
                                        impl,
                                        [wasm32, [progn]],
                                        [windows, [progn]],
                                        [
                                            aarch64,
                                            [
                                                'if',
                                                ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0],
                                                [
                                                    progn,
                                                    [store, i64, ['i64->ptr', dp], ['+', ocap, 16], lb],
                                                    [store, i64, ['i64->ptr', dp], ['+', ocap, 24], ol],
                                                    [
                                                        'let',
                                                        [[hd, i64, [call, "rt_r5_inflate_hw", 13, dp, rp, pp, ocap]]],
                                                        [store, i64, ['i64->ptr', dp], ['+', ocap, 32], hd]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            portable,
                                            [
                                                'let',
                                                [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                                [
                                                    'if',
                                                    ['!=', ['and', fl, 12], 0],
                                                    [
                                                        progn,
                                                        [store, i64, ['i64->ptr', dp], ['+', ocap, 16], lb],
                                                        [store, i64, ['i64->ptr', dp], ['+', ocap, 24], ol],
                                                        [
                                                            'let',
                                                            [[hd, i64, [call, "rt_r5_png_unfilter_hw", 13, dp, rp, pp, ocap]]],
                                                            [store, i64, ['i64->ptr', dp], ['+', ocap, 32], hd]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Checked JPEG SWAR token bitstream emitter entrypoint (flt 14): emits toks[soff..soff+n) via 4 KiB htab into out.
%% Writes emitted token count to out[56..59] (0 when HW unavailable or buffer needs growth); preserves all invariants.
% local
xa_air_rt_w1r5_jpeg_emit_ext_routine() ->
    [
        routine,
        "rt_w1r5_jpeg_emit_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", pw]
            ],
            [
                'let',
                [[rtg, i64, ['and', rw, 7]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', rtg, 5],
                        [
                            'and',
                            ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 184],
                            ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]
                        ]
                    ],
                    [tailcall, "rt_err_type_val"]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', ['val->i64', flt_v], ['val->i64', bpp_v]], 7], 0],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'if',
                    [
                        '!=',
                        [
                            'and',
                            [
                                'or',
                                ['val->i64', doff_v],
                                ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                            ],
                            7
                        ],
                        0
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let*',
                    [
                        [bpp, i64, [sar, ['val->i64', bpp_v], 3]],
                        [doff, i64, [sar, ['val->i64', doff_v], 3]],
                        [roff, i64, [sar, ['val->i64', roff_v], 3]],
                        [poff, i64, [sar, ['val->i64', poff_v], 3]],
                        [cnt, i64, [sar, ['val->i64', rb_v], 3]],
                        [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                        [
                            rlen,
                            i64,
                            [
                                'if',
                                ['==', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248],
                                [shr, [load, i64, ['i64->ptr', rw], 3], 2],
                                [load, i64, ['i64->ptr', rw], 3]
                            ]
                        ],
                        [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                        [sb, i64, ['tc-load', sandbox]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', bpp, 0],
                            ['!=', doff, 0],
                            ['<', dlen, 64],
                            ['<', cnt, 0],
                            ['u>', roff, rlen],
                            ['u>', cnt, ['-', rlen, roff]],
                            ['u>', poff, plen],
                            ['u<', ['-', plen, poff], 4096]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, cnt, 4]]]],
                    [
                        'let*',
                        [
                            [
                                in_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', affine, 0],
                                        ['!=', sb, 2],
                                        ['!=', dw, pw],
                                        ['!=', dw, rw],
                                        ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                            [dp, i64, ['+', ['val->i64', out], 11]],
                            [rp, i64, ['+', ['+', ['val->i64', raw], 11], [shl, roff, 2]]],
                            [pp, i64, ['+', ['+', ['val->i64', prev], 11], poff]],
                            [pos, i64, [zext, i64, [load, i32, ['i64->ptr', dp], 0]]],
                            [cap, i64, [zext, i64, [load, i32, ['i64->ptr', dp], 4]]],
                            [bc, i64, [zext, i64, [load, i32, ['i64->ptr', dp], 20]]],
                            [err, i64, [zext, i64, [load, i32, ['i64->ptr', dp], 24]]]
                        ],
                        [store, i32, ['i64->ptr', dp], 56, [trunc, i32, 0]],
                        [
                            'let',
                            [[hok, i64, 1], [hi, i64, 0]],
                            [
                                while,
                                ['<', hi, 1024],
                                [
                                    'if',
                                    ['u>', [shr, [zext, i64, [load, i32, ['i64->ptr', pp], [shl, hi, 2]]], 16], 16],
                                    ['set!', hok, 0]
                                ],
                                ['set!', hi, ['+', hi, 1]]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['==', hok, 1],
                                    ['>', cnt, 0],
                                    ['==', err, 0],
                                    ['<=', cap, dlen],
                                    ['>=', pos, 64],
                                    ['<=', pos, cap],
                                    ['>=', ['-', cap, pos], 16],
                                    ['<=', bc, 31]
                                ],
                                [
                                    impl,
                                    [wasm32, [progn]],
                                    [windows, [progn]],
                                    [aarch64, [progn]],
                                    [
                                        portable,
                                        [
                                            'let',
                                            [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                            ['if', ['!=', ['and', fl, 12], 0], ['call-void', "rt_r5_png_unfilter_hw", 14, dp, rp, pp, cnt]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Checked fused 1-pass MCU-row AVX2 FDCT + Quant + Direct Huffman encoder entrypoint (flt 15).
%% mode (bpp): 0=Gray8 (n 8x8 blocks), 1=Y420 (n MCUs = 6*n blocks). Validates all quant/zz tables once per row.
% local
xa_air_rt_w1r5_jpeg_enc_row_ext_routine() ->
    [
        routine,
        "rt_w1r5_jpeg_enc_row_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw_v, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'let*',
                [
                    [rtag, i64, ['and', rw, 7]],
                    [
                        rstr,
                        i64,
                        ['if', ['and', ['==', rtag, 2], ['==', ['and', [load, i64, ['i64->ptr', rw], -2], 248], 16]], 1, 0]
                    ]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', rstr, 0],
                        ['or', ['!=', rtag, 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]]
                    ],
                    [tailcall, "rt_w1d_err_not_u8v_val", rw]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', pw_v, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw_v], -5], 248], 248]],
                    [tailcall, "rt_w1d_err_not_u8v_val", pw_v]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', ['val->i64', flt_v], ['val->i64', bpp_v]], 7], 0],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'if',
                    [
                        '!=',
                        [
                            'and',
                            [
                                'or',
                                ['val->i64', doff_v],
                                ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                            ],
                            7
                        ],
                        0
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let*',
                    [
                        [mode, i64, [sar, ['val->i64', bpp_v], 3]],
                        [stride, i64, [sar, ['val->i64', doff_v], 3]],
                        [roff, i64, [sar, ['val->i64', roff_v], 3]],
                        [poff, i64, [sar, ['val->i64', poff_v], 3]],
                        [nmcu, i64, [sar, ['val->i64', rb_v], 3]],
                        [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                        [
                            rlen,
                            i64,
                            ['if', ['!=', rstr, 0], [load, i64, ['i64->ptr', rw], 6], [load, i64, ['i64->ptr', rw], 3]]
                        ],
                        [plen, i64, [load, i64, ['i64->ptr', pw_v], 3]],
                        [sb, i64, ['tc-load', sandbox]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            [
                                'and',
                                ['!=', mode, 0],
                                ['!=', mode, 1],
                                ['!=', mode, 4],
                                ['!=', mode, 5],
                                ['!=', mode, 11],
                                ['!=', mode, 15]
                            ],
                            ['<', dlen, 64],
                            ['<', nmcu, 0],
                            ['<', stride, 8],
                            ['>', stride, 1048576],
                            ['<', roff, 0],
                            ['u>', roff, rlen],
                            ['<', poff, 0],
                            ['>', poff, 4096],
                            ['and', ['>', poff, 0], ['!=', mode, 0], ['!=', mode, 11]],
                            ['<', plen, 6144]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        'let',
                        [[nrows, i64, ['if', ['>', poff, 0], poff, 1]]],
                        [
                            'if',
                            ['!=', ['and', mode, 8], 0],
                            [
                                'if',
                                ['or', ['u>', nmcu, [udiv, stride, 48]], ['<', ['-', rlen, roff], ['*', nrows, [shl, stride, 4]]]],
                                [tailcall, "rt_prim_oob_val"]
                            ],
                            [
                                'if',
                                ['==', ['and', mode, 1], 0],
                                [
                                    'if',
                                    ['or', ['u>', nmcu, [shr, stride, 3]], ['<', ['-', rlen, roff], ['*', nrows, [shl, stride, 3]]]],
                                    [tailcall, "rt_prim_oob_val"]
                                ],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['!=', ['and', stride, 1], 0],
                                        ['u>', nmcu, [shr, stride, 4]],
                                        ['<', ['-', rlen, roff], ['*', stride, 24]]
                                    ],
                                    [tailcall, "rt_prim_oob_val"]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['==', sb, 2],
                            [
                                'call-void',
                                "rt_w1d_sb_charge",
                                ['+', 1, ['*', nrows, ['*', nmcu, ['if', ['!=', ['and', mode, 1], 0], 12, 2]]]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [
                                    in_p,
                                    i64,
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['!=', affine, 0],
                                            ['!=', sb, 2],
                                            ['!=', dw, rw],
                                            ['!=', dw, pw_v],
                                            ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                                [dp, i64, ['+', ['val->i64', out], 11]],
                                [rp, i64, ['+', ['+', ['val->i64', raw], ['if', ['!=', rstr, 0], 14, 11]], roff]],
                                [pp, i64, ['+', ['val->i64', prev], 11]],
                                [pos, i64, [zext, i64, [load, i32, ['i64->ptr', dp], 0]]],
                                [cap, i64, [zext, i64, [load, i32, ['i64->ptr', dp], 4]]],
                                [bc, i64, [zext, i64, [load, i32, ['i64->ptr', dp], 20]]],
                                [err, i64, [zext, i64, [load, i32, ['i64->ptr', dp], 24]]],
                                [is_opt, i64, ['if', ['!=', ['and', mode, 4], 0], 1, 0]],
                                [min_pos, i64, ['if', ['!=', is_opt, 0], 4160, 64]],
                                [min_rsv, i64, ['if', ['!=', is_opt, 0], 1600, 3072]],
                                [row_step, i64, ['if', ['!=', ['and', mode, 8], 0], [shl, stride, 4], [shl, stride, 3]]],
                                [ok, i64, 1],
                                [k, i64, 0]
                            ],
                            [store, i32, ['i64->ptr', dp], 56, [trunc, i32, 0]],
                            [store, i32, ['i64->ptr', dp], 60, [trunc, i32, 0]],
                            [
                                while,
                                ['<', k, 64],
                                [
                                    'let',
                                    [
                                        [zz, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', 1536, k]]]],
                                        [nz, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', 1600, k]]]]
                                    ],
                                    ['if', ['or', ['>', zz, 63], ['>', nz, 63]], ['set!', ok, 0]]
                                ],
                                ['set!', k, ['+', k, 1]]
                            ],
                            [
                                'if',
                                ['==', is_opt, 0],
                                [
                                    'if',
                                    ['<', plen, 18432],
                                    ['set!', ok, 0],
                                    [
                                        progn,
                                        ['set!', k, 0],
                                        [
                                            while,
                                            ['<', k, 1024],
                                            [
                                                'if',
                                                ['u>', [shr, [zext, i64, [load, i32, ['i64->ptr', pp], ['+', 2048, [shl, k, 2]]]], 16], 16],
                                                ['set!', ok, 0]
                                            ],
                                            ['set!', k, ['+', k, 1]]
                                        ],
                                        ['set!', k, 0],
                                        [
                                            while,
                                            ['<', k, 2048],
                                            [
                                                'if',
                                                ['u>', [shr, [zext, i64, [load, i32, ['i64->ptr', pp], ['+', 6144, [shl, k, 2]]]], 16], 10],
                                                ['set!', ok, 0]
                                            ],
                                            ['set!', k, ['+', k, 1]]
                                        ],
                                        ['set!', k, 0],
                                        [
                                            while,
                                            ['<', k, 512],
                                            [
                                                'if',
                                                ['u>', [zext, i64, [load, i32, ['i64->ptr', pp], ['+', 14340, [shl, k, 3]]]], 26],
                                                ['set!', ok, 0]
                                            ],
                                            ['set!', k, ['+', k, 1]]
                                        ],
                                        ['set!', k, 0],
                                        [
                                            while,
                                            ['<', k, 32],
                                            [
                                                'if',
                                                ['u>', [zext, i64, [load, i32, ['i64->ptr', pp], ['+', 1796, [shl, k, 3]]]], 27],
                                                ['set!', ok, 0]
                                            ],
                                            ['set!', k, ['+', k, 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['==', ok, 1],
                                    ['>', nmcu, 0],
                                    ['==', err, 0],
                                    ['<=', cap, dlen],
                                    ['>=', pos, min_pos],
                                    ['<=', pos, cap],
                                    ['>=', ['-', cap, pos], min_rsv],
                                    ['<=', bc, 31]
                                ],
                                [
                                    impl,
                                    [wasm32, [progn]],
                                    [windows, [progn]],
                                    [
                                        aarch64,
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0],
                                                ['or', ['==', mode, 0], ['==', mode, 1], ['==', mode, 11]]
                                            ],
                                            [
                                                'let',
                                                [[fbm, i64, ['or', 15, ['or', [shl, mode, 4], [shl, stride, 16]]]], [ry, i64, 0]],
                                                [
                                                    while,
                                                    ['<', ry, nrows],
                                                    [store, i32, ['i64->ptr', dp], 56, [trunc, i32, 0]],
                                                    [
                                                        'let',
                                                        [
                                                            [cp, i64, [zext, i64, [load, i32, ['i64->ptr', dp], 0]]],
                                                            [ce, i64, [zext, i64, [load, i32, ['i64->ptr', dp], 24]]]
                                                        ],
                                                        ['if', ['or', ['!=', ce, 0], ['<', ['-', cap, cp], min_rsv]], [break]]
                                                    ],
                                                    ['call-void', "rt_r5_jenc_hw", fbm, dp, ['+', rp, ['*', ry, row_step]], pp, nmcu],
                                                    [
                                                        'if',
                                                        [
                                                            'or',
                                                            ['!=', [zext, i64, [load, i32, ['i64->ptr', dp], 24]], 0],
                                                            ['<', [zext, i64, [load, i32, ['i64->ptr', dp], 56]], nmcu]
                                                        ],
                                                        [break]
                                                    ],
                                                    ['set!', ry, ['+', ry, 1]]
                                                ],
                                                [store, i32, ['i64->ptr', dp], 60, [trunc, i32, ry]]
                                            ]
                                        ]
                                    ],
                                    [
                                        portable,
                                        [
                                            'let',
                                            [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                            [
                                                'if',
                                                ['!=', ['and', fl, 4], 0],
                                                [
                                                    'let',
                                                    [[fbm, i64, ['or', 15, ['or', [shl, mode, 4], [shl, stride, 16]]]], [ry, i64, 0]],
                                                    [
                                                        while,
                                                        ['<', ry, nrows],
                                                        [store, i32, ['i64->ptr', dp], 56, [trunc, i32, 0]],
                                                        [
                                                            'let',
                                                            [
                                                                [cp, i64, [zext, i64, [load, i32, ['i64->ptr', dp], 0]]],
                                                                [ce, i64, [zext, i64, [load, i32, ['i64->ptr', dp], 24]]]
                                                            ],
                                                            ['if', ['or', ['!=', ce, 0], ['<', ['-', cap, cp], min_rsv]], [break]]
                                                        ],
                                                        ['call-void', "rt_r5_png_unfilter_hw", fbm, dp, ['+', rp, ['*', ry, row_step]], pp, nmcu],
                                                        [
                                                            'if',
                                                            [
                                                                'or',
                                                                ['!=', [zext, i64, [load, i32, ['i64->ptr', dp], 24]], 0],
                                                                ['<', [zext, i64, [load, i32, ['i64->ptr', dp], 56]], nmcu]
                                                            ],
                                                            [break]
                                                        ],
                                                        ['set!', ry, ['+', ry, 1]]
                                                    ],
                                                    [store, i32, ['i64->ptr', dp], 60, [trunc, i32, ry]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Checked fused Baseline 4:2:0 JPEG Huffman + pure-VEX AVX2 IDCT MCU-row decoder (flt 16).
%% Writes Y(16*pw) | Cb(8*cw) | Cr(8*cw) directly into dst[doff..] and updates 64B state at dst[poff..poff+64).
%% Rolls back cleanly to exact MCU boundary on markers, EOF, invalid codes, or |c|>1023 so Alien fallback is bit-exact.
% local
xa_air_rt_w1r5_jpeg_dec_ext_routine() ->
    [
        routine,
        "rt_w1r5_jpeg_dec_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw_v, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw_v, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw_v], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", pw_v]
            ],
            [
                'let',
                [[rtg, i64, ['and', rw, 7]]],
                [
                    'if',
                    [
                        'and',
                        ['!=', rtg, 2],
                        ['or', ['!=', rtg, 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]]
                    ],
                    [tailcall, "rt_err_type_val"]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', ['val->i64', flt_v], ['val->i64', bpp_v]], 7], 0],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'if',
                    [
                        '!=',
                        [
                            'and',
                            [
                                'or',
                                ['val->i64', doff_v],
                                ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                            ],
                            7
                        ],
                        0
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let*',
                    [
                        [mode, i64, [sar, ['val->i64', bpp_v], 3]],
                        [pw, i64, [sar, ['val->i64', doff_v], 3]],
                        [send, i64, [sar, ['val->i64', roff_v], 3]],
                        [st_off, i64, [sar, ['val->i64', poff_v], 3]],
                        [nmcu, i64, [sar, ['val->i64', rb_v], 3]],
                        [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                        [plen, i64, [load, i64, ['i64->ptr', pw_v], 3]],
                        [
                            rlen,
                            i64,
                            ['if', ['==', rtg, 2], [load, i64, ['i64->ptr', rw], 6], [load, i64, ['i64->ptr', rw], 3]]
                        ],
                        [sb, i64, ['tc-load', sandbox]]
                    ],
                    ['if', ['u>', mode, 3], [tailcall, "rt_prim_oob_val"]],
                    [
                        'let*',
                        [
                            [sh, i64, ['-', 4, mode]],
                            [ms, i64, [shl, 1, sh]],
                            [min_st, i64, ['if', ['==', mode, 0], ['*', pw, 24], ['*', pw, ['*', 3, ms]]]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['<', pw, ms],
                                ['>', pw, 1048576],
                                ['!=', ['and', pw, ['-', ms, 1]], 0],
                                ['<', nmcu, 0],
                                ['u>', nmcu, [shr, pw, sh]],
                                ['u>', send, rlen],
                                ['u>', st_off, dlen],
                                ['u<', ['-', dlen, st_off], 64],
                                ['<', st_off, min_st],
                                ['<', plen, 19456]
                            ],
                            [tailcall, "rt_prim_oob_val"]
                        ]
                    ],
                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, ['*', nmcu, 12]]]],
                    [
                        'let*',
                        [
                            [
                                in_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', affine, 0],
                                        ['!=', sb, 2],
                                        ['!=', dw, pw_v],
                                        ['or', ['!=', rtg, 5], ['!=', dw, rw]],
                                        ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                            [dp, i64, ['+', ['val->i64', out], 11]],
                            [rp, i64, ['+', ['val->i64', raw], ['if', ['==', rtg, 2], 14, 11]]],
                            [pp, i64, ['+', ['val->i64', prev], 11]],
                            [pos, i64, [load, i64, ['i64->ptr', dp], st_off]],
                            [bc, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 16]]],
                            [ok, i64, 1],
                            [k, i64, 0]
                        ],
                        [store, i64, ['i64->ptr', dp], ['+', st_off, 48], 0],
                        [store, i64, ['i64->ptr', dp], ['+', st_off, 56], 0],
                        [
                            while,
                            ['<', k, 128],
                            [
                                'let',
                                [[bo, i64, ['and', [zext, i64, [load, i32, ['i64->ptr', pp], ['+', 16384, [shl, k, 2]]]], 65535]]],
                                ['if', ['or', ['>', bo, 126], ['!=', ['and', bo, 1], 0]], ['set!', ok, 0]]
                            ],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['==', ok, 1],
                                ['>', nmcu, 0],
                                ['>=', pos, 0],
                                ['<=', pos, send],
                                ['>=', bc, 0],
                                ['<=', bc, 63]
                            ],
                            [
                                impl,
                                [wasm32, [progn]],
                                [windows, [progn]],
                                [
                                    aarch64,
                                    [
                                        'if',
                                        ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', dp], ['+', st_off, 56], send],
                                            [
                                                'let',
                                                [[fbm, i64, ['or', 15, ['or', 32, ['or', [shl, mode, 12], ['or', [shl, pw, 16], [shl, nmcu, 40]]]]]]],
                                                ['call-void', "rt_r5_jdec_hw", fbm, dp, rp, pp, st_off]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    portable,
                                    [
                                        'let',
                                        [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                        [
                                            'if',
                                            ['!=', ['and', fl, 4], 0],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', dp], ['+', st_off, 56], send],
                                                [
                                                    'let',
                                                    [[fbm, i64, ['or', 15, ['or', 32, ['or', [shl, mode, 12], ['or', [shl, pw, 16], [shl, nmcu, 40]]]]]]],
                                                    ['call-void', "rt_r5_png_unfilter_hw", fbm, dp, rp, pp, st_off]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Checked R5 VP8L whole-image zero-copy pixel-stream decoder entrypoint (flt=17):
%% dst=pix_u8 (!u8-vec, pixels|cc|80B state at doff), raw=s (str), roff=send, prev=all_vtabs (u8-vec), poff=vtabs_off.
% local
xa_air_rt_w1r5_vp8l_dec_ext_routine() ->
    [
        routine,
        "rt_w1r5_vp8l_dec_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", pw]
            ],
            ['if', ['!=', ['and', rw, 7], 2], [tailcall, "rt_err_type_val"]],
            [
                'if',
                [
                    '!=',
                    [
                        'and',
                        [
                            'or',
                            ['val->i64', bpp_v],
                            ['or', ['val->i64', doff_v], ['or', ['val->i64', roff_v], ['val->i64', poff_v]]]
                        ],
                        7
                    ],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [st_off, i64, [sar, ['val->i64', doff_v], 3]],
                    [send, i64, [sar, ['val->i64', roff_v], 3]],
                    [vtabs_off, i64, [sar, ['val->i64', poff_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [rlen, i64, [load, i64, ['i64->ptr', rw], 6]],
                    [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', dlen, 80],
                        ['u>', st_off, ['-', dlen, 80]],
                        ['<', send, 16],
                        ['u>', send, rlen],
                        ['u>', send, 134217728],
                        ['<', plen, 128],
                        ['u>', vtabs_off, plen]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", 32]],
                [
                    'let*',
                    [
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                ['and', ['!=', affine, 0], ['!=', sb, 2], ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                        [dp, i64, ['+', ['val->i64', out], 11]],
                        [rp, i64, ['+', ['val->i64', raw], 14]],
                        [pp, i64, ['+', ['val->i64', prev], 11]],
                        [p0, i64, [load, i64, ['i64->ptr', dp], st_off]],
                        [i0, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 8]]],
                        [x0, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 16]]],
                        [y0, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 24]]],
                        [n0, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 32]]],
                        [cb0, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 40]]],
                        [w0, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 48]]],
                        [sh0, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 56]]],
                        [str0, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 64]]],
                        [cnt, i64, [zext, i64, [load, i32, ['i64->ptr', pp], 120]]],
                        [moff, i64, [zext, i64, [load, i32, ['i64->ptr', pp], 124]]],
                        [cc_sz, i64, ['if', ['>', cb0, 0], [shl, 1, cb0], 0]]
                    ],
                    [store, i64, ['i64->ptr', dp], ['+', st_off, 72], 0],
                    [
                        'if',
                        [
                            'or',
                            ['<', cnt, 1],
                            ['u>', cnt, 512],
                            ['u>', cb0, 11],
                            ['u>', n0, 16777216],
                            ['<', w0, 1],
                            ['u>', w0, 16384],
                            ['and', ['!=', sh0, 0], ['or', ['<', sh0, 2], ['u>', sh0, 9]]],
                            ['u>', ['+', n0, cc_sz], [shr, st_off, 2]],
                            ['u>', i0, n0],
                            ['u>=', x0, w0],
                            ['<', y0, 0],
                            ['u>', y0, [udiv, n0, w0]],
                            ['!=', ['+', ['*', y0, w0], x0], i0],
                            ['<', p0, 0],
                            ['u>', p0, [shl, ['-', send, 16], 3]],
                            ['!=', moff, ['+', 128, [shl, cnt, 3]]],
                            ['u>', moff, vtabs_off],
                            ['u>', ['*', cnt, 20480], ['-', plen, vtabs_off]]
                        ],
                        [ret, out]
                    ],
                    [
                        'if',
                        ['!=', sh0, 0],
                        [
                            'let*',
                            [
                                [h0, i64, [udiv, n0, w0]],
                                [ew, i64, [shr, ['+', w0, ['-', [shl, 1, sh0], 1]], sh0]],
                                [eh, i64, [shr, ['+', h0, ['-', [shl, 1, sh0], 1]], sh0]]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['!=', str0, ew],
                                    ['!=', ['*', h0, w0], n0],
                                    ['u>', [shl, ['*', ew, eh], 2], ['-', vtabs_off, moff]]
                                ],
                                [ret, out]
                            ]
                        ]
                    ],
                    [
                        impl,
                        [wasm32, [progn]],
                        [windows, [progn]],
                        [aarch64, [progn]],
                        [
                            portable,
                            [
                                'let',
                                [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                [
                                    'if',
                                    ['!=', ['and', fl, 12], 0],
                                    [
                                        'let*',
                                        [
                                            [sec_off, i64, ['+', vtabs_off, ['*', cnt, 20480]]],
                                            [sec_len, i64, [shr, ['-', plen, sec_off], 2]]
                                        ],
                                        [store, i64, ['i64->ptr', dp], ['+', st_off, 72], ['or', vtabs_off, [shl, sec_len, 32]]],
                                        [
                                            'let',
                                            [[fbm, i64, ['or', 15, ['or', 48, [shl, send, 8]]]]],
                                            ['call-void', "rt_r5_png_unfilter_hw", fbm, dp, rp, pp, st_off]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Checked in-place VP8L inverse transform on !u8-vec (flt=18, bpp=op 0..14): reuses rt_r5_vp8l_xform_hw directly.
%% dst=!u8-vec (4B/px), doff=px_off, prev=u8-vec or i32-vec (4B/px), poff=px_off, rb=px_count.
% local
xa_air_rt_w1r5_vp8l_xform_u8_routine() ->
    [
        routine,
        "rt_w1r5_vp8l_xform_u8_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'let',
                [[rtg, i64, ['and', rw, 7]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', rtg, 5],
                        [
                            'and',
                            ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 184],
                            ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]
                        ]
                    ],
                    [tailcall, "rt_err_type_val"]
                ],
                [
                    'if',
                    [
                        '!=',
                        [
                            'and',
                            [
                                'or',
                                ['val->i64', bpp_v],
                                ['or', ['val->i64', doff_v], ['or', ['val->i64', roff_v], ['val->i64', rb_v]]]
                            ],
                            7
                        ],
                        0
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let*',
                    [
                        [op, i64, [sar, ['val->i64', bpp_v], 3]],
                        [doff, i64, [sar, ['val->i64', doff_v], 3]],
                        [poff, i64, [sar, ['val->i64', roff_v], 3]],
                        [px, i64, [sar, ['val->i64', rb_v], 3]],
                        [dlen, i64, [shr, [load, i64, ['i64->ptr', dw], 3], 2]],
                        [
                            plen,
                            i64,
                            [
                                'if',
                                ['==', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248],
                                [shr, [load, i64, ['i64->ptr', rw], 3], 2],
                                [load, i64, ['i64->ptr', rw], 3]
                            ]
                        ],
                        [sb, i64, ['tc-load', sandbox]]
                    ],
                    [
                        'if',
                        ['or', ['u>', op, 14], ['u>', doff, dlen], ['u>', px, ['-', dlen, doff]], ['u>', poff, plen]],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    ['if', ['==', px, 0], [ret, dst]],
                    [
                        'let',
                        [
                            [
                                rd_l,
                                i64,
                                [
                                    'if',
                                    [
                                        'or',
                                        ['==', op, 1],
                                        ['==', op, 5],
                                        ['==', op, 6],
                                        ['==', op, 7],
                                        ['==', op, 10],
                                        ['==', op, 11],
                                        ['==', op, 12],
                                        ['==', op, 13]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [pspan, i64, 0]
                        ],
                        ['if', ['and', ['!=', rd_l, 0], ['<', doff, 1]], [tailcall, "rt_prim_oob_val"]],
                        [
                            'if',
                            ['==', op, 14],
                            [progn, ['if', ['u>=', poff, plen], [tailcall, "rt_prim_oob_val"]], ['set!', pspan, 1]],
                            [
                                'if',
                                ['or', ['==', op, 4], ['==', op, 6]],
                                [progn, ['if', ['u>', px, ['-', plen, poff]], [tailcall, "rt_prim_oob_val"]], ['set!', pspan, px]],
                                [
                                    'if',
                                    ['or', ['==', op, 2], ['==', op, 7], ['==', op, 8], ['==', op, 11], ['==', op, 12], ['==', op, 13]],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['or', ['u>=', poff, plen], ['u>', px, ['-', ['-', plen, poff], 1]]],
                                            [tailcall, "rt_prim_oob_val"]
                                        ],
                                        ['set!', pspan, ['+', px, 1]]
                                    ],
                                    [
                                        'if',
                                        ['or', ['==', op, 3], ['==', op, 5], ['==', op, 9], ['==', op, 10]],
                                        [
                                            progn,
                                            [
                                                'if',
                                                ['or', ['<', plen, 2], ['u>', poff, ['-', plen, 2]], ['u>', px, ['-', ['-', plen, 2], poff]]],
                                                [tailcall, "rt_prim_oob_val"]
                                            ],
                                            ['set!', pspan, ['+', px, 2]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, px, 4]]]],
                        [
                            'let*',
                            [
                                [
                                    p_ov,
                                    i64,
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['>', pspan, 0],
                                            ['==', dw, rw],
                                            [
                                                'or',
                                                ['and', ['u<', poff, doff], ['u<', ['-', doff, poff], pspan]],
                                                ['and', ['u<=', doff, poff], ['u<', ['-', poff, doff], px]]
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    in_p,
                                    i64,
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['!=', affine, 0],
                                            ['!=', sb, 2],
                                            ['==', p_ov, 0],
                                            ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    out,
                                    val,
                                    ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, [load, i64, ['i64->ptr', dw], 3], sb]]
                                ],
                                [dp, i64, ['+', ['+', ['val->i64', out], 11], [shl, doff, 2]]],
                                [pp, i64, ['+', ['+', ['val->i64', raw], 11], [shl, poff, 2]]],
                                [done, i64, 0]
                            ],
                            [
                                impl,
                                [wasm32, [progn]],
                                [windows, [progn]],
                                [
                                    aarch64,
                                    [
                                        'if',
                                        ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0],
                                        [
                                            'let',
                                            [[hd, i64, [call, "rt_r5_vp8l_xform_hw", ['or', op, 256], dp, pp, px]]],
                                            ['if', ['>', hd, 0], ['set!', done, hd]]
                                        ]
                                    ]
                                ],
                                [
                                    portable,
                                    [
                                        'let',
                                        [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                        [
                                            'if',
                                            ['!=', ['and', fl, 12], 0],
                                            [
                                                'let*',
                                                [
                                                    [hm, i64, ['if', ['!=', ['and', fl, 4], 0], 2, 1]],
                                                    [hd, i64, [call, "rt_r5_vp8l_xform_hw", ['or', op, [shl, hm, 8]], dp, pp, px]]
                                                ],
                                                ['if', ['>', hd, 0], ['set!', done, hd]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['<', done, px],
                                [
                                    'call-void',
                                    "rt_w1r5_vp8l_xform_sw",
                                    op,
                                    ['+', dp, [shl, done, 2]],
                                    ['if', ['==', op, 14], pp, ['+', pp, [shl, done, 2]]],
                                    ['-', px, done]
                                ]
                            ],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Progressive 4:2:0 interleaved DC First/Refine helper (flt 19 mode 3).
% local
xa_air_rt_w1r5_jpeg_prog_dc_routine() ->
    [
        routine,
        "rt_w1r5_jpeg_prog_dc",
        [[dst, val], [doff, i64], [raw, val], [roff, i64], [prev, val], [poff, i64], [affine, i64]],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]],
            ['if', ['!=', ['and', rw, 7], 2], [tailcall, "rt_err_type_val"]],
            [
                'let',
                [
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [rlen, i64, [load, i64, ['i64->ptr', rw], 6]],
                    [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', dlen, 64],
                        ['u>', doff, ['-', dlen, 64]],
                        ['<', roff, 0],
                        ['u>', roff, rlen],
                        ['u>', roff, 134217728],
                        ['!=', poff, 0],
                        ['<', plen, 9216]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", 64]],
                [
                    'let*',
                    [
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', affine, 0],
                                    ['!=', sb, 2],
                                    ['!=', dw, pw],
                                    ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                        [dp, i64, ['+', ['val->i64', out], 11]],
                        [rp, i64, ['+', ['val->i64', raw], 14]],
                        [pp, i64, ['+', ['val->i64', prev], 11]],
                        [pos0, i64, [load, i64, ['i64->ptr', dp], doff]],
                        [al0, i64, [load, i64, ['i64->ptr', dp], ['+', doff, 16]]],
                        [gm, i64, [load, i64, ['i64->ptr', dp], ['+', doff, 24]]],
                        [mc, i64, ['and', gm, 65535]],
                        [mr, i64, ['and', [shr, gm, 16], 65535]],
                        [bw0, i64, ['and', [shr, gm, 32], 65535]],
                        [bw1, i64, ['and', [shr, gm, 48], 65535]],
                        [off1, i64, [load, i64, ['i64->ptr', dp], ['+', doff, 32]]],
                        [off2, i64, [load, i64, ['i64->ptr', dp], ['+', doff, 40]]],
                        [ny_b, i64, [shl, ['*', ['*', mr, 2], bw0], 1]],
                        [nc_b, i64, [shl, ['*', mr, bw1], 1]]
                    ],
                    [store, i64, ['i64->ptr', dp], ['+', doff, 56], 0],
                    [
                        'if',
                        [
                            'and',
                            ['>=', pos0, 0],
                            ['<=', pos0, roff],
                            ['>=', al0, 0],
                            ['<=', al0, 13],
                            ['>=', mc, 1],
                            ['>=', mr, 1],
                            ['>=', bw0, [shl, mc, 1]],
                            ['>=', bw1, mc],
                            ['u<=', ny_b, off1],
                            ['u<=', off1, off2],
                            ['u<=', nc_b, ['-', off2, off1]],
                            ['u<=', off2, doff],
                            ['u<=', nc_b, ['-', doff, off2]]
                        ],
                        [
                            impl,
                            [wasm32, [progn]],
                            [windows, [progn]],
                            [aarch64, [progn]],
                            [
                                portable,
                                [
                                    'let',
                                    [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                    [
                                        'if',
                                        ['!=', ['and', fl, 12], 0],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', dp], ['+', doff, 56], roff],
                                            [
                                                'let',
                                                [[fbm, i64, ['or', 15, [shl, 9, 4]]]],
                                                ['call-void', "rt_r5_png_unfilter_hw", fbm, dp, rp, pp, doff]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Progressive DC scatter helper (flt 19 mode 4): scatters s16[rb] from raw[roff..] into dst[0,128,...].
% local
xa_air_rt_w1r5_jpeg_prog_dc_sc_routine() ->
    [
        routine,
        "rt_w1r5_jpeg_prog_dc_sc",
        [[dst, val], [doff, i64], [raw, val], [roff, i64], [poff, i64], [rb, i64], [affine, i64]],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]]],
            [
                'if',
                ['or', ['!=', ['and', rw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]],
                [tailcall, "rt_err_type_val"]
            ],
            [
                'let',
                [
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [rlen, i64, [load, i64, ['i64->ptr', rw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', doff, 0],
                        ['<', rb, 0],
                        ['u>', rb, 1048576],
                        ['u>', roff, rlen],
                        ['u>', [shl, rb, 1], ['-', rlen, roff]],
                        ['u>', [shl, rb, 7], dlen]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, rb, 6]]]],
                [
                    'let*',
                    [
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', affine, 0],
                                    ['!=', sb, 2],
                                    ['!=', dw, rw],
                                    ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                        [dp, i64, ['+', ['val->i64', out], 11]],
                        [rp, i64, ['+', ['+', ['val->i64', raw], 11], roff]],
                        [k, i64, 0]
                    ],
                    [
                        'if',
                        ['==', poff, 0],
                        [
                            while,
                            ['<', k, rb],
                            [store, i16, ['i64->ptr', dp], [shl, k, 7], [load, i16, ['i64->ptr', rp], [shl, k, 1]]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [
                            while,
                            ['<', k, rb],
                            [
                                'let*',
                                [
                                    [o, i64, [shl, k, 7]],
                                    [cur, i64, [zext, i64, [load, i16, ['i64->ptr', dp], o]]],
                                    [add, i64, [zext, i64, [load, i16, ['i64->ptr', rp], [shl, k, 1]]]]
                                ],
                                ['if', ['!=', add, 0], [store, i16, ['i64->ptr', dp], o, [trunc, i16, ['or', cur, add]]]]
                            ],
                            ['set!', k, ['+', k, 1]]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Progressive s16 dequant range checker helper (flt 19 mode 5): verifies -1024 <= c*q <= 1023 on all non-DC-only blocks in AVX2!
% local
xa_air_rt_w1r5_jpeg_prog_safe_routine() ->
    [
        routine,
        "rt_w1r5_jpeg_prog_safe",
        [[dst, val], [raw, val], [prev, val], [nblks, i64], [affine, i64]],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', rw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]],
                [tailcall, "rt_err_type_val"]
            ],
            [
                'let',
                [
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [rlen, i64, [load, i64, ['i64->ptr', rw], 3]],
                    [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', dlen, 8],
                        ['<', plen, 128],
                        ['<', nblks, 0],
                        ['u>', nblks, 1048576],
                        ['u>', [shl, nblks, 7], rlen]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, nblks, 5]]]],
                [
                    'let*',
                    [
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', affine, 0],
                                    ['!=', sb, 2],
                                    ['!=', dw, rw],
                                    ['!=', dw, pw],
                                    ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                        [dp, i64, ['+', ['val->i64', out], 11]],
                        [rp, i64, ['+', ['val->i64', raw], 11]],
                        [pp, i64, ['+', ['val->i64', prev], 11]]
                    ],
                    [store, i8, ['i64->ptr', dp], 0, [trunc, i8, 0]],
                    [
                        impl,
                        [wasm32, [progn]],
                        [windows, [progn]],
                        [aarch64, [progn]],
                        [
                            portable,
                            [
                                'let',
                                [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                [
                                    'if',
                                    ['!=', ['and', fl, 4], 0],
                                    ['call-void', "rt_r5_png_unfilter_hw", ['or', 15, [shl, 10, 4]], dp, rp, pp, nblks]
                                ]
                            ]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Checked R5 Progressive JPEG AC First (mode 0), AC Refine (mode 1), Strip IDCT (mode 2), DC (mode 3/4), SafeChk (mode 5) (flt 19).
% local
xa_air_rt_w1r5_jpeg_prog_ext_routine() ->
    [
        routine,
        "rt_w1r5_jpeg_prog_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", pw]
            ],
            [
                'if',
                [
                    '!=',
                    [
                        'and',
                        [
                            'or',
                            ['val->i64', bpp_v],
                            [
                                'or',
                                ['val->i64', doff_v],
                                ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [mode, i64, [sar, ['val->i64', bpp_v], 3]],
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [roff, i64, [sar, ['val->i64', roff_v], 3]],
                    [poff, i64, [sar, ['val->i64', poff_v], 3]],
                    [rb, i64, [sar, ['val->i64', rb_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                ['if', ['u>', mode, 5], [tailcall, "rt_prim_oob_val"]],
                ['if', ['==', mode, 5], [tailcall, "rt_w1r5_jpeg_prog_safe", dst, raw, prev, rb, affine]],
                [
                    'if',
                    ['==', mode, 3],
                    [tailcall, "rt_w1r5_jpeg_prog_dc", dst, doff, raw, roff, prev, poff, affine]
                ],
                [
                    'if',
                    ['==', mode, 4],
                    [tailcall, "rt_w1r5_jpeg_prog_dc_sc", dst, doff, raw, roff, poff, rb, affine]
                ],
                [
                    'if',
                    ['==', mode, 2],
                    [
                        'let',
                        [[rtg, i64, ['and', rw, 7]]],
                        [
                            'if',
                            [
                                'or',
                                ['!=', rtg, 5],
                                [
                                    'and',
                                    ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248],
                                    ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 184]
                                ]
                            ],
                            [tailcall, "rt_err_type_val"]
                        ],
                        [
                            'let*',
                            [
                                [
                                    rbytes,
                                    i64,
                                    [
                                        'if',
                                        ['==', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248],
                                        [load, i64, ['i64->ptr', rw], 3],
                                        [shl, [load, i64, ['i64->ptr', rw], 3], 2]
                                    ]
                                ],
                                [bw, i64, doff],
                                [by0, i64, roff],
                                [nrows, i64, rb],
                                [dst_off, i64, poff]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['<', bw, 1],
                                    ['u>', bw, 4096],
                                    ['<', nrows, 1],
                                    ['u>', nrows, 4096],
                                    ['<', by0, 0],
                                    ['u>', by0, 65536],
                                    ['<', plen, 192],
                                    ['<', dst_off, 0],
                                    ['u>', dst_off, dlen],
                                    ['u>', ['*', ['*', bw, nrows], 64], ['-', dlen, dst_off]],
                                    ['u>', ['*', ['*', ['+', by0, nrows], bw], 128], rbytes]
                                ],
                                [tailcall, "rt_prim_oob_val"]
                            ],
                            [
                                'let',
                                [[k, i64, 0], [ok, i64, 1]],
                                [
                                    while,
                                    ['<', k, 64],
                                    [
                                        'if',
                                        ['u>', [zext, i64, [load, i8, ['i64->ptr', ['+', pw, 11]], ['+', 128, k]]], 63],
                                        ['set!', ok, 0]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                ['if', ['==', ok, 0], [tailcall, "rt_prim_oob_val"]]
                            ],
                            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, ['*', bw, nrows]]]],
                            [
                                'let*',
                                [
                                    [
                                        in_p,
                                        i64,
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['!=', affine, 0],
                                                ['!=', sb, 2],
                                                ['!=', dw, rw],
                                                ['!=', dw, pw],
                                                ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                                    [dp, i64, ['+', ['+', ['val->i64', out], 11], dst_off]],
                                    [rp, i64, ['+', ['+', ['val->i64', raw], 11], [shl, ['*', by0, bw], 7]]],
                                    [pp, i64, ['+', ['val->i64', prev], 11]]
                                ],
                                [
                                    impl,
                                    [wasm32, [progn]],
                                    [windows, [progn]],
                                    [aarch64, [progn]],
                                    [
                                        portable,
                                        [
                                            'let',
                                            [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                            [
                                                'if',
                                                ['!=', ['and', fl, 4], 0],
                                                [
                                                    'let',
                                                    [[fbm, i64, ['or', 15, ['or', 128, [shl, bw, 8]]]]],
                                                    ['call-void', "rt_r5_png_unfilter_hw", fbm, dp, rp, pp, nrows]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [ret, out]
                            ]
                        ]
                    ],
                    [
                        progn,
                        ['if', ['!=', ['and', rw, 7], 2], [tailcall, "rt_err_type_val"]],
                        [
                            'let',
                            [[rlen, i64, [load, i64, ['i64->ptr', rw], 6]], [st_off, i64, doff], [send, i64, roff]],
                            [
                                'if',
                                [
                                    'or',
                                    ['<', dlen, 64],
                                    ['u>', st_off, ['-', dlen, 64]],
                                    ['<', send, 0],
                                    ['u>', send, rlen],
                                    ['u>', send, 134217728],
                                    ['!=', poff, 0],
                                    ['<', plen, 4608]
                                ],
                                [tailcall, "rt_prim_oob_val"]
                            ],
                            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", 32]],
                            [
                                'let*',
                                [
                                    [
                                        in_p,
                                        i64,
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['!=', affine, 0],
                                                ['!=', sb, 2],
                                                ['!=', dw, pw],
                                                ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                                    [dp, i64, ['+', ['val->i64', out], 11]],
                                    [rp, i64, ['+', ['val->i64', raw], 14]],
                                    [pp, i64, ['+', ['val->i64', prev], 11]],
                                    [pos0, i64, [load, i64, ['i64->ptr', dp], st_off]],
                                    [bc0, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 16]]],
                                    [blk0, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 24]]],
                                    [nblks, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 32]]],
                                    [eb0, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 40]]],
                                    [prm, i64, [load, i64, ['i64->ptr', dp], ['+', st_off, 48]]],
                                    [ss, i64, ['and', prm, 63]],
                                    [se, i64, ['and', [shr, prm, 8], 63]],
                                    [al, i64, ['and', [shr, prm, 16], 15]],
                                    [bw, i64, ['and', [shr, prm, 24], 65535]],
                                    [cbw, i64, ['and', [shr, prm, 40], 65535]]
                                ],
                                [store, i64, ['i64->ptr', dp], ['+', st_off, 56], 0],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['<', pos0, 0],
                                        ['u>', pos0, send],
                                        ['u>', bc0, 63],
                                        ['<', nblks, 1],
                                        ['u>', nblks, 16777216],
                                        ['<', blk0, 0],
                                        ['u>', blk0, nblks],
                                        ['<', eb0, 0],
                                        ['<', ss, 1],
                                        ['>', ss, se],
                                        ['>', se, 63],
                                        ['>', al, 13],
                                        ['<', bw, 1],
                                        ['<', cbw, 1],
                                        ['>', cbw, bw]
                                    ],
                                    [ret, out]
                                ],
                                [
                                    'let',
                                    [[cbh, i64, [udiv, ['+', nblks, ['-', cbw, 1]], cbw]]],
                                    ['if', ['u>', ['*', cbh, bw], [shr, st_off, 7]], [ret, out]]
                                ],
                                [
                                    impl,
                                    [wasm32, [progn]],
                                    [windows, [progn]],
                                    [aarch64, [progn]],
                                    [
                                        portable,
                                        [
                                            'let',
                                            [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                            [
                                                'if',
                                                ['!=', ['and', fl, 12], 0],
                                                [
                                                    'let',
                                                    [[fbm, i64, ['or', 15, ['or', [shl, ['+', 6, mode], 4], [shl, send, 8]]]]],
                                                    ['call-void', "rt_r5_png_unfilter_hw", fbm, dp, rp, pp, st_off]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [ret, out]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Whole-plane (rb==0) or single-row sliding-window (rb==1 no-top, rb==2 has-top at slot 1) normal VP8 loop filter (flt=20 mode=7).
% local
xa_air_rt_w1r5_vp8_lpf_plane_routine() ->
    [
        routine,
        "rt_w1r5_vp8_lpf_plane",
        [[dst, val], [is_y, i64], [raw, val], [mbw, i64], [mbh, i64], [rb, i64], [affine, i64]],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]]],
            [
                'if',
                ['or', ['!=', ['and', rw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]],
                [tailcall, "rt_err_type_val"]
            ],
            [
                'let*',
                [
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [rlen, i64, [load, i64, ['i64->ptr', rw], 3]],
                    [sb, i64, ['tc-load', sandbox]],
                    [paired, i64, ['if', ['>=', is_y, 2], 1, 0]],
                    [uv_in_yuv, i64, ['if', ['==', is_y, 3], 1, 0]],
                    [sz, i64, ['if', ['==', is_y, 1], 16, 8]],
                    [st, i64, ['*', mbw, sz]],
                    [s4, i64, [shl, st, 2]],
                    [sl_mode, i64, ['if', ['!=', rb, 0], 1, 0]],
                    [rows, i64, ['if', ['!=', sl_mode, 0], 1, mbh]],
                    [base_off, i64, ['if', ['!=', uv_in_yuv, 0], ['*', 96, st], 0]],
                    [need_rows, i64, ['if', ['!=', paired, 0], 6, ['if', ['!=', sl_mode, 0], 2, mbh]]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['u>', rb, 2],
                        ['u>', is_y, 3],
                        ['and', ['!=', paired, 0], ['==', sl_mode, 0]],
                        ['<', mbw, 1],
                        ['u>', mbw, 1024],
                        ['<', rows, 1],
                        ['u>', rows, 1024],
                        ['u>', [shl, ['*', mbw, rows], 2], rlen],
                        ['u>', ['+', base_off, ['*', ['*', need_rows, sz], st]], dlen]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, ['*', mbw, rows]]]],
                [
                    'let*',
                    [
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', affine, 0],
                                    ['!=', sb, 2],
                                    ['!=', dw, rw],
                                    ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                        [dp_b, i64, ['+', ['+', ['val->i64', out], 11], base_off]],
                        [mp_b, i64, ['+', ['val->i64', raw], 11]],
                        [use_hw, i64, 0],
                        [pl_i, i64, 0],
                        [n_pl, i64, ['if', ['!=', paired, 0], 2, 1]]
                    ],
                    [
                        impl,
                        [wasm32, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0], ['set!', use_hw, 1]]],
                        [windows, [progn]],
                        [aarch64, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_hw, 1]]],
                        [
                            portable,
                            [
                                'let',
                                [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                [
                                    'if',
                                    ['!=', ['and', fl, 4], 0],
                                    ['set!', use_hw, 2],
                                    ['if', ['!=', ['and', fl, 8], 0], ['set!', use_hw, 1]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['!=', use_hw, 0],
                        [
                            impl,
                            [wasm32, [progn]],
                            [windows, [progn]],
                            [
                                aarch64,
                                [
                                    'let*',
                                    [
                                        [ft, i64, ['if', ['==', rb, 2], 1, 0]],
                                        [base_p, i64, ['if', ['!=', sl_mode, 0], ['+', dp_b, ['*', sz, st]], dp_b]],
                                        [
                                            cmd,
                                            i64,
                                            [
                                                'or',
                                                720896,
                                                [
                                                    'or',
                                                    [shl, ['if', ['==', is_y, 1], 1, 0], 20],
                                                    ['or', [shl, mbw, 21], ['or', [shl, rows, 32], ['or', [shl, ft, 43], [shl, paired, 44]]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['call-void', "rt_r5_vp8_lpf_hw", cmd, base_p, st, mp_b],
                                    [ret, out]
                                ]
                            ],
                            [
                                portable,
                                [
                                    'let*',
                                    [
                                        [ft, i64, ['if', ['==', rb, 2], 1, 0]],
                                        [base_p, i64, ['if', ['!=', sl_mode, 0], ['+', dp_b, ['*', sz, st]], dp_b]],
                                        [
                                            cmd,
                                            i64,
                                            [
                                                'or',
                                                720896,
                                                [
                                                    'or',
                                                    [shl, ['if', ['==', is_y, 1], 1, 0], 20],
                                                    ['or', [shl, mbw, 21], ['or', [shl, rows, 32], ['or', [shl, ft, 43], [shl, paired, 44]]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['call-void', "rt_r5_vp8_lpf_hw", cmd, base_p, st, mp_b],
                                    [ret, out]
                                ]
                            ]
                        ]
                    ],
                    [
                        while,
                        ['<', pl_i, n_pl],
                        [
                            'let',
                            [[mby, i64, 0], [pl_off, i64, ['*', ['*', ['*', pl_i, 3], sz], st]]],
                            [
                                while,
                                ['<', mby, rows],
                                [
                                    'let',
                                    [
                                        [mbx, i64, 0],
                                        [row_p, i64, ['+', ['+', dp_b, pl_off], ['*', ['*', ['if', ['!=', sl_mode, 0], 1, mby], sz], st]]],
                                        [do_top, i64, ['if', ['!=', sl_mode, 0], ['if', ['==', rb, 2], 1, 0], ['if', ['>', mby, 0], 1, 0]]],
                                        [hm, i64, [shl, use_hw, 12]],
                                        [sc, i64, [shl, sz, 4]]
                                    ],
                                    [
                                        while,
                                        ['<', mbx, mbw],
                                        [
                                            'let*',
                                            [
                                                [mi, i64, [shl, ['+', ['*', mby, mbw], mbx], 2]],
                                                [lvl, i64, [zext, i64, [load, i8, ['i64->ptr', mp_b], mi]]]
                                            ],
                                            [
                                                'if',
                                                ['!=', lvl, 0],
                                                [
                                                    'let*',
                                                    [
                                                        [il, i64, [zext, i64, [load, i8, ['i64->ptr', mp_b], ['+', mi, 1]]]],
                                                        [hev, i64, [zext, i64, [load, i8, ['i64->ptr', mp_b], ['+', mi, 2]]]],
                                                        [sk, i64, [zext, i64, [load, i8, ['i64->ptr', mp_b], ['+', mi, 3]]]],
                                                        [blim, i64, ['+', [shl, lvl, 1], il]],
                                                        [mb_blh, i64, ['or', [shl, ['+', blim, 4], 16], ['or', [shl, il, 8], hev]]],
                                                        [in_blh, i64, ['or', [shl, blim, 16], ['or', [shl, il, 8], hev]]],
                                                        [p, i64, ['+', row_p, ['*', mbx, sz]]]
                                                    ],
                                                    [
                                                        'if',
                                                        ['!=', use_hw, 0],
                                                        [
                                                            progn,
                                                            ['if', ['>', mbx, 0], ['call-void', "rt_r5_vp8_lpf_hw", ['or', hm, ['or', 1, sc]], p, st, mb_blh]],
                                                            [
                                                                'if',
                                                                ['==', sk, 0],
                                                                [
                                                                    progn,
                                                                    ['call-void', "rt_r5_vp8_lpf_hw", ['or', hm, ['or', 3, sc]], ['+', p, 4], st, in_blh],
                                                                    [
                                                                        'if',
                                                                        ['==', sz, 16],
                                                                        [
                                                                            progn,
                                                                            ['call-void', "rt_r5_vp8_lpf_hw", ['or', hm, ['or', 3, sc]], ['+', p, 8], st, in_blh],
                                                                            ['call-void', "rt_r5_vp8_lpf_hw", ['or', hm, ['or', 3, sc]], ['+', p, 12], st, in_blh]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                'if',
                                                                ['!=', do_top, 0],
                                                                ['call-void', "rt_r5_vp8_lpf_hw", ['or', hm, ['or', 0, sc]], p, st, mb_blh]
                                                            ],
                                                            [
                                                                'if',
                                                                ['==', sk, 0],
                                                                [
                                                                    progn,
                                                                    ['call-void', "rt_r5_vp8_lpf_hw", ['or', hm, ['or', 2, sc]], ['+', p, s4], st, in_blh],
                                                                    [
                                                                        'if',
                                                                        ['==', sz, 16],
                                                                        [
                                                                            progn,
                                                                            ['call-void', "rt_r5_vp8_lpf_hw", ['or', hm, ['or', 2, sc]], ['+', p, [shl, s4, 1]], st, in_blh],
                                                                            ['call-void', "rt_r5_vp8_lpf_hw", ['or', hm, ['or', 2, sc]], ['+', p, ['*', 3, s4]], st, in_blh]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        [
                                                            progn,
                                                            ['if', ['>', mbx, 0], ['call-void', "rt_w1r5_vp8_lpf_sw", 1, p, st, sz, mb_blh]],
                                                            [
                                                                'if',
                                                                ['==', sk, 0],
                                                                [
                                                                    progn,
                                                                    ['call-void', "rt_w1r5_vp8_lpf_sw", 3, ['+', p, 4], st, sz, in_blh],
                                                                    [
                                                                        'if',
                                                                        ['==', sz, 16],
                                                                        [
                                                                            progn,
                                                                            ['call-void', "rt_w1r5_vp8_lpf_sw", 3, ['+', p, 8], st, 16, in_blh],
                                                                            ['call-void', "rt_w1r5_vp8_lpf_sw", 3, ['+', p, 12], st, 16, in_blh]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            ['if', ['!=', do_top, 0], ['call-void', "rt_w1r5_vp8_lpf_sw", 0, p, st, sz, mb_blh]],
                                                            [
                                                                'if',
                                                                ['==', sk, 0],
                                                                [
                                                                    progn,
                                                                    ['call-void', "rt_w1r5_vp8_lpf_sw", 2, ['+', p, s4], st, sz, in_blh],
                                                                    [
                                                                        'if',
                                                                        ['==', sz, 16],
                                                                        [
                                                                            progn,
                                                                            ['call-void', "rt_w1r5_vp8_lpf_sw", 2, ['+', p, [shl, s4, 1]], st, 16, in_blh],
                                                                            ['call-void', "rt_w1r5_vp8_lpf_sw", 2, ['+', p, ['*', 3, s4]], st, 16, in_blh]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        ['set!', mbx, ['+', mbx, 1]]
                                    ]
                                ],
                                ['set!', mby, ['+', mby, 1]]
                            ]
                        ],
                        ['set!', pl_i, ['+', pl_i, 1]]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Whole-row VP8 Partition 0 intra-mode bool-decoder helper (flt=20 mode=8): writes meta[mb_w*20] directly into v8tab[1456..]!
% local
xa_air_rt_w1r5_vp8_p0_row_routine() ->
    [
        routine,
        "rt_w1r5_vp8_p0_row",
        [[dst, val], [p0_off, i64], [raw, val], [send, i64], [affine, i64]],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]]],
            ['if', ['!=', ['and', rw, 7], 2], [tailcall, "rt_err_type_val"]],
            [
                'let',
                [
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [rlen, i64, [load, i64, ['i64->ptr', rw], 6]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', dlen, 2440],
                        ['<', p0_off, 1456],
                        ['u>', p0_off, ['-', dlen, 984]],
                        ['<', send, 0],
                        ['u>', send, rlen],
                        ['u>', send, 134217728]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", 64]],
                [
                    'let*',
                    [
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                ['and', ['!=', affine, 0], ['!=', sb, 2], ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                        [dp, i64, ['+', ['val->i64', out], 11]],
                        [rp, i64, ['+', ['val->i64', raw], 14]],
                        [pos0, i64, [load, i64, ['i64->ptr', dp], p0_off]],
                        [rng0, i64, [load, i64, ['i64->ptr', dp], ['+', p0_off, 16]]],
                        [bits0, i64, [load, i64, ['i64->ptr', dp], ['+', p0_off, 24]]],
                        [mbw, i64, [load, i64, ['i64->ptr', dp], ['+', p0_off, 40]]],
                        [ok, i64, 1],
                        [k, i64, 0]
                    ],
                    [store, i64, ['i64->ptr', dp], ['+', p0_off, 56], 0],
                    [
                        'if',
                        [
                            'or',
                            ['<', pos0, 0],
                            ['u>', pos0, send],
                            ['<', rng0, 128],
                            ['u>', rng0, 256],
                            ['<', bits0, -8],
                            ['>', bits0, 52],
                            ['<', mbw, 1],
                            ['u>', mbw, 1024],
                            ['u>', ['+', 1456, ['*', mbw, 20]], p0_off],
                            ['u>', ['+', ['+', p0_off, 984], [shl, mbw, 2]], dlen]
                        ],
                        ['set!', ok, 0]
                    ],
                    [
                        'if',
                        ['==', ok, 1],
                        [
                            progn,
                            [
                                while,
                                ['<', k, 18],
                                [
                                    'let',
                                    [[tv, i64, [sext, i64, [load, i8, ['i64->ptr', dp], ['+', ['+', p0_off, 964], k]]]]],
                                    ['if', ['or', ['<', tv, -9], ['>', tv, 8]], ['set!', ok, 0]]
                                ],
                                ['set!', k, ['+', k, 1]]
                            ],
                            ['set!', k, 0],
                            [
                                'let',
                                [[nt, i64, [shl, mbw, 2]]],
                                [
                                    while,
                                    ['<', k, nt],
                                    [
                                        'if',
                                        ['u>', [zext, i64, [load, i8, ['i64->ptr', dp], ['+', ['+', p0_off, 984], k]]], 9],
                                        ['set!', ok, 0]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', ok, 1],
                        [
                            impl,
                            [wasm32, [progn]],
                            [windows, [progn]],
                            [
                                aarch64,
                                [
                                    'if',
                                    ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0],
                                    [
                                        'let',
                                        [[fbm, i64, ['or', 589824, [shl, send, 20]]]],
                                        ['call-void', "rt_r5_vp8_lpf_hw", fbm, dp, rp, p0_off]
                                    ]
                                ]
                            ],
                            [
                                portable,
                                [
                                    'let',
                                    [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                    [
                                        'if',
                                        ['!=', ['and', fl, 12], 0],
                                        [
                                            'let',
                                            [[fbm, i64, ['or', 589824, [shl, send, 20]]]],
                                            ['call-void', "rt_r5_vp8_lpf_hw", fbm, dp, rp, p0_off]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Checked R5 VP8 Lossy Macroblock Token Bool-Decoder (mode 0) + 4x4 IDCT Add (mode 1/2/3) + Row/Plane (mode 4..8) (flt 20).
% local
xa_air_rt_w1r5_vp8_ext_routine() ->
    [
        routine,
        "rt_w1r5_vp8_ext",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", pw]
            ],
            [
                'if',
                [
                    '!=',
                    [
                        'and',
                        [
                            'or',
                            ['val->i64', bpp_v],
                            [
                                'or',
                                ['val->i64', doff_v],
                                ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [mode, i64, [sar, ['val->i64', bpp_v], 3]],
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [roff, i64, [sar, ['val->i64', roff_v], 3]],
                    [poff, i64, [sar, ['val->i64', poff_v], 3]],
                    [rb, i64, [sar, ['val->i64', rb_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                ['if', ['u>', mode, 8], [tailcall, "rt_prim_oob_val"]],
                ['if', ['==', mode, 8], [tailcall, "rt_w1r5_vp8_p0_row", dst, doff, raw, roff, affine]],
                ['if', ['==', mode, 7], [tailcall, "rt_w1r5_vp8_lpf_plane", dst, doff, raw, roff, poff, rb, affine]],
                [
                    'if',
                    ['or', ['==', mode, 5], ['==', mode, 6]],
                    [
                        progn,
                        [
                            'if',
                            ['or', ['!=', ['and', rw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]],
                            [tailcall, "rt_err_type_val"]
                        ],
                        [
                            'let*',
                            [
                                [rlen, i64, [load, i64, ['i64->ptr', rw], 3]],
                                [kind, i64, ['and', poff, 3]],
                                [ht, i64, ['and', [shr, poff, 2], 1]],
                                [mbw, i64, [shr, poff, 4]],
                                [dn, i64, rb],
                                [stride, i64, roff],
                                [pxh, i64, ['if', ['==', kind, 0], 16, 8]],
                                [mbb, i64, ['and', ['+', 71, [shl, mbw, 1]], -8]]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['>', kind, 2],
                                    ['<', mbw, 1],
                                    ['u>', mbw, 1024],
                                    ['<', dn, 0],
                                    ['u>', dn, mbw],
                                    ['<', stride, ['*', mbw, pxh]],
                                    ['u>', stride, 32767],
                                    ['u>', doff, dlen],
                                    ['and', ['!=', ht, 0], ['u<', doff, stride]],
                                    ['u>', ['+', ['*', ['-', pxh, 1], stride], ['*', mbw, pxh]], ['-', dlen, doff]],
                                    ['u>', ['+', 1456, ['*', mbw, 20]], plen],
                                    ['u>', ['+', mbb, ['*', dn, 896]], rlen]
                                ],
                                [tailcall, "rt_prim_oob_val"]
                            ],
                            ['if', ['==', dn, 0], [ret, dst]],
                            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, ['*', dn, 4]]]],
                            [
                                'let*',
                                [
                                    [
                                        in_p,
                                        i64,
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['!=', affine, 0],
                                                ['!=', sb, 2],
                                                ['!=', dw, rw],
                                                ['!=', dw, pw],
                                                ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                                    [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                                    [rp, i64, ['+', ['val->i64', raw], 11]],
                                    [pp, i64, ['+', ['val->i64', prev], 11]]
                                ],
                                [
                                    impl,
                                    [wasm32, [progn]],
                                    [windows, [progn]],
                                    [aarch64, [progn]],
                                    [
                                        portable,
                                        [
                                            'let',
                                            [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                            [
                                                'if',
                                                ['!=', ['and', fl, 12], 0],
                                                [
                                                    'let',
                                                    [
                                                        [
                                                            arg,
                                                            i64,
                                                            ['or', kind, ['or', [shl, ht, 2], ['or', [shl, mbw, 4], ['or', [shl, dn, 16], [shl, stride, 28]]]]]
                                                        ]
                                                    ],
                                                    ['call-void', "rt_r5_vp8_lpf_hw", ['or', 458752, [shl, arg, 19]], dp, rp, pp]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [ret, out]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', mode, 0], ['==', mode, 4]],
                    [
                        progn,
                        ['if', ['!=', ['and', rw, 7], 2], [tailcall, "rt_err_type_val"]],
                        [
                            'let*',
                            [
                                [rlen, i64, [load, i64, ['i64->ptr', rw], 6]],
                                [mbw0, i64, ['if', ['==', mode, 0], rb, 1]],
                                [st_off, i64, ['if', ['==', mode, 0], ['*', 1152, mbw0], 0]],
                                [
                                    lf_off,
                                    i64,
                                    ['if', ['==', mode, 0], ['+', ['+', st_off, 96], ['and', ['+', [shl, mbw0, 1], 7], -8]], 0]
                                ]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['!=', poff, 0],
                                    ['<', roff, 0],
                                    ['u>', roff, rlen],
                                    ['u>', roff, 134217728],
                                    [
                                        'if',
                                        ['==', mode, 0],
                                        [
                                            'or',
                                            ['u>', doff, 1],
                                            ['<', mbw0, 1],
                                            ['u>', mbw0, 1024],
                                            ['u>', ['+', lf_off, [shl, mbw0, 2]], dlen],
                                            ['u>', ['+', 1456, ['*', mbw0, 20]], plen]
                                        ],
                                        ['or', ['!=', doff, 0], ['<', dlen, 64], ['<', plen, 1456]]
                                    ]
                                ],
                                [tailcall, "rt_prim_oob_val"]
                            ],
                            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", 128]],
                            [
                                'let*',
                                [
                                    [
                                        in_p,
                                        i64,
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['!=', affine, 0],
                                                ['!=', sb, 2],
                                                ['!=', dw, pw],
                                                ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                                    [dp, i64, ['+', ['val->i64', out], 11]],
                                    [sp, i64, ['+', dp, st_off]],
                                    [rp, i64, ['+', ['val->i64', raw], 14]],
                                    [pp, i64, ['+', ['val->i64', prev], 11]],
                                    [pos0, i64, [load, i64, ['i64->ptr', sp], 0]],
                                    [rng0, i64, [load, i64, ['i64->ptr', sp], 16]],
                                    [bits0, i64, [load, i64, ['i64->ptr', sp], 24]]
                                ],
                                [store, i64, ['i64->ptr', sp], 56, 0],
                                [
                                    'let',
                                    [[ok, i64, 1], [k, i64, 0]],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['<', pos0, 0],
                                            ['u>', pos0, roff],
                                            ['<', rng0, 128],
                                            ['u>', rng0, 256],
                                            ['<', bits0, -8],
                                            ['>', bits0, 52]
                                        ],
                                        ['set!', ok, 0]
                                    ],
                                    [
                                        'if',
                                        ['==', mode, 4],
                                        [
                                            'let*',
                                            [[mbw, i64, [load, i64, ['i64->ptr', dp], 32]], [mbb, i64, ['and', ['+', 71, [shl, mbw, 1]], -8]]],
                                            [
                                                'if',
                                                [
                                                    'or',
                                                    ['<', mbw, 1],
                                                    ['u>', mbw, 1024],
                                                    ['u>', ['+', 1456, ['*', mbw, 20]], plen],
                                                    ['u>', ['+', mbb, ['*', mbw, 896]], dlen]
                                                ],
                                                ['set!', ok, 0]
                                            ]
                                        ]
                                    ],
                                    [
                                        while,
                                        ['<', k, 16],
                                        [
                                            'if',
                                            [
                                                'or',
                                                ['u>', [zext, i64, [load, i8, ['i64->ptr', pp], ['+', 1312, k]]], 15],
                                                ['u>', [zext, i64, [load, i8, ['i64->ptr', pp], ['+', 1328, k]]], 231]
                                            ],
                                            ['set!', ok, 0]
                                        ],
                                        ['set!', k, ['+', k, 1]]
                                    ],
                                    ['set!', k, 0],
                                    [
                                        while,
                                        ['<', k, 25],
                                        [
                                            'let',
                                            [[nzb, i64, [zext, i64, [load, i8, ['i64->ptr', pp], ['+', 1344, k]]]]],
                                            ['if', ['or', ['u>', ['and', nzb, 15], 8], ['u>', [shr, nzb, 4], 8]], ['set!', ok, 0]]
                                        ],
                                        ['set!', k, ['+', k, 1]]
                                    ],
                                    [
                                        'if',
                                        ['==', ok, 1],
                                        [
                                            impl,
                                            [wasm32, [progn]],
                                            [windows, [progn]],
                                            [
                                                aarch64,
                                                [
                                                    'if',
                                                    ['and', ['==', mode, 0], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0]],
                                                    [
                                                        'let',
                                                        [[fbm, i64, ['or', 65536, ['or', [shl, doff, 20], ['or', [shl, mbw0, 21], [shl, roff, 32]]]]]],
                                                        ['call-void', "rt_r5_vp8_lpf_hw", fbm, dp, rp, pp]
                                                    ]
                                                ]
                                            ],
                                            [
                                                portable,
                                                [
                                                    'let',
                                                    [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                                    [
                                                        'if',
                                                        ['!=', ['and', fl, 12], 0],
                                                        [
                                                            'let',
                                                            [
                                                                [
                                                                    fbm,
                                                                    i64,
                                                                    [
                                                                        'if',
                                                                        ['==', mode, 4],
                                                                        ['or', 327680, [shl, roff, 19]],
                                                                        ['or', 65536, ['or', [shl, doff, 20], ['or', [shl, mbw0, 21], [shl, roff, 32]]]]
                                                                    ]
                                                                ]
                                                            ],
                                                            ['call-void', "rt_r5_vp8_lpf_hw", fbm, dp, rp, pp]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [ret, out]
                            ]
                        ]
                    ],
                    [
                        progn,
                        [
                            'if',
                            ['or', ['!=', ['and', rw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]],
                            [tailcall, "rt_err_type_val"]
                        ],
                        [
                            'let*',
                            [
                                [rlen, i64, [load, i64, ['i64->ptr', rw], 3]],
                                [stride, i64, roff],
                                [hpx, i64, ['if', ['==', mode, 1], 16, ['if', ['==', mode, 2], 8, 4]]],
                                [wpx, i64, hpx]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['<', rlen, 896],
                                    ['u>', poff, ['-', rlen, 896]],
                                    ['<', stride, wpx],
                                    ['u>', stride, 65536],
                                    ['u>', doff, dlen],
                                    ['u>', ['+', ['*', ['-', hpx, 1], stride], wpx], ['-', dlen, doff]],
                                    ['and', ['==', mode, 2], ['and', ['!=', rb, 16], ['!=', rb, 20]]],
                                    ['and', ['==', mode, 3], ['u>', rb, 23]]
                                ],
                                [tailcall, "rt_prim_oob_val"]
                            ],
                            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", 16]],
                            [
                                'let*',
                                [
                                    [
                                        in_p,
                                        i64,
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['!=', affine, 0],
                                                ['!=', sb, 2],
                                                ['!=', dw, rw],
                                                ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                                    [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                                    [rp, i64, ['+', ['+', ['val->i64', raw], 11], poff]]
                                ],
                                [
                                    impl,
                                    [wasm32, [progn]],
                                    [windows, [progn]],
                                    [aarch64, [progn]],
                                    [
                                        portable,
                                        [
                                            'let',
                                            [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                            [
                                                'if',
                                                ['!=', ['and', fl, 12], 0],
                                                [
                                                    'let',
                                                    [[fbm, i64, ['or', 196608, ['or', [shl, mode, 20], [shl, ['if', ['==', mode, 1], 0, rb], 23]]]]],
                                                    ['call-void', "rt_r5_vp8_lpf_hw", fbm, dp, rp, stride]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [ret, out]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Checked PNG row unfilter core (flt 0..6 ONLY; zero references to JPEG/WebP/color/inflate extensions).
% local
xa_air_rt_w1r5_png_core_routine() ->
    [
        routine,
        "rt_w1r5_png_core",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [rw, i64, ['val->i64', raw]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", pw]
            ],
            [
                'let',
                [[rtg, i64, ['and', rw, 7]]],
                [
                    'if',
                    [
                        'and',
                        ['!=', rtg, 2],
                        ['or', ['!=', rtg, 5], ['!=', ['and', [load, i64, ['i64->ptr', rw], -5], 248], 248]]
                    ],
                    [tailcall, "rt_err_type_val"]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', ['val->i64', flt_v], ['val->i64', bpp_v]], 7], 0],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'if',
                    [
                        '!=',
                        [
                            'and',
                            [
                                'or',
                                ['val->i64', doff_v],
                                ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                            ],
                            7
                        ],
                        0
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let*',
                    [
                        [flt, i64, [sar, ['val->i64', flt_v], 3]],
                        [bpp, i64, [sar, ['val->i64', bpp_v], 3]],
                        [doff, i64, [sar, ['val->i64', doff_v], 3]],
                        [roff, i64, [sar, ['val->i64', roff_v], 3]],
                        [poff, i64, [sar, ['val->i64', poff_v], 3]],
                        [rb, i64, [sar, ['val->i64', rb_v], 3]],
                        [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                        [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                        [
                            rlen,
                            i64,
                            ['if', ['==', rtg, 2], [load, i64, ['i64->ptr', rw], 6], [load, i64, ['i64->ptr', rw], 3]]
                        ],
                        [sb, i64, ['tc-load', sandbox]],
                        [
                            bpp_ok,
                            i64,
                            [
                                'if',
                                [
                                    'or',
                                    ['==', bpp, 1],
                                    ['==', bpp, 2],
                                    ['==', bpp, 3],
                                    ['==', bpp, 4],
                                    ['==', bpp, 6],
                                    ['==', bpp, 8]
                                ],
                                1,
                                0
                            ]
                        ],
                        [uprev, i64, ['if', ['and', ['>=', flt, 2], ['<=', flt, 4]], 1, 0]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['u>', flt, 6],
                            ['==', bpp_ok, 0],
                            ['u>', doff, dlen],
                            ['u>', rb, ['-', dlen, doff]],
                            ['u>', roff, rlen],
                            ['u>', rb, ['-', rlen, roff]],
                            ['u>', poff, plen],
                            ['and', ['!=', uprev, 0], ['u>', rb, ['-', plen, poff]]]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    ['if', ['==', rb, 0], [ret, dst]],
                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, rb, 5]]]],
                    [
                        'let*',
                        [
                            [
                                p_ov,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', uprev, 0],
                                        ['==', dw, pw],
                                        [
                                            'or',
                                            ['and', ['u<', poff, doff], ['u<', ['-', doff, poff], rb]],
                                            ['and', ['u<=', doff, poff], ['u<', ['-', poff, doff], rb]]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                r_bwd,
                                i64,
                                [
                                    'if',
                                    ['and', ['==', rtg, 5], ['==', dw, rw], ['u<', roff, doff], ['u<', ['-', doff, roff], rb]],
                                    1,
                                    0
                                ]
                            ],
                            [
                                in_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', affine, 0],
                                        ['!=', sb, 2],
                                        ['==', p_ov, 0],
                                        ['==', r_bwd, 0],
                                        ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                            [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                            [rp, i64, ['+', ['+', ['val->i64', raw], ['if', ['==', rtg, 2], 14, 11]], roff]],
                            [pp, i64, ['+', ['+', ['val->i64', prev], 11], poff]],
                            [done, i64, 0]
                        ],
                        [
                            'if',
                            ['==', flt, 0],
                            [
                                'if',
                                ['==', dp, rp],
                                ['set!', done, rb],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['!=', ['val->i64', out], ['val->i64', raw]],
                                        ['u<=', ['+', doff, rb], roff],
                                        ['u<=', ['+', roff, rb], doff]
                                    ],
                                    [progn, [memcpy, ['i64->ptr', dp], ['i64->ptr', rp], rb], ['set!', done, rb]]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [
                                        disj,
                                        i64,
                                        [
                                            'if',
                                            [
                                                'or',
                                                ['==', rtg, 2],
                                                ['!=', ['val->i64', out], ['val->i64', raw]],
                                                ['u<=', ['+', doff, rb], roff],
                                                ['u<=', ['+', roff, rb], doff]
                                            ],
                                            4096,
                                            0
                                        ]
                                    ],
                                    [fb, i64, ['or', flt, ['or', [shl, bpp, 4], disj]]]
                                ],
                                [
                                    impl,
                                    [
                                        wasm32,
                                        [
                                            'if',
                                            ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0],
                                            [
                                                'let',
                                                [[hd, i64, [call, "rt_r5_png_unfilter_hw", ['or', fb, 256], dp, rp, pp, rb]]],
                                                ['if', ['>', hd, 0], ['set!', done, hd]]
                                            ]
                                        ]
                                    ],
                                    [windows, [progn]],
                                    [
                                        aarch64,
                                        [
                                            'if',
                                            ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0],
                                            [
                                                'let',
                                                [[hd, i64, [call, "rt_r5_png_unfilter_hw", ['or', fb, 256], dp, rp, pp, rb]]],
                                                ['if', ['>', hd, 0], ['set!', done, hd]]
                                            ]
                                        ]
                                    ],
                                    [
                                        portable,
                                        [
                                            'let',
                                            [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                            [
                                                'if',
                                                ['!=', ['and', fl, 12], 0],
                                                [
                                                    'let*',
                                                    [
                                                        [hm, i64, ['if', ['!=', ['and', fl, 4], 0], 2, 1]],
                                                        [hd, i64, [call, "rt_r5_png_unfilter_hw", ['or', fb, [shl, hm, 8]], dp, rp, pp, rb]]
                                                    ],
                                                    ['if', ['>', hd, 0], ['set!', done, hd]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['if', ['<', done, rb], ['call-void', "rt_w1r5_png_unfilter_sw", flt, bpp, dp, rp, pp, rb, done]],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% General fallback R5 dispatcher (used only when flt is unknown at compile time or via `apply`).
% local
xa_air_rt_w1r5_png_routine() ->
    [
        routine,
        "rt_w1r5_png_unfilter",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [attrs, noguard],
        [
            'if',
            ['and', ['==', ['and', ['val->i64', flt_v], 7], 0], ['u>', [sar, ['val->i64', flt_v], 3], 6]],
            [
                'let',
                [[f0, i64, [sar, ['val->i64', flt_v], 3]]],
                [
                    'if',
                    ['==', f0, 13],
                    [
                        tailcall,
                        "rt_w1r5_inflate_ext",
                        flt_v,
                        bpp_v,
                        dst,
                        doff_v,
                        raw,
                        roff_v,
                        prev,
                        poff_v,
                        rb_v,
                        affine
                    ],
                    [
                        'if',
                        ['==', f0, 14],
                        [
                            tailcall,
                            "rt_w1r5_jpeg_emit_ext",
                            flt_v,
                            bpp_v,
                            dst,
                            doff_v,
                            raw,
                            roff_v,
                            prev,
                            poff_v,
                            rb_v,
                            affine
                        ],
                        [
                            'if',
                            ['==', f0, 15],
                            [
                                tailcall,
                                "rt_w1r5_jpeg_enc_row_ext",
                                flt_v,
                                bpp_v,
                                dst,
                                doff_v,
                                raw,
                                roff_v,
                                prev,
                                poff_v,
                                rb_v,
                                affine
                            ],
                            [
                                'if',
                                ['==', f0, 16],
                                [
                                    tailcall,
                                    "rt_w1r5_jpeg_dec_ext",
                                    flt_v,
                                    bpp_v,
                                    dst,
                                    doff_v,
                                    raw,
                                    roff_v,
                                    prev,
                                    poff_v,
                                    rb_v,
                                    affine
                                ],
                                [
                                    'if',
                                    ['==', f0, 17],
                                    [
                                        tailcall,
                                        "rt_w1r5_vp8l_dec_ext",
                                        flt_v,
                                        bpp_v,
                                        dst,
                                        doff_v,
                                        raw,
                                        roff_v,
                                        prev,
                                        poff_v,
                                        rb_v,
                                        affine
                                    ],
                                    [
                                        'if',
                                        ['==', f0, 18],
                                        [
                                            tailcall,
                                            "rt_w1r5_vp8l_xform_u8_ext",
                                            flt_v,
                                            bpp_v,
                                            dst,
                                            doff_v,
                                            raw,
                                            roff_v,
                                            prev,
                                            poff_v,
                                            rb_v,
                                            affine
                                        ],
                                        [
                                            'if',
                                            ['==', f0, 19],
                                            [
                                                tailcall,
                                                "rt_w1r5_jpeg_prog_ext",
                                                flt_v,
                                                bpp_v,
                                                dst,
                                                doff_v,
                                                raw,
                                                roff_v,
                                                prev,
                                                poff_v,
                                                rb_v,
                                                affine
                                            ],
                                            [
                                                'if',
                                                ['==', f0, 20],
                                                [tailcall, "rt_w1r5_vp8_ext", flt_v, bpp_v, dst, doff_v, raw, roff_v, prev, poff_v, rb_v, affine],
                                                [
                                                    'if',
                                                    ['and', ['>=', f0, 9], ['<=', f0, 11]],
                                                    [tailcall, "rt_w1r5_color_ext", flt_v, bpp_v, dst, doff_v, raw, roff_v, prev, poff_v, rb_v, affine],
                                                    [tailcall, "rt_w1r5_media_ext", flt_v, bpp_v, dst, doff_v, raw, roff_v, prev, poff_v, rb_v, affine]
                                                ]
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
        [tailcall, "rt_w1r5_png_core", flt_v, bpp_v, dst, doff_v, raw, roff_v, prev, poff_v, rb_v, affine]
    ].

%% Portable helper: byte-wise floor average of two packed u32 ARGB words.
% local
xa_air_rt_w1r5_vp8l_avg2_routine() ->
    [
        routine,
        "rt_w1r5_vp8l_avg2",
        [[a, i64], [b, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [ret, ['+', ['and', a, b], ['and', [shr, ['xor', a, b], 1], 2139062143]]]
    ].

%% Portable helper: byte-wise modular add of two packed u32 ARGB words.
% local
xa_air_rt_w1r5_vp8l_add_routine() ->
    [
        routine,
        "rt_w1r5_vp8l_add",
        [[a, i64], [b, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            ret,
            [
                'and',
                ['xor', ['+', ['and', a, 2139062143], ['and', b, 2139062143]], ['and', ['xor', a, b], 2155905152]],
                4294967295
            ]
        ]
    ].

%% Portable helper: sum of absolute channel differences between two packed u32 ARGB words.
% local
xa_air_rt_w1r5_vp8l_sad_routine() ->
    [
        routine,
        "rt_w1r5_vp8l_sad",
        [[a, i64], [b, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [
                [d0, i64, ['-', ['and', a, 255], ['and', b, 255]]],
                [d1, i64, ['-', ['and', [shr, a, 8], 255], ['and', [shr, b, 8], 255]]],
                [d2, i64, ['-', ['and', [shr, a, 16], 255], ['and', [shr, b, 16], 255]]],
                [d3, i64, ['-', ['and', [shr, a, 24], 255], ['and', [shr, b, 24], 255]]],
                [s0, i64, ['if', ['<', d0, 0], ['-', 0, d0], d0]],
                [s1, i64, ['if', ['<', d1, 0], ['-', 0, d1], d1]],
                [s2, i64, ['if', ['<', d2, 0], ['-', 0, d2], d2]],
                [s3, i64, ['if', ['<', d3, 0], ['-', 0, d3], d3]]
            ],
            [ret, ['+', ['+', s0, s1], ['+', s2, s3]]]
        ]
    ].

%% Portable helper: ClampAddSubtractFull (mode 12) or ClampAddSubtractHalf (mode 13) per channel.
% local
xa_air_rt_w1r5_vp8l_clamp_routine() ->
    [
        routine,
        "rt_w1r5_vp8l_clamp",
        [[mode, i64], [l, i64], [tp, i64], [tl, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [[out, i64, 0], [sh, i64, 0]],
            [
                while,
                ['<', sh, 32],
                [
                    'let*',
                    [
                        [lc, i64, ['and', [shr, l, sh], 255]],
                        [tc, i64, ['and', [shr, tp, sh], 255]],
                        [tlc, i64, ['and', [shr, tl, sh], 255]],
                        [v, i64, 0]
                    ],
                    [
                        'if',
                        ['==', mode, 12],
                        ['set!', v, ['-', ['+', lc, tc], tlc]],
                        [
                            'let*',
                            [
                                [av, i64, [shr, ['+', lc, tc], 1]],
                                [df, i64, ['-', av, tlc]],
                                [tr, i64, ['if', ['<', df, 0], ['-', 0, [shr, ['-', 0, df], 1]], [shr, df, 1]]]
                            ],
                            ['set!', v, ['+', av, tr]]
                        ]
                    ],
                    ['if', ['<', v, 0], ['set!', v, 0]],
                    ['if', ['>', v, 255], ['set!', v, 255]],
                    ['set!', out, ['or', out, [shl, v, sh]]]
                ],
                ['set!', sh, ['+', sh, 8]]
            ],
            [ret, out]
        ]
    ].

%% Portable exact scalar VP8L inverse transform (op 0..14) on live LE 0xAARRGGBB i32-vec payload.
% local
xa_air_rt_w1r5_vp8l_sw_routine() ->
    [
        routine,
        "rt_w1r5_vp8l_xform_sw",
        [[op, i64], [dp, i64], [pp, i64], [px, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[i, i64, 0]],
            [
                'if',
                ['==', op, 0],
                [
                    while,
                    ['<', i, px],
                    [
                        'let*',
                        [
                            [off, i64, [shl, i, 2]],
                            [w, i64, [zext, i64, [load, i32, ['i64->ptr', dp], off]]],
                            [g, i64, ['and', [shr, w, 8], 255]],
                            [b, i64, ['and', ['+', ['and', w, 255], g], 255]],
                            [r, i64, ['and', ['+', ['and', [shr, w, 16], 255], g], 255]],
                            [nw, i64, ['or', ['and', w, 4278255360], ['or', b, [shl, r, 16]]]]
                        ],
                        [store, i32, ['i64->ptr', dp], off, [trunc, i32, nw]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'if',
                    ['==', op, 14],
                    [
                        'let*',
                        [
                            [k, i64, [zext, i64, [load, i32, ['i64->ptr', pp], 0]]],
                            [g2r, i64, [sar, [shl, ['and', k, 255], 56], 56]],
                            [g2b, i64, [sar, [shl, ['and', [shr, k, 8], 255], 56], 56]],
                            [r2b, i64, [sar, [shl, ['and', [shr, k, 16], 255], 56], 56]]
                        ],
                        [
                            while,
                            ['<', i, px],
                            [
                                'let*',
                                [
                                    [off, i64, [shl, i, 2]],
                                    [w, i64, [zext, i64, [load, i32, ['i64->ptr', dp], off]]],
                                    [gs, i64, [sar, [shl, ['and', [shr, w, 8], 255], 56], 56]],
                                    [r, i64, ['and', ['+', ['and', [shr, w, 16], 255], [sar, ['*', g2r, gs], 5]], 255]],
                                    [rs, i64, [sar, [shl, r, 56], 56]],
                                    [
                                        b,
                                        i64,
                                        ['and', ['+', ['and', w, 255], ['+', [sar, ['*', g2b, gs], 5], [sar, ['*', r2b, rs], 5]]], 255]
                                    ],
                                    [nw, i64, ['or', ['and', w, 4278255360], ['or', b, [shl, r, 16]]]]
                                ],
                                [store, i32, ['i64->ptr', dp], off, [trunc, i32, nw]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [
                        while,
                        ['<', i, px],
                        [
                            'let*',
                            [[off, i64, [shl, i, 2]], [res, i64, [zext, i64, [load, i32, ['i64->ptr', dp], off]]], [p, i64, 0]],
                            [
                                'if',
                                ['==', op, 1],
                                ['set!', p, [zext, i64, [load, i32, ['i64->ptr', dp], ['-', off, 4]]]],
                                [
                                    'if',
                                    ['==', op, 2],
                                    ['set!', p, [zext, i64, [load, i32, ['i64->ptr', pp], ['+', off, 4]]]],
                                    [
                                        'if',
                                        ['==', op, 3],
                                        ['set!', p, [zext, i64, [load, i32, ['i64->ptr', pp], ['+', off, 8]]]],
                                        [
                                            'if',
                                            ['==', op, 4],
                                            ['set!', p, [zext, i64, [load, i32, ['i64->ptr', pp], off]]],
                                            [
                                                'if',
                                                ['==', op, 5],
                                                [
                                                    'let',
                                                    [
                                                        [l, i64, [zext, i64, [load, i32, ['i64->ptr', dp], ['-', off, 4]]]],
                                                        [tp, i64, [zext, i64, [load, i32, ['i64->ptr', pp], ['+', off, 4]]]],
                                                        [tr, i64, [zext, i64, [load, i32, ['i64->ptr', pp], ['+', off, 8]]]]
                                                    ],
                                                    ['set!', p, [call, "rt_w1r5_vp8l_avg2", [call, "rt_w1r5_vp8l_avg2", l, tr], tp]]
                                                ],
                                                [
                                                    'if',
                                                    ['==', op, 6],
                                                    [
                                                        'set!',
                                                        p,
                                                        [
                                                            call,
                                                            "rt_w1r5_vp8l_avg2",
                                                            [zext, i64, [load, i32, ['i64->ptr', dp], ['-', off, 4]]],
                                                            [zext, i64, [load, i32, ['i64->ptr', pp], off]]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['==', op, 7],
                                                        [
                                                            'set!',
                                                            p,
                                                            [
                                                                call,
                                                                "rt_w1r5_vp8l_avg2",
                                                                [zext, i64, [load, i32, ['i64->ptr', dp], ['-', off, 4]]],
                                                                [zext, i64, [load, i32, ['i64->ptr', pp], ['+', off, 4]]]
                                                            ]
                                                        ],
                                                        [
                                                            'if',
                                                            ['==', op, 8],
                                                            [
                                                                'set!',
                                                                p,
                                                                [
                                                                    call,
                                                                    "rt_w1r5_vp8l_avg2",
                                                                    [zext, i64, [load, i32, ['i64->ptr', pp], off]],
                                                                    [zext, i64, [load, i32, ['i64->ptr', pp], ['+', off, 4]]]
                                                                ]
                                                            ],
                                                            [
                                                                'if',
                                                                ['==', op, 9],
                                                                [
                                                                    'set!',
                                                                    p,
                                                                    [
                                                                        call,
                                                                        "rt_w1r5_vp8l_avg2",
                                                                        [zext, i64, [load, i32, ['i64->ptr', pp], ['+', off, 4]]],
                                                                        [zext, i64, [load, i32, ['i64->ptr', pp], ['+', off, 8]]]
                                                                    ]
                                                                ],
                                                                [
                                                                    'if',
                                                                    ['==', op, 10],
                                                                    [
                                                                        'let',
                                                                        [
                                                                            [
                                                                                a1,
                                                                                i64,
                                                                                [
                                                                                    call,
                                                                                    "rt_w1r5_vp8l_avg2",
                                                                                    [zext, i64, [load, i32, ['i64->ptr', dp], ['-', off, 4]]],
                                                                                    [zext, i64, [load, i32, ['i64->ptr', pp], off]]
                                                                                ]
                                                                            ],
                                                                            [
                                                                                a2,
                                                                                i64,
                                                                                [
                                                                                    call,
                                                                                    "rt_w1r5_vp8l_avg2",
                                                                                    [zext, i64, [load, i32, ['i64->ptr', pp], ['+', off, 4]]],
                                                                                    [zext, i64, [load, i32, ['i64->ptr', pp], ['+', off, 8]]]
                                                                                ]
                                                                            ]
                                                                        ],
                                                                        ['set!', p, [call, "rt_w1r5_vp8l_avg2", a1, a2]]
                                                                    ],
                                                                    [
                                                                        'if',
                                                                        ['==', op, 11],
                                                                        [
                                                                            'let*',
                                                                            [
                                                                                [l, i64, [zext, i64, [load, i32, ['i64->ptr', dp], ['-', off, 4]]]],
                                                                                [tl, i64, [zext, i64, [load, i32, ['i64->ptr', pp], off]]],
                                                                                [tp, i64, [zext, i64, [load, i32, ['i64->ptr', pp], ['+', off, 4]]]],
                                                                                [pl, i64, [call, "rt_w1r5_vp8l_sad", tp, tl]],
                                                                                [pt, i64, [call, "rt_w1r5_vp8l_sad", l, tl]]
                                                                            ],
                                                                            ['set!', p, ['if', ['<', pl, pt], l, tp]]
                                                                        ],
                                                                        [
                                                                            'let',
                                                                            [
                                                                                [l, i64, [zext, i64, [load, i32, ['i64->ptr', dp], ['-', off, 4]]]],
                                                                                [tl, i64, [zext, i64, [load, i32, ['i64->ptr', pp], off]]],
                                                                                [tp, i64, [zext, i64, [load, i32, ['i64->ptr', pp], ['+', off, 4]]]]
                                                                            ],
                                                                            ['set!', p, [call, "rt_w1r5_vp8l_clamp", op, l, tp, tl]]
                                                                        ]
                                                                    ]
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
                            [store, i32, ['i64->ptr', dp], off, [trunc, i32, [call, "rt_w1r5_vp8l_add", res, p]]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ]
            ]
        ]
    ].

%% Checked VP8L inverse transform entrypoint: validates tags, wrap-free bounds, aliasing, fuel, and dispatches HW.
% local
xa_air_rt_w1r5_vp8l_routine() ->
    [
        routine,
        "rt_w1r5_vp8l_xform",
        [[op_v, val], [dst, val], [doff_v, val], [prev, val], [poff_v, val], [px_v, val], [affine, i64]],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [pw, i64, ['val->i64', prev]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 184]],
                [tailcall, "rt_w1d_err_not_i32v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 184]],
                [tailcall, "rt_w1d_err_not_i32v_val", pw]
            ],
            ['if', ['!=', ['and', ['val->i64', op_v], 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
            [
                'if',
                [
                    '!=',
                    ['and', ['or', ['val->i64', doff_v], ['or', ['val->i64', poff_v], ['val->i64', px_v]]], 7],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [op, i64, [sar, ['val->i64', op_v], 3]],
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [poff, i64, [sar, ['val->i64', poff_v], 3]],
                    [px, i64, [sar, ['val->i64', px_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [plen, i64, [load, i64, ['i64->ptr', pw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    ['or', ['u>', op, 14], ['u>', doff, dlen], ['u>', px, ['-', dlen, doff]], ['u>', poff, plen]],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', px, 0], [ret, dst]],
                [
                    'let',
                    [
                        [
                            rd_l,
                            i64,
                            [
                                'if',
                                [
                                    'or',
                                    ['==', op, 1],
                                    ['==', op, 5],
                                    ['==', op, 6],
                                    ['==', op, 7],
                                    ['==', op, 10],
                                    ['==', op, 11],
                                    ['==', op, 12],
                                    ['==', op, 13]
                                ],
                                1,
                                0
                            ]
                        ],
                        [pspan, i64, 0]
                    ],
                    ['if', ['and', ['!=', rd_l, 0], ['<', doff, 1]], [tailcall, "rt_prim_oob_val"]],
                    [
                        'if',
                        ['==', op, 14],
                        [progn, ['if', ['u>=', poff, plen], [tailcall, "rt_prim_oob_val"]], ['set!', pspan, 1]],
                        [
                            'if',
                            ['or', ['==', op, 4], ['==', op, 6]],
                            [progn, ['if', ['u>', px, ['-', plen, poff]], [tailcall, "rt_prim_oob_val"]], ['set!', pspan, px]],
                            [
                                'if',
                                ['or', ['==', op, 2], ['==', op, 7], ['==', op, 8], ['==', op, 11], ['==', op, 12], ['==', op, 13]],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['or', ['u>=', poff, plen], ['u>', px, ['-', ['-', plen, poff], 1]]],
                                        [tailcall, "rt_prim_oob_val"]
                                    ],
                                    ['set!', pspan, ['+', px, 1]]
                                ],
                                [
                                    'if',
                                    ['or', ['==', op, 3], ['==', op, 5], ['==', op, 9], ['==', op, 10]],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['or', ['<', plen, 2], ['u>', poff, ['-', plen, 2]], ['u>', px, ['-', ['-', plen, 2], poff]]],
                                            [tailcall, "rt_prim_oob_val"]
                                        ],
                                        ['set!', pspan, ['+', px, 2]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, px, 4]]]],
                    [
                        'let*',
                        [
                            [
                                p_ov,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['>', pspan, 0],
                                        ['==', dw, pw],
                                        [
                                            'or',
                                            ['and', ['u<', poff, doff], ['u<', ['-', doff, poff], pspan]],
                                            ['and', ['u<=', doff, poff], ['u<', ['-', poff, doff], px]]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                in_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', affine, 0],
                                        ['!=', sb, 2],
                                        ['==', p_ov, 0],
                                        ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_i32v", dst, dlen, sb]]],
                            [dp, i64, ['+', ['+', ['val->i64', out], 11], [shl, doff, 2]]],
                            [pp, i64, ['+', ['+', ['val->i64', prev], 11], [shl, poff, 2]]],
                            [done, i64, 0]
                        ],
                        [
                            impl,
                            [
                                wasm32,
                                [
                                    'if',
                                    ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0],
                                    [
                                        'let',
                                        [[hd, i64, [call, "rt_r5_vp8l_xform_hw", ['or', op, 256], dp, pp, px]]],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ]
                            ],
                            [windows, [progn]],
                            [
                                aarch64,
                                [
                                    'if',
                                    ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0],
                                    [
                                        'let',
                                        [[hd, i64, [call, "rt_r5_vp8l_xform_hw", ['or', op, 256], dp, pp, px]]],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ]
                            ],
                            [
                                portable,
                                [
                                    'let',
                                    [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                    [
                                        'if',
                                        ['!=', ['and', fl, 12], 0],
                                        [
                                            'let*',
                                            [
                                                [hm, i64, ['if', ['!=', ['and', fl, 4], 0], 2, 1]],
                                                [hd, i64, [call, "rt_r5_vp8l_xform_hw", ['or', op, [shl, hm, 8]], dp, pp, px]]
                                            ],
                                            ['if', ['>', hd, 0], ['set!', done, hd]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['<', done, px],
                            [
                                'call-void',
                                "rt_w1r5_vp8l_xform_sw",
                                op,
                                ['+', dp, [shl, done, 2]],
                                ['if', ['==', op, 14], pp, ['+', pp, [shl, done, 2]]],
                                ['-', px, done]
                            ]
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Helper: clamp a signed i64 sample to [0, 255].
% local
xa_air_rt_w1r5_clamp255_routine() ->
    [
        routine,
        "rt_w1r5_clamp255",
        [[v, i64]],
        '->',
        [i64],
        [attrs, noguard],
        ['if', ['<', v, 0], [ret, 0]],
        ['if', ['>', v, 255], [ret, 255]],
        [ret, v]
    ].

%% Exact 64-bit scalar Loeffler 8x8 IDCT (Pass 1 cols into stack scratch, Pass 2 rows into packed i32 dst).
% local
xa_air_rt_w1r5_idct_sw_routine() ->
    [
        routine,
        "rt_w1r5_idct8x8_sw",
        [[dp, i64], [stride4, i64], [cp, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[ws, ptr, [alloca, 512]], [c, i64, 0], [r, i64, 0]],
            [
                while,
                ['<', c, 8],
                [
                    'let*',
                    [
                        [b, i64, [shl, c, 3]],
                        [d0, i64, [load, i64, ['i64->ptr', cp], b]],
                        [d1, i64, [load, i64, ['i64->ptr', cp], ['+', b, 64]]],
                        [d2, i64, [load, i64, ['i64->ptr', cp], ['+', b, 128]]],
                        [d3, i64, [load, i64, ['i64->ptr', cp], ['+', b, 192]]],
                        [d4, i64, [load, i64, ['i64->ptr', cp], ['+', b, 256]]],
                        [d5, i64, [load, i64, ['i64->ptr', cp], ['+', b, 320]]],
                        [d6, i64, [load, i64, ['i64->ptr', cp], ['+', b, 384]]],
                        [d7, i64, [load, i64, ['i64->ptr', cp], ['+', b, 448]]]
                    ],
                    [
                        'if',
                        ['==', ['or', ['or', ['or', d1, d2], ['or', d3, d4]], ['or', ['or', d5, d6], d7]], 0],
                        [
                            'let',
                            [[dc, i64, [shl, d0, 2]]],
                            [store, i64, ws, b, dc],
                            [store, i64, ws, ['+', b, 64], dc],
                            [store, i64, ws, ['+', b, 128], dc],
                            [store, i64, ws, ['+', b, 192], dc],
                            [store, i64, ws, ['+', b, 256], dc],
                            [store, i64, ws, ['+', b, 320], dc],
                            [store, i64, ws, ['+', b, 384], dc],
                            [store, i64, ws, ['+', b, 448], dc]
                        ],
                        [
                            'let*',
                            [
                                [z1, i64, ['*', ['+', d2, d6], 4433]],
                                [tmp2, i64, ['+', z1, ['*', d6, -15137]]],
                                [tmp3, i64, ['+', z1, ['*', d2, 6270]]],
                                [tmp0, i64, [shl, ['+', d0, d4], 13]],
                                [tmp1, i64, [shl, ['-', d0, d4], 13]],
                                [t10, i64, ['+', tmp0, tmp3]],
                                [t13, i64, ['-', tmp0, tmp3]],
                                [t11, i64, ['+', tmp1, tmp2]],
                                [t12, i64, ['-', tmp1, tmp2]],
                                [oz1, i64, ['+', d7, d1]],
                                [oz2, i64, ['+', d5, d3]],
                                [oz3, i64, ['+', d7, d3]],
                                [oz4, i64, ['+', d5, d1]],
                                [oz5, i64, ['*', ['+', oz3, oz4], 9633]],
                                [mz1, i64, ['*', oz1, -7373]],
                                [mz2, i64, ['*', oz2, -20995]],
                                [mz3, i64, ['+', ['*', oz3, -16069], oz5]],
                                [mz4, i64, ['+', ['*', oz4, -3196], oz5]],
                                [s0, i64, ['+', ['*', d7, 2446], ['+', mz1, mz3]]],
                                [s1, i64, ['+', ['*', d5, 16819], ['+', mz2, mz4]]],
                                [s2, i64, ['+', ['*', d3, 25172], ['+', mz2, mz3]]],
                                [s3, i64, ['+', ['*', d1, 12299], ['+', mz1, mz4]]]
                            ],
                            [store, i64, ws, b, [sar, ['+', ['+', t10, s3], 1024], 11]],
                            [store, i64, ws, ['+', b, 64], [sar, ['+', ['+', t11, s2], 1024], 11]],
                            [store, i64, ws, ['+', b, 128], [sar, ['+', ['+', t12, s1], 1024], 11]],
                            [store, i64, ws, ['+', b, 192], [sar, ['+', ['+', t13, s0], 1024], 11]],
                            [store, i64, ws, ['+', b, 256], [sar, ['+', ['-', t13, s0], 1024], 11]],
                            [store, i64, ws, ['+', b, 320], [sar, ['+', ['-', t12, s1], 1024], 11]],
                            [store, i64, ws, ['+', b, 384], [sar, ['+', ['-', t11, s2], 1024], 11]],
                            [store, i64, ws, ['+', b, 448], [sar, ['+', ['-', t10, s3], 1024], 11]]
                        ]
                    ]
                ],
                ['set!', c, ['+', c, 1]]
            ],
            [
                while,
                ['<', r, 8],
                [
                    'let*',
                    [
                        [rb, i64, [shl, r, 6]],
                        [doff, i64, [shl, ['*', r, stride4], 2]],
                        [w0, i64, [load, i64, ws, rb]],
                        [w1, i64, [load, i64, ws, ['+', rb, 8]]],
                        [w2, i64, [load, i64, ws, ['+', rb, 16]]],
                        [w3, i64, [load, i64, ws, ['+', rb, 24]]],
                        [w4, i64, [load, i64, ws, ['+', rb, 32]]],
                        [w5, i64, [load, i64, ws, ['+', rb, 40]]],
                        [w6, i64, [load, i64, ws, ['+', rb, 48]]],
                        [w7, i64, [load, i64, ws, ['+', rb, 56]]]
                    ],
                    [
                        'if',
                        ['==', ['or', ['or', ['or', w1, w2], ['or', w3, w4]], ['or', ['or', w5, w6], w7]], 0],
                        [
                            'let*',
                            [
                                [v, i64, [call, "rt_w1r5_clamp255", ['+', 128, [sar, ['+', w0, 16], 5]]]],
                                [pw, i64, ['or', v, ['or', [shl, v, 8], ['or', [shl, v, 16], [shl, v, 24]]]]]
                            ],
                            [store, i32, ['i64->ptr', dp], doff, [trunc, i32, pw]],
                            [store, i32, ['i64->ptr', dp], ['+', doff, 4], [trunc, i32, pw]]
                        ],
                        [
                            'let*',
                            [
                                [z1, i64, ['*', ['+', w2, w6], 4433]],
                                [tmp2, i64, ['+', z1, ['*', w6, -15137]]],
                                [tmp3, i64, ['+', z1, ['*', w2, 6270]]],
                                [tmp0, i64, [shl, ['+', w0, w4], 13]],
                                [tmp1, i64, [shl, ['-', w0, w4], 13]],
                                [t10, i64, ['+', tmp0, tmp3]],
                                [t13, i64, ['-', tmp0, tmp3]],
                                [t11, i64, ['+', tmp1, tmp2]],
                                [t12, i64, ['-', tmp1, tmp2]],
                                [oz1, i64, ['+', w7, w1]],
                                [oz2, i64, ['+', w5, w3]],
                                [oz3, i64, ['+', w7, w3]],
                                [oz4, i64, ['+', w5, w1]],
                                [oz5, i64, ['*', ['+', oz3, oz4], 9633]],
                                [mz1, i64, ['*', oz1, -7373]],
                                [mz2, i64, ['*', oz2, -20995]],
                                [mz3, i64, ['+', ['*', oz3, -16069], oz5]],
                                [mz4, i64, ['+', ['*', oz4, -3196], oz5]],
                                [s0, i64, ['+', ['*', w7, 2446], ['+', mz1, mz3]]],
                                [s1, i64, ['+', ['*', w5, 16819], ['+', mz2, mz4]]],
                                [s2, i64, ['+', ['*', w3, 25172], ['+', mz2, mz3]]],
                                [s3, i64, ['+', ['*', w1, 12299], ['+', mz1, mz4]]],
                                [p0, i64, [call, "rt_w1r5_clamp255", ['+', 128, [sar, ['+', ['+', t10, s3], 131072], 18]]]],
                                [p1, i64, [call, "rt_w1r5_clamp255", ['+', 128, [sar, ['+', ['+', t11, s2], 131072], 18]]]],
                                [p2, i64, [call, "rt_w1r5_clamp255", ['+', 128, [sar, ['+', ['+', t12, s1], 131072], 18]]]],
                                [p3, i64, [call, "rt_w1r5_clamp255", ['+', 128, [sar, ['+', ['+', t13, s0], 131072], 18]]]],
                                [p4, i64, [call, "rt_w1r5_clamp255", ['+', 128, [sar, ['+', ['-', t13, s0], 131072], 18]]]],
                                [p5, i64, [call, "rt_w1r5_clamp255", ['+', 128, [sar, ['+', ['-', t12, s1], 131072], 18]]]],
                                [p6, i64, [call, "rt_w1r5_clamp255", ['+', 128, [sar, ['+', ['-', t11, s2], 131072], 18]]]],
                                [p7, i64, [call, "rt_w1r5_clamp255", ['+', 128, [sar, ['+', ['-', t10, s3], 131072], 18]]]],
                                [pw0, i64, ['or', p0, ['or', [shl, p1, 8], ['or', [shl, p2, 16], [shl, p3, 24]]]]],
                                [pw1, i64, ['or', p4, ['or', [shl, p5, 8], ['or', [shl, p6, 16], [shl, p7, 24]]]]]
                            ],
                            [store, i32, ['i64->ptr', dp], doff, [trunc, i32, pw0]],
                            [store, i32, ['i64->ptr', dp], ['+', doff, 4], [trunc, i32, pw1]]
                        ]
                    ]
                ],
                ['set!', r, ['+', r, 1]]
            ]
        ]
    ].

%% Checked JPEG 8x8 IDCT entrypoint: validates tags (i64-vec=136), bounds, [-2147483647,2147483647] domain, fuel.
% local
xa_air_rt_w1r5_idct_routine() ->
    [
        routine,
        "rt_w1r5_idct8x8",
        [[dst, val], [doff_v, val], [stride4_v, val], [coeffs, val], [coff_v, val], [affine, i64]],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [cw, i64, ['val->i64', coeffs]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 184]],
                [tailcall, "rt_w1d_err_not_i32v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', cw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', cw], -5], 248], 136]],
                [tailcall, "rt_w1d_err_not_i64v_val", cw]
            ],
            [
                'if',
                [
                    '!=',
                    ['and', ['or', ['val->i64', doff_v], ['or', ['val->i64', stride4_v], ['val->i64', coff_v]]], 7],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [stride4, i64, [sar, ['val->i64', stride4_v], 3]],
                    [coff, i64, [sar, ['val->i64', coff_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [clen, i64, [load, i64, ['i64->ptr', cw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['u>', doff, dlen],
                        ['<', ['-', dlen, doff], 2],
                        ['<', stride4, 2],
                        ['u>', stride4, [udiv, ['-', ['-', dlen, doff], 2], 7]],
                        ['u>', coff, clen],
                        ['<', ['-', clen, coff], 64]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", 8]],
                [
                    'let*',
                    [
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                ['and', ['!=', affine, 0], ['!=', sb, 2], ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_i32v", dst, dlen, sb]]],
                        [dp, i64, ['+', ['+', ['val->i64', out], 11], [shl, doff, 2]]],
                        [cp, i64, ['+', ['+', ['val->i64', coeffs], 11], [shl, coff, 3]]],
                        [done, i64, 0]
                    ],
                    [
                        impl,
                        [
                            wasm32,
                            [
                                'if',
                                ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0],
                                [
                                    'let',
                                    [[hd, i64, [call, "rt_r5_idct8x8_hw", dp, stride4, cp, 1]]],
                                    ['if', ['>', hd, 0], ['set!', done, hd]]
                                ]
                            ]
                        ],
                        [windows, [progn]],
                        [
                            aarch64,
                            [
                                'if',
                                ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0],
                                [
                                    'let',
                                    [[hd, i64, [call, "rt_r5_idct8x8_hw", dp, stride4, cp, 1]]],
                                    ['if', ['>', hd, 0], ['set!', done, hd]]
                                ]
                            ]
                        ],
                        [
                            portable,
                            [
                                'let',
                                [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                [
                                    'if',
                                    ['!=', ['and', fl, 12], 0],
                                    [
                                        'let*',
                                        [
                                            [hm, i64, ['if', ['!=', ['and', fl, 4], 0], 2, 1]],
                                            [hd, i64, [call, "rt_r5_idct8x8_hw", dp, stride4, cp, hm]]
                                        ],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', done, 0],
                        [
                            'let',
                            [[k, i64, 0]],
                            [
                                while,
                                ['<', k, 64],
                                [
                                    'let',
                                    [[cv, i64, [load, i64, ['i64->ptr', cp], [shl, k, 3]]]],
                                    ['if', ['or', ['<', cv, -2147483647], ['>', cv, 2147483647]], [tailcall, "rt_prim_oob_val"]]
                                ],
                                ['set!', k, ['+', k, 1]]
                            ],
                            ['call-void', "rt_w1r5_idct8x8_sw", dp, stride4, cp]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Helper: quantize one Pass-2 FDCT value v with raw quantizer q in 1..255 using exact 24-bit reciprocal table.
% local
xa_air_rt_w1r5_quant1_routine() ->
    [
        routine,
        "rt_w1r5_quant1",
        [[v, i64], [q, i64], [rtab, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [[h, i64, [shl, q, 2]], [rec, i64, [zext, i64, [load, i32, ['i64->ptr', rtab], [shl, q, 2]]]]],
            [
                'if',
                ['>=', v, 0],
                [ret, [shr, ['*', [shr, ['+', v, h], 3], rec], 24]],
                [ret, ['-', 0, [shr, ['*', [shr, ['+', ['-', 0, v], h], 3], rec], 24]]]
            ]
        ]
    ].

%% Helper: map natural index (0..63) to JPEG zigzag index (0..63).
% local
xa_air_rt_w1r5_nat_to_zz_routine() ->
    [
        routine,
        "rt_w1r5_nat_to_zz",
        [[nat, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [
                [r, i64, [shr, nat, 3]],
                [c, i64, ['and', nat, 7]],
                [s, i64, ['+', [shr, nat, 3], ['and', nat, 7]]]
            ],
            [
                'if',
                ['<=', s, 7],
                [
                    'let',
                    [[tri, i64, [shr, ['*', s, ['+', s, 1]], 1]]],
                    [ret, ['if', ['==', ['and', s, 1], 0], ['+', tri, c], ['+', tri, r]]]
                ],
                [
                    'let*',
                    [[s2, i64, ['-', 14, s]], [tri, i64, ['-', 64, [shr, ['*', ['+', s2, 1], ['+', s2, 2]], 1]]]],
                    [
                        ret,
                        [
                            'if',
                            ['==', ['and', s, 1], 0],
                            ['+', tri, ['-', c, ['-', s, 7]]],
                            ['+', tri, ['-', r, ['-', s, 7]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Portable exact scalar JPEG 8x8 FDCT + quantization + zigzag store using private stack scratch.
% local
xa_air_rt_w1r5_fdct_sw_routine() ->
    [
        routine,
        "rt_w1r5_fdct8x8_sw",
        [[wsp, i64], [coff, i64], [sp, i64], [stride, i64], [qp, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[scr, ptr, [alloca, 512]], [r, i64, 0], [c, i64, 0]],
            [
                while,
                ['<', r, 8],
                [
                    'let*',
                    [
                        [rp, i64, ['+', sp, ['*', r, stride]]],
                        [d0, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', rp], 0]], 128]],
                        [d1, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', rp], 1]], 128]],
                        [d2, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', rp], 2]], 128]],
                        [d3, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', rp], 3]], 128]],
                        [d4, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', rp], 4]], 128]],
                        [d5, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', rp], 5]], 128]],
                        [d6, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', rp], 6]], 128]],
                        [d7, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', rp], 7]], 128]],
                        [t0, i64, ['+', d0, d7]],
                        [t7, i64, ['-', d0, d7]],
                        [t1, i64, ['+', d1, d6]],
                        [t6, i64, ['-', d1, d6]],
                        [t2, i64, ['+', d2, d5]],
                        [t5, i64, ['-', d2, d5]],
                        [t3, i64, ['+', d3, d4]],
                        [t4, i64, ['-', d3, d4]],
                        [t10, i64, ['+', t0, t3]],
                        [t13, i64, ['-', t0, t3]],
                        [t11, i64, ['+', t1, t2]],
                        [t12, i64, ['-', t1, t2]],
                        [ez1, i64, ['*', ['+', t12, t13], 4433]],
                        [oz1, i64, ['+', t4, t7]],
                        [oz2, i64, ['+', t5, t6]],
                        [oz3, i64, ['+', t4, t6]],
                        [oz4, i64, ['+', t5, t7]],
                        [oz5, i64, ['*', ['+', oz3, oz4], 9633]],
                        [mz1, i64, ['*', oz1, -7373]],
                        [mz2, i64, ['*', oz2, -20995]],
                        [mz3, i64, ['+', ['*', oz3, -16069], oz5]],
                        [mz4, i64, ['+', ['*', oz4, -3196], oz5]],
                        [rb, i64, [shl, r, 6]]
                    ],
                    [store, i64, scr, rb, [shl, ['+', t10, t11], 2]],
                    [store, i64, scr, ['+', rb, 32], [shl, ['-', t10, t11], 2]],
                    [store, i64, scr, ['+', rb, 16], [sar, ['+', ['+', ez1, ['*', t13, 6270]], 1024], 11]],
                    [store, i64, scr, ['+', rb, 48], [sar, ['+', ['+', ez1, ['*', t12, -15137]], 1024], 11]],
                    [store, i64, scr, ['+', rb, 56], [sar, ['+', ['+', ['*', t4, 2446], ['+', mz1, mz3]], 1024], 11]],
                    [store, i64, scr, ['+', rb, 40], [sar, ['+', ['+', ['*', t5, 16819], ['+', mz2, mz4]], 1024], 11]],
                    [store, i64, scr, ['+', rb, 24], [sar, ['+', ['+', ['*', t6, 25172], ['+', mz2, mz3]], 1024], 11]],
                    [store, i64, scr, ['+', rb, 8], [sar, ['+', ['+', ['*', t7, 12299], ['+', mz1, mz4]], 1024], 11]]
                ],
                ['set!', r, ['+', r, 1]]
            ],
            [
                'let',
                [[lnz, i64, 0], [outp, i64, ['+', wsp, [shl, coff, 3]]]],
                [
                    while,
                    ['<', c, 8],
                    [
                        'let*',
                        [
                            [cb, i64, [shl, c, 3]],
                            [d0, i64, [load, i64, scr, cb]],
                            [d1, i64, [load, i64, scr, ['+', cb, 64]]],
                            [d2, i64, [load, i64, scr, ['+', cb, 128]]],
                            [d3, i64, [load, i64, scr, ['+', cb, 192]]],
                            [d4, i64, [load, i64, scr, ['+', cb, 256]]],
                            [d5, i64, [load, i64, scr, ['+', cb, 320]]],
                            [d6, i64, [load, i64, scr, ['+', cb, 384]]],
                            [d7, i64, [load, i64, scr, ['+', cb, 448]]],
                            [t0, i64, ['+', d0, d7]],
                            [t7, i64, ['-', d0, d7]],
                            [t1, i64, ['+', d1, d6]],
                            [t6, i64, ['-', d1, d6]],
                            [t2, i64, ['+', d2, d5]],
                            [t5, i64, ['-', d2, d5]],
                            [t3, i64, ['+', d3, d4]],
                            [t4, i64, ['-', d3, d4]],
                            [t10, i64, ['+', t0, t3]],
                            [t13, i64, ['-', t0, t3]],
                            [t11, i64, ['+', t1, t2]],
                            [t12, i64, ['-', t1, t2]],
                            [ez1, i64, ['*', ['+', t12, t13], 4433]],
                            [oz1, i64, ['+', t4, t7]],
                            [oz2, i64, ['+', t5, t6]],
                            [oz3, i64, ['+', t4, t6]],
                            [oz4, i64, ['+', t5, t7]],
                            [oz5, i64, ['*', ['+', oz3, oz4], 9633]],
                            [mz1, i64, ['*', oz1, -7373]],
                            [mz2, i64, ['*', oz2, -20995]],
                            [mz3, i64, ['+', ['*', oz3, -16069], oz5]],
                            [mz4, i64, ['+', ['*', oz4, -3196], oz5]],
                            [y0, i64, [sar, ['+', ['+', t10, t11], 2], 2]],
                            [y4, i64, [sar, ['+', ['-', t10, t11], 2], 2]],
                            [y2, i64, [sar, ['+', ['+', ez1, ['*', t13, 6270]], 16384], 15]],
                            [y6, i64, [sar, ['+', ['+', ez1, ['*', t12, -15137]], 16384], 15]],
                            [y7, i64, [sar, ['+', ['+', ['*', t4, 2446], ['+', mz1, mz3]], 16384], 15]],
                            [y5, i64, [sar, ['+', ['+', ['*', t5, 16819], ['+', mz2, mz4]], 16384], 15]],
                            [y3, i64, [sar, ['+', ['+', ['*', t6, 25172], ['+', mz2, mz3]], 16384], 15]],
                            [y1, i64, [sar, ['+', ['+', ['*', t7, 12299], ['+', mz1, mz4]], 16384], 15]]
                        ],
                        [store, i64, scr, cb, y0],
                        [store, i64, scr, ['+', cb, 64], y1],
                        [store, i64, scr, ['+', cb, 128], y2],
                        [store, i64, scr, ['+', cb, 192], y3],
                        [store, i64, scr, ['+', cb, 256], y4],
                        [store, i64, scr, ['+', cb, 320], y5],
                        [store, i64, scr, ['+', cb, 384], y6],
                        [store, i64, scr, ['+', cb, 448], y7]
                    ],
                    ['set!', c, ['+', c, 1]]
                ],
                [
                    'let',
                    [[nat, i64, 0], [rtab, i64, ['val->i64', [data, "rt_d_w1r5_qrecip"]]]],
                    [
                        while,
                        ['<', nat, 64],
                        [
                            'let*',
                            [
                                [v, i64, [load, i64, scr, [shl, nat, 3]]],
                                [q, i64, [load, i64, ['i64->ptr', qp], [shl, nat, 3]]],
                                [qv, i64, [call, "rt_w1r5_quant1", v, q, rtab]],
                                [zz, i64, [call, "rt_w1r5_nat_to_zz", nat]]
                            ],
                            [store, i64, ['i64->ptr', outp], [shl, zz, 3], qv],
                            ['if', ['and', ['!=', qv, 0], ['>', zz, lnz]], ['set!', lnz, zz]]
                        ],
                        ['set!', nat, ['+', nat, 1]]
                    ]
                ],
                [store, i64, ['i64->ptr', wsp], 0, lnz]
            ]
        ]
    ].

%% Portable scalar range validation for 64-entry JPEG quantization table (1 <= q[0..63] <= 255).
% local
xa_air_rt_w1r5_fdct_chkq_sw_routine() ->
    [
        routine,
        "rt_w1r5_fdct_chkq_sw",
        [[qp0, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [[k, i64, 0], [qacc, i64, 0]],
            [
                while,
                ['<', k, 512],
                [
                    'let*',
                    [
                        [q0, i64, [load, i64, ['i64->ptr', qp0], k]],
                        [q1, i64, [load, i64, ['i64->ptr', qp0], ['+', k, 8]]],
                        [q2, i64, [load, i64, ['i64->ptr', qp0], ['+', k, 16]]],
                        [q3, i64, [load, i64, ['i64->ptr', qp0], ['+', k, 24]]],
                        [m0, i64, ['or', ['-', q0, 1], ['-', 255, q0]]],
                        [m1, i64, ['or', ['-', q1, 1], ['-', 255, q1]]],
                        [m2, i64, ['or', ['-', q2, 1], ['-', 255, q2]]],
                        [m3, i64, ['or', ['-', q3, 1], ['-', 255, q3]]]
                    ],
                    ['set!', qacc, ['or', qacc, ['or', ['or', m0, m1], ['or', m2, m3]]]]
                ],
                ['set!', k, ['+', k, 32]]
            ],
            [ret, ['if', ['<', qacc, 0], -1, 0]]
        ]
    ].

%% Checked JPEG 8x8 FDCT entrypoint: validates tags (i64-vec=136), bounds, q in 1..255, aliasing, fuel.
% local
xa_air_rt_w1r5_fdct_routine() ->
    [
        routine,
        "rt_w1r5_fdct8x8",
        [
            [ws, val],
            [coff_v, val],
            [src, val],
            [soff_v, val],
            [stride_v, val],
            [quant, val],
            [qoff_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[ww, i64, ['val->i64', ws]], [sw, i64, ['val->i64', src]], [qw, i64, ['val->i64', quant]]],
            [
                'if',
                ['or', ['!=', ['and', ww, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', ww], -5], 248], 136]],
                [tailcall, "rt_w1d_err_not_i64v_val", ww]
            ],
            [
                'if',
                ['or', ['!=', ['and', sw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', sw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", sw]
            ],
            [
                'if',
                ['or', ['!=', ['and', qw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', qw], -5], 248], 136]],
                [tailcall, "rt_w1d_err_not_i64v_val", qw]
            ],
            [
                'if',
                [
                    '!=',
                    [
                        'and',
                        [
                            'or',
                            ['val->i64', coff_v],
                            ['or', ['val->i64', soff_v], ['or', ['val->i64', stride_v], ['val->i64', qoff_v]]]
                        ],
                        7
                    ],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [coff, i64, [sar, ['val->i64', coff_v], 3]],
                    [soff, i64, [sar, ['val->i64', soff_v], 3]],
                    [stride, i64, [sar, ['val->i64', stride_v], 3]],
                    [qoff, i64, [sar, ['val->i64', qoff_v], 3]],
                    [wlen, i64, [load, i64, ['i64->ptr', ww], 3]],
                    [slen, i64, [load, i64, ['i64->ptr', sw], 3]],
                    [qlen, i64, [load, i64, ['i64->ptr', qw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', wlen, 1],
                        ['<', coff, 1],
                        ['u>', coff, wlen],
                        ['<', ['-', wlen, coff], 64],
                        ['u>', soff, slen],
                        ['<', ['-', slen, soff], 8],
                        ['<', stride, 8],
                        ['u>', stride, [udiv, ['-', ['-', slen, soff], 8], 7]],
                        ['u>', qoff, qlen],
                        ['<', ['-', qlen, qoff], 64]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", 8]],
                [
                    'let*',
                    [[fl0, i64, [call, "rt_w1f_media_hw_flags"]], [avx_q, i64, 0]],
                    [
                        impl,
                        [wasm32, [progn]],
                        [windows, [progn]],
                        [aarch64, [progn]],
                        [
                            portable,
                            [
                                'if',
                                ['and', ['!=', ['and', fl0, 4], 0], ['>=', coff, 0], ['<', coff, 4294967296]],
                                ['set!', avx_q, 1]
                            ]
                        ]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['==', avx_q, 0],
                            ['<', [call, "rt_w1r5_fdct_chkq_sw", ['+', ['+', qw, 11], [shl, qoff, 3]]], 0]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        'let*',
                        [
                            [
                                q_ov,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['==', ww, qw],
                                        [
                                            'or',
                                            ['==', qoff, 0],
                                            ['and', ['u<', qoff, coff], ['u<', ['-', coff, qoff], 64]],
                                            ['and', ['u<=', coff, qoff], ['u<', ['-', qoff, coff], 64]]
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                in_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', affine, 0],
                                        ['!=', sb, 2],
                                        ['==', q_ov, 0],
                                        ['==', [call, "rt_w1d_vec_writable", ['-', ww, 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [out, val, ['if', ['!=', in_p, 0], ws, [call, "rt_w1f_clone_i64v", ws, wlen, sb]]],
                            [wsp, i64, ['+', ['val->i64', out], 11]],
                            [sp, i64, ['+', ['+', ['val->i64', src], 11], soff]],
                            [qp, i64, ['+', ['+', ['val->i64', quant], 11], [shl, qoff, 3]]],
                            [rtab, i64, ['val->i64', [data, "rt_d_w1r5_qrecip"]]],
                            [done, i64, 0]
                        ],
                        [
                            impl,
                            [
                                wasm32,
                                [
                                    'if',
                                    ['!=', ['and', fl0, 1], 0],
                                    [
                                        'let',
                                        [[hd, i64, [call, "rt_r5_fdct8x8_hw", wsp, coff, sp, stride, qp, rtab]]],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ]
                            ],
                            [windows, [progn]],
                            [
                                aarch64,
                                [
                                    'if',
                                    ['!=', ['and', fl0, 4], 0],
                                    [
                                        'let',
                                        [[hd, i64, [call, "rt_r5_fdct8x8_hw", wsp, coff, sp, stride, qp, rtab]]],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ]
                            ],
                            [
                                portable,
                                [
                                    'if',
                                    ['and', ['!=', ['and', fl0, 12], 0], ['>=', coff, 0], ['<', coff, 4294967296]],
                                    [
                                        'let*',
                                        [
                                            [coff_m, i64, ['if', ['!=', ['and', fl0, 4], 0], ['or', coff, 4294967296], coff]],
                                            [hd, i64, [call, "rt_r5_fdct8x8_hw", wsp, coff_m, sp, stride, qp, rtab]]
                                        ],
                                        ['if', ['<', hd, 0], [tailcall, "rt_prim_oob_val"]],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['==', done, 0],
                            [
                                progn,
                                [
                                    'if',
                                    ['and', ['!=', avx_q, 0], ['<', [call, "rt_w1r5_fdct_chkq_sw", qp], 0]],
                                    [tailcall, "rt_prim_oob_val"]
                                ],
                                ['call-void', "rt_w1r5_fdct8x8_sw", wsp, coff, sp, stride, qp]
                            ]
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Helper: clamp signed i64 to [-128, 127].
% local
xa_air_rt_w1r5_clamp_s8_routine() ->
    [
        routine,
        "rt_w1r5_clamp_s8",
        [[v, i64]],
        '->',
        [i64],
        [attrs, noguard],
        ['if', ['<', v, -128], [ret, -128]],
        ['if', ['>', v, 127], [ret, 127]],
        [ret, v]
    ].

%% Helper: absolute difference |a - b|.
% local
xa_air_rt_w1r5_adiff_routine() ->
    [
        routine,
        "rt_w1r5_adiff",
        [[a, i64], [b, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [ret, ['if', ['>=', a, b], ['-', a, b], ['-', b, a]]]
    ].

%% Helper: filter one 8-tap VP8 normal edge line at base `p` with tap step `step` (writes ONLY modified taps).
% local
xa_air_rt_w1r5_vp8_lpf_line_routine() ->
    [
        routine,
        "rt_w1r5_vp8_lpf_line",
        [[is_mb, i64], [p, i64], [step, i64], [thresh2, i64], [lim, i64], [hev, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let*',
            [
                [s2, i64, ['+', step, step]],
                [s3, i64, ['+', s2, step]],
                [s4, i64, ['+', s2, s2]],
                [p0, i64, [zext, i64, [load, i8, ['i64->ptr', ['-', p, step]], 0]]],
                [q0, i64, [zext, i64, [load, i8, ['i64->ptr', p], 0]]],
                [p1, i64, [zext, i64, [load, i8, ['i64->ptr', ['-', p, s2]], 0]]],
                [q1, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', p, step]], 0]]],
                [p2, i64, [zext, i64, [load, i8, ['i64->ptr', ['-', p, s3]], 0]]],
                [q2, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', p, s2]], 0]]],
                [p3, i64, [zext, i64, [load, i8, ['i64->ptr', ['-', p, s4]], 0]]],
                [q3, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', p, s3]], 0]]],
                [dq0, i64, ['-', q0, p0]],
                [dp1, i64, ['-', p1, q1]],
                [adq0, i64, [call, "rt_w1r5_adiff", q0, p0]],
                [adp1, i64, [call, "rt_w1r5_adiff", p1, q1]]
            ],
            ['if', ['>', ['+', [shl, adq0, 2], adp1], thresh2], [ret]],
            [
                'if',
                [
                    'or',
                    ['>', [call, "rt_w1r5_adiff", p1, p0], lim],
                    ['>', [call, "rt_w1r5_adiff", q1, q0], lim],
                    ['>', [call, "rt_w1r5_adiff", p2, p1], lim],
                    ['>', [call, "rt_w1r5_adiff", q2, q1], lim],
                    ['>', [call, "rt_w1r5_adiff", p3, p2], lim],
                    ['>', [call, "rt_w1r5_adiff", q3, q2], lim]
                ],
                [ret]
            ],
            [
                'let',
                [
                    [
                        is_hev,
                        i64,
                        [
                            'if',
                            ['or', ['>', [call, "rt_w1r5_adiff", p1, p0], hev], ['>', [call, "rt_w1r5_adiff", q1, q0], hev]],
                            1,
                            0
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', is_hev, 0],
                    [
                        'let*',
                        [
                            [a, i64, [call, "rt_w1r5_clamp_s8", ['+', ['*', 3, dq0], [call, "rt_w1r5_clamp_s8", dp1]]]],
                            [a1, i64, [sar, [call, "rt_w1r5_clamp_s8", ['+', a, 4]], 3]],
                            [a2, i64, [sar, [call, "rt_w1r5_clamp_s8", ['+', a, 3]], 3]]
                        ],
                        [store, i8, ['i64->ptr', ['-', p, step]], 0, [trunc, i8, [call, "rt_w1r5_clamp255", ['+', p0, a2]]]],
                        [store, i8, ['i64->ptr', p], 0, [trunc, i8, [call, "rt_w1r5_clamp255", ['-', q0, a1]]]]
                    ],
                    [
                        'if',
                        ['!=', is_mb, 0],
                        [
                            'let*',
                            [
                                [a, i64, [call, "rt_w1r5_clamp_s8", ['+', ['*', 3, dq0], [call, "rt_w1r5_clamp_s8", dp1]]]],
                                [a1, i64, [sar, ['+', ['*', 27, a], 63], 7]],
                                [a2, i64, [sar, ['+', ['*', 18, a], 63], 7]],
                                [a3, i64, [sar, ['+', ['*', 9, a], 63], 7]]
                            ],
                            [store, i8, ['i64->ptr', ['-', p, s3]], 0, [trunc, i8, [call, "rt_w1r5_clamp255", ['+', p2, a3]]]],
                            [store, i8, ['i64->ptr', ['-', p, s2]], 0, [trunc, i8, [call, "rt_w1r5_clamp255", ['+', p1, a2]]]],
                            [store, i8, ['i64->ptr', ['-', p, step]], 0, [trunc, i8, [call, "rt_w1r5_clamp255", ['+', p0, a1]]]],
                            [store, i8, ['i64->ptr', p], 0, [trunc, i8, [call, "rt_w1r5_clamp255", ['-', q0, a1]]]],
                            [store, i8, ['i64->ptr', ['+', p, step]], 0, [trunc, i8, [call, "rt_w1r5_clamp255", ['-', q1, a2]]]],
                            [store, i8, ['i64->ptr', ['+', p, s2]], 0, [trunc, i8, [call, "rt_w1r5_clamp255", ['-', q2, a3]]]]
                        ],
                        [
                            'let*',
                            [
                                [fw, i64, [call, "rt_w1r5_clamp_s8", ['*', 3, dq0]]],
                                [a1, i64, [sar, [call, "rt_w1r5_clamp_s8", ['+', fw, 4]], 3]],
                                [a2, i64, [sar, [call, "rt_w1r5_clamp_s8", ['+', fw, 3]], 3]],
                                [a3, i64, [sar, ['+', a1, 1], 1]]
                            ],
                            [store, i8, ['i64->ptr', ['-', p, s2]], 0, [trunc, i8, [call, "rt_w1r5_clamp255", ['+', p1, a3]]]],
                            [store, i8, ['i64->ptr', ['-', p, step]], 0, [trunc, i8, [call, "rt_w1r5_clamp255", ['+', p0, a2]]]],
                            [store, i8, ['i64->ptr', p], 0, [trunc, i8, [call, "rt_w1r5_clamp255", ['-', q0, a1]]]],
                            [store, i8, ['i64->ptr', ['+', p, step]], 0, [trunc, i8, [call, "rt_w1r5_clamp255", ['-', q1, a3]]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Portable exact scalar VP8 normal loop filter across `count` (8 or 16) lines.
% local
xa_air_rt_w1r5_vp8_lpf_sw_routine() ->
    [
        routine,
        "rt_w1r5_vp8_lpf_sw",
        [[mode, i64], [dp, i64], [stride, i64], [cnt, i64], [blh, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let*',
            [
                [is_mb, i64, ['if', ['<', mode, 2], 1, 0]],
                [is_v, i64, ['and', mode, 1]],
                [tap_step, i64, ['if', ['!=', is_v, 0], 1, stride]],
                [line_step, i64, ['if', ['!=', is_v, 0], stride, 1]],
                [blim, i64, ['and', [shr, blh, 16], 255]],
                [thresh2, i64, ['+', [shl, blim, 1], 1]],
                [lim, i64, ['and', [shr, blh, 8], 255]],
                [hev, i64, ['and', blh, 255]],
                [i, i64, 0]
            ],
            [
                while,
                ['<', i, cnt],
                [
                    'call-void',
                    "rt_w1r5_vp8_lpf_line",
                    is_mb,
                    ['+', dp, ['*', i, line_step]],
                    tap_step,
                    thresh2,
                    lim,
                    hev
                ],
                ['set!', i, ['+', i, 1]]
            ]
        ]
    ].

%% Checked VP8 normal loop filter entrypoint: validates tags, H/V row-local column bounds, fuel, and dispatches HW.
% local
xa_air_rt_w1r5_vp8_lpf_routine() ->
    [
        routine,
        "rt_w1r5_vp8_lpf",
        [
            [mode_v, val],
            [dst, val],
            [doff_v, val],
            [stride_v, val],
            [cnt_v, val],
            [blh_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            ['if', ['!=', ['and', ['val->i64', mode_v], 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
            [
                'if',
                [
                    '!=',
                    [
                        'and',
                        [
                            'or',
                            ['val->i64', doff_v],
                            ['or', ['val->i64', stride_v], ['or', ['val->i64', cnt_v], ['val->i64', blh_v]]]
                        ],
                        7
                    ],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [mode, i64, [sar, ['val->i64', mode_v], 3]],
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [stride, i64, [sar, ['val->i64', stride_v], 3]],
                    [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                    [blh, i64, [sar, ['val->i64', blh_v], 3]],
                    [blim, i64, ['and', [shr, blh, 16], 255]],
                    [lim, i64, ['and', [shr, blh, 8], 255]],
                    [hev, i64, ['and', blh, 255]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['u>', mode, 3],
                        ['and', ['!=', cnt, 8], ['!=', cnt, 16]],
                        ['u>', blim, 193],
                        ['u>', lim, 63],
                        ['u>', hev, 2],
                        ['!=', blh, ['or', [shl, blim, 16], ['or', [shl, lim, 8], hev]]],
                        ['u>', doff, dlen]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'if',
                    ['==', ['and', mode, 1], 0],
                    [
                        'if',
                        [
                            'or',
                            ['<', stride, cnt],
                            ['u>', stride, [shr, dlen, 2]],
                            ['u<', doff, [shl, stride, 2]],
                            ['<', ['-', dlen, doff], cnt],
                            ['u>', ['*', 3, stride], ['-', ['-', dlen, doff], cnt]],
                            ['u>', [urem, doff, stride], ['-', stride, cnt]]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        progn,
                        [
                            'if',
                            [
                                'or',
                                ['<', dlen, 8],
                                ['<', stride, 8],
                                ['u>', stride, [udiv, ['-', dlen, 4], ['-', cnt, 1]]],
                                ['<', doff, 4],
                                ['<', ['-', dlen, doff], 4],
                                ['u>', ['*', ['-', cnt, 1], stride], ['-', ['-', dlen, doff], 4]]
                            ],
                            [tailcall, "rt_prim_oob_val"]
                        ],
                        [
                            'let',
                            [[col, i64, [urem, doff, stride]]],
                            ['if', ['or', ['<', col, 4], ['u>', col, ['-', stride, 4]]], [tailcall, "rt_prim_oob_val"]]
                        ]
                    ]
                ],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", 4]],
                [
                    'let*',
                    [
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                ['and', ['!=', affine, 0], ['!=', sb, 2], ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                        [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                        [done, i64, 0],
                        [mc, i64, ['or', mode, [shl, cnt, 4]]]
                    ],
                    [
                        impl,
                        [
                            wasm32,
                            [
                                'if',
                                ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0],
                                [
                                    'let',
                                    [[hd, i64, [call, "rt_r5_vp8_lpf_hw", ['or', mc, 4096], dp, stride, blh]]],
                                    ['if', ['>', hd, 0], ['set!', done, hd]]
                                ]
                            ]
                        ],
                        [windows, [progn]],
                        [
                            aarch64,
                            [
                                'if',
                                ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0],
                                [
                                    'let',
                                    [[hd, i64, [call, "rt_r5_vp8_lpf_hw", ['or', mc, 4096], dp, stride, blh]]],
                                    ['if', ['>', hd, 0], ['set!', done, hd]]
                                ]
                            ]
                        ],
                        [
                            portable,
                            [
                                'let',
                                [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                [
                                    'if',
                                    ['!=', ['and', fl, 12], 0],
                                    [
                                        'let*',
                                        [
                                            [hm, i64, ['if', ['!=', ['and', fl, 4], 0], 2, 1]],
                                            [hd, i64, [call, "rt_r5_vp8_lpf_hw", ['or', mc, [shl, hm, 12]], dp, stride, blh]]
                                        ],
                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['==', done, 0], ['call-void', "rt_w1r5_vp8_lpf_sw", mode, dp, stride, cnt, blh]],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Build one shared/affine pair of 9-arg R5 codec entrypoints tailcalling `target` with affine 0 or 1.
% local
xa_air_rt_w1r5_mk_pair(Sfx, Target) ->
    [
        [routine, ("rt_b_r5_" ++ Sfx), [[flt, val], [bpp, val], [dst, val], [doff, val], [raw, val], [roff, val], [prev, val], [poff, val], [rb, val]], '->', [val], [attrs, noguard], [tailcall, Target, flt, bpp, dst, doff, raw, roff, prev, poff, rb, 0]],
        [routine, ("rt_fbip_r5_" ++ Sfx), [[flt, val], [bpp, val], [dst, val], [doff, val], [raw, val], [roff, val], [prev, val], [poff, val], [rb, val]], '->', [val], [attrs, noguard], [tailcall, Target, flt, bpp, dst, doff, raw, roff, prev, poff, rb, 1]]
    ].

%% Build all per-codec specialized R5 entrypoints for automatic dead-code tree-shaking.
% local
xa_air_rt_w1r5_split_entries(Specs, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Acc;
        false ->
            xa_air_rt_w1r5_split_entries(
                al_cdr(Specs),
                (xa_air_rt_w1r5_mk_pair(al_car(al_car(Specs)), al_cdr(al_car(Specs))) ++ Acc)
            )
    end.

%% Shared and affine FBIP entrypoints for all 5 R5 codec builtins plus per-codec tree-shaken entrypoints.
% local
xa_air_rt_w1r5_entries() ->
    (xa_air_rt_w1r5_split_entries(
    [
        ["png_core" | "rt_w1r5_png_core"],
        ["pal8_rows" | "rt_w1r5_pal8_rows_ext"],
        ["alpha_splice" | "rt_w1r5_alpha_splice_ext"],
        ["media_row" | "rt_w1r5_media_row_ext"],
        ["media_ext" | "rt_w1r5_media_ext"],
        ["color_row" | "rt_w1r5_color_row_ext"],
        ["color_strip420" | "rt_w1r5_color_strip420_ext"],
        ["vp8_fancy_strip" | "rt_w1r5_vp8_fancy_strip_ext"],
        ["color_strip_rgb420" | "rt_w1r5_color_strip_rgb420_ext"],
        ["color_ext" | "rt_w1r5_color_ext"],
        ["inflate_ext" | "rt_w1r5_inflate_ext"],
        ["jpeg_emit_ext" | "rt_w1r5_jpeg_emit_ext"],
        ["jpeg_enc_row_ext" | "rt_w1r5_jpeg_enc_row_ext"],
        ["jpeg_dec_ext" | "rt_w1r5_jpeg_dec_ext"],
        ["vp8l_dec_ext" | "rt_w1r5_vp8l_dec_ext"],
        ["vp8l_xform_u8_ext" | "rt_w1r5_vp8l_xform_u8_ext"],
        ["jpeg_prog_ext" | "rt_w1r5_jpeg_prog_ext"],
        ["vp8_ext" | "rt_w1r5_vp8_ext"]
    ],
    nil
) ++ [
    [
        routine,
        "rt_b_u8_vec_png_unfilter_row",
        [
            [flt, val],
            [bpp, val],
            [dst, val],
            [doff, val],
            [raw, val],
            [roff, val],
            [prev, val],
            [poff, val],
            [rb, val]
        ],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1r5_png_unfilter", flt, bpp, dst, doff, raw, roff, prev, poff, rb, 0]
    ],
    [
        routine,
        "rt_fbip_u8_vec_png_unfilter_row",
        [
            [flt, val],
            [bpp, val],
            [dst, val],
            [doff, val],
            [raw, val],
            [roff, val],
            [prev, val],
            [poff, val],
            [rb, val]
        ],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1r5_png_unfilter", flt, bpp, dst, doff, raw, roff, prev, poff, rb, 1]
    ],
    [
        routine,
        "rt_b_i32_vec_vp8l_xform",
        [[op, val], [dst, val], [doff, val], [prev, val], [poff, val], [px, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1r5_vp8l_xform", op, dst, doff, prev, poff, px, 0]
    ],
    [
        routine,
        "rt_fbip_i32_vec_vp8l_xform",
        [[op, val], [dst, val], [doff, val], [prev, val], [poff, val], [px, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1r5_vp8l_xform", op, dst, doff, prev, poff, px, 1]
    ],
    [
        routine,
        "rt_b_i32_vec_jpeg_idct8x8",
        [[dst, val], [doff, val], [stride4, val], [coeffs, val], [coff, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1r5_idct8x8", dst, doff, stride4, coeffs, coff, 0]
    ],
    [
        routine,
        "rt_fbip_i32_vec_jpeg_idct8x8",
        [[dst, val], [doff, val], [stride4, val], [coeffs, val], [coff, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1r5_idct8x8", dst, doff, stride4, coeffs, coff, 1]
    ],
    [
        routine,
        "rt_b_i64_vec_jpeg_fdct8x8",
        [[ws, val], [coff, val], [src, val], [soff, val], [stride, val], [quant, val], [qoff, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1r5_fdct8x8", ws, coff, src, soff, stride, quant, qoff, 0]
    ],
    [
        routine,
        "rt_fbip_i64_vec_jpeg_fdct8x8",
        [[ws, val], [coff, val], [src, val], [soff, val], [stride, val], [quant, val], [qoff, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1r5_fdct8x8", ws, coff, src, soff, stride, quant, qoff, 1]
    ],
    [
        routine,
        "rt_b_u8_vec_vp8_lpf",
        [[mode, val], [dst, val], [doff, val], [stride, val], [cnt, val], [blh, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1r5_vp8_lpf", mode, dst, doff, stride, cnt, blh, 0]
    ],
    [
        routine,
        "rt_fbip_u8_vec_vp8_lpf",
        [[mode, val], [dst, val], [doff, val], [stride, val], [cnt, val], [blh, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1r5_vp8_lpf", mode, dst, doff, stride, cnt, blh, 1]
    ]
]).

%% Assemble all Wave 13 R5 runtime routines into one flat list appended to xa-air-rt-w1f-routines.
xa_air_rt_w1r5_routines() ->
    ([xa_air_rt_w1r5_clone_i64v_routine()] ++ (xa_air_rt_w1r5_hw_stubs() ++ ([
    xa_air_rt_w1r5_png_sw_routine(),
    xa_air_rt_w1r5_media_ext_sw_routine(),
    xa_air_rt_w1r5_pal8_rows_routine(),
    xa_air_rt_w1r5_pal8_rows_ext_routine(),
    xa_air_rt_w1r5_alpha_splice_ext_routine(),
    xa_air_rt_w1r5_media_row_ext_routine(),
    xa_air_rt_w1r5_media_ext_routine(),
    xa_air_rt_w1r5_color_sw_routine(),
    xa_air_rt_w1r5_color420_dir_sw_routine(),
    xa_air_rt_w1r5_color_strip420_routine(),
    xa_air_rt_w1r5_vp8_fancy_dir_sw_routine(),
    xa_air_rt_w1r5_vp8_fancy_strip_routine(),
    xa_air_rt_w1r5_color_strip_rgb420_routine(),
    xa_air_rt_w1r5_color_strip_ext_routine(
        "rt_w1r5_color_strip420_ext",
        "rt_w1r5_color_strip420",
        10,
        11,
        true
    ),
    xa_air_rt_w1r5_color_strip_ext_routine(
        "rt_w1r5_vp8_fancy_strip_ext",
        "rt_w1r5_vp8_fancy_strip",
        10,
        15,
        true
    ),
    xa_air_rt_w1r5_color_strip_ext_routine(
        "rt_w1r5_color_strip_rgb420_ext",
        "rt_w1r5_color_strip_rgb420",
        11,
        11,
        nil
    ),
    xa_air_rt_w1r5_color_row_ext_routine(),
    xa_air_rt_w1r5_color_ext_routine(),
    xa_air_rt_w1r5_inflate_ext_routine(),
    xa_air_rt_w1r5_jpeg_emit_ext_routine(),
    xa_air_rt_w1r5_jpeg_enc_row_ext_routine(),
    xa_air_rt_w1r5_jpeg_dec_ext_routine(),
    xa_air_rt_w1r5_vp8l_dec_ext_routine(),
    xa_air_rt_w1r5_vp8l_xform_u8_routine(),
    xa_air_rt_w1r5_jpeg_prog_dc_routine(),
    xa_air_rt_w1r5_jpeg_prog_dc_sc_routine(),
    xa_air_rt_w1r5_jpeg_prog_safe_routine(),
    xa_air_rt_w1r5_jpeg_prog_ext_routine(),
    xa_air_rt_w1r5_vp8_lpf_plane_routine(),
    xa_air_rt_w1r5_vp8_p0_row_routine(),
    xa_air_rt_w1r5_vp8_ext_routine(),
    xa_air_rt_w1r5_png_core_routine(),
    xa_air_rt_w1r5_png_routine(),
    xa_air_rt_w1r5_vp8l_avg2_routine(),
    xa_air_rt_w1r5_vp8l_add_routine(),
    xa_air_rt_w1r5_vp8l_sad_routine(),
    xa_air_rt_w1r5_vp8l_clamp_routine(),
    xa_air_rt_w1r5_vp8l_sw_routine(),
    xa_air_rt_w1r5_vp8l_routine(),
    xa_air_rt_w1r5_clamp255_routine(),
    xa_air_rt_w1r5_idct_sw_routine(),
    xa_air_rt_w1r5_idct_routine(),
    xa_air_rt_w1r5_quant1_routine(),
    xa_air_rt_w1r5_nat_to_zz_routine(),
    xa_air_rt_w1r5_fdct_sw_routine(),
    xa_air_rt_w1r5_fdct_chkq_sw_routine(),
    xa_air_rt_w1r5_fdct_routine(),
    xa_air_rt_w1r5_clamp_s8_routine(),
    xa_air_rt_w1r5_adiff_routine(),
    xa_air_rt_w1r5_vp8_lpf_line_routine(),
    xa_air_rt_w1r5_vp8_lpf_sw_routine(),
    xa_air_rt_w1r5_vp8_lpf_routine()
] ++ xa_air_rt_w1r5_entries()))).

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

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

