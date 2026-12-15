% [Alien pure view (erlang) | 51 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_slice_routines/0, xa_air_rt_w1d_crypto_routines/0, xa_air_rt_w1d_vec_make_routines/0, xa_air_rt_w1d_f32_dots_win/0, xa_air_rt_w1d_beam_search_routines/0, xa_air_rt_w1d_code_scan_routines/0, xa_air_rt_w1d_u8_2d_routines/0, xa_air_rt_w1d_rng/0, xa_air_rt_w1d_strbuf_freeze_routines/0, xa_air_rt_w1d_html_data/0, xa_air_rt_w1d_html_scan_routines/0]).

%% Emits a string-or-slice decode form assigning byte pointer `bvar` and length `lvar` from word `wvar`/`tvar`.
% local
xa_air_rt_w1d_str_or_slice(Wvar, Tvar, Bvar, Lvar, Spvar, Bsvar, Err) ->
    xa_air_rt_pal_ffi_sub(
        [
            'if',
            ['==', '__t__', 2],
            [
                progn,
                ['set!', '__l__', [load, i64, ['i64->ptr', ['-', '__w__', 2]], 8]],
                ['set!', '__b__', ['+', ['-', '__w__', 2], 16]]
            ],
            [
                'if',
                [
                    'and',
                    ['==', '__t__', 5],
                    ['==', ['and', [load, i64, ['i64->ptr', ['-', '__w__', 5]], 0], 248], 200]
                ],
                [
                    'let*',
                    [['__sp__', ptr, ['i64->ptr', ['-', '__w__', 5]]], ['__bs__', val, [load, val, '__sp__', 8]]],
                    ['set!', '__l__', [load, i64, '__sp__', 24]],
                    ['set!', '__b__', ['+', ['+', ['-', ['val->i64', '__bs__'], 2], 16], [load, i64, '__sp__', 16]]]
                ],
                '__err__'
            ]
        ],
        [
            al_cons('__w__', Wvar),
            al_cons('__t__', Tvar),
            al_cons('__b__', Bvar),
            al_cons('__l__', Lvar),
            al_cons('__sp__', Spvar),
            al_cons('__bs__', Bsvar),
            al_cons('__err__', Err)
        ]
    ).

%% Part 1 of the Group C slice/string routine bundle (`rt_slice_chk` .. `rt_b_slice_ref`).
% local
xa_air_rt_w1d_slice_part_01() ->
    [
        [
            routine,
            "rt_slice_chk",
            [[s, val], [i, val], [j, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wi, i64, ['val->i64', i]], [wj, i64, ['val->i64', j]]],
                ['if', ['or', ['!=', ['and', wi, 7], 0], ['!=', ['and', wj, 7], 0]], [tailcall, "rt_prim_oob_val"]],
                [
                    'let*',
                    [
                        [si, i64, [sar, wi, 3]],
                        [sj, i64, [sar, wj, 3]],
                        [ws, i64, ['val->i64', s]],
                        [ts, i64, ['and', ws, 7]],
                        [slen, i64, 0]
                    ],
                    [
                        'if',
                        ['==', ts, 2],
                        ['set!', slen, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]],
                        [
                            'if',
                            ['and', ['==', ts, 5], ['==', ['and', [load, i64, ['i64->ptr', ['-', ws, 5]], 0], 248], 200]],
                            ['set!', slen, [load, i64, ['i64->ptr', ['-', ws, 5]], 24]],
                            [tailcall, "rt_w1d_err_not_str_val"]
                        ]
                    ],
                    ['if', ['or', ['<', si, 0], ['>', si, sj], ['>', sj, slen]], [tailcall, "rt_prim_oob_val"]],
                    [ret, [nil]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_slice_alloc_slow",
            [[bstr, val], [off, i64], [slen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[p, i64, [call, "rt_alloc", 32]], [pp, ptr, ['i64->ptr', p]]],
                [store, i64, pp, 0, 8392],
                [store, val, pp, 8, bstr],
                [store, i64, pp, 16, off],
                [store, i64, pp, 24, slen],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_b_slice",
            [[s, val], [start, val], ['end', val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w1, i64, ['val->i64', start]], [w2, i64, ['val->i64', 'end']]],
                ['if', ['or', ['!=', ['and', w1, 7], 0], ['!=', ['and', w2, 7], 0]], [tailcall, "rt_prim_oob_val"]],
                [
                    'let*',
                    [
                        [ws, i64, ['val->i64', s]],
                        [ts, i64, ['and', ws, 7]],
                        [bstr, val, s],
                        [off0, i64, 0],
                        [len0, i64, 0]
                    ],
                    [
                        'if',
                        ['==', ts, 2],
                        ['set!', len0, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]],
                        [
                            'if',
                            ['and', ['==', ts, 5], ['==', ['and', [load, i64, ['i64->ptr', ['-', ws, 5]], 0], 248], 200]],
                            [
                                'let',
                                [[sp, ptr, ['i64->ptr', ['-', ws, 5]]]],
                                ['set!', bstr, [load, val, sp, 8]],
                                ['set!', off0, [load, i64, sp, 16]],
                                ['set!', len0, [load, i64, sp, 24]]
                            ],
                            [tailcall, "rt_w1d_err_not_str_val"]
                        ]
                    ],
                    [
                        'let',
                        [[si, i64, [sar, w1, 3]], [ei, i64, [sar, w2, 3]]],
                        ['if', ['or', ['<', si, 0], ['>', si, ei], ['>', ei, len0]], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let*',
                            [[cur, i64, ['hp-get']], [lim, i64, ['hl-get']], [nxt, i64, ['+', cur, 32]]],
                            [
                                'if',
                                ['and', ['u>=', nxt, cur], ['u<=', nxt, lim]],
                                [
                                    progn,
                                    ['hp-set', nxt],
                                    [
                                        'let',
                                        [[pp, ptr, ['i64->ptr', cur]]],
                                        [store, i64, pp, 0, 8392],
                                        [store, val, pp, 8, bstr],
                                        [store, i64, pp, 16, ['+', off0, si]],
                                        [store, i64, pp, 24, ['-', ei, si]],
                                        [ret, ['i64->val', ['or', cur, 5]]]
                                    ]
                                ]
                            ],
                            [tailcall, "rt_w1d_slice_alloc_slow", bstr, ['+', off0, si], ['-', ei, si]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_slicep",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 5], [ret, [nil]]],
                [
                    'let',
                    [[hdr, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 0]]],
                    [ret, ['if', ['==', ['and', hdr, 248], 200], ['$alien:sym:true'], [nil]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_slice_len",
            [[sl, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', sl]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_slice_val"]],
                [
                    'let',
                    [[sp, ptr, ['i64->ptr', ['-', w, 5]]]],
                    ['if', ['!=', ['and', [load, i64, sp, 0], 248], 200], [tailcall, "rt_w1d_err_not_slice_val"]],
                    [ret, ['fix-word', [shl, [load, i64, sp, 24], 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_slice_ref",
            [[sl, val], [idx, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', sl]], [wi, i64, ['val->i64', idx]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_slice_val"]],
                [
                    'let',
                    [[sp, ptr, ['i64->ptr', ['-', w, 5]]]],
                    ['if', ['!=', ['and', [load, i64, sp, 0], 248], 200], [tailcall, "rt_w1d_err_not_slice_val"]],
                    ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                    [
                        'let*',
                        [[slen, i64, [load, i64, sp, 24]], [i, i64, [sar, wi, 3]]],
                        [
                            'if',
                            ['u>=', i, slen],
                            [
                                progn,
                                ['if', ['<', i, 0], ['set!', i, ['+', i, slen]]],
                                ['if', ['u>=', i, slen], [tailcall, "rt_prim_oob_val"]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [bstr, val, [load, val, sp, 8]],
                                [off, i64, [load, i64, sp, 16]],
                                [b, i8, [load, i8, ['i64->ptr', ['val->i64', bstr]], ['+', ['+', 14, off], i]]]
                            ],
                            [ret, ['fix-word', [shl, [zext, i64, b], 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 2 of the Group C slice/string routine bundle (`rt_b_slice_eq` .. `rt_b_slice_to_symbol`).
% local
xa_air_rt_w1d_slice_part_02() ->
    xa_air_rt_pal_ffi_sub(
        [
            [
                routine,
                "rt_b_slice_eq",
                [[a, val], [b, val]],
                '->',
                [val],
                [attrs, noguard],
                [
                    'let',
                    [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                    ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_slice_eq_full", a, b]],
                    [
                        'if',
                        ['==', ['and', wa, 7], 2],
                        [
                            progn,
                            [
                                'if',
                                ['==', ['and', wb, 7], 2],
                                [
                                    tailcall,
                                    "rt_w1d_eq_bytes_val",
                                    ['+', wa, 14],
                                    [load, i64, ['i64->ptr', ['-', wa, 2]], 8],
                                    ['+', wb, 14],
                                    [load, i64, ['i64->ptr', ['-', wb, 2]], 8]
                                ]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['!=', ['and', wb, 7], 5],
                                    ['!=', ['and', [load, i64, ['i64->ptr', ['-', wb, 5]], 0], 248], 200]
                                ],
                                [tailcall, "rt_w1d_slice_eq_full", a, b]
                            ],
                            [
                                'let',
                                [[spb, ptr, ['i64->ptr', ['-', wb, 5]]]],
                                [
                                    tailcall,
                                    "rt_w1d_eq_bytes_val",
                                    ['+', wa, 14],
                                    [load, i64, ['i64->ptr', ['-', wa, 2]], 8],
                                    ['+', ['+', ['val->i64', [load, val, spb, 8]], 14], [load, i64, spb, 16]],
                                    [load, i64, spb, 24]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['and', wa, 7], 5],
                            ['!=', ['and', [load, i64, ['i64->ptr', ['-', wa, 5]], 0], 248], 200]
                        ],
                        [tailcall, "rt_w1d_slice_eq_full", a, b]
                    ],
                    [
                        'let*',
                        [
                            [spa, ptr, ['i64->ptr', ['-', wa, 5]]],
                            [pa, i64, ['+', ['+', ['val->i64', [load, val, spa, 8]], 14], [load, i64, spa, 16]]],
                            [la, i64, [load, i64, spa, 24]]
                        ],
                        [
                            'if',
                            ['==', ['and', wb, 7], 2],
                            [tailcall, "rt_w1d_eq_bytes_val", pa, la, ['+', wb, 14], [load, i64, ['i64->ptr', ['-', wb, 2]], 8]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['!=', ['and', wb, 7], 5],
                                ['!=', ['and', [load, i64, ['i64->ptr', ['-', wb, 5]], 0], 248], 200]
                            ],
                            [tailcall, "rt_w1d_slice_eq_full", a, b]
                        ],
                        [
                            'let',
                            [[spb, ptr, ['i64->ptr', ['-', wb, 5]]]],
                            [
                                tailcall,
                                "rt_w1d_eq_bytes_val",
                                pa,
                                la,
                                ['+', ['+', ['val->i64', [load, val, spb, 8]], 14], [load, i64, spb, 16]],
                                [load, i64, spb, 24]
                            ]
                        ]
                    ]
                ]
            ],
            [
                routine,
                "rt_w1d_slice_eq_full",
                [[a, val], [b, val]],
                '->',
                [val],
                [attrs, noguard],
                [
                    'let*',
                    [
                        [wa, i64, ['val->i64', a]],
                        [wb, i64, ['val->i64', b]],
                        [ta, i64, ['and', wa, 7]],
                        [tb, i64, ['and', wb, 7]],
                        [ba, i64, 0],
                        [la, i64, 0],
                        [bb, i64, 0],
                        [lb, i64, 0]
                    ],
                    '__dec_a__',
                    '__dec_b__',
                    ['if', ['!=', la, lb], [ret, [nil]]],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, la, 6]]]],
                    ['if', ['==', ba, bb], [ret, ['$alien:sym:true']]],
                    [ret, ['if', ['!=', [call, "rt_w1d_eq_bytes_raw", ba, la, bb, lb], 0], ['$alien:sym:true'], [nil]]]
                ]
            ],
            [
                routine,
                "rt_b_slice_to_string",
                [[sl, val]],
                '->',
                [val],
                [
                    'let',
                    [[w, i64, ['val->i64', sl]]],
                    ['if', ['!=', ['and', w, 7], 5], [progn, ['call-void', "rt_err_not_slice"], [ret, [nil]]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 200],
                        [progn, ['call-void', "rt_err_not_slice"], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[slen, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 24]]],
                        ['if', ['<=', slen, 0], [ret, [data, "rt_d_empty"]]],
                        [
                            'if',
                            ['==', slen, 1],
                            [
                                'let*',
                                [
                                    [sp, ptr, ['i64->ptr', ['-', w, 5]]],
                                    [bstr, val, [load, val, sp, 8]],
                                    [off, i64, [load, i64, sp, 16]],
                                    [b, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', ['-', ['val->i64', bstr], 2], 16]], off]]],
                                    [tbl, i64, ['val->i64', [data, "rt_d_byte_strs"]]]
                                ],
                                [ret, ['i64->val', ['or', ['+', tbl, ['*', b, 24]], 2]]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [out, val, [call, "rt_str_alloc_any", slen]],
                                [oo, i64, ['-', ['val->i64', out], 2]],
                                [sp, ptr, ['i64->ptr', ['-', ['val->i64', sl], 5]]],
                                [bstr, val, [load, val, sp, 8]],
                                [off, i64, [load, i64, sp, 16]],
                                [src, i64, ['+', ['+', ['-', ['val->i64', bstr], 2], 16], off]]
                            ],
                            [memcpy, ['i64->ptr', ['+', oo, 16]], ['i64->ptr', src], slen],
                            [ret, out]
                        ]
                    ]
                ]
            ],
            [
                routine,
                "rt_w1d_slice_to_symbol_long",
                [[sl, val]],
                '->',
                [val],
                ['let', [[s, val, [call, "rt_b_slice_to_string", sl]]], [tailcall, "rt_b_string_to_symbol", s]]
            ],
            [
                routine,
                "rt_b_slice_to_symbol",
                [[sl, val]],
                '->',
                [val],
                [attrs, noguard],
                [
                    'let',
                    [[w, i64, ['val->i64', sl]]],
                    ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_slice_val"]],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['-', w, 5]]]],
                        ['if', ['!=', ['and', [load, i64, sp, 0], 248], 200], [tailcall, "rt_w1d_err_not_slice_val"]],
                        [
                            'let',
                            [[slen, i64, [load, i64, sp, 24]]],
                            [
                                'if',
                                ['<=', slen, 512],
                                [
                                    'let*',
                                    [
                                        [bstr, val, [load, val, sp, 8]],
                                        [off, i64, [load, i64, sp, 16]],
                                        [src, i64, ['+', ['+', ['-', ['val->i64', bstr], 2], 16], off]]
                                    ],
                                    [tailcall, "rt_intern_buf_ptr", src, slen]
                                ],
                                [tailcall, "rt_w1d_slice_to_symbol_long", sl]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            al_cons('__dec_a__', xa_air_rt_w1d_str_or_slice(
                wa,
                ta,
                ba,
                la,
                sp,
                bs,
                [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
            )),
            al_cons('__dec_b__', xa_air_rt_w1d_str_or_slice(
                wb,
                tb,
                bb,
                lb,
                sp,
                bs,
                [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
            ))
        ]
    ).

%% Short-span (< 16 B) overlapping word/byte equality checks for pointers `a`/`b` and length symbol `n`.
% local
xa_air_rt_w1d_short_eq(N) ->
    xa_air_rt_pal_ffi_sub(
        [
            [
                'if',
                ['>=', '__n__', 8],
                [
                    ret,
                    [
                        select,
                        [
                            '==',
                            [
                                'or',
                                ['xor', [load, i64, a, 0], [load, i64, b, 0]],
                                ['xor', [load, i64, a, ['-', '__n__', 8]], [load, i64, b, ['-', '__n__', 8]]]
                            ],
                            0
                        ],
                        ['$alien:sym:true'],
                        [nil]
                    ]
                ]
            ],
            [
                'if',
                ['>=', '__n__', 4],
                [
                    ret,
                    [
                        select,
                        [
                            '==',
                            [
                                'or',
                                ['xor', [zext, i64, [load, i32, a, 0]], [zext, i64, [load, i32, b, 0]]],
                                [
                                    'xor',
                                    [zext, i64, [load, i32, a, ['-', '__n__', 4]]],
                                    [zext, i64, [load, i32, b, ['-', '__n__', 4]]]
                                ]
                            ],
                            0
                        ],
                        ['$alien:sym:true'],
                        [nil]
                    ]
                ]
            ],
            [
                'if',
                ['>=', '__n__', 2],
                [
                    ret,
                    [
                        select,
                        [
                            '==',
                            [
                                'or',
                                ['xor', [zext, i64, [load, i16, a, 0]], [zext, i64, [load, i16, b, 0]]],
                                [
                                    'xor',
                                    [zext, i64, [load, i16, a, ['-', '__n__', 2]]],
                                    [zext, i64, [load, i16, b, ['-', '__n__', 2]]]
                                ]
                            ],
                            0
                        ],
                        ['$alien:sym:true'],
                        [nil]
                    ]
                ]
            ],
            [
                'if',
                ['==', '__n__', 1],
                [
                    ret,
                    [
                        select,
                        ['==', [zext, i64, [load, i8, a, 0]], [zext, i64, [load, i8, b, 0]]],
                        ['$alien:sym:true'],
                        [nil]
                    ]
                ]
            ],
            [ret, ['$alien:sym:true']]
        ],
        [al_cons('__n__', N)]
    ).

%% x86-64 >= 16 B equality forms (16..32B SSE2, >= 64B AVX2 tailcall, prefix-first 32B SSE2 loop).
% local
xa_air_rt_w1d_eq_x64_16() ->
    [
        [
            'if',
            ['<=', n, 32],
            [
                ret,
                [
                    select,
                    [
                        '==',
                        [
                            'and',
                            [vmask, [veq, [vload, [vec, i8, 16], a, 0], [vload, [vec, i8, 16], b, 0]]],
                            [vmask, [veq, [vload, [vec, i8, 16], a, ['-', n, 16]], [vload, [vec, i8, 16], b, ['-', n, 16]]]]
                        ],
                        65535
                    ],
                    ['$alien:sym:true'],
                    [nil]
                ]
            ]
        ],
        [
            'if',
            ['and', ['>=', n, 64], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
            [tailcall, "rt_w1x_eq_bytes_avx_val", a, b, n]
        ],
        [
            'let',
            [[a0, ptr, a], [b0, ptr, b], [k, i64, [shr, ['-', n, 1], 5]]],
            [
                'if',
                [
                    '!=',
                    [
                        'and',
                        [vmask, [veq, [vload, [vec, i8, 16], a, ['-', n, 32]], [vload, [vec, i8, 16], b, ['-', n, 32]]]],
                        [vmask, [veq, [vload, [vec, i8, 16], a, ['-', n, 16]], [vload, [vec, i8, 16], b, ['-', n, 16]]]]
                    ],
                    65535
                ],
                [ret, [nil]]
            ],
            [
                while,
                ['>', k, 0],
                [
                    'if',
                    [
                        '!=',
                        [
                            'and',
                            [vmask, [veq, [vload, [vec, i8, 16], a, 0], [vload, [vec, i8, 16], b, 0]]],
                            [vmask, [veq, [vload, [vec, i8, 16], a, 16], [vload, [vec, i8, 16], b, 16]]]
                        ],
                        65535
                    ],
                    [ret, [nil]]
                ],
                ['set!', a, ['ptr+', a, 32]],
                ['set!', b, ['ptr+', b, 32]],
                ['set!', k, ['-', k, 1]]
            ],
            [ret, ['$alien:sym:true']]
        ]
    ].

%% AArch64 NEON 16..32B return form and 32B/iter loop form for `a`/`b` and length `n`.
% local
xa_air_rt_w1d_eq_a64_parts() ->
    al_cons([
    ret,
    [
        select,
        [
            '==',
            [
                vred,
                max,
                [
                    vadd,
                    [veq, [vload, [vec, i8, 16], a, 0], [vload, [vec, i8, 16], b, 0]],
                    [veq, [vload, [vec, i8, 16], a, ['-', n, 16]], [vload, [vec, i8, 16], b, ['-', n, 16]]]
                ]
            ],
            -2
        ],
        ['$alien:sym:true'],
        [nil]
    ]
], [
    'let',
    [[a0, ptr, a], [b0, ptr, b], [k, i64, [shr, ['-', n, 1], 5]]],
    [
        'if',
        [
            '!=',
            [
                vred,
                max,
                [
                    vadd,
                    [veq, [vload, [vec, i8, 16], a, ['-', n, 32]], [vload, [vec, i8, 16], b, ['-', n, 32]]],
                    [veq, [vload, [vec, i8, 16], a, ['-', n, 16]], [vload, [vec, i8, 16], b, ['-', n, 16]]]
                ]
            ],
            -2
        ],
        [ret, [nil]]
    ],
    [
        while,
        ['>', k, 0],
        [
            'if',
            [
                '!=',
                [
                    vred,
                    max,
                    [
                        vadd,
                        [veq, [vload, [vec, i8, 16], a, 0], [vload, [vec, i8, 16], b, 0]],
                        [veq, [vload, [vec, i8, 16], a, 16], [vload, [vec, i8, 16], b, 16]]
                    ]
                ],
                -2
            ],
            [ret, [nil]]
        ],
        ['set!', a, ['ptr+', a, 32]],
        ['set!', b, ['ptr+', b, 32]],
        ['set!', k, ['-', k, 1]]
    ],
    [ret, ['$alien:sym:true']]
]).

%% Part 3 of the Group C slice/string routine bundle (`rt_str_range_eq` .. `rt_str_range_to_sym`).
% local
xa_air_rt_w1d_slice_part_03() ->
    xa_air_rt_pal_ffi_sub(
        [
            [
                routine,
                "rt_str_range_eq",
                [[s, val], [i, val], [j, val], [other, val]],
                '->',
                [val],
                [attrs, noguard],
                [
                    'let',
                    [[wi, i64, ['val->i64', i]], [wj, i64, ['val->i64', j]]],
                    ['if', ['or', ['!=', ['and', wi, 7], 0], ['!=', ['and', wj, 7], 0]], [tailcall, "rt_prim_oob_val"]],
                    [
                        'let*',
                        [
                            [si, i64, [sar, wi, 3]],
                            [sj, i64, [sar, wj, 3]],
                            [ws, i64, ['val->i64', s]],
                            [ts, i64, ['and', ws, 7]],
                            [ba, i64, 0],
                            [slen, i64, 0]
                        ],
                        '__dec_s__',
                        ['if', ['or', ['<', si, 0], ['>', si, sj], ['>', sj, slen]], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let*',
                            [[wo, i64, ['val->i64', other]], [to, i64, ['and', wo, 7]], [bb, i64, 0], [lb, i64, 0]],
                            '__dec_o__',
                            [
                                'let',
                                [[rlen, i64, ['-', sj, si]]],
                                ['if', ['!=', rlen, lb], [ret, [nil]]],
                                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, rlen, 6]]]],
                                [
                                    'let',
                                    [[pa, i64, ['+', ba, si]]],
                                    ['if', ['==', pa, bb], [ret, ['$alien:sym:true']]],
                                    ['if', ['<', rlen, 16], '__short_eq__'],
                                    [
                                        ret,
                                        ['if', ['!=', [call, "rt_w1d_eq_bytes_raw", pa, rlen, bb, lb], 0], ['$alien:sym:true'], [nil]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                routine,
                "rt_str_range_to_str",
                [[s, val], [i, val], [j, val]],
                '->',
                [val],
                [
                    'let',
                    [[wi, i64, ['val->i64', i]], [wj, i64, ['val->i64', j]]],
                    [
                        'if',
                        ['or', ['!=', ['and', wi, 7], 0], ['!=', ['and', wj, 7], 0]],
                        [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [
                            [si, i64, [sar, wi, 3]],
                            [sj, i64, [sar, wj, 3]],
                            [ws, i64, ['val->i64', s]],
                            [ts, i64, ['and', ws, 7]],
                            [slen, i64, 0],
                            [is_slice, i64, 0]
                        ],
                        [
                            'if',
                            ['==', ts, 2],
                            ['set!', slen, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]],
                            [
                                'if',
                                ['and', ['==', ts, 5], ['==', ['and', [load, i64, ['i64->ptr', ['-', ws, 5]], 0], 248], 200]],
                                [progn, ['set!', slen, [load, i64, ['i64->ptr', ['-', ws, 5]], 24]], ['set!', is_slice, 1]],
                                [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['<', si, 0], ['>', si, sj], ['>', sj, slen]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [
                            'let',
                            [[rlen, i64, ['-', sj, si]]],
                            ['if', ['==', rlen, 0], [ret, [data, "rt_d_empty"]]],
                            [
                                'let*',
                                [
                                    [out, val, [call, "rt_str_alloc_any", rlen]],
                                    [oo, i64, ['-', ['val->i64', out], 2]],
                                    [src, i64, 0]
                                ],
                                [
                                    'if',
                                    ['==', is_slice, 0],
                                    ['set!', src, ['+', ['-', ['val->i64', s], 2], ['+', 16, si]]],
                                    [
                                        'let*',
                                        [
                                            [sp, ptr, ['i64->ptr', ['-', ['val->i64', s], 5]]],
                                            [bstr, val, [load, val, sp, 8]],
                                            [off, i64, [load, i64, sp, 16]]
                                        ],
                                        ['set!', src, ['+', ['+', ['-', ['val->i64', bstr], 2], ['+', 16, off]], si]]
                                    ]
                                ],
                                [memcpy, ['i64->ptr', ['+', oo, 16]], ['i64->ptr', src], rlen],
                                [ret, out]
                            ]
                        ]
                    ]
                ]
            ],
            [
                routine,
                "rt_w1d_str_range_to_sym_long",
                [[s, val], [i, val], [j, val]],
                '->',
                [val],
                [
                    'let',
                    [[tmp, val, [call, "rt_str_range_to_str", s, i, j]]],
                    [tailcall, "rt_b_string_to_symbol", tmp]
                ]
            ],
            [
                routine,
                "rt_str_range_to_sym",
                [[s, val], [i, val], [j, val]],
                '->',
                [val],
                [attrs, noguard],
                [
                    'let',
                    [[wi, i64, ['val->i64', i]], [wj, i64, ['val->i64', j]]],
                    ['if', ['or', ['!=', ['and', wi, 7], 0], ['!=', ['and', wj, 7], 0]], [tailcall, "rt_prim_oob_val"]],
                    [
                        'let*',
                        [
                            [si, i64, [sar, wi, 3]],
                            [sj, i64, [sar, wj, 3]],
                            [ws, i64, ['val->i64', s]],
                            [ts, i64, ['and', ws, 7]]
                        ],
                        [
                            'if',
                            ['==', ts, 2],
                            [
                                'let',
                                [[slen, i64, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]]],
                                ['if', ['or', ['<', si, 0], ['>', si, sj], ['>', sj, slen]], [tailcall, "rt_prim_oob_val"]],
                                [
                                    'let',
                                    [[rlen, i64, ['-', sj, si]]],
                                    [
                                        'if',
                                        ['<=', rlen, 512],
                                        [tailcall, "rt_intern_buf_ptr", ['+', ['+', ws, 14], si], rlen],
                                        [tailcall, "rt_w1d_str_range_to_sym_long", s, i, j]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['and', ['==', ts, 5], ['==', ['and', [load, i64, ['i64->ptr', ['-', ws, 5]], 0], 248], 200]],
                            [
                                'let*',
                                [[sp, ptr, ['i64->ptr', ['-', ws, 5]]], [slen, i64, [load, i64, sp, 24]]],
                                ['if', ['or', ['<', si, 0], ['>', si, sj], ['>', sj, slen]], [tailcall, "rt_prim_oob_val"]],
                                [
                                    'let',
                                    [[rlen, i64, ['-', sj, si]]],
                                    [
                                        'if',
                                        ['<=', rlen, 512],
                                        [
                                            'let*',
                                            [[bstr, val, [load, val, sp, 8]], [off, i64, [load, i64, sp, 16]]],
                                            [
                                                tailcall,
                                                "rt_intern_buf_ptr",
                                                ['+', ['+', ['-', ['val->i64', bstr], 2], ['+', 16, off]], si],
                                                rlen
                                            ]
                                        ],
                                        [tailcall, "rt_w1d_str_range_to_sym_long", s, i, j]
                                    ]
                                ]
                            ]
                        ],
                        [tailcall, "rt_w1d_err_not_str_val"]
                    ]
                ]
            ]
        ],
        [
            al_cons('__dec_s__', xa_air_rt_w1d_str_or_slice(ws, ts, ba, slen, sp, bstr, [tailcall, "rt_w1d_err_not_str_val"])),
            al_cons('__dec_o__', xa_air_rt_w1d_str_or_slice(wo, to, bb, lb, sp2, bstr2, [tailcall, "rt_w1d_err_not_str_val"])),
            ['__short_eq__' | ['let' | al_cons([[a, ptr, ['i64->ptr', pa]], [b, ptr, ['i64->ptr', bb]]], xa_air_rt_w1d_short_eq(rlen))]]
        ]
    ).

%% Part 4a of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
%% `rt_b_string_eq_at`, with straight-line 16..32B and prefix-first 32B SSE2/NEON matching.
% local
xa_air_rt_w1d_slice_part_04a() ->
    A64 = xa_air_rt_w1d_eq_a64_parts(),
    xa_air_rt_pal_ffi_sub(
        [
            [
                routine,
                "rt_b_string_eq_at",
                [[s, val], [idx, val], [sub, val]],
                '->',
                [val],
                [attrs, noguard],
                [
                    'let',
                    [[ws, i64, ['val->i64', s]], [wsub, i64, ['val->i64', sub]], [wi, i64, ['val->i64', idx]]],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['and', ['or', ['or', ['xor', ws, 2], ['xor', wsub, 2]], wi], 7], 0],
                            ['==', ['tc-load', sandbox], 2]
                        ],
                        [tailcall, "rt_w1d_string_eq_at_full", s, idx, sub]
                    ],
                    [
                        'let*',
                        [
                            [i, i64, [sar, wi, 3]],
                            [slen, i64, [load, i64, ['i64->ptr', ws], 6]],
                            [n, i64, [load, i64, ['i64->ptr', wsub], 6]]
                        ],
                        ['if', ['or', ['<', slen, n], ['u>', i, ['-', slen, n]]], [ret, [nil]]],
                        [
                            'let',
                            [[a, ptr, ['i64->ptr', ['+', ws, ['+', i, 14]]]], [b, ptr, ['i64->ptr', ['+', wsub, 14]]]],
                            ['if', ['<', n, 16], '__short_eq__'],
                            [impl, '__x64__', '__a64__'],
                            [tailcall, "rt_w1d_eq_bytes_val", ['+', ws, ['+', i, 14]], n, ['+', wsub, 14], n]
                        ]
                    ]
                ]
            ]
        ],
        [
            ['__short_eq__' | al_cons(progn, xa_air_rt_w1d_short_eq(n))],
            ['__x64__' | al_cons('x86-64', xa_air_rt_w1d_eq_x64_16())],
            ['__a64__' | [aarch64, ['if', ['<=', n, 32], al_car(A64)], al_cdr(A64)]]
        ]
    ).

%% Part 4b of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
%% `rt_w1d_eq_bytes_val`, with straight-line 16..32B and prefix-first 32B SSE2/NEON matching.
% local
xa_air_rt_w1d_slice_part_04b() ->
    A64 = xa_air_rt_w1d_eq_a64_parts(),
    Short = ['let' | al_cons([[a, ptr, ['i64->ptr', pa]], [b, ptr, ['i64->ptr', pb]]], xa_air_rt_w1d_short_eq(n))],
    xa_air_rt_pal_ffi_sub(
        [
            [
                routine,
                "rt_w1d_eq_bytes_val",
                [[pa, i64], [n, i64], [pb, i64], [lb, i64]],
                '->',
                [val],
                [attrs, noguard],
                [
                    impl,
                    [
                        'x86-64',
                        ['if', ['!=', n, lb], [ret, [nil]]],
                        ['if', ['==', pa, pb], [ret, ['$alien:sym:true']]],
                        ['if', ['>=', n, 16], '__x64_let__'],
                        '__short_eq__'
                    ],
                    [
                        aarch64,
                        ['if', ['!=', n, lb], [ret, [nil]]],
                        ['if', ['==', pa, pb], [ret, ['$alien:sym:true']]],
                        [
                            'if',
                            ['>=', n, 16],
                            [
                                'let',
                                [[a, ptr, ['i64->ptr', pa]], [b, ptr, ['i64->ptr', pb]]],
                                ['if', ['>=', n, 32], '__a64_32__'],
                                '__a64_16__'
                            ]
                        ],
                        '__short_eq__'
                    ],
                    [
                        portable,
                        [ret, ['if', ['!=', [call, "rt_w1d_eq_bytes_raw", pa, n, pb, lb], 0], ['$alien:sym:true'], [nil]]]
                    ]
                ]
            ]
        ],
        [
            al_cons('__short_eq__', Short),
            ['__x64_let__' | ['let' | al_cons([[a, ptr, ['i64->ptr', pa]], [b, ptr, ['i64->ptr', pb]]], xa_air_rt_w1d_eq_x64_16())]],
            al_cons('__a64_32__', al_cdr(A64)),
            al_cons('__a64_16__', al_car(A64))
        ]
    ).

%% Part 5 of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
%% `rt_w1d_string_eq_at_full` .. `rt_w1d_sfind_verify_resume` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_slice_part_05() ->
    [
        [
            routine,
            "rt_w1d_string_eq_at_full",
            [[s, val], [idx, val], [sub, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wsub, i64, ['val->i64', sub]], [wi, i64, ['val->i64', idx]]],
                [
                    'if',
                    ['or', ['!=', ['and', ws, 7], 2], ['!=', ['and', wsub, 7], 2]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'let',
                    [[ti, i64, ['and', wi, 7]]],
                    ['if', ['==', ti, 6], [ret, [nil]]],
                    ['if', ['!=', ti, 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]]
                ],
                [
                    'let*',
                    [
                        [i, i64, [sar, wi, 3]],
                        [slen, i64, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]],
                        [sublen, i64, [load, i64, ['i64->ptr', ['-', wsub, 2]], 8]]
                    ],
                    ['if', ['or', ['<', i, 0], ['>', ['+', i, sublen], slen]], [ret, [nil]]],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, sublen, 6]]]
                    ],
                    [
                        ret,
                        [
                            'if',
                            [
                                '!=',
                                [
                                    call,
                                    "rt_w1d_eq_bytes_raw",
                                    ['+', ['+', ['-', ws, 2], 16], i],
                                    sublen,
                                    ['+', ['-', wsub, 2], 16],
                                    sublen
                                ],
                                0
                            ],
                            ['$alien:sym:true'],
                            [nil]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_string_find_sb",
            [[hay, val], [needle, val], [start, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [wh, i64, ['val->i64', hay]],
                    [wn, i64, ['val->i64', needle]],
                    [hlen, i64, [load, i64, ['i64->ptr', wh], 6]],
                    [nlen, i64, [load, i64, ['i64->ptr', wn], 6]],
                    [si, i64, [sar, ['val->i64', start], 3]]
                ],
                ['if', ['<', si, 0], ['set!', si, 0]],
                [
                    'if',
                    ['==', nlen, 0],
                    [
                        progn,
                        ['call-void', "rt_w1d_sb_charge", 1],
                        [ret, ['if', ['>', si, hlen], ['i64->val', -8], ['fix-word', [shl, si, 3]]]]
                    ]
                ],
                [
                    'let',
                    [[lim, i64, ['-', hlen, nlen]]],
                    ['if', ['>', si, lim], [progn, ['call-void', "rt_w1d_sb_charge", 1], [ret, ['i64->val', -8]]]],
                    [
                        'let',
                        [[c0, i64, [zext, i64, [load, i8, ['i64->ptr', wn], 14]]], [pos, i64, si]],
                        ['call-void', "rt_w1d_sb_charge", 1],
                        [
                            while,
                            ['<=', pos, lim],
                            [
                                'let',
                                [[hp1, ptr, ['i64->ptr', ['+', ['val->i64', hay], 14]]]],
                                [
                                    'if',
                                    ['!=', [zext, i64, [load, i8, hp1, pos]], c0],
                                    [
                                        progn,
                                        ['set!', pos, ['+', pos, 1]],
                                        ['if', ['==', ['and', pos, 63], 0], ['call-void', "rt_w1d_sb_charge", 1]]
                                    ],
                                    [
                                        'let',
                                        [[k, i64, 1], [ok, i64, 1]],
                                        [
                                            while,
                                            ['<', k, nlen],
                                            ['if', ['==', ['and', k, 63], 0], ['call-void', "rt_w1d_sb_charge", 1]],
                                            [
                                                'let',
                                                [
                                                    [hp2, ptr, ['i64->ptr', ['+', ['val->i64', hay], 14]]],
                                                    [np2, ptr, ['i64->ptr', ['+', ['val->i64', needle], 14]]]
                                                ],
                                                [
                                                    'if',
                                                    ['!=', [zext, i64, [load, i8, hp2, ['+', pos, k]]], [zext, i64, [load, i8, np2, k]]],
                                                    [progn, ['set!', ok, 0], [break]]
                                                ]
                                            ],
                                            ['set!', k, ['+', k, 1]]
                                        ],
                                        ['if', ['!=', ok, 0], [ret, ['fix-word', [shl, pos, 3]]]],
                                        ['call-void', "rt_w1d_sb_charge", 1],
                                        ['set!', pos, ['+', pos, 1]]
                                    ]
                                ]
                            ]
                        ],
                        [ret, ['i64->val', -8]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sfind_tail",
            [[hp, ptr], [np, ptr], [si, i64], [lim, i64], [nlen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [li, i64, ['-', nlen, 1]],
                    [c0, i64, [zext, i64, [load, i8, np, 0]]],
                    [clast, i64, [zext, i64, [load, i8, np, li]]],
                    [pos, i64, si]
                ],
                [
                    while,
                    ['<=', pos, lim],
                    [
                        'if',
                        [
                            'and',
                            ['==', [zext, i64, [load, i8, hp, pos]], c0],
                            ['==', [zext, i64, [load, i8, hp, ['+', pos, li]]], clast]
                        ],
                        [
                            progn,
                            ['if', ['==', li, 1], [ret, ['fix-word', [shl, pos, 3]]]],
                            [tailcall, "rt_w1d_sfind_verify_resume", hp, np, pos, lim, ['+', li, 1], 1, 1]
                        ]
                    ],
                    ['set!', pos, ['+', pos, 1]]
                ],
                [ret, ['i64->val', -8]]
            ]
        ],
        [
            routine,
            "rt_w1d_sfind_verify_resume",
            [[hp, ptr], [np, ptr], [pos, i64], [lim, i64], [nlen, i64], [m_in, i64], [step, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[last_idx, i64, ['-', nlen, 1]], [mm, i64, m_in]],
                [
                    while,
                    ['!=', mm, 0],
                    [
                        'let',
                        [[cand, ptr, ['ptr+', hp, ['+', pos, [ctz, mm]]]], [j, i64, 1]],
                        [
                            while,
                            ['and', ['<=', ['+', j, 8], last_idx], ['==', [load, i64, cand, j], [load, i64, np, j]]],
                            ['set!', j, ['+', j, 8]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['<=', ['+', j, 4], last_idx],
                                ['==', [zext, i64, [load, i32, cand, j]], [zext, i64, [load, i32, np, j]]]
                            ],
                            ['set!', j, ['+', j, 4]]
                        ],
                        [
                            while,
                            [
                                'and',
                                ['<', j, last_idx],
                                ['==', [zext, i64, [load, i8, cand, j]], [zext, i64, [load, i8, np, j]]]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ],
                        [
                            'if',
                            ['==', j, last_idx],
                            [ret, ['fix-word', [shl, ['-', ['ptr->i64', cand], ['ptr->i64', hp]], 3]]]
                        ]
                    ],
                    ['set!', mm, ['and', mm, ['-', mm, 1]]]
                ],
                [
                    'let',
                    [[nxt, i64, ['+', pos, step]]],
                    ['if', ['>', nxt, lim], [ret, ['i64->val', -8]]],
                    [
                        'let',
                        [[span, i64, ['-', lim, nxt]]],
                        [
                            impl,
                            [
                                'x86-64',
                                [
                                    'if',
                                    ['and', ['>=', span, 31], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                                    [tailcall, "rt_w1d_sfind_avx2", hp, np, nxt, lim, nlen]
                                ],
                                ['if', ['>=', span, 15], [tailcall, "rt_w1d_sfind_sse2", hp, np, nxt, lim, nlen]],
                                ['if', ['>=', span, 7], [tailcall, "rt_w1d_sfind_tail8", hp, np, nxt, lim, nlen]],
                                [tailcall, "rt_w1d_sfind_tail", hp, np, nxt, lim, nlen]
                            ],
                            [
                                aarch64,
                                ['if', ['>=', span, 15], [tailcall, "rt_w1d_sfind_neon", hp, np, nxt, lim, nlen]],
                                ['if', ['>=', span, 7], [tailcall, "rt_w1d_sfind_tail8", hp, np, nxt, lim, nlen]],
                                [tailcall, "rt_w1d_sfind_tail", hp, np, nxt, lim, nlen]
                            ],
                            [portable, [tailcall, "rt_w1d_sfind_tail", hp, np, nxt, lim, nlen]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 6a of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
%% `rt_w1d_sfind_sse2` (moved `rt_w1d_sfind_tail8` to xa-air-rt-w1d-poly-part-20 to keep shard LOC < 3000).
% local
xa_air_rt_w1d_slice_part_06a() ->
    [
        [
            routine,
            "rt_w1d_sfind_sse2",
            [[hp, ptr], [np, ptr], [si, i64], [lim, i64], [nlen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['<', ['-', lim, si], 15],
                        [
                            'if',
                            ['>=', ['-', lim, si], 7],
                            [tailcall, "rt_w1d_sfind_tail8", hp, np, si, lim, nlen],
                            [tailcall, "rt_w1d_sfind_tail", hp, np, si, lim, nlen]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [cur0, ptr, ['ptr+', hp, si]],
                            [cur1, ptr, ['ptr+', cur0, ['-', nlen, 1]]],
                            [end16, i64, ['+', ['ptr->i64', hp], ['-', lim, 15]]],
                            [vc0, [vec, i8, 16], [vbcast, [vec, i8, 16], [zext, i64, [load, i8, np, 0]]]],
                            [vcl, [vec, i8, 16], [vbcast, [vec, i8, 16], [zext, i64, [load, i8, np, ['-', nlen, 1]]]]]
                        ],
                        [
                            'if',
                            ['u<=', ['+', ['ptr->i64', cur0], 16], end16],
                            [
                                'let',
                                [[end32, i64, ['-', end16, 16]]],
                                [
                                    while,
                                    ['u<=', ['ptr->i64', cur0], end32],
                                    [
                                        'let*',
                                        [
                                            [
                                                m0,
                                                i64,
                                                [
                                                    'and',
                                                    [vmask, [veq, [vload, [vec, i8, 16], cur0, 0], vc0]],
                                                    [vmask, [veq, [vload, [vec, i8, 16], cur1, 0], vcl]]
                                                ]
                                            ],
                                            [
                                                m1,
                                                i64,
                                                [
                                                    'and',
                                                    [vmask, [veq, [vload, [vec, i8, 16], cur0, 16], vc0]],
                                                    [vmask, [veq, [vload, [vec, i8, 16], cur1, 16], vcl]]
                                                ]
                                            ],
                                            [m, i64, ['or', m0, [shl, m1, 16]]]
                                        ],
                                        [
                                            'if',
                                            ['!=', m, 0],
                                            [
                                                'let',
                                                [
                                                    [pos, i64, ['-', ['ptr->i64', cur0], ['ptr->i64', hp]]],
                                                    [nl, i64, ['+', ['-', ['ptr->i64', cur1], ['ptr->i64', cur0]], 1]]
                                                ],
                                                ['if', ['==', nl, 2], [ret, ['fix-word', [shl, ['+', pos, [ctz, m]], 3]]]],
                                                [
                                                    tailcall,
                                                    "rt_w1d_sfind_verify_resume",
                                                    hp,
                                                    np,
                                                    pos,
                                                    ['+', ['-', end32, ['ptr->i64', hp]], 31],
                                                    nl,
                                                    m,
                                                    32
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', cur0, ['ptr+', cur0, 32]],
                                    ['set!', cur1, ['ptr+', cur1, 32]]
                                ],
                                ['set!', end16, ['+', end32, 16]]
                            ]
                        ],
                        [
                            'if',
                            ['u<=', ['ptr->i64', cur0], end16],
                            [
                                'let',
                                [
                                    [
                                        m,
                                        i64,
                                        [
                                            'and',
                                            [vmask, [veq, [vload, [vec, i8, 16], cur0, 0], vc0]],
                                            [vmask, [veq, [vload, [vec, i8, 16], cur1, 0], vcl]]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', m, 0],
                                    [
                                        'let',
                                        [
                                            [pos, i64, ['-', ['ptr->i64', cur0], ['ptr->i64', hp]]],
                                            [nl, i64, ['+', ['-', ['ptr->i64', cur1], ['ptr->i64', cur0]], 1]]
                                        ],
                                        ['if', ['==', nl, 2], [ret, ['fix-word', [shl, ['+', pos, [ctz, m]], 3]]]],
                                        [
                                            tailcall,
                                            "rt_w1d_sfind_verify_resume",
                                            hp,
                                            np,
                                            pos,
                                            ['+', ['-', end16, ['ptr->i64', hp]], 15],
                                            nl,
                                            m,
                                            16
                                        ]
                                    ]
                                ],
                                ['set!', cur0, ['ptr+', cur0, 16]],
                                ['set!', cur1, ['ptr+', cur1, 16]]
                            ]
                        ],
                        [
                            'let',
                            [
                                [pos, i64, ['-', ['ptr->i64', cur0], ['ptr->i64', hp]]],
                                [last, i64, ['-', end16, ['ptr->i64', hp]]]
                            ],
                            [
                                'if',
                                ['<=', pos, ['+', last, 15]],
                                [
                                    'let*',
                                    [
                                        [nl, i64, ['+', ['-', ['ptr->i64', cur1], ['ptr->i64', cur0]], 1]],
                                        [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                                        [
                                            m,
                                            i64,
                                            [
                                                'and',
                                                [
                                                    'and',
                                                    [vmask, [veq, [vload, [vec, i8, 16], hp, last], vc0]],
                                                    [vmask, [veq, [vload, [vec, i8, 16], hp, ['+', last, ['-', nl, 1]]], vcl]]
                                                ],
                                                [load, i64, hm, [shl, ['-', pos, last], 3]]
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['!=', m, 0],
                                        [
                                            progn,
                                            ['if', ['==', nl, 2], [ret, ['fix-word', [shl, ['+', last, [ctz, m]], 3]]]],
                                            [tailcall, "rt_w1d_sfind_verify_resume", hp, np, last, ['+', last, 15], nl, m, 16]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, ['i64->val', -8]]
                        ]
                    ]
                ],
                [portable, [tailcall, "rt_w1d_sfind_tail", hp, np, si, lim, nlen]]
            ]
        ]
    ].

%% Part 6b of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
%% `rt_w1d_sfind_avx2` .. `rt_w1d_sfind_swar` (3 routines), verbatim in template order.
% local
xa_air_rt_w1d_slice_part_06b() ->
    [
        [
            routine,
            "rt_w1d_sfind_avx2",
            [[hp, ptr], [np, ptr], [si, i64], [lim, i64], [nlen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let*',
                        [
                            [cur0, ptr, ['ptr+', hp, si]],
                            [cur1, ptr, ['ptr+', cur0, ['-', nlen, 1]]],
                            [end32, i64, ['+', ['ptr->i64', hp], ['-', lim, 31]]],
                            [vc0, [vec, i8, 32], [vbcast, [vec, i8, 32], [zext, i64, [load, i8, np, 0]]]],
                            [vcl, [vec, i8, 32], [vbcast, [vec, i8, 32], [zext, i64, [load, i8, np, ['-', nlen, 1]]]]]
                        ],
                        [
                            while,
                            ['u<=', ['ptr->i64', cur0], end32],
                            [
                                'let',
                                [
                                    [
                                        m,
                                        i64,
                                        [
                                            'and',
                                            [vmask, [veq, [vload, [vec, i8, 32], cur0, 0], vc0]],
                                            [vmask, [veq, [vload, [vec, i8, 32], cur1, 0], vcl]]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', m, 0],
                                    [
                                        progn,
                                        [vzeroupper],
                                        [
                                            'let',
                                            [
                                                [pos, i64, ['-', ['ptr->i64', cur0], ['ptr->i64', hp]]],
                                                [nl, i64, ['+', ['-', ['ptr->i64', cur1], ['ptr->i64', cur0]], 1]]
                                            ],
                                            ['if', ['==', nl, 2], [ret, ['fix-word', [shl, ['+', pos, [ctz, m]], 3]]]],
                                            [
                                                tailcall,
                                                "rt_w1d_sfind_verify_resume",
                                                hp,
                                                np,
                                                pos,
                                                ['+', ['-', end32, ['ptr->i64', hp]], 31],
                                                nl,
                                                m,
                                                32
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', cur0, ['ptr+', cur0, 32]],
                            ['set!', cur1, ['ptr+', cur1, 32]]
                        ],
                        [
                            'let',
                            [
                                [pos, i64, ['-', ['ptr->i64', cur0], ['ptr->i64', hp]]],
                                [last, i64, ['-', end32, ['ptr->i64', hp]]]
                            ],
                            [
                                'if',
                                ['<=', pos, ['+', last, 31]],
                                [
                                    'let*',
                                    [
                                        [nl, i64, ['+', ['-', ['ptr->i64', cur1], ['ptr->i64', cur0]], 1]],
                                        [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                                        [
                                            m,
                                            i64,
                                            [
                                                'and',
                                                [
                                                    'and',
                                                    [vmask, [veq, [vload, [vec, i8, 32], hp, last], vc0]],
                                                    [vmask, [veq, [vload, [vec, i8, 32], hp, ['+', last, ['-', nl, 1]]], vcl]]
                                                ],
                                                [load, i64, hm, [shl, ['-', pos, last], 3]]
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['!=', m, 0],
                                        [
                                            progn,
                                            [vzeroupper],
                                            ['if', ['==', nl, 2], [ret, ['fix-word', [shl, ['+', last, [ctz, m]], 3]]]],
                                            [tailcall, "rt_w1d_sfind_verify_resume", hp, np, last, ['+', last, 31], nl, m, 32]
                                        ]
                                    ]
                                ]
                            ],
                            [vzeroupper],
                            [ret, ['i64->val', -8]]
                        ]
                    ]
                ],
                [portable, [tailcall, "rt_w1d_sfind_tail", hp, np, si, lim, nlen]]
            ]
        ],
        [
            routine,
            "rt_w1d_sfind_neon",
            [[hp, ptr], [np, ptr], [si, i64], [lim, i64], [nlen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    aarch64,
                    ['if', ['<', ['-', lim, si], 15], [tailcall, "rt_w1d_sfind_tail", hp, np, si, lim, nlen]],
                    [
                        'let*',
                        [
                            [cur0, ptr, ['ptr+', hp, si]],
                            [cur1, ptr, ['ptr+', cur0, ['-', nlen, 1]]],
                            [end0, i64, ['+', ['ptr->i64', hp], ['-', lim, 15]]],
                            [vc0, [vec, i8, 16], [vbcast, [vec, i8, 16], [zext, i64, [load, i8, np, 0]]]],
                            [vcl, [vec, i8, 16], [vbcast, [vec, i8, 16], [zext, i64, [load, i8, np, ['-', nlen, 1]]]]]
                        ],
                        [
                            while,
                            ['u<=', ['ptr->i64', cur0], end0],
                            [
                                'let',
                                [[e0, [vec, i8, 16], [veq, [vload, [vec, i8, 16], cur0, 0], vc0]]],
                                [
                                    'if',
                                    ['!=', [vred, min, e0], 0],
                                    [
                                        'let',
                                        [[m, i64, ['and', [vmask, e0], [vmask, [veq, [vload, [vec, i8, 16], cur1, 0], vcl]]]]],
                                        [
                                            'if',
                                            ['!=', m, 0],
                                            [
                                                'let',
                                                [[pos, i64, ['-', ['ptr->i64', cur0], ['ptr->i64', hp]]]],
                                                ['if', ['==', nlen, 2], [ret, ['fix-word', [shl, ['+', pos, [ctz, m]], 3]]]],
                                                [tailcall, "rt_w1d_sfind_verify_resume", hp, np, pos, lim, nlen, m, 16]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', cur0, ['ptr+', cur0, 16]],
                            ['set!', cur1, ['ptr+', cur1, 16]]
                        ],
                        [
                            'let',
                            [[pos, i64, ['-', ['ptr->i64', cur0], ['ptr->i64', hp]]]],
                            ['if', ['>', pos, lim], [ret, ['i64->val', -8]]],
                            [tailcall, "rt_w1d_sfind_tail", hp, np, pos, lim, nlen]
                        ]
                    ]
                ],
                [portable, [tailcall, "rt_w1d_sfind_tail", hp, np, si, lim, nlen]]
            ]
        ],
        [
            routine,
            "rt_w1d_sfind_swar",
            [[hp, ptr], [np, ptr], [si, i64], [lim, i64], [nlen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [last_idx, i64, ['-', nlen, 1]],
                    [c0, i64, [zext, i64, [load, i8, np, 0]]],
                    [clast, i64, [zext, i64, [load, i8, np, last_idx]]],
                    [ones, i64, 72340172838076673],
                    [highs, i64, -9187201950435737472],
                    [pat0, i64, ['*', c0, ones]],
                    [patl, i64, ['*', clast, ones]],
                    [swar_lim, i64, ['-', lim, 7]],
                    [pos, i64, si]
                ],
                [
                    while,
                    ['<=', pos, swar_lim],
                    [
                        'let*',
                        [
                            [x0, i64, ['xor', [load, i64, hp, pos], pat0]],
                            [hz0, i64, ['and', ['and', ['-', x0, ones], ['xor', x0, -1]], highs]]
                        ],
                        [
                            'if',
                            ['!=', hz0, 0],
                            [
                                'let*',
                                [
                                    [x1, i64, ['xor', [load, i64, hp, ['+', pos, last_idx]], patl]],
                                    [hz, i64, ['and', hz0, ['and', ['and', ['-', x1, ones], ['xor', x1, -1]], highs]]]
                                ],
                                [
                                    while,
                                    ['!=', hz, 0],
                                    [
                                        'let*',
                                        [[off, i64, [shr, [ctz, hz], 3]], [cand, i64, ['+', pos, off]]],
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['==', [zext, i64, [load, i8, hp, cand]], c0],
                                                ['==', [zext, i64, [load, i8, hp, ['+', cand, last_idx]]], clast]
                                            ],
                                            [
                                                'let',
                                                [[ok, i64, 1], [k, i64, 1]],
                                                ['if', ['==', nlen, 2], [ret, ['fix-word', [shl, cand, 3]]]],
                                                [
                                                    while,
                                                    ['<=', ['+', k, 8], last_idx],
                                                    [
                                                        'if',
                                                        ['!=', [load, i64, hp, ['+', cand, k]], [load, i64, np, k]],
                                                        [progn, ['set!', ok, 0], [break]]
                                                    ],
                                                    ['set!', k, ['+', k, 8]]
                                                ],
                                                [
                                                    'if',
                                                    ['!=', ok, 0],
                                                    [
                                                        while,
                                                        ['<', k, last_idx],
                                                        [
                                                            'if',
                                                            ['!=', [zext, i64, [load, i8, hp, ['+', cand, k]]], [zext, i64, [load, i8, np, k]]],
                                                            [progn, ['set!', ok, 0], [break]]
                                                        ],
                                                        ['set!', k, ['+', k, 1]]
                                                    ]
                                                ],
                                                ['if', ['!=', ok, 0], [ret, ['fix-word', [shl, cand, 3]]]]
                                            ]
                                        ]
                                    ],
                                    ['set!', hz, ['and', hz, ['-', hz, 1]]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', pos, ['+', pos, 8]]
                ],
                ['if', ['>', pos, lim], [ret, ['i64->val', -8]]],
                [tailcall, "rt_w1d_sfind_tail", hp, np, pos, lim, nlen]
            ]
        ]
    ].

%% Part 7a of the Group C slice/string routine bundle: `rt_w1d_string_find_dispatch`.
% local
xa_air_rt_w1d_slice_part_07a() ->
    [
        [
            routine,
            "rt_w1d_string_find_dispatch",
            [[wh, i64], [wn, i64], [si, i64], [nlen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[hlen, i64, [load, i64, ['i64->ptr', wh], 6]], [lim, i64, ['-', hlen, nlen]]],
                ['if', ['>', si, lim], [ret, ['i64->val', -8]]],
                [
                    'let',
                    [
                        [hp, ptr, ['i64->ptr', ['+', wh, 14]]],
                        [np, ptr, ['i64->ptr', ['+', wn, 14]]],
                        [span, i64, ['-', lim, si]]
                    ],
                    [
                        impl,
                        [
                            'x86-64',
                            [
                                'if',
                                ['and', ['>=', span, 31], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                                [tailcall, "rt_w1d_sfind_avx2", hp, np, si, lim, nlen]
                            ],
                            ['if', ['>=', span, 15], [tailcall, "rt_w1d_sfind_sse2", hp, np, si, lim, nlen]],
                            [
                                'if',
                                ['>=', lim, 15],
                                [
                                    'let*',
                                    [
                                        [last0, i64, ['-', lim, 15]],
                                        [vc0, [vec, i8, 16], [vbcast, [vec, i8, 16], [zext, i64, [load, i8, np, 0]]]],
                                        [vcl, [vec, i8, 16], [vbcast, [vec, i8, 16], [zext, i64, [load, i8, np, ['-', nlen, 1]]]]],
                                        [
                                            m,
                                            i64,
                                            [
                                                shr,
                                                [
                                                    'and',
                                                    [vmask, [veq, [vload, [vec, i8, 16], hp, last0], vc0]],
                                                    [vmask, [veq, [vload, [vec, i8, 16], hp, ['+', last0, ['-', nlen, 1]]], vcl]]
                                                ],
                                                ['-', si, last0]
                                            ]
                                        ]
                                    ],
                                    ['if', ['==', m, 0], [ret, ['i64->val', -8]]],
                                    ['if', ['==', nlen, 2], [ret, ['fix-word', [shl, ['+', si, [ctz, m]], 3]]]],
                                    [
                                        'if',
                                        ['<=', nlen, 16],
                                        [
                                            progn,
                                            [
                                                while,
                                                ['!=', m, 0],
                                                [
                                                    'let',
                                                    [[cand, ptr, ['ptr+', hp, ['+', si, [ctz, m]]]]],
                                                    [
                                                        'if',
                                                        [
                                                            'if',
                                                            ['==', nlen, 3],
                                                            ['==', [zext, i64, [load, i8, cand, 1]], [zext, i64, [load, i8, np, 1]]],
                                                            [
                                                                'if',
                                                                ['<=', nlen, 7],
                                                                [
                                                                    'and',
                                                                    ['==', [zext, i64, [load, i32, cand, 0]], [zext, i64, [load, i32, np, 0]]],
                                                                    ['==', [zext, i64, [load, i32, cand, ['-', nlen, 4]]], [zext, i64, [load, i32, np, ['-', nlen, 4]]]]
                                                                ],
                                                                [
                                                                    'and',
                                                                    ['==', [load, i64, cand, 0], [load, i64, np, 0]],
                                                                    ['==', [load, i64, cand, ['-', nlen, 8]], [load, i64, np, ['-', nlen, 8]]]
                                                                ]
                                                            ]
                                                        ],
                                                        [ret, ['fix-word', [shl, ['-', ['ptr->i64', cand], ['ptr->i64', hp]], 3]]]
                                                    ]
                                                ],
                                                ['set!', m, ['and', m, ['-', m, 1]]]
                                            ],
                                            [ret, ['i64->val', -8]]
                                        ]
                                    ],
                                    [tailcall, "rt_w1d_sfind_verify_resume", hp, np, si, lim, nlen, m, 16]
                                ]
                            ],
                            ['if', ['>=', span, 7], [tailcall, "rt_w1d_sfind_tail8", hp, np, si, lim, nlen]],
                            [tailcall, "rt_w1d_sfind_tail", hp, np, si, lim, nlen]
                        ],
                        [
                            aarch64,
                            ['if', ['>=', span, 15], [tailcall, "rt_w1d_sfind_neon", hp, np, si, lim, nlen]],
                            ['if', ['>=', span, 7], [tailcall, "rt_w1d_sfind_tail8", hp, np, si, lim, nlen]],
                            [tailcall, "rt_w1d_sfind_tail", hp, np, si, lim, nlen]
                        ],
                        [portable, [tailcall, "rt_w1d_sfind_swar", hp, np, si, lim, nlen]]
                    ]
                ]
            ]
        ]
    ].

%% Part 7b of the Group C slice/string routine bundle: `rt_b_string_find`.
% local
xa_air_rt_w1d_slice_part_07b() ->
    [
        [
            routine,
            "rt_b_string_find",
            [[hay, val], [needle, val], [start, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wh, i64, ['val->i64', hay]], [wn, i64, ['val->i64', needle]], [ws, i64, ['val->i64', start]]],
                [
                    'if',
                    ['!=', ['and', ['or', ['or', ['xor', wh, 2], ['xor', wn, 2]], ws], 7], 0],
                    [
                        progn,
                        [
                            'if',
                            ['or', ['!=', ['and', wh, 7], 2], ['!=', ['and', wn, 7], 2]],
                            [tailcall, "rt_w1d_err_not_str_val"]
                        ],
                        [tailcall, "rt_w1d_err_not_num_val"]
                    ]
                ],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [tailcall, "rt_w1d_string_find_sb", ['i64->val', wh], ['i64->val', wn], ['i64->val', ws]]
                ],
                [
                    'let',
                    [[si, i64, [sar, ws, 3]], [nlen, i64, [load, i64, ['i64->ptr', wn], 6]]],
                    ['if', ['<', si, 0], ['set!', si, 0]],
                    [
                        'if',
                        ['==', nlen, 1],
                        [
                            'let',
                            [[hlen, i64, [load, i64, ['i64->ptr', wh], 6]]],
                            ['if', ['>=', si, hlen], [ret, ['i64->val', -8]]],
                            [
                                'let',
                                [
                                    [sp, ptr, ['i64->ptr', ['+', wh, 14]]],
                                    [target, i64, [zext, i64, [load, i8, ['i64->ptr', wn], 14]]]
                                ],
                                [
                                    impl,
                                    [
                                        'x86-64',
                                        [
                                            'if',
                                            ['>=', hlen, 16],
                                            [
                                                'let',
                                                [[vt, [vec, i8, 16], [vbcast, [vec, i8, 16], target]]],
                                                [
                                                    'if',
                                                    [
                                                        'and',
                                                        ['>=', ['-', hlen, si], 64],
                                                        ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]
                                                    ],
                                                    [tailcall, "rt_w1d_find_byte_words", sp, si, hlen, target]
                                                ],
                                                [
                                                    'if',
                                                    ['<=', ['+', si, 16], hlen],
                                                    [
                                                        'let',
                                                        [[m0, i64, [vmask, [veq, [vload, [vec, i8, 16], sp, si], vt]]]],
                                                        ['if', ['!=', m0, 0], [ret, ['fix-word', [shl, ['+', si, [ctz, m0]], 3]]]],
                                                        [
                                                            'let',
                                                            [[p, i64, ['+', si, 16]], [cap, i64, ['+', si, 272]]],
                                                            ['if', ['>', cap, hlen], ['set!', cap, hlen]],
                                                            [
                                                                while,
                                                                ['<=', ['+', p, 32], cap],
                                                                [
                                                                    'let',
                                                                    [
                                                                        [v0, [vec, i8, 16], [veq, [vload, [vec, i8, 16], sp, p], vt]],
                                                                        [v1, [vec, i8, 16], [veq, [vload, [vec, i8, 16], sp, ['+', p, 16]], vt]]
                                                                    ],
                                                                    [
                                                                        'if',
                                                                        ['!=', [vmask, [vor, v0, v1]], 0],
                                                                        [
                                                                            'let',
                                                                            [[ma, i64, [vmask, v0]]],
                                                                            [
                                                                                'if',
                                                                                ['!=', ma, 0],
                                                                                [ret, ['fix-word', [shl, ['+', p, [ctz, ma]], 3]]],
                                                                                [ret, ['fix-word', [shl, ['+', ['+', p, 16], [ctz, [vmask, v1]]], 3]]]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ],
                                                                ['set!', p, ['+', p, 32]]
                                                            ],
                                                            [
                                                                'if',
                                                                ['<=', ['+', p, 16], cap],
                                                                [
                                                                    'let',
                                                                    [[m1, i64, [vmask, [veq, [vload, [vec, i8, 16], sp, p], vt]]]],
                                                                    ['if', ['!=', m1, 0], [ret, ['fix-word', [shl, ['+', p, [ctz, m1]], 3]]]],
                                                                    ['set!', p, ['+', p, 16]]
                                                                ]
                                                            ],
                                                            ['if', ['==', p, hlen], [ret, ['i64->val', -8]]],
                                                            [
                                                                'if',
                                                                ['<', ['-', hlen, p], 16],
                                                                [
                                                                    'let*',
                                                                    [
                                                                        [last, i64, ['-', hlen, 16]],
                                                                        [mt, i64, [shr, [vmask, [veq, [vload, [vec, i8, 16], sp, last], vt]], ['-', p, last]]]
                                                                    ],
                                                                    [ret, ['if', ['!=', mt, 0], ['fix-word', [shl, ['+', p, [ctz, mt]], 3]], ['i64->val', -8]]]
                                                                ]
                                                            ],
                                                            [tailcall, "rt_w1d_find_byte_words", sp, p, hlen, target]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    'let*',
                                                    [
                                                        [last, i64, ['-', hlen, 16]],
                                                        [mt, i64, [shr, [vmask, [veq, [vload, [vec, i8, 16], sp, last], vt]], ['-', si, last]]]
                                                    ],
                                                    [ret, ['if', ['!=', mt, 0], ['fix-word', [shl, ['+', si, [ctz, mt]], 3]], ['i64->val', -8]]]
                                                ]
                                            ]
                                        ],
                                        ['if', ['>=', ['-', hlen, si], 8], [tailcall, "rt_w1x_find_byte_sse", sp, si, hlen, target]],
                                        [
                                            while,
                                            ['<', si, hlen],
                                            ['if', ['==', [zext, i64, [load, i8, sp, si]], target], [ret, ['fix-word', [shl, si, 3]]]],
                                            ['set!', si, ['+', si, 1]]
                                        ],
                                        [ret, ['i64->val', -8]]
                                    ],
                                    [portable, [tailcall, "rt_w1d_find_byte_words", sp, si, hlen, target]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', nlen, 0],
                        [
                            ret,
                            ['if', ['>', si, [load, i64, ['i64->ptr', wh], 6]], ['i64->val', -8], ['fix-word', [shl, si, 3]]]
                        ]
                    ],
                    [tailcall, "rt_w1d_string_find_dispatch", wh, wn, si, nlen]
                ]
            ]
        ]
    ].

%% Returns Wave 1 Data zero-copy string slice routines (slice, ref, eq, conversions)
%% along with range-based string equality, search, and join utilities.
xa_air_rt_w1d_slice_routines() ->
    xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_slice_part_01(),
            xa_air_rt_w1d_slice_part_02(),
            xa_air_rt_w1d_slice_part_03(),
            xa_air_rt_w1d_slice_part_04a(),
            xa_air_rt_w1d_slice_part_04b(),
            xa_air_rt_w1d_slice_part_05(),
            xa_air_rt_w1d_slice_part_06a(),
            xa_air_rt_w1d_slice_part_06b(),
            xa_air_rt_w1d_slice_part_07a(),
            xa_air_rt_w1d_slice_part_07b()
        ]
    ).

%% Part 1 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
%% `rt_w1d_sha256_block` .. `rt_w1d_sha_final` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_crypto_part_01() ->
    [
        [
            routine,
            "rt_w1d_sha256_block",
            [[st, ptr], [blk, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0], 0],
                [tailcall, "rt_sha256_blocks_shani", st, blk, 1],
                [tailcall, "rt_w1d_sha256_blocks_scalar", st, blk, 1]
            ]
        ],
        [
            routine,
            "rt_w1d_sha_init",
            [[st, ptr]],
            '->',
            nil,
            [attrs, noguard],
            [memcpy, st, ['i64->ptr', ['val->i64', [data, "rt_d_sha_h0"]]], 32],
            [store, i64, st, 32, 0]
        ],
        [
            routine,
            "rt_w1d_sha_update",
            [[st, ptr], [buf, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [tot0, i64, [load, i64, st, 32]],
                    [fill, i64, ['and', tot0, 63]],
                    [pos, i64, 0],
                    [sbuf, i64, ['+', ['ptr->i64', st], 40]]
                ],
                [store, i64, st, 32, ['+', tot0, n]],
                [
                    'if',
                    ['and', ['>', fill, 0], ['>=', ['+', fill, n], 64]],
                    [
                        'let',
                        [[need, i64, ['-', 64, fill]]],
                        [memcpy, ['i64->ptr', ['+', sbuf, fill]], ['i64->ptr', buf], need],
                        ['call-void', "rt_w1d_sha256_block", st, sbuf],
                        ['set!', pos, need],
                        ['set!', fill, 0]
                    ]
                ],
                [
                    'if',
                    ['>', n, pos],
                    [
                        'let',
                        [[rem_b, i64, [shr, ['-', n, pos], 6]]],
                        [
                            'if',
                            ['>', rem_b, 0],
                            [
                                'let',
                                [[end_p, i64, ['+', pos, [shl, rem_b, 6]]]],
                                [
                                    'if',
                                    ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0], 0],
                                    ['call-void', "rt_sha256_blocks_shani", st, ['+', buf, pos], rem_b],
                                    ['call-void', "rt_w1d_sha256_blocks_scalar", st, ['+', buf, pos], rem_b]
                                ],
                                ['set!', pos, end_p]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [['rem', i64, ['-', n, pos]]],
                    [
                        'if',
                        ['>', 'rem', 0],
                        [memcpy, ['i64->ptr', ['+', sbuf, fill]], ['i64->ptr', ['+', buf, pos]], 'rem']
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sha_final",
            [[st, ptr], [out32, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [tot, i64, [load, i64, st, 32]],
                    [fill, i64, ['and', tot, 63]],
                    [sbuf, i64, ['+', ['ptr->i64', st], 40]],
                    [sptr, ptr, ['i64->ptr', sbuf]]
                ],
                [store, i8, sptr, fill, [trunc, i8, 128]],
                ['set!', fill, ['+', fill, 1]],
                [
                    'if',
                    ['>', fill, 56],
                    [
                        progn,
                        ['if', ['<', fill, 64], [memset, ['i64->ptr', ['+', sbuf, fill]], [trunc, i8, 0], ['-', 64, fill]]],
                        ['call-void', "rt_w1d_sha256_block", st, sbuf],
                        ['set!', fill, 0]
                    ]
                ],
                ['if', ['<', fill, 56], [memset, ['i64->ptr', ['+', sbuf, fill]], [trunc, i8, 0], ['-', 56, fill]]],
                [store, i64, sptr, 56, [bswap64, [shl, tot, 3]]],
                ['call-void', "rt_w1d_sha256_block", st, sbuf],
                [
                    'let',
                    [[op, ptr, ['i64->ptr', out32]]],
                    [store, i32, op, 0, [bswap32, [load, i32, st, 0]]],
                    [store, i32, op, 4, [bswap32, [load, i32, st, 4]]],
                    [store, i32, op, 8, [bswap32, [load, i32, st, 8]]],
                    [store, i32, op, 12, [bswap32, [load, i32, st, 12]]],
                    [store, i32, op, 16, [bswap32, [load, i32, st, 16]]],
                    [store, i32, op, 20, [bswap32, [load, i32, st, 20]]],
                    [store, i32, op, 24, [bswap32, [load, i32, st, 24]]],
                    [store, i32, op, 28, [bswap32, [load, i32, st, 28]]]
                ]
            ]
        ]
    ].

%% Part 2 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
%% `rt_sha256_raw` .. `rt_b_sha256` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_crypto_part_02() ->
    [
        [
            routine,
            "rt_sha256_raw",
            [[msg_ptr, i64], [mlen, i64], [out32_ptr, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [scratch, ptr, [alloca, 96]],
                    [st, ptr, scratch],
                    [blk, ptr, ['ptr+', scratch, 32]],
                    [h0p, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha_h0"]]]],
                    [shani, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0]],
                    [pos, i64, 0]
                ],
                [vstore, [vec, i8, 16], st, 0, [vload, [vec, i8, 16], h0p, 0]],
                [vstore, [vec, i8, 16], st, 16, [vload, [vec, i8, 16], h0p, 16]],
                [
                    'if',
                    ['>=', mlen, 64],
                    [
                        'let',
                        [[nblks, i64, [shr, mlen, 6]]],
                        [
                            'if',
                            ['!=', shani, 0],
                            ['call-void', "rt_sha256_blocks_shani", st, msg_ptr, nblks],
                            ['call-void', "rt_w1d_sha256_blocks_scalar", st, msg_ptr, nblks]
                        ],
                        ['set!', pos, [shl, nblks, 6]]
                    ]
                ],
                [
                    'let',
                    [['rem', i64, ['-', mlen, pos]], [mptr, ptr, ['i64->ptr', ['+', msg_ptr, pos]]], [i, i64, 0]],
                    [
                        while,
                        ['<=', ['+', i, 8], 'rem'],
                        [store, i64, blk, i, [load, i64, mptr, i]],
                        ['set!', i, ['+', i, 8]]
                    ],
                    [
                        'if',
                        ['>=', 'rem', 56],
                        [
                            progn,
                            [store, i64, blk, 56, 0],
                            [while, ['<', i, 'rem'], [store, i8, blk, i, [load, i8, mptr, i]], ['set!', i, ['+', i, 1]]],
                            [store, i8, blk, 'rem', [trunc, i8, 128]],
                            [
                                'if',
                                ['!=', shani, 0],
                                ['call-void', "rt_sha256_blocks_shani", st, ['ptr->i64', blk], 1],
                                ['call-void', "rt_w1d_sha256_blocks_scalar", st, ['ptr->i64', blk], 1]
                            ],
                            [store, i64, blk, 0, 0],
                            [store, i64, blk, 8, 0],
                            [store, i64, blk, 16, 0],
                            [store, i64, blk, 24, 0],
                            [store, i64, blk, 32, 0],
                            [store, i64, blk, 40, 0],
                            [store, i64, blk, 48, 0]
                        ],
                        [
                            progn,
                            ['let', [[z, i64, i]], [while, ['<', z, 56], [store, i64, blk, z, 0], ['set!', z, ['+', z, 8]]]],
                            [while, ['<', i, 'rem'], [store, i8, blk, i, [load, i8, mptr, i]], ['set!', i, ['+', i, 1]]],
                            [store, i8, blk, 'rem', [trunc, i8, 128]]
                        ]
                    ],
                    [store, i64, blk, 56, [bswap64, [shl, mlen, 3]]],
                    [
                        'if',
                        ['!=', shani, 0],
                        ['call-void', "rt_sha256_blocks_shani", st, ['ptr->i64', blk], 1],
                        ['call-void', "rt_w1d_sha256_blocks_scalar", st, ['ptr->i64', blk], 1]
                    ]
                ],
                [
                    'let',
                    [[op, ptr, ['i64->ptr', out32_ptr]]],
                    [store, i32, op, 0, [bswap32, [load, i32, st, 0]]],
                    [store, i32, op, 4, [bswap32, [load, i32, st, 4]]],
                    [store, i32, op, 8, [bswap32, [load, i32, st, 8]]],
                    [store, i32, op, 12, [bswap32, [load, i32, st, 12]]],
                    [store, i32, op, 16, [bswap32, [load, i32, st, 16]]],
                    [store, i32, op, 20, [bswap32, [load, i32, st, 20]]],
                    [store, i32, op, 24, [bswap32, [load, i32, st, 24]]],
                    [store, i32, op, 28, [bswap32, [load, i32, st, 28]]]
                ],
                [
                    'let',
                    [[base, i64, ['ptr->i64', scratch]], [wi, i64, 0]],
                    [
                        while,
                        ['<', wi, 96],
                        ['store-rel', i64, ['i64->ptr', ['+', base, wi]], 0, 0],
                        ['set!', wi, ['+', wi, 8]]
                    ]
                ],
                [fence]
            ]
        ],
        [
            routine,
            "rt_b_sha256",
            [[s, val]],
            '->',
            [val],
            [
                'let',
                [[ws, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [
                        'let',
                        [[slen0, i64, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]]],
                        ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, slen0, 6]]]
                    ]
                ],
                [
                    'let*',
                    [[hp0, i64, ['hp-get']], [lim, i64, ['hl-get']], [nxt, i64, ['+', hp0, 56]]],
                    [
                        'if',
                        ['and', ['==', ['tc-load', 'arena-depth'], 0], ['u>=', nxt, hp0], ['u<=', nxt, lim]],
                        [
                            progn,
                            ['hp-set', nxt],
                            [
                                'let*',
                                [
                                    [op, ptr, ['i64->ptr', hp0]],
                                    [os, i64, ['-', ws, 2]],
                                    [slen, i64, [load, i64, ['i64->ptr', os], 8]]
                                ],
                                [store, i64, op, 0, 14352],
                                [store, i64, op, 8, 32],
                                [store, i64, op, 48, 0],
                                ['call-void', "rt_sha256_raw", ['+', os, 16], slen, ['+', hp0, 16]],
                                [ret, ['i64->val', ['or', hp0, 2]]]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [out, val, [call, "rt_str_alloc", 32]],
                            [os, i64, ['-', ['val->i64', s], 2]],
                            [slen, i64, [load, i64, ['i64->ptr', os], 8]],
                            [oo, i64, ['-', ['val->i64', out], 2]]
                        ],
                        ['call-void', "rt_sha256_raw", ['+', os, 16], slen, ['+', oo, 16]],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Piece 1 of the oversized `rt_hmac_sha256_raw` routine form: consecutive child forms of one
%% nested list, verbatim, spliced back in order by xa-air-rt-w1d-hmac-sha256-raw-form.
% local
xa_air_rt_w1d_hmac_sha256_raw_piece_1() ->
    [
        'let*',
        [
            [scratch, ptr, [alloca, 288]],
            [shani, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0]]
        ],
        [
            'if',
            ['==', klen, 32],
            [
                'let*',
                [
                    [kptr, ptr, ['i64->ptr', kp]],
                    [k0, i64, [load, i64, kptr, 0]],
                    [k1, i64, [load, i64, kptr, 8]],
                    [k2, i64, [load, i64, kptr, 16]],
                    [k3, i64, [load, i64, kptr, 24]],
                    [hcp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_hmac_consts"]]]],
                    [ip16, [vec, i8, 16], [vload, [vec, i8, 16], hcp, 0]],
                    [op16, [vec, i8, 16], [vload, [vec, i8, 16], hcp, 16]]
                ],
                [store, i64, scratch, 32, ['xor', k0, 3906369333256140342]],
                [store, i64, scratch, 40, ['xor', k1, 3906369333256140342]],
                [store, i64, scratch, 48, ['xor', k2, 3906369333256140342]],
                [store, i64, scratch, 56, ['xor', k3, 3906369333256140342]],
                [vstore, [vec, i8, 16], scratch, 64, ip16],
                [vstore, [vec, i8, 16], scratch, 80, ip16],
                [store, i64, scratch, 160, ['xor', k0, 6655295901103053916]],
                [store, i64, scratch, 168, ['xor', k1, 6655295901103053916]],
                [store, i64, scratch, 176, ['xor', k2, 6655295901103053916]],
                [store, i64, scratch, 184, ['xor', k3, 6655295901103053916]],
                [vstore, [vec, i8, 16], scratch, 192, op16],
                [vstore, [vec, i8, 16], scratch, 208, op16]
            ],
            [
                'if',
                ['>', klen, 64],
                [
                    progn,
                    ['call-void', "rt_sha256_raw", kp, klen, ['+', ['ptr->i64', scratch], 32]],
                    [
                        'let',
                        [
                            [k0, i64, [load, i64, scratch, 32]],
                            [k1, i64, [load, i64, scratch, 40]],
                            [k2, i64, [load, i64, scratch, 48]],
                            [k3, i64, [load, i64, scratch, 56]],
                            [hcp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_hmac_consts"]]]]
                        ],
                        [store, i64, scratch, 32, ['xor', k0, 3906369333256140342]],
                        [store, i64, scratch, 40, ['xor', k1, 3906369333256140342]],
                        [store, i64, scratch, 48, ['xor', k2, 3906369333256140342]],
                        [store, i64, scratch, 56, ['xor', k3, 3906369333256140342]],
                        [
                            'let',
                            [
                                [ip16, [vec, i8, 16], [vload, [vec, i8, 16], hcp, 0]],
                                [op16, [vec, i8, 16], [vload, [vec, i8, 16], hcp, 16]]
                            ],
                            [vstore, [vec, i8, 16], scratch, 64, ip16],
                            [vstore, [vec, i8, 16], scratch, 80, ip16],
                            [store, i64, scratch, 160, ['xor', k0, 6655295901103053916]],
                            [store, i64, scratch, 168, ['xor', k1, 6655295901103053916]],
                            [store, i64, scratch, 176, ['xor', k2, 6655295901103053916]],
                            [store, i64, scratch, 184, ['xor', k3, 6655295901103053916]],
                            [vstore, [vec, i8, 16], scratch, 192, op16],
                            [vstore, [vec, i8, 16], scratch, 208, op16]
                        ]
                    ]
                ],
                [
                    'let',
                    [
                        [kptr, ptr, ['i64->ptr', kp]],
                        [ipad, ptr, ['ptr+', scratch, 32]],
                        [opad, ptr, ['ptr+', scratch, 160]],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<=', ['+', i, 8], klen],
                        [store, i64, ipad, i, [load, i64, kptr, i]],
                        ['set!', i, ['+', i, 8]]
                    ],
                    ['let', [[z, i64, i]], [while, ['<', z, 64], [store, i64, ipad, z, 0], ['set!', z, ['+', z, 8]]]],
                    [while, ['<', i, klen], [store, i8, ipad, i, [load, i8, kptr, i]], ['set!', i, ['+', i, 1]]],
                    [
                        'let',
                        [[j, i64, 0]],
                        [
                            while,
                            ['<', j, 8],
                            [
                                'let',
                                [[kw, i64, [loadx, i64, ipad, j, 8, 0]]],
                                [storex, i64, ipad, j, 8, 0, ['xor', kw, 3906369333256140342]],
                                [storex, i64, opad, j, 8, 0, ['xor', kw, 6655295901103053916]]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            'let',
            [[h0p, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha_h0"]]]]],
            [vstore, [vec, i8, 16], scratch, 0, [vload, [vec, i8, 16], h0p, 0]],
            [vstore, [vec, i8, 16], scratch, 16, [vload, [vec, i8, 16], h0p, 16]]
        ]
    ].

%% Piece 2 of the oversized `rt_hmac_sha256_raw` routine form: consecutive child forms of one
%% nested list, verbatim, spliced back in order by xa-air-rt-w1d-hmac-sha256-raw-form.
% local
xa_air_rt_w1d_hmac_sha256_raw_piece_2() ->
    [
        [
            'if',
            ['<', mlen, 56],
            [
                'let',
                [[mptr, ptr, ['i64->ptr', mp]], [mblk, ptr, ['ptr+', scratch, 96]], [i, i64, 0]],
                [
                    while,
                    ['<=', ['+', i, 8], mlen],
                    [store, i64, mblk, i, [load, i64, mptr, i]],
                    ['set!', i, ['+', i, 8]]
                ],
                ['let', [[z, i64, i]], [while, ['<', z, 56], [store, i64, mblk, z, 0], ['set!', z, ['+', z, 8]]]],
                [while, ['<', i, mlen], [store, i8, mblk, i, [load, i8, mptr, i]], ['set!', i, ['+', i, 1]]],
                [store, i8, mblk, mlen, [trunc, i8, 128]],
                [store, i64, scratch, 152, [bswap64, [shl, ['+', 64, mlen], 3]]],
                [
                    'if',
                    ['!=', shani, 0],
                    ['call-void', "rt_sha256_blocks_shani", scratch, ['+', ['ptr->i64', scratch], 32], 2],
                    ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', ['ptr->i64', scratch], 32], 2]
                ]
            ],
            [
                progn,
                [
                    'if',
                    ['!=', shani, 0],
                    ['call-void', "rt_sha256_blocks_shani", scratch, ['+', ['ptr->i64', scratch], 32], 1],
                    ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', ['ptr->i64', scratch], 32], 1]
                ],
                [
                    'let',
                    [[pos, i64, 0]],
                    [
                        'if',
                        ['>=', mlen, 64],
                        [
                            'let',
                            [[nblks, i64, [shr, mlen, 6]]],
                            [
                                'if',
                                ['!=', shani, 0],
                                ['call-void', "rt_sha256_blocks_shani", scratch, mp, nblks],
                                ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, mp, nblks]
                            ],
                            ['set!', pos, [shl, nblks, 6]]
                        ]
                    ],
                    [
                        'let',
                        [
                            ['rem', i64, ['-', mlen, pos]],
                            [mptr, ptr, ['i64->ptr', ['+', mp, pos]]],
                            [mblk, ptr, ['ptr+', scratch, 96]],
                            [i, i64, 0]
                        ],
                        [
                            while,
                            ['<=', ['+', i, 8], 'rem'],
                            [store, i64, mblk, i, [load, i64, mptr, i]],
                            ['set!', i, ['+', i, 8]]
                        ],
                        [
                            'if',
                            ['>=', 'rem', 56],
                            [
                                progn,
                                [store, i64, mblk, 56, 0],
                                [while, ['<', i, 'rem'], [store, i8, mblk, i, [load, i8, mptr, i]], ['set!', i, ['+', i, 1]]],
                                [store, i8, mblk, 'rem', [trunc, i8, 128]],
                                [
                                    'if',
                                    ['!=', shani, 0],
                                    ['call-void', "rt_sha256_blocks_shani", scratch, ['+', ['ptr->i64', scratch], 96], 1],
                                    ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', ['ptr->i64', scratch], 96], 1]
                                ],
                                [store, i64, mblk, 0, 0],
                                [store, i64, mblk, 8, 0],
                                [store, i64, mblk, 16, 0],
                                [store, i64, mblk, 24, 0],
                                [store, i64, mblk, 32, 0],
                                [store, i64, mblk, 40, 0],
                                [store, i64, mblk, 48, 0]
                            ],
                            [
                                progn,
                                ['let', [[z, i64, i]], [while, ['<', z, 56], [store, i64, mblk, z, 0], ['set!', z, ['+', z, 8]]]],
                                [while, ['<', i, 'rem'], [store, i8, mblk, i, [load, i8, mptr, i]], ['set!', i, ['+', i, 1]]],
                                [store, i8, mblk, 'rem', [trunc, i8, 128]]
                            ]
                        ],
                        [store, i64, mblk, 56, [bswap64, [shl, ['+', 64, mlen], 3]]],
                        [
                            'if',
                            ['!=', shani, 0],
                            ['call-void', "rt_sha256_blocks_shani", scratch, ['+', ['ptr->i64', scratch], 96], 1],
                            ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', ['ptr->i64', scratch], 96], 1]
                        ]
                    ]
                ]
            ]
        ],
        [store, i32, scratch, 224, [bswap32, [load, i32, scratch, 0]]],
        [store, i32, scratch, 228, [bswap32, [load, i32, scratch, 4]]],
        [store, i32, scratch, 232, [bswap32, [load, i32, scratch, 8]]],
        [store, i32, scratch, 236, [bswap32, [load, i32, scratch, 12]]],
        [store, i32, scratch, 240, [bswap32, [load, i32, scratch, 16]]],
        [store, i32, scratch, 244, [bswap32, [load, i32, scratch, 20]]],
        [store, i32, scratch, 248, [bswap32, [load, i32, scratch, 24]]],
        [store, i32, scratch, 252, [bswap32, [load, i32, scratch, 28]]],
        [
            'let',
            [
                [hcp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_hmac_consts"]]]],
                [h0p, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha_h0"]]]]
            ],
            [vstore, [vec, i8, 16], scratch, 256, [vload, [vec, i8, 16], hcp, 32]],
            [vstore, [vec, i8, 16], scratch, 272, [vload, [vec, i8, 16], hcp, 48]],
            [vstore, [vec, i8, 16], scratch, 0, [vload, [vec, i8, 16], h0p, 0]],
            [vstore, [vec, i8, 16], scratch, 16, [vload, [vec, i8, 16], h0p, 16]]
        ],
        [
            'if',
            ['!=', shani, 0],
            ['call-void', "rt_sha256_blocks_shani", scratch, ['+', ['ptr->i64', scratch], 160], 2],
            ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', ['ptr->i64', scratch], 160], 2]
        ],
        [
            'let',
            [[op, ptr, ['i64->ptr', outp]]],
            [store, i32, op, 0, [bswap32, [load, i32, scratch, 0]]],
            [store, i32, op, 4, [bswap32, [load, i32, scratch, 4]]],
            [store, i32, op, 8, [bswap32, [load, i32, scratch, 8]]],
            [store, i32, op, 12, [bswap32, [load, i32, scratch, 12]]],
            [store, i32, op, 16, [bswap32, [load, i32, scratch, 16]]],
            [store, i32, op, 20, [bswap32, [load, i32, scratch, 20]]],
            [store, i32, op, 24, [bswap32, [load, i32, scratch, 24]]],
            [store, i32, op, 28, [bswap32, [load, i32, scratch, 28]]]
        ],
        [
            'let',
            [[base, i64, ['ptr->i64', scratch]], [wi, i64, 0]],
            [
                while,
                ['<', wi, 288],
                ['store-rel', i64, ['i64->ptr', ['+', base, wi]], 0, 0],
                ['set!', wi, ['+', wi, 8]]
            ]
        ],
        [fence]
    ].

%% Rebuilds the oversized `rt_hmac_sha256_raw` routine form from inline quoted heads and same-shard
%% pieces so no helper exceeds the function size cap; the result is `equal` to the original.
% local
xa_air_rt_w1d_hmac_sha256_raw_form() ->
    xa_air_rt_w1d_concat(
        [
            [
                routine,
                "rt_hmac_sha256_raw",
                [[kp, i64], [klen, i64], [mp, i64], [mlen, i64], [outp, i64]],
                '->',
                nil,
                [attrs, noguard]
            ],
            [xa_air_rt_w1d_concat([xa_air_rt_w1d_hmac_sha256_raw_piece_1(), xa_air_rt_w1d_hmac_sha256_raw_piece_2()])]
        ]
    ).

%% Part 3 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
%% `rt_b_hmac_sha256`, verbatim in template order.
% local
xa_air_rt_w1d_crypto_part_03() ->
    [
        [
            routine,
            "rt_b_hmac_sha256",
            [[key, val], [msg, val]],
            '->',
            [val],
            [attrs, noguard],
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
                            [kcost, i64, ['if', ['>', klen0, 64], klen0, 0]]
                        ],
                        ['call-void', "rt_w1d_sb_charge", ['+', 2, [shr, ['+', kcost, mlen0], 6]]]
                    ]
                ],
                [
                    'let*',
                    [[hp0, i64, ['hp-get']], [lim, i64, ['hl-get']], [nxt, i64, ['+', hp0, 56]]],
                    [
                        'if',
                        ['and', ['==', ['tc-load', 'arena-depth'], 0], ['u>=', nxt, hp0], ['u<=', nxt, lim]],
                        [
                            progn,
                            ['hp-set', nxt],
                            [
                                'let*',
                                [
                                    [op, ptr, ['i64->ptr', hp0]],
                                    [ok, i64, ['-', wk, 2]],
                                    [klen, i64, [load, i64, ['i64->ptr', ok], 8]],
                                    [om, i64, ['-', wm, 2]],
                                    [mlen, i64, [load, i64, ['i64->ptr', om], 8]]
                                ],
                                [store, i64, op, 0, 14352],
                                [store, i64, op, 8, 32],
                                [store, i64, op, 48, 0],
                                ['call-void', "rt_hmac_sha256_raw", ['+', ok, 16], klen, ['+', om, 16], mlen, ['+', hp0, 16]],
                                [ret, ['i64->val', ['or', hp0, 2]]]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [out, val, [call, "rt_str_alloc", 32]],
                            [ok, i64, ['-', ['val->i64', key], 2]],
                            [klen, i64, [load, i64, ['i64->ptr', ok], 8]],
                            [om, i64, ['-', ['val->i64', msg], 2]],
                            [mlen, i64, [load, i64, ['i64->ptr', om], 8]],
                            [oo, i64, ['-', ['val->i64', out], 2]]
                        ],
                        ['call-void', "rt_hmac_sha256_raw", ['+', ok, 16], klen, ['+', om, 16], mlen, ['+', oo, 16]],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Returns Wave 1 Data streaming SHA-256 (init, block compression, update, final) and HMAC-SHA256 routines.
xa_air_rt_w1d_crypto_routines() ->
    al_cons(xa_air_rt_w1d_sha256_block_routine(), xa_air_rt_w1d_concat(
    [
        xa_air_rt_w1d_crypto_part_01(),
        xa_air_rt_w1d_crypto_part_02(),
        [xa_air_rt_w1d_hmac_sha256_raw_form()],
        xa_air_rt_w1d_crypto_part_03()
    ]
)).

%% Boxed `vec-make`, `list-to-vec`, and family-polymorphic `vecx` routines: inline nursery bump fills and
%% checked GC-safe paths keeping old-to-young and cross-arena write barriers for boxed vectors.
xa_air_rt_w1d_vec_make_routines() ->
    xa_append_fast(
        xa_air_rt_w1d_vecx_routines(),
        xa_append_fast(
            xa_air_rt_w1d_list_to_vec_routines(),
            [
                [
                    routine,
                    "rt_w1d_vec_make_slow",
                    [[n, i64], [init, val]],
                    '->',
                    [val],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 6], 1]]],
                    [
                        'let*',
                        [
                            [totb, i64, ['+', 16, [shl, n, 3]]],
                            [p, i64, [call, "rt_alloc", totb]],
                            [pp, ptr, ['i64->ptr', p]],
                            [wi, i64, ['val->i64', init]],
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [dp, ptr, ['i64->ptr', ['+', p, 16]]],
                            [k, i64, n]
                        ],
                        [store, i64, pp, 0, ['or', [shl, totb, 8], 104]],
                        [store, i64, pp, 8, n],
                        [
                            'let',
                            [[res, val, [call, "rt_w1x_fill64", dp, n, wi, ['i64->val', ['or', p, 5]]]]],
                            [
                                'if',
                                [
                                    'and',
                                    ['>', n, 0],
                                    ['u<', ['-', ['and', wi, 7], 1], 6],
                                    ['or', ['!=', ['tc-load', 'arena-depth'], 0], ['u>=', ['-', p, ns], ['-', ne, ns]]]
                                ],
                                ['call-void', "rt_rem_slot", ['+', p, 16], wi]
                            ],
                            [ret, res]
                        ]
                    ]
                ],
                [
                    routine,
                    "rt_b_vec_make",
                    [[n_v, val], [init, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[wn, i64, ['val->i64', n_v]]],
                        ['if', ['!=', ['and', wn, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                        [
                            'let',
                            [[n, i64, [sar, wn, 3]]],
                            ['if', ['u>', n, 33554432], [tailcall, "rt_w1d_err_vsz_val", 33554432]],
                            [
                                'if',
                                ['or', ['==', ['tc-load', sandbox], 2], ['!=', ['tc-load', 'arena-depth'], 0]],
                                [tailcall, "rt_w1d_vec_make_slow", n, init]
                            ],
                            [
                                'let*',
                                [
                                    [totb, i64, ['+', 16, [shl, n, 3]]],
                                    [cur, i64, ['hp-get']],
                                    [nxt, i64, ['+', cur, totb]],
                                    [ns, i64, ['tc-load', 'nursery-start']]
                                ],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['u<', nxt, cur],
                                        ['u>', nxt, ['hl-get']],
                                        ['u>=', ['-', cur, ns], ['-', ['tc-load', 'nursery-end'], ns]]
                                    ],
                                    [tailcall, "rt_w1d_vec_make_slow", n, init]
                                ],
                                ['hp-set', nxt],
                                [
                                    'let',
                                    [
                                        [pp, ptr, ['i64->ptr', cur]],
                                        [dp, ptr, ['i64->ptr', ['+', cur, 16]]],
                                        [wi, i64, ['val->i64', init]]
                                    ],
                                    [store, i64, pp, 0, ['or', [shl, totb, 8], 104]],
                                    [store, i64, pp, 8, n],
                                    ['if', ['>=', n, 24], [tailcall, "rt_w1x_fill64", dp, n, wi, ['i64->val', ['or', cur, 5]]]],
                                    [
                                        'let',
                                        [[k, i64, n]],
                                        [
                                            while,
                                            ['>=', k, 8],
                                            [store, i64, dp, 0, wi],
                                            [store, i64, dp, 8, wi],
                                            [store, i64, dp, 16, wi],
                                            [store, i64, dp, 24, wi],
                                            [store, i64, dp, 32, wi],
                                            [store, i64, dp, 40, wi],
                                            [store, i64, dp, 48, wi],
                                            [store, i64, dp, 56, wi],
                                            ['set!', dp, ['ptr+', dp, 64]],
                                            ['set!', k, ['-', k, 8]]
                                        ],
                                        [
                                            'if',
                                            ['>=', k, 4],
                                            [
                                                progn,
                                                [store, i64, dp, 0, wi],
                                                [store, i64, dp, 8, wi],
                                                [store, i64, dp, 16, wi],
                                                [store, i64, dp, 24, wi],
                                                ['set!', dp, ['ptr+', dp, 32]],
                                                ['set!', k, ['-', k, 4]]
                                            ]
                                        ],
                                        [
                                            while,
                                            ['>', k, 0],
                                            [store, i64, dp, 0, wi],
                                            ['set!', dp, ['ptr+', dp, 8]],
                                            ['set!', k, ['-', k, 1]]
                                        ]
                                    ],
                                    [ret, ['i64->val', ['or', cur, 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        )
    ).

%% Windows x64 one-row gather-dot loop of rt_w1d_f32_dots (src/xa_air_rt_w1_data_bytes.aln, kept here for that file's
%% size cap): Win64 allocates only xmm0..xmm5, so the x86-64 arm's eight 8-lane accumulators spill and a spilled
%% 256-bit value has no lowering. Each row keeps its own two accumulators (the same 16 canonical lanes, f64 reduction
%% xa-air-rt-w1d-f32-red-x64 and unfused tail), so every result is bit-identical to the x86-64 arm.
xa_air_rt_w1d_f32_dots_win() ->
    [
        windows,
        [
            'let',
            [
                [has, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]],
                [rb4, i64, [shl, rs, 2]],
                [lim16, i64, ['and', dim, -16]],
                [i, i64, 0]
            ],
            [
                'if',
                ['==', has, 0],
                [
                    progn,
                    [
                        while,
                        ['<', i, cnt],
                        [
                            'let',
                            [
                                [
                                    r,
                                    i64,
                                    ['if', ['==', idp, 0], ['+', start, i], [sext, i64, [loadx, i32, ['i64->ptr', idp], i, 4, 0]]]
                                ]
                            ],
                            [
                                storex,
                                f64,
                                ['i64->ptr', op],
                                i,
                                8,
                                0,
                                [call, "rt_w1d_f32_dot32_sc", qp, ['+', fp, ['*', r, rb4]], dim]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret]
                ]
            ],
            [
                while,
                ['<', i, cnt],
                [
                    'let*',
                    [
                        [
                            r0,
                            i64,
                            ['if', ['==', idp, 0], ['+', start, i], [sext, i64, [loadx, i32, ['i64->ptr', idp], i, 4, 0]]]
                        ],
                        [pa, ptr, ['i64->ptr', ['+', fp, ['*', r0, rb4]]]],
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
                        ['<=', ['+', k, 8], dim],
                        [
                            progn,
                            ['set!', a0, [vfma, [vload, [vec, f32, 8], pa, 0], [vload, [vec, f32, 8], pq, 0], a0]],
                            ['set!', pq, ['ptr+', pq, 32]],
                            ['set!', pa, ['ptr+', pa, 32]],
                            ['set!', k, ['+', k, 8]]
                        ]
                    ],
                    xa_air_rt_w1d_f32_red_x64(a0, a1, da),
                    [vzeroupper],
                    [
                        while,
                        ['<', k, dim],
                        ['set!', da, [fadd, da, [fmul, ['f32->f64', [load, f32, pq, 0]], ['f32->f64', [load, f32, pa, 0]]]]],
                        ['set!', pq, ['ptr+', pq, 4]],
                        ['set!', pa, ['ptr+', pa, 4]],
                        ['set!', k, ['+', k, 1]]
                    ],
                    [storex, f64, ['i64->ptr', op], i, 8, 0, da],
                    ['set!', i, ['+', i, 1]]
                ]
            ],
            [ret]
        ]
    ].

%% Argument checks and the stepwise heap walk of f32-beam-search.
% local
xa_air_rt_w1d_beam_search_a() ->
    [
        [
            routine,
            "rt_w1d_beam_search_chk",
            [
                [s, val],
                [b_v, val],
                [q, val],
                [fl, val],
                [rs_v, val],
                [g, val],
                [gb_v, val],
                [gs_v, val],
                [skip, val],
                [sl_v, val]
            ],
            '->',
            [i64],
            ['if', ['==', [call, "rt_w1d_beam_chk", s, b_v], 0], [ret, -1]],
            [
                'let',
                [
                    [wq, i64, ['val->i64', q]],
                    [wf, i64, ['val->i64', fl]],
                    [wg, i64, ['val->i64', g]],
                    [wk, i64, ['val->i64', skip]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wq, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wq], -5], 248], 88]],
                    [progn, ['call-void', "rt_err_not_f32v", wq], [ret, -1]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wf, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wf], -5], 248], 88]],
                    [progn, ['call-void', "rt_err_not_f32v", wf], [ret, -1]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wg, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wg], -5], 248], 184]],
                    [progn, ['call-void', "rt_err_not_i32v", wg], [ret, -1]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wk, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wk], -5], 248], 248]],
                    [progn, ['call-void', "rt_err_not_u8v", wk], [ret, -1]]
                ],
                [
                    'if',
                    [
                        '!=',
                        [
                            'and',
                            [
                                'or',
                                ['val->i64', rs_v],
                                ['or', ['val->i64', gb_v], ['or', ['val->i64', gs_v], ['val->i64', sl_v]]]
                            ],
                            7
                        ],
                        0
                    ],
                    [progn, ['call-void', "rt_err_not_num"], [ret, -1]]
                ],
                [
                    'let*',
                    [
                        [b, i64, [sar, ['val->i64', b_v], 3]],
                        [rs, i64, [sar, ['val->i64', rs_v], 3]],
                        [gb, i64, [sar, ['val->i64', gb_v], 3]],
                        [gs, i64, [sar, ['val->i64', gs_v], 3]],
                        [sl, i64, [sar, ['val->i64', sl_v], 3]],
                        [ns, i64, [load, i64, ['i64->ptr', ['val->i64', s]], 3]],
                        [nf, i64, [load, i64, ['i64->ptr', wf], 3]],
                        [ng, i64, [load, i64, ['i64->ptr', wg], 3]],
                        [nk, i64, [load, i64, ['i64->ptr', wk], 3]],
                        [sp, ptr, ['i64->ptr', ['+', ['val->i64', s], 11]]],
                        [
                            bend,
                            i64,
                            [
                                '+',
                                ['+', b, 4],
                                [shl, ['+', ['f64->i64', [loadx, f64, sp, b, 8, 0]], ['f64->i64', [loadx, f64, sp, b, 8, 16]]], 1]
                            ]
                        ]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', b, 1],
                            ['<', rs, 1],
                            ['>', rs, [load, i64, ['i64->ptr', wq], 3]],
                            ['>', rs, nf],
                            ['<', gb, 0],
                            ['>', gb, ng],
                            ['<', gs, 1],
                            ['>', gs, ng],
                            ['<=', sl, bend],
                            ['>', sl, ns]
                        ],
                        [progn, ['call-void', "rt_prim_oob"], [ret, -1]]
                    ],
                    [
                        'let*',
                        [
                            [nrow, i64, [udiv, nf, rs]],
                            [xs, i64, [shl, ['-', ns, sl], 1]],
                            [x1, i64, [select, ['<', xs, nrow], xs, nrow]]
                        ],
                        [ret, [select, ['and', ['>', nk, 0], ['<', nk, x1]], nk, x1]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_beam_search_run",
            [
                [ws, i64],
                [b, i64],
                [wq, i64],
                [wf, i64],
                [rs, i64],
                [wg, i64],
                [gb, i64],
                [gs, i64],
                [wk, i64],
                [sl, i64],
                [xmax, i64]
            ],
            '->',
            [i64],
            [
                'let*',
                [
                    [sa, i64, ['+', ws, 11]],
                    [ga, i64, ['+', wg, 11]],
                    [ng, i64, [load, i64, ['i64->ptr', wg], 3]],
                    [umax, i64, ['if', ['>', ng, gb], [udiv, ['-', ['-', ng, gb], 1], gs], -1]],
                    [k, i64, ['f64->i64', [loadx, f64, ['i64->ptr', sa], b, 8, 0]]],
                    [sb, i64, ['tc-load', sandbox]],
                    [go, i64, 1]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', [load, i64, ['i64->ptr', wk], 3], 0],
                        ['==', ['f64->i64', [loadx, f64, ['i64->ptr', sa], b, 8, 8]], 0],
                        ['>=', k, 1],
                        ['>=', ['f64->i64', [loadx, f64, ['i64->ptr', sa], b, 8, 16]], k],
                        ['<', k, 2147483648]
                    ],
                    [tailcall, "rt_w1d_beam_pool_run", ws, b, wq, wf, rs, wg, gb, gs, umax, sl, xmax]
                ],
                [
                    while,
                    ['!=', go, 0],
                    [
                        'let*',
                        [[uf, f64, [loadx, f64, ['i64->ptr', sa], ['-', b, 1], 8, 0]], [u, i64, ['f64->i64', uf]]],
                        [
                            'if',
                            ['f<', uf, [f, 0.0]],
                            ['set!', go, 0],
                            [
                                progn,
                                [
                                    'if',
                                    ['or', ['!=', ['f64->bits', ['i64->f64', u]], ['f64->bits', uf]], ['>', u, umax]],
                                    [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                                ],
                                [
                                    'let*',
                                    [
                                        [base, i64, ['+', gb, ['*', u, gs]]],
                                        [cnt, i64, [sext, i64, [loadx, i32, ['i64->ptr', ga], base, 4, 0]]],
                                        [i, i64, 0]
                                    ],
                                    [
                                        'if',
                                        ['or', ['<', cnt, 0], ['>', cnt, 512], ['>', ['+', ['+', base, 1], cnt], ng]],
                                        [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                                    ],
                                    [
                                        while,
                                        ['<', i, cnt],
                                        [
                                            'let',
                                            [[x, i64, [sext, i64, [loadx, i32, ['i64->ptr', ga], ['+', ['+', base, 1], i], 4, 0]]]],
                                            ['if', ['or', ['<', x, 0], ['>=', x, xmax]], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]]
                                        ],
                                        ['set!', i, ['+', i, 1]]
                                    ],
                                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, ['*', cnt, ['+', rs, 1]]]]],
                                    ['call-void', "rt_w1d_beam_step_run", ws, b, wq, wf, rs, wg, ['+', base, 1], cnt, wk, sl]
                                ]
                            ]
                        ]
                    ]
                ],
                [ret, 1]
            ]
        ]
    ].

%% The pool walk of f32-beam-search and its builtin forms.
% local
xa_air_rt_w1d_beam_search_b() ->
    [
        [
            routine,
            "rt_w1d_pool_stamp",
            [[vp, i64], [cnt, i64], [st, i64], [g32, i64], [idp, i64], [xmax, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [v, ptr, ['i64->ptr', vp]],
                    [sp, ptr, ['i64->ptr', st]],
                    [ip, ptr, ['i64->ptr', idp]],
                    [w, i64, 0],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let',
                        [[x, i64, [sext, i64, [loadx, i32, v, i, 4, 0]]]],
                        ['if', ['or', ['<', x, 0], ['>=', x, xmax]], [ret, -1]],
                        [
                            'let',
                            [[nw, i64, [select, ['!=', [sext, i64, [loadx, i32, sp, x, 4, 0]], g32], 1, 0]]],
                            [storex, i32, sp, x, 4, 0, [trunc, i32, g32]],
                            [storex, i32, ip, w, 4, 0, [trunc, i32, x]],
                            ['set!', w, ['+', w, nw]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, w]
            ]
        ],
        [
            routine,
            "rt_w1d_pool_merge",
            [[h, i64], [k, i64], [rn, i64], [cur, i64], [bp, i64], [idp, i64], [w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[hp, ptr, ['i64->ptr', h]], [n, i64, rn], [c, i64, cur], [i, i64, 0]],
                [
                    while,
                    ['<', i, w],
                    [
                        'let',
                        [[key, f64, [loadx, f64, ['i64->ptr', bp], i, 8, 0]]],
                        [
                            'if',
                            ['or', ['<', n, k], ['f<', key, [loadx, f64, hp, ['-', n, 1], 16, 0]]],
                            [
                                'let*',
                                [
                                    [j, i64, [select, ['<', n, k], n, ['-', n, 1]]],
                                    [q, ptr, ['i64->ptr', ['+', h, [shl, j, 4]]]],
                                    [go, i64, 1]
                                ],
                                [
                                    while,
                                    ['and', ['!=', go, 0], ['>', j, 0]],
                                    [
                                        'let',
                                        [[pk, f64, [load, f64, q, -16]]],
                                        [
                                            'if',
                                            ['f>', pk, key],
                                            [
                                                progn,
                                                [store, f64, q, 0, pk],
                                                [store, i64, q, 8, [load, i64, q, -8]],
                                                ['set!', q, ['ptr+', q, -16]],
                                                ['set!', j, ['-', j, 1]]
                                            ],
                                            ['set!', go, 0]
                                        ]
                                    ]
                                ],
                                [store, f64, q, 0, key],
                                [store, f64, q, 8, ['i64->f64', [sext, i64, [loadx, i32, ['i64->ptr', idp], i, 4, 0]]]],
                                ['if', ['<', n, k], ['set!', n, ['+', n, 1]]],
                                ['if', ['<', j, c], ['set!', c, j]]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, ['or', [shl, n, 32], c]]
            ]
        ],
        [
            routine,
            "rt_w1d_beam_pool_run",
            [
                [ws, i64],
                [b, i64],
                [wq, i64],
                [wf, i64],
                [rs, i64],
                [wg, i64],
                [gb, i64],
                [gs, i64],
                [umax, i64],
                [sl, i64],
                [xmax, i64]
            ],
            '->',
            [i64],
            [
                'let*',
                [
                    [buf, i64, ['ptr->i64', [alloca, 4096]]],
                    [ids, i64, ['ptr->i64', [alloca, 2048]]],
                    [sa, i64, ['+', ws, 11]],
                    [ga, i64, ['+', wg, 11]],
                    [st, i64, ['+', sa, [shl, sl, 3]]],
                    [
                        g32,
                        i64,
                        [sext, i64, [trunc, i32, ['f64->i64', [loadx, f64, ['i64->ptr', sa], ['-', sl, 1], 8, 0]]]]
                    ],
                    [k, i64, ['f64->i64', [loadx, f64, ['i64->ptr', sa], b, 8, 0]]],
                    [ra, i64, ['+', sa, [shl, ['+', b, 4], 3]]],
                    [ng, i64, [load, i64, ['i64->ptr', wg], 3]],
                    [sb, i64, ['tc-load', sandbox]],
                    [rn, i64, 0],
                    [cur, i64, 0],
                    [j, i64, 0],
                    [uf, f64, [loadx, f64, ['i64->ptr', sa], ['-', b, 1], 8, 0]],
                    [go, i64, 1]
                ],
                ['call-void', "rt_w1d_beam_sort_run", ws, b, k],
                ['set!', rn, ['f64->i64', [loadx, f64, ['i64->ptr', sa], b, 8, 24]]],
                ['if', ['or', ['<', rn, 0], ['>', rn, k]], ['set!', rn, k]],
                [
                    while,
                    ['<', j, rn],
                    [
                        storex,
                        f64,
                        ['i64->ptr', ra],
                        j,
                        16,
                        8,
                        [fsub, [f, -1.0], [loadx, f64, ['i64->ptr', ra], j, 16, 8]]
                    ],
                    ['set!', j, ['+', j, 1]]
                ],
                ['set!', cur, rn],
                ['if', ['f<', uf, [f, 0.0]], ['set!', go, 0]],
                [
                    while,
                    ['!=', go, 0],
                    [
                        'let',
                        [[u, i64, ['f64->i64', uf]]],
                        [
                            'if',
                            ['or', ['!=', ['f64->bits', ['i64->f64', u]], ['f64->bits', uf]], ['>', u, umax]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                        ],
                        [
                            'let*',
                            [
                                [base, i64, ['+', gb, ['*', u, gs]]],
                                [cnt, i64, [sext, i64, [loadx, i32, ['i64->ptr', ga], base, 4, 0]]],
                                [w, i64, 0]
                            ],
                            [
                                'if',
                                ['or', ['<', cnt, 0], ['>', cnt, 512], ['>', ['+', ['+', base, 1], cnt], ng]],
                                [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                            ],
                            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, ['*', cnt, ['+', rs, 1]]]]],
                            [
                                'set!',
                                w,
                                [call, "rt_w1d_pool_stamp", ['+', ga, [shl, ['+', base, 1], 2]], cnt, st, g32, ids, xmax]
                            ],
                            ['if', ['<', w, 0], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
                            [
                                'if',
                                ['>', w, 0],
                                [
                                    'let',
                                    [[r, i64, 0]],
                                    ['call-void', "rt_w1d_f32_dots", ['+', wq, 11], ['+', wf, 11], rs, rs, ids, 0, w, buf],
                                    ['set!', r, [call, "rt_w1d_pool_merge", ra, k, rn, cur, buf, ids, w]],
                                    ['set!', rn, [shr, r, 32]],
                                    ['set!', cur, ['and', r, 4294967295]]
                                ]
                            ],
                            [
                                while,
                                ['and', ['<', cur, rn], ['f<', [loadx, f64, ['i64->ptr', ra], cur, 16, 8], [f, 0.0]]],
                                ['set!', cur, ['+', cur, 1]]
                            ],
                            [
                                'if',
                                ['>=', cur, rn],
                                ['set!', go, 0],
                                [
                                    progn,
                                    ['set!', uf, [loadx, f64, ['i64->ptr', ra], cur, 16, 8]],
                                    [storex, f64, ['i64->ptr', ra], cur, 16, 8, [fsub, [f, -1.0], uf]],
                                    ['set!', cur, ['+', cur, 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                ['set!', j, 0],
                [
                    while,
                    ['<', j, rn],
                    [
                        storex,
                        f64,
                        ['i64->ptr', ra],
                        j,
                        16,
                        8,
                        [fsub, [f, -1.0], [loadx, f64, ['i64->ptr', ra], j, 16, 8]]
                    ],
                    ['set!', j, ['+', j, 1]]
                ],
                ['call-void', "rt_w1d_pairs_reverse", ra, rn],
                [storex, f64, ['i64->ptr', sa], b, 8, 8, [f, 0.0]],
                [storex, f64, ['i64->ptr', sa], b, 8, 24, ['i64->f64', rn]],
                [storex, f64, ['i64->ptr', sa], ['-', b, 1], 8, 0, [f, -1.0]],
                [ret, 1]
            ]
        ],
        '__beam_b__',
        '__beam_fbip__'
    ].

%% Builds the copying and in-place FBIP entry routines for `f32-beam-search`.
% local
xa_air_rt_w1d_beam_entries() ->
    Params = [
        [s, val],
        [b_v, val],
        [q, val],
        [fl, val],
        [rs_v, val],
        [g, val],
        [gb_v, val],
        [gs_v, val],
        [skip, val],
        [sl_v, val]
    ],
    RunCall = [
        call,
        "rt_w1d_beam_search_run",
        ['val->i64', '__target__'],
        [sar, ['val->i64', b_v], 3],
        ['val->i64', q],
        ['val->i64', fl],
        [sar, ['val->i64', rs_v], 3],
        ['val->i64', g],
        [sar, ['val->i64', gb_v], 3],
        [sar, ['val->i64', gs_v], 3],
        ['val->i64', skip],
        [sar, ['val->i64', sl_v], 3],
        lim
    ],
    al_cons(xa_air_rt_pal_ffi_sub(
    [
        routine,
        "rt_b_f32_beam_search",
        '__params__',
        '->',
        [val],
        [
            'let',
            [[lim, i64, [call, "rt_w1d_beam_search_chk", s, b_v, q, fl, rs_v, g, gb_v, gs_v, skip, sl_v]]],
            ['if', ['<', lim, 0], [ret, [nil]]],
            [
                'let',
                [[c, val, [call, "rt_w1d_f64v_copy", s]]],
                ['if', ['==', '__run__', 0], [ret, [nil]]],
                [ret, c]
            ]
        ]
    ],
    [
        al_cons('__params__', Params),
        al_cons('__run__', xa_air_rt_pal_ffi_sub(RunCall, [['__target__' | c]]))
    ]
), xa_air_rt_pal_ffi_sub(
    [
        routine,
        "rt_fbip_f32_beam_search",
        '__params__',
        '->',
        [val],
        [
            'if',
            ['==', [call, "rt_w1d_f64v_inplace", s], 0],
            [tailcall, "rt_b_f32_beam_search", s, b_v, q, fl, rs_v, g, gb_v, gs_v, skip, sl_v]
        ],
        [
            'let',
            [[lim, i64, [call, "rt_w1d_beam_search_chk", s, b_v, q, fl, rs_v, g, gb_v, gs_v, skip, sl_v]]],
            ['if', ['<', lim, 0], [ret, [nil]]],
            ['if', ['==', '__run__', 0], [ret, [nil]]],
            [ret, s]
        ]
    ],
    [
        al_cons('__params__', Params),
        al_cons('__run__', xa_air_rt_pal_ffi_sub(RunCall, [['__target__' | s]]))
    ]
)).

%% Returns the f32-beam-search routines (argument checks, heap and pool walks, builtin forms).
xa_air_rt_w1d_beam_search_routines() ->
    Ents = xa_air_rt_w1d_beam_entries(),
    xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_beam_search_a(),
            xa_air_rt_pal_ffi_sub(
                xa_air_rt_w1d_beam_search_b(),
                [al_cons('__beam_b__', al_car(Ents)), al_cons('__beam_fbip__', al_cdr(Ents))]
            )
        ]
    ).

%% Argument checks and kernels of the code row scans.
% local
xa_air_rt_w1d_code_scan_a() ->
    [
        [
            routine,
            "rt_w1d_code_rows_chk",
            [[c, val], [w_v, val], [st_v, val], [cnt_v, val], [out, val]],
            '->',
            [i64],
            [
                'let',
                [[wc, i64, ['val->i64', c]], [wo, i64, ['val->i64', out]]],
                [
                    'if',
                    ['or', ['!=', ['and', wc, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wc], -5], 248], 248]],
                    [progn, ['call-void', "rt_err_not_u8v", wc], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wo, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wo], -5], 248], 56]],
                    [progn, ['call-void', "rt_err_not_f64v", wo], [ret, 0]]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', ['val->i64', w_v], ['or', ['val->i64', st_v], ['val->i64', cnt_v]]], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, 0]]
                ],
                [
                    'let',
                    [
                        [w, i64, [sar, ['val->i64', w_v], 3]],
                        [st, i64, [sar, ['val->i64', st_v], 3]],
                        [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                        [nc, i64, [load, i64, ['i64->ptr', wc], 3]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', w, 0],
                            ['<', st, 0],
                            ['<', cnt, 0],
                            ['>', cnt, [load, i64, ['i64->ptr', wo], 3]],
                            ['and', ['>', w, 0], ['or', ['>', st, nc], ['>', ['+', st, cnt], [udiv, nc, w]]]]
                        ],
                        [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['+', 1, ['+', cnt, [shr, ['*', cnt, w], 3]]]]
                    ],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_ham_chk",
            [[q, val], [c, val], [nb_v, val], [st_v, val], [cnt_v, val], [out, val]],
            '->',
            [i64],
            [
                'let',
                [[wq, i64, ['val->i64', q]]],
                [
                    'if',
                    ['or', ['!=', ['and', wq, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wq], -5], 248], 248]],
                    [progn, ['call-void', "rt_err_not_u8v", wq], [ret, 0]]
                ],
                ['if', ['==', [call, "rt_w1d_code_rows_chk", c, nb_v, st_v, cnt_v, out], 0], [ret, 0]],
                [
                    'if',
                    ['>', [sar, ['val->i64', nb_v], 3], [load, i64, ['i64->ptr', wq], 3]],
                    [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_w1d_adc_chk",
            [[c, val], [m_v, val], [lut, val], [st_v, val], [cnt_v, val], [out, val]],
            '->',
            [i64],
            [
                'let',
                [[wl, i64, ['val->i64', lut]]],
                [
                    'if',
                    ['or', ['!=', ['and', wl, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wl], -5], 248], 56]],
                    [progn, ['call-void', "rt_err_not_f64v", wl], [ret, 0]]
                ],
                ['if', ['==', [call, "rt_w1d_code_rows_chk", c, m_v, st_v, cnt_v, out], 0], [ret, 0]],
                [
                    'if',
                    ['>', [sar, ['val->i64', m_v], 3], [shr, [load, i64, ['i64->ptr', wl], 3], 8]],
                    [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_w1d_ham_run",
            [[qp, i64], [cp, i64], [nb, i64], [st, i64], [cnt, i64], [op, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [o, ptr, ['i64->ptr', op]],
                    [lim, i64, ['and', nb, -8]],
                    [rp, i64, ['+', cp, ['*', st, nb]]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let',
                        [[j, i64, 0], [d, i64, 0]],
                        [
                            while,
                            ['<', j, lim],
                            [
                                'set!',
                                d,
                                [
                                    '+',
                                    d,
                                    [
                                        popcnt,
                                        ['xor', [load, i64, ['i64->ptr', ['+', qp, j]], 0], [load, i64, ['i64->ptr', ['+', rp, j]], 0]]
                                    ]
                                ]
                            ],
                            ['set!', j, ['+', j, 8]]
                        ],
                        [
                            while,
                            ['<', j, nb],
                            [
                                'set!',
                                d,
                                [
                                    '+',
                                    d,
                                    [
                                        popcnt,
                                        [
                                            'xor',
                                            [zext, i64, [load, i8, ['i64->ptr', ['+', qp, j]], 0]],
                                            [zext, i64, [load, i8, ['i64->ptr', ['+', rp, j]], 0]]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ],
                        [storex, f64, o, i, 8, 0, ['i64->f64', d]]
                    ],
                    ['set!', rp, ['+', rp, nb]],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_w1d_adc_run",
            [[cp, i64], [m, i64], [lp, i64], [st, i64], [cnt, i64], [op, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [o, ptr, ['i64->ptr', op]],
                    [l, ptr, ['i64->ptr', lp]],
                    [rp, i64, ['+', cp, ['*', st, m]]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let',
                        [
                            [r, ptr, ['i64->ptr', rp]],
                            [j, i64, 0],
                            [s0, f64, [f, 0.0]],
                            [s1, f64, [f, 0.0]],
                            [s2, f64, [f, 0.0]],
                            [s3, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<=', ['+', j, 4], m],
                            [
                                'set!',
                                s0,
                                [fadd, s0, [loadx, f64, l, ['+', [shl, j, 8], [zext, i64, [loadx, i8, r, j, 1, 0]]], 8, 0]]
                            ],
                            [
                                'set!',
                                s1,
                                [
                                    fadd,
                                    s1,
                                    [loadx, f64, l, ['+', [shl, ['+', j, 1], 8], [zext, i64, [loadx, i8, r, ['+', j, 1], 1, 0]]], 8, 0]
                                ]
                            ],
                            [
                                'set!',
                                s2,
                                [
                                    fadd,
                                    s2,
                                    [loadx, f64, l, ['+', [shl, ['+', j, 2], 8], [zext, i64, [loadx, i8, r, ['+', j, 2], 1, 0]]], 8, 0]
                                ]
                            ],
                            [
                                'set!',
                                s3,
                                [
                                    fadd,
                                    s3,
                                    [loadx, f64, l, ['+', [shl, ['+', j, 3], 8], [zext, i64, [loadx, i8, r, ['+', j, 3], 1, 0]]], 8, 0]
                                ]
                            ],
                            ['set!', j, ['+', j, 4]]
                        ],
                        [
                            'if',
                            ['<', j, m],
                            [
                                'set!',
                                s0,
                                [fadd, s0, [loadx, f64, l, ['+', [shl, j, 8], [zext, i64, [loadx, i8, r, j, 1, 0]]], 8, 0]]
                            ]
                        ],
                        [
                            'if',
                            ['<', ['+', j, 1], m],
                            [
                                'set!',
                                s1,
                                [
                                    fadd,
                                    s1,
                                    [loadx, f64, l, ['+', [shl, ['+', j, 1], 8], [zext, i64, [loadx, i8, r, ['+', j, 1], 1, 0]]], 8, 0]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['<', ['+', j, 2], m],
                            [
                                'set!',
                                s2,
                                [
                                    fadd,
                                    s2,
                                    [loadx, f64, l, ['+', [shl, ['+', j, 2], 8], [zext, i64, [loadx, i8, r, ['+', j, 2], 1, 0]]], 8, 0]
                                ]
                            ]
                        ],
                        [storex, f64, o, i, 8, 0, [fadd, [fadd, s0, s1], [fadd, s2, s3]]]
                    ],
                    ['set!', rp, ['+', rp, m]],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret]
            ]
        ]
    ].

%% Public code row scan builtins: copying (rt_b_*) and in-place FBIP (rt_fbip_*, unique out) forms.
% local
xa_air_rt_w1d_code_scan_b() ->
    xa_air_rt_w1d_concat(
        xa_air_rt_sub_rows(
            [
                [
                    routine,
                    '__bnm__',
                    [['__a1__', val], ['__a2__', val], ['__a3__', val], [st_v, val], [cnt_v, val], [out, val]],
                    '->',
                    [val],
                    ['if', ['==', [call, '__chk__', '__a1__', '__a2__', '__a3__', st_v, cnt_v, out], 0], [ret, [nil]]],
                    [
                        'let',
                        [[o, val, [call, "rt_w1d_f64v_copy", out]]],
                        [
                            'call-void',
                            '__run__',
                            '__r1__',
                            '__r2__',
                            '__r3__',
                            [sar, ['val->i64', st_v], 3],
                            [sar, ['val->i64', cnt_v], 3],
                            ['+', ['val->i64', o], 11]
                        ],
                        [ret, o]
                    ]
                ],
                [
                    routine,
                    '__fnm__',
                    [['__a1__', val], ['__a2__', val], ['__a3__', val], [st_v, val], [cnt_v, val], [out, val]],
                    '->',
                    [val],
                    ['if', '__guard__', [tailcall, '__bnm__', '__a1__', '__a2__', '__a3__', st_v, cnt_v, out]],
                    ['if', ['==', [call, '__chk__', '__a1__', '__a2__', '__a3__', st_v, cnt_v, out], 0], [ret, [nil]]],
                    [
                        'call-void',
                        '__run__',
                        '__r1__',
                        '__r2__',
                        '__r3__',
                        [sar, ['val->i64', st_v], 3],
                        [sar, ['val->i64', cnt_v], 3],
                        ['+', ['val->i64', out], 11]
                    ],
                    [ret, out]
                ]
            ],
            [
                '__bnm__',
                '__fnm__',
                '__a1__',
                '__a2__',
                '__a3__',
                '__chk__',
                '__run__',
                '__r1__',
                '__r2__',
                '__r3__',
                '__guard__'
            ],
            [
                [
                    routine,
                    "rt_b_u8_vec_hamming_rows",
                    "rt_fbip_u8_vec_hamming_rows",
                    q,
                    c,
                    nb_v,
                    "rt_w1d_ham_chk",
                    "rt_w1d_ham_run",
                    ['+', ['val->i64', q], 11],
                    ['+', ['val->i64', c], 11],
                    [sar, ['val->i64', nb_v], 3],
                    ['==', [call, "rt_w1d_f64v_inplace", out], 0]
                ],
                [
                    routine,
                    "rt_b_u8_vec_adc_rows",
                    "rt_fbip_u8_vec_adc_rows",
                    c,
                    m_v,
                    lut,
                    "rt_w1d_adc_chk",
                    "rt_w1d_adc_run",
                    ['+', ['val->i64', c], 11],
                    [sar, ['val->i64', m_v], 3],
                    ['+', ['val->i64', lut], 11],
                    ['or', ['==', ['val->i64', out], ['val->i64', lut]], ['==', [call, "rt_w1d_f64v_inplace", out], 0]]
                ]
            ],
            nil
        )
    ).

%% Returns the compact-code row scan routines (u8-vec-hamming-rows, u8-vec-adc-rows).
xa_air_rt_w1d_code_scan_routines() ->
    xa_air_rt_w1d_concat([xa_air_rt_w1d_code_scan_a(), xa_air_rt_w1d_code_scan_b()]).

%% Rectangle geometry, overlap-safe move and row-copy kernels shared by the 2D byte copies.
% local
xa_air_rt_w1d_u8_2d_a() ->
    [
        [
            routine,
            "rt_w1d_span2d_ok",
            [[len, i64], [off, i64], [st, i64], [w, i64], [rows, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [['rem', i64, ['-', len, off]]],
                ['if', ['u>', w, 'rem'], [ret, 0]],
                ['if', ['or', ['==', rows, 1], ['==', st, 0]], [ret, 1]],
                [ret, ['if', ['u<=', ['-', rows, 1], [udiv, ['-', 'rem', w], st]], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_w1d_mul_sat62",
            [[a, i64], [b, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['==', a, 0], ['==', b, 0]], [ret, 0]],
            ['if', ['u>', a, [udiv, 4611686018427387904, b]], [ret, 4611686018427387904]],
            [ret, ['*', a, b]]
        ],
        [
            routine,
            "rt_w1d_u8_move",
            [[d, i64], [s, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['or', ['==', d, s], ['==', n, 0]], [ret]],
            [
                'if',
                ['or', ['u<=', ['+', s, n], d], ['u<=', ['+', d, n], s]],
                [progn, [memcpy, ['i64->ptr', d], ['i64->ptr', s], n], [ret]]
            ],
            [
                'if',
                ['u<', d, s],
                [
                    'let',
                    [[gap, i64, ['-', s, d]], [i, i64, 0]],
                    [
                        'if',
                        ['u>=', gap, 64],
                        [
                            while,
                            ['u<', i, n],
                            [
                                'let',
                                [[k, i64, ['if', ['u<', gap, ['-', n, i]], gap, ['-', n, i]]]],
                                [memcpy, ['i64->ptr', ['+', d, i]], ['i64->ptr', ['+', s, i]], k],
                                ['set!', i, ['+', i, k]]
                            ]
                        ],
                        [
                            progn,
                            [
                                while,
                                ['u<=', ['+', i, 8], n],
                                [store, i64, ['i64->ptr', ['+', d, i]], 0, [load, i64, ['i64->ptr', ['+', s, i]], 0]],
                                ['set!', i, ['+', i, 8]]
                            ],
                            [
                                while,
                                ['u<', i, n],
                                [store, i8, ['i64->ptr', ['+', d, i]], 0, [load, i8, ['i64->ptr', ['+', s, i]], 0]],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[gap, i64, ['-', d, s]], [j, i64, n]],
                    [
                        'if',
                        ['u>=', gap, 64],
                        [
                            while,
                            ['u>', j, 0],
                            [
                                'let',
                                [[k, i64, ['if', ['u<', gap, j], gap, j]]],
                                ['set!', j, ['-', j, k]],
                                [memcpy, ['i64->ptr', ['+', d, j]], ['i64->ptr', ['+', s, j]], k]
                            ]
                        ],
                        [
                            progn,
                            [
                                while,
                                ['u>=', j, 8],
                                ['set!', j, ['-', j, 8]],
                                [store, i64, ['i64->ptr', ['+', d, j]], 0, [load, i64, ['i64->ptr', ['+', s, j]], 0]]
                            ],
                            [
                                while,
                                ['u>', j, 0],
                                ['set!', j, ['-', j, 1]],
                                [store, i8, ['i64->ptr', ['+', d, j]], 0, [load, i8, ['i64->ptr', ['+', s, j]], 0]]
                            ]
                        ]
                    ]
                ]
            ],
            [ret]
        ],
        [
            routine,
            "rt_w1d_blit2d_rows",
            [[dp, i64], [dst, i64], [sp, i64], [sst, i64], [w, i64], [rows, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['==', dst, 0],
                [
                    'let',
                    [[s1, i64, ['+', sp, ['*', ['-', rows, 1], sst]]]],
                    [
                        'if',
                        ['and', ['u>=', w, 32], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                        [tailcall, "rt_w1f_u8_copy_avx", dp, s1, w]
                    ],
                    [memcpy, ['i64->ptr', dp], ['i64->ptr', s1], w],
                    [ret]
                ]
            ],
            [
                'let',
                [[k, i64, ['if', ['u<', dst, w], dst, w]]],
                [
                    'if',
                    ['and', ['u>=', k, 32], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                    [tailcall, "rt_w1f_blit2d_rows_avx", dp, dst, sp, sst, w, rows]
                ],
                [
                    'let',
                    [[r, i64, rows], [d, i64, dp], [s, i64, sp]],
                    [
                        while,
                        ['>', r, 1],
                        [memcpy, ['i64->ptr', d], ['i64->ptr', s], k],
                        ['set!', d, ['+', d, dst]],
                        ['set!', s, ['+', s, sst]],
                        ['set!', r, ['-', r, 1]]
                    ],
                    [memcpy, ['i64->ptr', d], ['i64->ptr', s], w]
                ]
            ],
            [ret]
        ],
        [
            routine,
            "rt_w1d_blit2d_self",
            [[d, val], [doff, i64], [soff, i64], [st, i64], [w, i64], [rows, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['u<=', st, w],
                [
                    'call-void',
                    "rt_w1d_u8_move",
                    ['+', ['val->i64', d], ['+', 11, doff]],
                    ['+', ['val->i64', d], ['+', 11, soff]],
                    ['+', ['*', ['-', rows, 1], st], w]
                ],
                [
                    'if',
                    ['u<', doff, soff],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['<', i, rows],
                            [
                                'call-void',
                                "rt_w1d_u8_move",
                                ['+', ['val->i64', d], ['+', 11, ['+', doff, ['*', i, st]]]],
                                ['+', ['val->i64', d], ['+', 11, ['+', soff, ['*', i, st]]]],
                                w
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [
                        'let',
                        [[i, i64, rows]],
                        [
                            while,
                            ['>', i, 0],
                            ['set!', i, ['-', i, 1]],
                            [
                                'call-void',
                                "rt_w1d_u8_move",
                                ['+', ['val->i64', d], ['+', 11, ['+', doff, ['*', i, st]]]],
                                ['+', ['val->i64', d], ['+', 11, ['+', soff, ['*', i, st]]]],
                                w
                            ]
                        ]
                    ]
                ]
            ],
            [ret, d]
        ]
    ].

%% Checked entries of the 2D byte copies: copying (rt_b_*) and in-place FBIP (rt_fbip_*, affine destination) forms.
% local
xa_air_rt_w1d_u8_2d_b() ->
    CpTmpl = [
        'let',
        [[total, i64, ['and', ['+', '__len__', 23], -8]]],
        [
            'if',
            ['==', sb, 2],
            [
                'call-void',
                "rt_w1d_sb_charge",
                ['+', 1, [shr, ['+', total, [call, "rt_w1d_mul_sat62", r, '__wid__']], 6]]
            ]
        ],
        ['set!', obj, [call, "rt_alloc", total]],
        [
            'let',
            [[src, i64, ['-', ['val->i64', '__vec__'], 5]]],
            [memcpy, ['i64->ptr', ['+', obj, 8]], ['i64->ptr', ['+', src, 8]], ['-', total, 8]],
            [store, i64, ['i64->ptr', obj], 0, ['or', [shl, total, 8], 248]]
        ]
    ],
    CopyWrap = xa_air_rt_sub_rows(
        [
            routine,
            '__nm__',
            [[v, val], [off, val], [st, val], [rows, val], [s, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_u8_copy_str_2d", v, off, st, rows, s, '__af__']
        ],
        ['__nm__', '__af__'],
        [[routine, "rt_b_u8_vec_copy_str_2d", 0], [routine, "rt_fbip_u8_vec_copy_str_2d", 1]],
        nil
    ),
    BlitWrap = xa_air_rt_sub_rows(
        [
            routine,
            '__nm__',
            [[d, val], [doff, val], [dst, val], [s, val], [soff, val], [sst, val], [w, val], [rows, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_u8_blit_2d", '__af__', d, doff, dst, s, soff, sst, w, rows]
        ],
        ['__nm__', '__af__'],
        [[routine, "rt_b_u8_vec_blit_2d", 0], [routine, "rt_fbip_u8_vec_blit_2d", 1]],
        nil
    ),
    Core = xa_air_rt_pal_ffi_sub(
        [
            [
                routine,
                "rt_w1d_u8_copy_str_2d",
                [[v, val], [off, val], [st_v, val], [rows_v, val], [s, val], [affine, i64]],
                '->',
                [val],
                [
                    'let',
                    [[vw, i64, ['val->i64', v]]],
                    ['if', ['!=', ['and', vw, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", vw]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', vw], -5], 248], 248],
                        [tailcall, "rt_w1d_err_not_u8v_val", vw]
                    ],
                    ['if', ['!=', ['and', ['val->i64', s], 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                    [
                        'if',
                        ['!=', ['and', ['or', ['val->i64', off], ['or', ['val->i64', st_v], ['val->i64', rows_v]]], 7], 0],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        'let',
                        [
                            [i, i64, [sar, ['val->i64', off], 3]],
                            [st, i64, [sar, ['val->i64', st_v], 3]],
                            [r, i64, [sar, ['val->i64', rows_v], 3]],
                            [len, i64, [load, i64, ['i64->ptr', vw], 3]],
                            [n, i64, [load, i64, ['i64->ptr', ['val->i64', s]], 6]],
                            [sb, i64, ['tc-load', sandbox]],
                            [obj, i64, 0]
                        ],
                        ['if', ['or', ['<', st, 0], ['<', r, 0], ['u>', i, len]], [tailcall, "rt_prim_oob_val"]],
                        ['if', ['or', ['==', r, 0], ['==', n, 0]], [ret, v]],
                        ['if', ['==', [call, "rt_w1d_span2d_ok", len, i, st, n, r], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'if',
                            [
                                'and',
                                ['!=', affine, 0],
                                ['!=', sb, 2],
                                ['==', [call, "rt_w1d_vec_writable", ['-', ['val->i64', v], 5]], 1]
                            ],
                            ['set!', obj, ['-', ['val->i64', v], 5]],
                            '__cp_str__'
                        ],
                        [
                            'let',
                            [[res, val, ['i64->val', ['or', obj, 5]]]],
                            [
                                'call-void',
                                "rt_w1d_blit2d_rows",
                                ['+', ['val->i64', res], ['+', 11, i]],
                                st,
                                ['+', ['val->i64', s], 14],
                                0,
                                n,
                                r
                            ],
                            [ret, res]
                        ]
                    ]
                ]
            ],
            [
                routine,
                "rt_w1d_u8_blit_2d",
                [
                    [affine, i64],
                    [d, val],
                    [doff_v, val],
                    [dst_v, val],
                    [s, val],
                    [soff_v, val],
                    [sst_v, val],
                    [w_v, val],
                    [rows_v, val]
                ],
                '->',
                [val],
                [
                    'let',
                    [[dw, i64, ['val->i64', d]], [sw, i64, ['val->i64', s]]],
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
                        [
                            '!=',
                            [
                                'and',
                                [
                                    'or',
                                    ['or', ['val->i64', doff_v], ['val->i64', dst_v]],
                                    [
                                        'or',
                                        ['or', ['val->i64', soff_v], ['val->i64', sst_v]],
                                        ['or', ['val->i64', w_v], ['val->i64', rows_v]]
                                    ]
                                ],
                                7
                            ],
                            0
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        'let',
                        [
                            [doff, i64, [sar, ['val->i64', doff_v], 3]],
                            [dst, i64, [sar, ['val->i64', dst_v], 3]],
                            [soff, i64, [sar, ['val->i64', soff_v], 3]],
                            [sst, i64, [sar, ['val->i64', sst_v], 3]],
                            [w, i64, [sar, ['val->i64', w_v], 3]],
                            [r, i64, [sar, ['val->i64', rows_v], 3]],
                            [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                            [slen, i64, [load, i64, ['i64->ptr', sw], 3]],
                            [sb, i64, ['tc-load', sandbox]],
                            [same, i64, ['if', ['==', dw, sw], 1, 0]],
                            [reuse, i64, 0],
                            [obj, i64, 0]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['<', dst, 0],
                                ['<', sst, 0],
                                ['<', w, 0],
                                ['<', r, 0],
                                ['u>', doff, dlen],
                                ['u>', soff, slen]
                            ],
                            [tailcall, "rt_prim_oob_val"]
                        ],
                        ['if', ['or', ['==', r, 0], ['==', w, 0]], [ret, d]],
                        [
                            'if',
                            [
                                'or',
                                ['==', [call, "rt_w1d_span2d_ok", dlen, doff, dst, w, r], 0],
                                ['==', [call, "rt_w1d_span2d_ok", slen, soff, sst, w, r], 0]
                            ],
                            [tailcall, "rt_prim_oob_val"]
                        ],
                        ['if', ['and', ['==', same, 1], ['==', doff, soff], ['==', dst, sst]], [ret, d]],
                        [
                            'if',
                            [
                                'and',
                                ['!=', affine, 0],
                                ['!=', sb, 2],
                                ['==', [call, "rt_w1d_vec_writable", ['-', ['val->i64', d], 5]], 1]
                            ],
                            ['set!', reuse, 1]
                        ],
                        [
                            'if',
                            ['and', ['==', reuse, 1], ['==', same, 1]],
                            [
                                'if',
                                ['==', dst, sst],
                                [tailcall, "rt_w1d_blit2d_self", d, doff, soff, dst, w, r],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['u<', soff, ['+', ['+', doff, ['*', ['-', r, 1], dst]], w]],
                                        ['u<', doff, ['+', ['+', soff, ['*', ['-', r, 1], sst]], w]]
                                    ],
                                    ['set!', reuse, 0]
                                ]
                            ]
                        ],
                        ['if', ['==', reuse, 1], ['set!', obj, ['-', ['val->i64', d], 5]], '__cp_blit__'],
                        [
                            'let',
                            [[res, val, ['i64->val', ['or', obj, 5]]]],
                            [
                                'call-void',
                                "rt_w1d_blit2d_rows",
                                ['+', ['val->i64', res], ['+', 11, doff]],
                                dst,
                                ['+', ['val->i64', s], ['+', 11, soff]],
                                sst,
                                w,
                                r
                            ],
                            [ret, res]
                        ]
                    ]
                ]
            ]
        ],
        [
            al_cons('__cp_str__', xa_air_rt_pal_ffi_sub(CpTmpl, [['__len__' | len], ['__wid__' | n], ['__vec__' | v]])),
            al_cons('__cp_blit__', xa_air_rt_pal_ffi_sub(CpTmpl, [['__len__' | dlen], ['__wid__' | w], ['__vec__' | d]]))
        ]
    ),
    xa_air_rt_w1d_concat([[al_car(Core)], CopyWrap, al_cdr(Core), BlitWrap]).

%% Returns the 2D byte copy routines (u8-vec-copy-str-2d, u8-vec-blit-2d).
xa_air_rt_w1d_u8_2d_routines() ->
    xa_air_rt_w1d_concat([xa_air_rt_w1d_u8_2d_a(), xa_air_rt_w1d_u8_2d_b()]).

%% Diversity-pruning neighbor selection (the HNSW/NSG/Vamana heuristic) and its builtin forms.
xa_air_rt_w1d_rng() ->
    [
        [
            routine,
            "rt_w1d_rng_chk",
            [
                [g, val],
                [ob_v, val],
                [mt_v, val],
                [s, val],
                [b_v, val],
                [qadd, val],
                [fl, val],
                [dim_v, val],
                [rs_v, val],
                [mc_v, val]
            ],
            '->',
            [i64],
            [
                'let',
                [[wg, i64, ['val->i64', g]], [wq, i64, ['val->i64', qadd]], [wf, i64, ['val->i64', fl]]],
                [
                    'if',
                    ['or', ['!=', ['and', wg, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wg], -5], 248], 184]],
                    [progn, ['call-void', "rt_err_not_i32v", wg], [ret, 0]]
                ],
                ['if', ['==', [call, "rt_w1d_beam_chk", s, b_v], 0], [ret, 0]],
                [
                    'if',
                    ['or', ['!=', ['and', wq, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wq], -5], 248], 216]],
                    [progn, ['call-void', "rt_err_not_f64", wq], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wf, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wf], -5], 248], 88]],
                    [progn, ['call-void', "rt_err_not_f32v", wf], [ret, 0]]
                ],
                [
                    'if',
                    [
                        '!=',
                        [
                            'and',
                            [
                                'or',
                                ['val->i64', ob_v],
                                [
                                    'or',
                                    ['val->i64', mt_v],
                                    ['or', ['val->i64', dim_v], ['or', ['val->i64', rs_v], ['val->i64', mc_v]]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    [progn, ['call-void', "rt_err_not_num"], [ret, 0]]
                ],
                [
                    'let',
                    [
                        [ob, i64, [sar, ['val->i64', ob_v], 3]],
                        [mt, i64, [sar, ['val->i64', mt_v], 3]],
                        [dim, i64, [sar, ['val->i64', dim_v], 3]],
                        [rs, i64, [sar, ['val->i64', rs_v], 3]],
                        [mc, i64, [sar, ['val->i64', mc_v], 3]],
                        [ng, i64, [load, i64, ['i64->ptr', wg], 3]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', ob, 0],
                            ['<', mt, 0],
                            ['>', mt, 512],
                            ['>', ob, ng],
                            ['>=', ['+', ob, mt], ng],
                            ['<', dim, 0],
                            ['<=', rs, dim],
                            ['>', rs, [load, i64, ['i64->ptr', wf], 3]],
                            ['<', mc, 0],
                            ['>', mc, 2]
                        ],
                        [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        [
                            'call-void',
                            "rt_w1d_sb_charge",
                            [
                                '+',
                                1,
                                [
                                    '*',
                                    [
                                        'f64->i64',
                                        [load, f64, ['i64->ptr', ['+', ['val->i64', s], 11]], [shl, [sar, ['val->i64', b_v], 3], 3]]
                                    ],
                                    ['*', ['+', mt, 1], ['+', dim, 1]]
                                ]
                            ]
                        ]
                    ],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_rng_keep",
            [[bp, i64], [np, i64], [n, i64], [cx, f64], [wgt, f64], [dq, f64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[b, ptr, ['i64->ptr', bp]], [nb, ptr, ['i64->ptr', np]], [j, i64, 0]],
                [
                    while,
                    ['<', j, n],
                    [
                        'let*',
                        [
                            [nv, f64, [load, f64, nb, 0]],
                            [dv, f64, [load, f64, b, 0]],
                            [t1, f64, [fadd, cx, nv]],
                            [t2, f64, [fmul, wgt, dv]],
                            [d, f64, [fsub, t1, t2]]
                        ],
                        ['if', ['f<', d, dq], [ret, 0]]
                    ],
                    ['set!', b, ['ptr+', b, 8]],
                    ['set!', nb, ['ptr+', nb, 8]],
                    ['set!', j, ['+', j, 1]]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_w1d_rng_run",
            [
                [wg, i64],
                [ob, i64],
                [mt, i64],
                [ws, i64],
                [b, i64],
                [qadd, f64],
                [wf, i64],
                [dim, i64],
                [rs, i64],
                [mc, i64]
            ],
            '->',
            [i64],
            [
                'let*',
                [
                    [sp, ptr, ['i64->ptr', ['+', ws, 11]]],
                    [k, i64, ['f64->i64', [loadx, f64, sp, b, 8, 0]]],
                    [rp, ptr, ['i64->ptr', ['+', ['+', ws, 11], [shl, ['+', b, 4], 3]]]],
                    [gp, ptr, ['i64->ptr', ['+', wg, 11]]],
                    [fp, i64, ['+', wf, 11]],
                    [nf, i64, [load, i64, ['i64->ptr', wf], 3]],
                    [mx0, i64, [udiv, ['-', nf, ['+', dim, 1]], rs]],
                    [maxx, i64, ['if', ['>', mx0, 2147483647], 2147483647, mx0]],
                    [rb4, i64, [shl, rs, 2]],
                    [wgt, f64, ['if', ['==', mc, 0], [f, 2.0], [f, 1.0]]],
                    [buf, ptr, [alloca, 4096]],
                    [nbuf, ptr, [alloca, 4096]],
                    [nsel, i64, 0],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['and', ['<', i, k], ['<', nsel, mt]],
                    [
                        'let',
                        [[key, f64, [loadx, f64, rp, i, 16, 0]]],
                        [
                            'if',
                            ['f<', key, [f, 1.0e+299]],
                            [
                                'let*',
                                [
                                    [xf, f64, [loadx, f64, rp, i, 16, 8]],
                                    [x, i64, ['f64->i64', xf]],
                                    [dq, f64, [fadd, key, qadd]],
                                    [keep, i64, 1]
                                ],
                                [
                                    'if',
                                    ['or', ['!=', ['f64->bits', ['i64->f64', x]], ['f64->bits', xf]], ['<', x, 0], ['>', x, maxx]],
                                    [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                                ],
                                [
                                    'let',
                                    [
                                        [
                                            nx,
                                            f64,
                                            ['f32->f64', [load, f32, ['i64->ptr', ['+', fp, ['+', ['*', x, rb4], [shl, dim, 2]]]], 0]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['>', nsel, 0],
                                        [
                                            'let',
                                            [[cx, f64, ['if', ['==', mc, 0], nx, ['if', ['==', mc, 1], [f, 1.0], [f, 0.0]]]]],
                                            [
                                                'call-void',
                                                "rt_w1d_f32_dots",
                                                ['+', fp, ['*', x, rb4]],
                                                fp,
                                                dim,
                                                rs,
                                                ['+', ['ptr->i64', gp], [shl, ['+', ob, 1], 2]],
                                                0,
                                                nsel,
                                                ['ptr->i64', buf]
                                            ],
                                            ['set!', keep, [call, "rt_w1d_rng_keep", ['ptr->i64', buf], ['ptr->i64', nbuf], nsel, cx, wgt, dq]]
                                        ]
                                    ],
                                    ['if', ['!=', keep, 0], [storex, f64, nbuf, nsel, 8, 0, nx]]
                                ],
                                [
                                    'if',
                                    ['!=', keep, 0],
                                    [
                                        progn,
                                        [storex, i32, gp, ['+', ['+', ob, 1], nsel], 4, 0, [trunc, i32, x]],
                                        ['set!', nsel, ['+', nsel, 1]]
                                    ]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            ['set!', i, k]
                        ]
                    ]
                ],
                [storex, i32, gp, ob, 4, 0, [trunc, i32, nsel]],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_b_f32_vec_rng_select",
            [
                [g, val],
                [ob_v, val],
                [mt_v, val],
                [s, val],
                [b_v, val],
                [qadd, val],
                [fl, val],
                [dim_v, val],
                [rs_v, val],
                [mc_v, val]
            ],
            '->',
            [val],
            [
                'if',
                ['==', [call, "rt_w1d_rng_chk", g, ob_v, mt_v, s, b_v, qadd, fl, dim_v, rs_v, mc_v], 0],
                [ret, [nil]]
            ],
            [
                'let*',
                [
                    [totb, i64, [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', g], 5]], 0], 8]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [c, i64, ['or', p, 5]]
                ],
                [memcpy, ['i64->ptr', p], ['i64->ptr', ['-', ['val->i64', g], 5]], totb],
                [store, i64, ['i64->ptr', p], 0, ['and', [load, i64, ['i64->ptr', p], 0], -5]],
                [
                    'if',
                    [
                        '==',
                        [
                            call,
                            "rt_w1d_rng_run",
                            c,
                            [sar, ['val->i64', ob_v], 3],
                            [sar, ['val->i64', mt_v], 3],
                            ['val->i64', s],
                            [sar, ['val->i64', b_v], 3],
                            [load, f64, ['i64->ptr', ['val->i64', qadd]], 3],
                            ['val->i64', fl],
                            [sar, ['val->i64', dim_v], 3],
                            [sar, ['val->i64', rs_v], 3],
                            [sar, ['val->i64', mc_v], 3]
                        ],
                        0
                    ],
                    [ret, [nil]]
                ],
                [ret, ['i64->val', c]]
            ]
        ],
        [
            routine,
            "rt_fbip_f32_vec_rng_select",
            [
                [g, val],
                [ob_v, val],
                [mt_v, val],
                [s, val],
                [b_v, val],
                [qadd, val],
                [fl, val],
                [dim_v, val],
                [rs_v, val],
                [mc_v, val]
            ],
            '->',
            [val],
            [
                'let',
                [[wg, i64, ['val->i64', g]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', sandbox], 2],
                        ['!=', ['and', wg, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', wg], -5], 248], 184],
                        ['==', [call, "rt_w1d_vec_writable", ['-', wg, 5]], 0]
                    ],
                    [tailcall, "rt_b_f32_vec_rng_select", g, ob_v, mt_v, s, b_v, qadd, fl, dim_v, rs_v, mc_v]
                ],
                [
                    'if',
                    ['==', [call, "rt_w1d_rng_chk", g, ob_v, mt_v, s, b_v, qadd, fl, dim_v, rs_v, mc_v], 0],
                    [ret, [nil]]
                ],
                [
                    'if',
                    [
                        '==',
                        [
                            call,
                            "rt_w1d_rng_run",
                            wg,
                            [sar, ['val->i64', ob_v], 3],
                            [sar, ['val->i64', mt_v], 3],
                            ['val->i64', s],
                            [sar, ['val->i64', b_v], 3],
                            [load, f64, ['i64->ptr', ['val->i64', qadd]], 3],
                            ['val->i64', fl],
                            [sar, ['val->i64', dim_v], 3],
                            [sar, ['val->i64', rs_v], 3],
                            [sar, ['val->i64', mc_v], 3]
                        ],
                        0
                    ],
                    [ret, [nil]]
                ],
                [ret, g]
            ]
        ]
    ].

%% `rt_fbip_strbuf_to_str`, which AIR lowering selects for the `strbuf-to-str` of a uniquely owned builder that is dead
%% after the call (xa-air-sbf-fn turns every other site back into the copying `rt_b_strbuf_to_str`).
xa_air_rt_w1d_strbuf_freeze_routines() ->
    [
        [
            routine,
            "rt_w1d_fbip_strbuf_to_str_old",
            [[sb, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [w, i64, ['val->i64', sb]],
                    [mode, i64, ['tc-load', sandbox]],
                    [p, ptr, ['i64->ptr', w]],
                    [hdr, i64, [load, i64, p, -5]],
                    [n, i64, [load, i64, p, 3]],
                    [wa, i64, ['and', n, -8]],
                    [obj, i64, ['-', w, 5]],
                    ['end', i64, ['+', obj, [shr, hdr, 8]]],
                    [send, i64, ['+', obj, ['+', wa, 32]]],
                    [ab, i64, ['tc-load', 'arena-base']]
                ],
                [
                    'if',
                    [
                        'and',
                        ['or', ['==', mode, 0], ['==', mode, 3]],
                        ['u>=', obj, ['tc-load', 'old-start']],
                        ['u<', obj, ['tc-load', 'old-bump']]
                    ],
                    [
                        'let',
                        [[old_ok, i64, 0]],
                        [
                            'if',
                            ['and', ['==', ab, 0], ['==', ['tc-load', 'arena-depth'], 0]],
                            ['set!', old_ok, 1],
                            [
                                'let',
                                [[ep, i64, ['tc-load', 'arena-epoch']]],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', ep, 0],
                                        ['u>=', ['-', 'end', obj], ['+', [load, i64, p, 11], 33]],
                                        ['==', [load, i64, ['i64->ptr', ['-', 'end', 8]], 0], ep]
                                    ],
                                    ['set!', old_ok, 1]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', old_ok, 0],
                            [
                                'let',
                                [
                                    [tail, i64, ['-', 'end', send]],
                                    [
                                        at_ob,
                                        i64,
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['==', 'end', ['tc-load', 'old-bump']],
                                                ['or', ['!=', ['and', ['tc-load', 'old-alt-start'], 1], 0], ['==', ['tc-load', 'non-main'], 2]]
                                            ],
                                            1,
                                            0
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['and', ['==', at_ob, 0], ['u>', tail, 4096], ['u<', n, tail]],
                                    [tailcall, "rt_b_strbuf_to_str", sb]
                                ],
                                [
                                    store,
                                    i64,
                                    p,
                                    ['+', wa, 19],
                                    ['and', [load, i64, p, ['+', wa, 19]], ['-', [shl, 1, [shl, ['and', n, 7], 3]], 1]]
                                ],
                                [store, i64, p, 11, n],
                                [store, i64, p, 3, ['or', [shl, ['+', wa, 24], 8], 16]],
                                [store, i64, p, -5, 2064],
                                [
                                    'if',
                                    ['!=', at_ob, 0],
                                    ['tc-store', 'old-bump', send],
                                    ['if', ['!=', tail, 0], [store, i64, ['i64->ptr', send], 0, ['or', [shl, tail, 8], 16]]]
                                ],
                                [ret, ['i64->val', ['+', w, 5]]]
                            ]
                        ]
                    ]
                ],
                [tailcall, "rt_b_strbuf_to_str", sb]
            ]
        ],
        [
            routine,
            "rt_fbip_strbuf_to_str",
            [[sb, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', sb]]],
                [
                    'if',
                    ['or', ['!=', ['and', w, 7], 5], ['==', ['tc-load', sandbox], 2]],
                    [tailcall, "rt_b_strbuf_to_str", ['i64->val', w]]
                ],
                [
                    'let',
                    [[hdr, i64, [load, i64, ['i64->ptr', w], -5]]],
                    ['if', ['!=', ['and', hdr, 248], 208], [tailcall, "rt_b_strbuf_to_str", ['i64->val', w]]],
                    [
                        'let*',
                        [
                            [n, i64, [load, i64, ['i64->ptr', w], 3]],
                            [wa, i64, ['and', n, -8]],
                            ['end', i64, ['+', ['-', w, 5], [shr, hdr, 8]]],
                            [send, i64, ['+', ['+', w, 27], wa]]
                        ],
                        ['if', ['or', ['==', n, 0], ['u>', send, 'end']], [tailcall, "rt_b_strbuf_to_str", ['i64->val', w]]],
                        [
                            'let*',
                            [
                                [ns, i64, ['tc-load', 'nursery-start']],
                                [ab, i64, ['tc-load', 'arena-base']],
                                [lo, i64, [select, ['u<', ns, ab], ab, ns]]
                            ],
                            [
                                'if',
                                ['or', ['u<', ['-', w, 5], lo], ['u>=', ['-', w, 5], ['tc-load', 'nursery-end']]],
                                [tailcall, "rt_w1d_fbip_strbuf_to_str_old", ['i64->val', w]]
                            ]
                        ],
                        [
                            'if',
                            ['==', 'end', ['hp-get']],
                            ['hp-set', send],
                            [
                                'let',
                                [[tail, i64, ['-', 'end', send]]],
                                [
                                    'if',
                                    ['and', ['u>', tail, 4096], ['u<', n, tail]],
                                    [tailcall, "rt_b_strbuf_to_str", ['i64->val', w]]
                                ],
                                ['if', ['!=', tail, 0], [store, i64, ['i64->ptr', send], 0, ['or', [shl, tail, 8], 16]]]
                            ]
                        ],
                        [store, i64, ['i64->ptr', w], 3, ['or', [shl, ['+', wa, 24], 8], 16]],
                        [store, i64, ['i64->ptr', w], 11, n],
                        [store, i64, ['i64->ptr', w], -5, 2064],
                        [
                            'let',
                            [['rem', i64, ['and', n, 7]], [sp, ptr, ['i64->ptr', send]]],
                            [
                                'if',
                                ['==', 'rem', 0],
                                [store, i64, sp, -8, 0],
                                [
                                    'if',
                                    ['<=', 'rem', 4],
                                    [
                                        progn,
                                        [store, i32, ['ptr+', sp, ['-', 'rem', 8]], 0, [trunc, i32, 0]],
                                        [store, i32, sp, -4, [trunc, i32, 0]]
                                    ],
                                    [
                                        'if',
                                        ['<=', 'rem', 6],
                                        [
                                            progn,
                                            [store, i16, ['ptr+', sp, ['-', 'rem', 8]], 0, [trunc, i16, 0]],
                                            [store, i16, sp, -2, [trunc, i16, 0]]
                                        ],
                                        [store, i8, sp, -1, [trunc, i8, 0]]
                                    ]
                                ]
                            ]
                        ],
                        [ret, ['i64->val', ['+', w, 5]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_strbuf_alloc_slow",
            [[cap, i64], [n, i64], [size, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[p, i64, [call, "rt_w1s_pfree_large_alloc", size]], [pp, ptr, ['i64->ptr', p]]],
                [store, i64, pp, 0, ['or', [shl, size, 8], 208]],
                [store, i64, pp, 8, n],
                [store, i64, pp, 16, cap],
                ['if', ['==', ['tc-load', sandbox], 2], [memset, ['ptr+', pp, 24], [trunc, i8, 0], ['-', size, 24]]],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_w1d_strbuf_alloc_arena",
            [[cap, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [tailcall, "rt_w1d_strbuf_alloc_slow", cap, n, ['and', ['+', cap, 32], -8]]
            ],
            [
                'let*',
                [[size, i64, ['and', ['+', cap, 40], -8]], [ep, i64, ['tc-load', 'arena-epoch']]],
                [
                    'if',
                    ['==', ep, 0],
                    [
                        'let',
                        [[gen, i64, ['tc-load', 'arena-epoch-gen']]],
                        [
                            'if',
                            ['<=', [sext, i64, [trunc, i32, gen]], 0],
                            [tailcall, "rt_w1d_strbuf_alloc_arena_slow", cap, n, size]
                        ],
                        ['set!', ep, ['+', gen, 1]],
                        ['tc-store', 'arena-epoch-gen', ep],
                        ['tc-store', 'arena-epoch', ep]
                    ]
                ],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, size]]],
                    [
                        'if',
                        ['and', ['u>=', nxt, cur], ['u<=', nxt, ['hl-get']]],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            ['hp-set', nxt],
                            [store, i64, pp, 0, ['or', [shl, size, 8], 208]],
                            [store, i64, pp, 8, n],
                            [store, i64, pp, 16, cap],
                            [store, i64, ['i64->ptr', ['-', nxt, 8]], 0, ep],
                            [ret, ['i64->val', ['or', cur, 5]]]
                        ]
                    ],
                    [tailcall, "rt_w1d_strbuf_alloc_arena_slow", cap, n, size]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_strbuf_alloc_arena_slow",
            [[cap, i64], [n, i64], [size, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ep, i64, ['tc-load', 'arena-epoch']]],
                [
                    'if',
                    ['==', ep, 0],
                    [
                        'let',
                        [[gen, i64, ['tc-load', 'arena-epoch-gen']]],
                        [
                            'if',
                            ['<=', [sext, i64, [trunc, i32, gen]], 0],
                            [
                                'set!',
                                gen,
                                ['+', [xadd, i64, ['i64->ptr', ['sym-addr', "rt_arena_epoch_gen"]], 0, 4294967296], 4294967296]
                            ]
                        ],
                        ['set!', ep, ['+', gen, 1]],
                        ['tc-store', 'arena-epoch-gen', ep],
                        ['tc-store', 'arena-epoch', ep]
                    ]
                ]
            ],
            [
                'let*',
                [[p, i64, [call, "rt_alloc", size]], [pp, ptr, ['i64->ptr', p]]],
                [store, i64, pp, 0, ['or', [shl, size, 8], 208]],
                [store, i64, pp, 8, n],
                [store, i64, pp, 16, cap],
                [store, i64, ['i64->ptr', ['+', p, ['-', size, 8]]], 0, ['tc-load', 'arena-epoch']],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ]
    ].

%% Single-pass proper-list to fresh boxed vector routines backing direct `(apply vec xs)` lowering: frameless nursery
%% bump fast path plus checked slow path for sandbox-2, arenas, and full-nursery/old-space allocations.
% local
xa_air_rt_w1d_list_to_vec_routines() ->
    [
        [
            routine,
            "rt_w1d_list_to_vec_slow_n",
            [[xs, val], [n, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [totb, i64, ['+', 16, [shl, n, 3]]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [pp, ptr, ['i64->ptr', p]],
                    [vec, val, ['i64->val', ['or', p, 5]]],
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ne, i64, ['tc-load', 'nursery-end']]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 104]],
                [store, i64, pp, 8, n],
                [
                    'if',
                    ['and', ['==', ['tc-load', 'arena-depth'], 0], ['u<', ['-', p, ns], ['-', ne, ns]]],
                    [
                        'let',
                        [[dp, ptr, ['i64->ptr', ['+', p, 16]]], [c, i64, ['val->i64', xs]], [k, i64, n]],
                        [
                            while,
                            ['>', k, 0],
                            [store, i64, dp, 0, [load, i64, ['i64->ptr', c], 7]],
                            ['set!', c, [load, i64, ['i64->ptr', c], 15]],
                            ['set!', dp, ['ptr+', dp, 8]],
                            ['set!', k, ['-', k, 1]]
                        ]
                    ],
                    [
                        'let',
                        [[cur, val, xs], [i, i64, 0]],
                        [
                            while,
                            ['<', i, n],
                            [
                                'call-void',
                                "rt_rem_slot",
                                ['+', ['+', p, 16], [shl, i, 3]],
                                ['val->i64', [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]]
                            ],
                            ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ]
                ],
                [ret, vec]
            ]
        ],
        [
            routine,
            "rt_w1d_list_to_vec_slow",
            [[xs, val]],
            '->',
            [val],
            [
                'let',
                [[cur, val, xs], [n, i64, 0], [sb2, b1, ['==', ['tc-load', sandbox], 2]]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    ['if', sb2, ['call-void', "rt_w1d_sb_charge", 1]],
                    ['set!', n, ['+', n, 1]],
                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                ],
                ['if', ['and', sb2, ['==', n, 0]], ['call-void', "rt_w1d_sb_charge", 1]],
                [
                    'if',
                    ['!=', ['val->i64', cur], 7],
                    [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_aplist"], ['val->i64', cur]], [ret, [nil]]]
                ],
                ['if', ['u>', n, 33554432], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                [tailcall, "rt_w1d_list_to_vec_slow_n", xs, n]
            ]
        ],
        [
            routine,
            "rt_b_list_to_vec",
            [[xs, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['or', ['==', ['tc-load', sandbox], 2], ['!=', ['tc-load', 'arena-depth'], 0]],
                [tailcall, "rt_w1d_list_to_vec_slow", xs]
            ],
            [
                'let',
                [[c, i64, ['val->i64', xs]], [n, i64, 0]],
                [
                    while,
                    ['==', ['and', c, 7], 1],
                    ['set!', n, ['+', n, 1]],
                    ['set!', c, [load, i64, ['i64->ptr', c], 15]]
                ],
                ['if', ['!=', c, 7], [tailcall, "rt_w1d_err_expects_val", [data, "rt_d_ef_aplist"], c]],
                ['if', ['u>', n, 33554432], [tailcall, "rt_prim_oob_val"]],
                [
                    'let*',
                    [
                        [totb, i64, ['+', 16, [shl, n, 3]]],
                        [cur, i64, ['hp-get']],
                        [nxt, i64, ['+', cur, totb]],
                        [ns, i64, ['tc-load', 'nursery-start']]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['u<', nxt, cur],
                            ['u>', nxt, ['hl-get']],
                            ['u>=', ['-', cur, ns], ['-', ['tc-load', 'nursery-end'], ns]]
                        ],
                        [tailcall, "rt_w1d_list_to_vec_slow_n", xs, n]
                    ],
                    ['hp-set', nxt],
                    [
                        'let',
                        [
                            [pp, ptr, ['i64->ptr', cur]],
                            [dp, ptr, ['i64->ptr', ['+', cur, 16]]],
                            [src, i64, ['val->i64', xs]],
                            [k, i64, [shr, n, 2]]
                        ],
                        [store, i64, pp, 0, ['or', [shl, totb, 8], 104]],
                        [store, i64, pp, 8, n],
                        [
                            while,
                            ['>', k, 0],
                            [
                                'let*',
                                [
                                    [s1, i64, [load, i64, ['i64->ptr', src], 15]],
                                    [s2, i64, [load, i64, ['i64->ptr', s1], 15]],
                                    [s3, i64, [load, i64, ['i64->ptr', s2], 15]]
                                ],
                                [store, i64, dp, 0, [load, i64, ['i64->ptr', src], 7]],
                                [store, i64, dp, 8, [load, i64, ['i64->ptr', s1], 7]],
                                [store, i64, dp, 16, [load, i64, ['i64->ptr', s2], 7]],
                                [store, i64, dp, 24, [load, i64, ['i64->ptr', s3], 7]],
                                ['set!', src, [load, i64, ['i64->ptr', s3], 15]],
                                ['set!', dp, ['ptr+', dp, 32]],
                                ['set!', k, ['-', k, 1]]
                            ]
                        ],
                        ['set!', k, ['and', n, 3]],
                        [
                            while,
                            ['>', k, 0],
                            [store, i64, dp, 0, [load, i64, ['i64->ptr', src], 7]],
                            ['set!', src, [load, i64, ['i64->ptr', src], 15]],
                            ['set!', dp, ['ptr+', dp, 8]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret, ['i64->val', ['or', cur, 5]]]
                    ]
                ]
            ]
        ]
    ].

%% Emits the boxed write-barrier check and return tail shared by `vecx` append, push, and sub.
% local
xa_air_rt_w1d_vecx_wb_ret(Cnd) ->
    xa_air_rt_pal_ffi_sub(
        [
            'let',
            [[res, val, ['i64->val', ['or', p, 5]]]],
            [
                'if',
                '__cnd__',
                [
                    'let',
                    [[ns, i64, ['tc-load', 'nursery-start']], [ne, i64, ['tc-load', 'nursery-end']]],
                    [
                        'if',
                        ['or', ['!=', ['tc-load', 'arena-depth'], 0], ['u>=', ['-', p, ns], ['-', ne, ns]]],
                        ['call-void', "rt_w1d_vecx_wb_slots", res, n]
                    ]
                ]
            ],
            [ret, res]
        ],
        [al_cons('__cnd__', Cnd)]
    ).

%% Emits the single-segment 3-way memcpy / `rt_w1d_vecx_fin` copy dispatch for `vec-push` and `vec-sub`.
% local
xa_air_rt_w1d_vecx_copy1(Src, Nb) ->
    xa_air_rt_pal_ffi_sub(
        [
            'if',
            ['u<', ['-', '__nb__', 1], 255],
            [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', '__src__'], '__nb__'],
            [
                'if',
                ['u<', ['-', '__nb__', 256], 192],
                [tailcall, "rt_w1d_vecx_fin", ['i64->val', ['or', p, 5]], '__src__', '__nb__', 0, 0],
                ['if', ['>', '__nb__', 0], [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', '__src__'], '__nb__']]
            ]
        ],
        [al_cons('__src__', Src), al_cons('__nb__', Nb)]
    ).

%% Part 1 of the family-polymorphic vector bundle: family classification, boxed write-barrier sweep, and `vec-append`.
% local
xa_air_rt_w1d_vecx_part_01() ->
    xa_air_rt_pal_ffi_sub(
        [
            [
                routine,
                "rt_w1d_vecx_fam",
                [[v, val]],
                '->',
                [i64, i64, i64],
                [attrs, noguard],
                [
                    'let',
                    [[w, i64, ['val->i64', v]]],
                    ['if', ['!=', ['and', w, 7], 5], [progn, ['call-void', "rt_err_type"], [ret, 0, 0, 0]]],
                    [
                        'let',
                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                        ['if', ['or', ['==', sub, 104], ['==', sub, 136], ['==', sub, 56]], [ret, sub, 3, 33554432]],
                        ['if', ['or', ['==', sub, 88], ['==', sub, 184]], [ret, sub, 2, 134217724]],
                        ['if', ['==', sub, 248], [ret, sub, 0, 268435456]],
                        ['call-void', "rt_err_type"],
                        [ret, 0, 0, 0]
                    ]
                ]
            ],
            [
                routine,
                "rt_w1d_vecx_wb_slots",
                [[res, val], [n, i64]],
                '->',
                nil,
                [
                    'let*',
                    [[p, i64, ['-', ['val->i64', res], 5]], [ns, i64, ['tc-load', 'nursery-start']]],
                    ['if', ['==', ['tc-load', 'arena-depth'], 0], [ret]],
                    [
                        'if',
                        [
                            'and',
                            ['u<', ['-', p, ns], ['-', ['tc-load', 'nursery-end'], ns]],
                            ['u>=', p, ['tc-load', 'arena-base']],
                            ['u<=', ['+', ['+', p, 16], [shl, n, 3]], ['hp-get']]
                        ],
                        [ret]
                    ]
                ],
                [
                    'let',
                    [[i, i64, 0]],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let*',
                            [
                                [slot, i64, ['+', ['+', ['-', ['val->i64', res], 5], 16], [shl, i, 3]]],
                                [vw, i64, [load, i64, ['i64->ptr', slot], 0]]
                            ],
                            ['if', ['u<', ['-', ['and', vw, 7], 1], 6], ['call-void', "rt_rem_slot", slot, vw]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ]
            ],
            [
                routine,
                "rt_w1d_vecx_fin",
                [[res, val], [s1, i64], [n1, i64], [s2, i64], [n2, i64]],
                '->',
                [val],
                [
                    'let',
                    [[dd, i64, ['+', ['val->i64', res], 11]], [ss, i64, s1], [nb, i64, n1], [seg, i64, 2]],
                    [
                        while,
                        ['>', seg, 0],
                        [
                            'if',
                            ['u<', ['-', nb, 256], 192],
                            [
                                'let',
                                [[dp, ptr, ['i64->ptr', dd]], [sp, ptr, ['i64->ptr', ss]], [k, i64, [shr, nb, 5]]],
                                [
                                    while,
                                    ['>', k, 0],
                                    [vstore, [vec, i8, 16], dp, 0, [vload, [vec, i8, 16], sp, 0]],
                                    [vstore, [vec, i8, 16], dp, 16, [vload, [vec, i8, 16], sp, 16]],
                                    ['set!', dp, ['ptr+', dp, 32]],
                                    ['set!', sp, ['ptr+', sp, 32]],
                                    ['set!', k, ['-', k, 1]]
                                ],
                                [
                                    'if',
                                    ['!=', ['and', nb, 16], 0],
                                    [
                                        progn,
                                        [vstore, [vec, i8, 16], dp, 0, [vload, [vec, i8, 16], sp, 0]],
                                        ['set!', dp, ['ptr+', dp, 16]],
                                        ['set!', sp, ['ptr+', sp, 16]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', ['and', nb, 8], 0],
                                    [
                                        progn,
                                        [store, i64, dp, 0, [load, i64, sp, 0]],
                                        ['set!', dp, ['ptr+', dp, 8]],
                                        ['set!', sp, ['ptr+', sp, 8]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', ['and', nb, 4], 0],
                                    [
                                        progn,
                                        [store, i32, dp, 0, [load, i32, sp, 0]],
                                        ['set!', dp, ['ptr+', dp, 4]],
                                        ['set!', sp, ['ptr+', sp, 4]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', ['and', nb, 2], 0],
                                    [
                                        progn,
                                        [store, i16, dp, 0, [load, i16, sp, 0]],
                                        ['set!', dp, ['ptr+', dp, 2]],
                                        ['set!', sp, ['ptr+', sp, 2]]
                                    ]
                                ],
                                ['if', ['!=', ['and', nb, 1], 0], [store, i8, dp, 0, [load, i8, sp, 0]]]
                            ],
                            ['if', ['>', nb, 0], [memcpy, ['i64->ptr', dd], ['i64->ptr', ss], nb]]
                        ],
                        ['set!', dd, ['+', dd, nb]],
                        ['set!', ss, s2],
                        ['set!', nb, n2],
                        ['set!', seg, ['-', seg, 1]]
                    ]
                ],
                [
                    'let*',
                    [
                        [p, i64, ['-', ['val->i64', res], 5]],
                        [n, i64, [load, i64, ['i64->ptr', p], 8]],
                        [ns, i64, ['tc-load', 'nursery-start']]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['==', ['and', [load, i64, ['i64->ptr', p], 0], 248], 104],
                            ['>', n, 0],
                            [
                                'or',
                                ['!=', ['tc-load', 'arena-depth'], 0],
                                ['u>=', ['-', p, ns], ['-', ['tc-load', 'nursery-end'], ns]]
                            ]
                        ],
                        ['call-void', "rt_w1d_vecx_wb_slots", res, n]
                    ]
                ],
                [ret, res]
            ],
            [
                routine,
                "rt_b_vecx_append",
                [[a, val], [b, val]],
                '->',
                [val],
                [
                    'let-mv',
                    [[sub, i64], [sh, i64], [mx, i64]],
                    [call, "rt_w1d_vecx_fam", a],
                    [
                        'let',
                        [[wb, i64, ['val->i64', b]]],
                        ['if', ['!=', ['and', wb, 7], 5], [progn, ['call-void', "rt_err_type"], [ret, [nil]]]],
                        [
                            'let',
                            [[sub_b, i64, ['and', [load, i64, ['i64->ptr', ['-', wb, 5]], 0], 248]]],
                            ['if', ['!=', sub_b, sub], [progn, ['call-void', "rt_err_type"], [ret, [nil]]]]
                        ],
                        [
                            'let*',
                            [
                                [na, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', a], 5]], 8]],
                                [nb, i64, [load, i64, ['i64->ptr', ['-', wb, 5]], 8]],
                                [n, i64, ['+', na, nb]]
                            ],
                            ['if', ['u>', n, mx], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 6], 1]]],
                            [
                                'let*',
                                [
                                    [totb, i64, ['and', ['+', ['+', 16, [shl, n, sh]], 7], -8]],
                                    [p, i64, [call, "rt_alloc", totb]],
                                    [pp, ptr, ['i64->ptr', p]],
                                    [oa, i64, ['-', ['val->i64', a], 5]],
                                    [ob, i64, ['-', ['val->i64', b], 5]],
                                    [ba, i64, [shl, na, sh]],
                                    [bb, i64, [shl, nb, sh]]
                                ],
                                [store, i64, pp, 0, ['or', [shl, totb, 8], sub]],
                                [store, i64, pp, 8, n],
                                ['if', ['and', ['!=', sub, 104], ['>', n, 0]], [store, i64, pp, ['-', totb, 8], 0]],
                                [
                                    'if',
                                    ['or', ['u<', ['-', ba, 256], 192], ['u<', ['-', bb, 256], 192]],
                                    [tailcall, "rt_w1d_vecx_fin", ['i64->val', ['or', p, 5]], ['+', oa, 16], ba, ['+', ob, 16], bb],
                                    [
                                        progn,
                                        ['if', ['>', ba, 0], [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', ['+', oa, 16]], ba]],
                                        [
                                            'if',
                                            ['>', bb, 0],
                                            [memcpy, ['i64->ptr', ['+', ['+', p, 16], ba]], ['i64->ptr', ['+', ob, 16]], bb]
                                        ]
                                    ]
                                ],
                                '__wb_ret__'
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [al_cons('__wb_ret__', xa_air_rt_w1d_vecx_wb_ret(['and', ['==', sub, 104], ['>', n, 0]]))]
    ).

%% Part 2 of the family-polymorphic vector bundle: `vec-push` with exact family element conversion and barriers.
% local
xa_air_rt_w1d_vecx_part_02() ->
    xa_air_rt_pal_ffi_sub(
        [
            [
                routine,
                "rt_b_vecx_push",
                [[v, val], [x, val]],
                '->',
                [val],
                [
                    'let-mv',
                    [[sub, i64], [sh, i64], [mx, i64]],
                    [call, "rt_w1d_vecx_fam", v],
                    [
                        'let',
                        [[lane, i64, 0]],
                        [
                            'if',
                            ['==', sub, 136],
                            ['set!', lane, [call, "rt_w1d_val_to_i64", x]],
                            [
                                'if',
                                ['==', sub, 56],
                                ['set!', lane, ['f64->bits', [call, "rt_w1d_val_to_f64", x]]],
                                [
                                    'if',
                                    ['==', sub, 88],
                                    ['set!', lane, [zext, i64, [call, "rt_w1d_val_to_f32_bits", x]]],
                                    [
                                        'if',
                                        ['==', sub, 184],
                                        ['set!', lane, [call, "rt_w1d_val_to_i32", x]],
                                        ['if', ['==', sub, 248], ['set!', lane, [call, "rt_w1d_val_to_u8", x]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [[nv, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], 8]], [n, i64, ['+', nv, 1]]],
                            ['if', ['u>', n, mx], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 6], 1]]],
                            [
                                'let*',
                                [
                                    [totb, i64, ['and', ['+', ['+', 16, [shl, n, sh]], 7], -8]],
                                    [p, i64, [call, "rt_alloc", totb]],
                                    [pp, ptr, ['i64->ptr', p]],
                                    [ov, i64, ['-', ['val->i64', v], 5]],
                                    [bv, i64, [shl, nv, sh]]
                                ],
                                [store, i64, pp, 0, ['or', [shl, totb, 8], sub]],
                                [store, i64, pp, 8, n],
                                ['if', ['!=', sub, 104], [store, i64, pp, ['-', totb, 8], 0]],
                                [
                                    'if',
                                    ['==', sub, 104],
                                    [storex, val, pp, nv, 8, 16, x],
                                    [
                                        'if',
                                        ['==', sh, 3],
                                        [storex, i64, pp, nv, 8, 16, lane],
                                        [
                                            'if',
                                            ['==', sh, 2],
                                            [storex, i32, pp, nv, 4, 16, [trunc, i32, lane]],
                                            [storex, i8, pp, nv, 1, 16, [trunc, i8, lane]]
                                        ]
                                    ]
                                ],
                                '__cp1__',
                                '__wb_ret__'
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            al_cons('__cp1__', xa_air_rt_w1d_vecx_copy1(['+', ov, 16], bv)),
            al_cons('__wb_ret__', xa_air_rt_w1d_vecx_wb_ret(['==', sub, 104]))
        ]
    ).

%% Part 3 of the family-polymorphic vector bundle: `vec-sub` and thin tail-calling `vec-take`, `vec-drop`, `vec-tail`.
% local
xa_air_rt_w1d_vecx_part_03() ->
    xa_append_fast(
        xa_air_rt_pal_ffi_sub(
            [
                [
                    routine,
                    "rt_b_vecx_sub",
                    [[v, val], [lo_v, val], [hi_v, val]],
                    '->',
                    [val],
                    [
                        'let-mv',
                        [[sub, i64], [sh, i64], [mx, i64]],
                        [call, "rt_w1d_vecx_fam", v],
                        [
                            'let',
                            [[wlo, i64, ['val->i64', lo_v]], [whi, i64, ['val->i64', hi_v]]],
                            [
                                'if',
                                ['or', ['!=', ['and', wlo, 7], 0], ['!=', ['and', whi, 7], 0]],
                                [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                            ],
                            [
                                'let*',
                                [
                                    [lo, i64, [sar, wlo, 3]],
                                    [hi, i64, [sar, whi, 3]],
                                    [nv, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], 8]]
                                ],
                                [
                                    'if',
                                    ['or', ['<', lo, 0], ['>', lo, hi], ['>', hi, nv]],
                                    [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                                ],
                                [
                                    'let',
                                    [[n, i64, ['-', hi, lo]]],
                                    ['if', ['u>', n, mx], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 6], 1]]],
                                    [
                                        'let*',
                                        [
                                            [totb, i64, ['and', ['+', ['+', 16, [shl, n, sh]], 7], -8]],
                                            [p, i64, [call, "rt_alloc", totb]],
                                            [pp, ptr, ['i64->ptr', p]],
                                            [ov, i64, ['-', ['val->i64', v], 5]],
                                            [nb, i64, [shl, n, sh]]
                                        ],
                                        [store, i64, pp, 0, ['or', [shl, totb, 8], sub]],
                                        [store, i64, pp, 8, n],
                                        ['if', ['and', ['!=', sub, 104], ['>', n, 0]], [store, i64, pp, ['-', totb, 8], 0]],
                                        '__cp1__',
                                        '__wb_ret__'
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    routine,
                    "rt_b_vecx_take",
                    [[v, val], [k, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [tailcall, "rt_b_vecx_sub", v, ['fix-word', 0], k]
                ]
            ],
            [
                al_cons('__cp1__', xa_air_rt_w1d_vecx_copy1(['+', ['+', ov, 16], [shl, lo, sh]], nb)),
                al_cons('__wb_ret__', xa_air_rt_w1d_vecx_wb_ret(['and', ['==', sub, 104], ['>', n, 0]]))
            ]
        ),
        xa_air_rt_sub_rows(
            [
                routine,
                '__nm__',
                '__params__',
                '->',
                [val],
                [attrs, noguard],
                [
                    'let',
                    [[wv, i64, ['val->i64', v]]],
                    ['if', ['!=', ['and', wv, 7], 5], [tailcall, "rt_err_type_val"]],
                    [
                        'let',
                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', wv, 5]], 0], 248]]],
                        [
                            'if',
                            [
                                'or',
                                ['==', sub, 104],
                                ['==', sub, 136],
                                ['==', sub, 56],
                                ['==', sub, 88],
                                ['==', sub, 184],
                                ['==', sub, 248]
                            ],
                            [
                                tailcall,
                                "rt_b_vecx_sub",
                                v,
                                '__lo__',
                                ['fix-word', [shl, [load, i64, ['i64->ptr', ['-', wv, 5]], 8], 3]]
                            ],
                            [tailcall, "rt_err_type_val"]
                        ]
                    ]
                ]
            ],
            ['__nm__', '__params__', '__lo__'],
            [["rt_b_vecx_drop", [[v, val], [k, val]], k], ["rt_b_vecx_tail", [[v, val]], ['fix-word', 8]]],
            nil
        )
    ).

%% Assembles the Wave-T21 Pillar C family-polymorphic vector routines merged via xa-air-rt-w1d-vec-make-routines.
% local
xa_air_rt_w1d_vecx_routines() ->
    _Th1 = xa_air_rt_w1d_vecx_part_03(),
    _Th2 = xa_append_fast(xa_air_rt_w1d_vecx_part_02(), _Th1),
    xa_append_fast(xa_air_rt_w1d_vecx_part_01(), _Th2).

%% Splat rows of the vector classifier (34, 1, 39, 2 and 62 at 32-byte strides): the SSE2 and NEON kernels read the
%% first 16 bytes of a row and the AVX2 kernel all 32.
xa_air_rt_w1d_html_data() ->
    [[data, "rt_d_simd_html", "raw", xa_air_rt_w1d_splats32_rev([62, 2, 39, 1, 34], nil)]].

%% Emits the vector HTML special-byte classifier expression for vector variable `v`.
% local
xa_air_rt_w1d_html_cls(V) ->
    xa_air_rt_pal_ffi_sub(
        [vor, [veq, '__v__', k34], [vor, [veq, [vor, '__v__', k1], k39], [veq, [vor, '__v__', k2], k62]]],
        [al_cons('__v__', V)]
    ).

%% Emits the 6 `let*` bindings loading the HTML splat table rows at vector width `w` (16 or 32).
% local
xa_air_rt_w1d_html_splats(W) ->
    xa_air_rt_pal_ffi_sub(
        [
            [tb, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_html"]]]],
            [k34, [vec, i8, '__w__'], [vload, [vec, i8, '__w__'], tb, 0]],
            [k1, [vec, i8, '__w__'], [vload, [vec, i8, '__w__'], tb, 32]],
            [k39, [vec, i8, '__w__'], [vload, [vec, i8, '__w__'], tb, 64]],
            [k2, [vec, i8, '__w__'], [vload, [vec, i8, '__w__'], tb, 96]],
            [k62, [vec, i8, '__w__'], [vload, [vec, i8, '__w__'], tb, 128]]
        ],
        [al_cons('__w__', W)]
    ).

%% Emits the 8-byte SWAR HTML special-byte test `let*` block for word expression `wexpr` and trailing forms `tail`.
% local
xa_air_rt_w1d_html_swar(Wexpr, Tail) ->
    ['let*' | [xa_air_rt_pal_ffi_sub(
    [
        [w, i64, '__wexpr__'],
        [x1, i64, ['xor', w, 2459565876494606882]],
        [x2, i64, ['xor', ['or', w, ones], 2821266740684990247]],
        [x3, i64, ['xor', ['or', w, 144680345676153346], 4485090715960753726]],
        [
            hz,
            i64,
            [
                'and',
                [
                    'or',
                    ['and', ['-', x1, ones], ['xor', x1, -1]],
                    ['or', ['and', ['-', x2, ones], ['xor', x2, -1]], ['and', ['-', x3, ones], ['xor', x3, -1]]]
                ],
                highs
            ]
        ]
    ],
    [al_cons('__wexpr__', Wexpr)]
) | al_cons(['if', ['!=', hz, 0], [ret, ['fix-word', [shl, ['+', pos, [shr, [ctz, hz], 3]], 3]]]], Tail)]].

%% Entry, full checks and the SWAR word scan of bytes-find-html-special.
% local
xa_air_rt_w1d_html_scan_a() ->
    xa_air_rt_pal_ffi_sub(
        [
            [
                routine,
                "rt_b_bytes_find_html_special",
                [[s, val], [start, val]],
                '->',
                [val],
                [attrs, noguard],
                [
                    'let',
                    [[ws, i64, ['val->i64', s]], [wstart, i64, ['val->i64', start]]],
                    [
                        'if',
                        ['or', ['!=', ['and', ['or', ['+', ws, 6], wstart], 7], 0], ['==', ['tc-load', sandbox], 2]],
                        [tailcall, "rt_w1d_html_special_full", ['i64->val', ws], ['i64->val', wstart]]
                    ],
                    [
                        'let',
                        [[pos, i64, [sar, wstart, 3]], [slen, i64, [load, i64, ['i64->ptr', ws], 6]]],
                        [
                            'if',
                            ['u>=', pos, slen],
                            [
                                'if',
                                ['<', pos, 0],
                                [tailcall, "rt_w1d_html_special_full", ['i64->val', ws], ['i64->val', wstart]],
                                [ret, ['i64->val', -8]]
                            ]
                        ],
                        [
                            'let',
                            [[sp, ptr, ['i64->ptr', ['+', ws, 14]]]],
                            ['if', ['>', ['+', pos, 16], slen], [tailcall, "rt_w1d_html_special_words", sp, pos, slen]],
                            [
                                impl,
                                [
                                    'x86-64',
                                    [
                                        'let*',
                                        '__splats16_entry__',
                                        ['if', ['!=', m, 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, m]], 3]]]],
                                        [
                                            'if',
                                            ['>', ['+', p2, 16], slen],
                                            [
                                                progn,
                                                ['if', ['>=', p2, slen], [ret, ['i64->val', -8]]],
                                                [
                                                    'let*',
                                                    [
                                                        [last, i64, ['-', slen, 16]],
                                                        [w, [vec, i8, 16], [vload, [vec, i8, 16], sp, last]],
                                                        [m2, i64, [vmask, '__clsw__']]
                                                    ],
                                                    ['if', ['!=', m2, 0], [ret, ['fix-word', [shl, ['+', last, [ctz, m2]], 3]]]],
                                                    [ret, ['i64->val', -8]]
                                                ]
                                            ]
                                        ],
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['>=', ['-', slen, p2], 64],
                                                ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]
                                            ],
                                            [tailcall, "rt_w1x_html_special_avx", sp, p2, slen]
                                        ],
                                        [tailcall, "rt_w1x_html_special_sse", sp, p2, slen]
                                    ]
                                ],
                                [aarch64, [tailcall, "rt_w1x_html_special_sse", sp, pos, slen]],
                                [portable, [tailcall, "rt_w1d_html_special_words", sp, pos, slen]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                routine,
                "rt_w1d_html_special_full",
                [[s, val], [start, val]],
                '->',
                [val],
                [attrs, noguard],
                [
                    'let',
                    [[ws, i64, ['val->i64', s]], [wstart, i64, ['val->i64', start]]],
                    ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                    ['if', ['!=', ['and', wstart, 7], 0], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    [
                        'let',
                        [[pos, i64, [sar, wstart, 3]], [slen, i64, [load, i64, ['i64->ptr', ws], 6]]],
                        ['if', ['<', pos, 0], ['set!', pos, 0]],
                        ['if', ['>=', pos, slen], [progn, ['call-void', "rt_w1d_sb_charge", 1], [ret, ['i64->val', -8]]]],
                        [
                            'if',
                            ['!=', ['tc-load', sandbox], 2],
                            [tailcall, "rt_b_bytes_find_html_special", ['i64->val', ws], ['i64->val', [shl, pos, 3]]]
                        ],
                        [
                            'let*',
                            [
                                [sp, ptr, ['i64->ptr', ['+', ws, 14]]],
                                [tc, i64, ['tc-load', base]],
                                [f, i64, [load, i64, ['i64->ptr', ['+', tc, 328]], 0]],
                                [p0, i64, pos],
                                [lim, i64, slen]
                            ],
                            ['if', ['<=', f, 0], [progn, ['call-void', "rt_w1d_sb_charge", 1], [ret, ['i64->val', -8]]]],
                            [
                                'if',
                                ['and', ['<=', f, 1048576], ['<', ['+', p0, [shl, f, 6]], slen]],
                                ['set!', lim, ['+', p0, [shl, f, 6]]]
                            ],
                            [
                                while,
                                ['<', pos, lim],
                                [
                                    'let',
                                    [[b, i64, [zext, i64, [load, i8, sp, pos]]]],
                                    [
                                        'if',
                                        ['and', ['u<', b, 64], ['!=', ['and', [shr, 5764608364847824896, b], 1], 0]],
                                        [
                                            progn,
                                            ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['-', pos, p0], 6]]],
                                            [ret, ['fix-word', [shl, pos, 3]]]
                                        ]
                                    ]
                                ],
                                ['set!', pos, ['+', pos, 1]]
                            ],
                            [
                                'if',
                                ['<', lim, slen],
                                ['call-void', "rt_w1d_sb_charge", ['+', f, 1]],
                                ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['-', slen, p0], 6]]]
                            ],
                            [ret, ['i64->val', -8]]
                        ]
                    ]
                ]
            ],
            [
                routine,
                "rt_w1d_html_special_words",
                [[sp, ptr], [pos, i64], [slen, i64]],
                '->',
                [val],
                [attrs, noguard],
                [
                    'let',
                    [[ones, i64, 72340172838076673], [highs, i64, -9187201950435737472]],
                    [while, ['<=', ['+', pos, 8], slen], '__swar1__', ['set!', pos, ['+', pos, 8]]],
                    ['if', ['>=', pos, slen], [ret, ['i64->val', -8]]],
                    ['if', ['>=', slen, 8], '__swar2__'],
                    [
                        while,
                        ['<', pos, slen],
                        [
                            'let',
                            [[b, i64, [zext, i64, [load, i8, sp, pos]]]],
                            [
                                'if',
                                ['and', ['u<', b, 64], ['!=', ['and', [shr, 5764608364847824896, b], 1], 0]],
                                [ret, ['fix-word', [shl, pos, 3]]]
                            ]
                        ],
                        ['set!', pos, ['+', pos, 1]]
                    ],
                    [ret, ['i64->val', -8]]
                ]
            ]
        ],
        [
            al_cons('__splats16_entry__', xa_append_fast(
                xa_air_rt_w1d_html_splats(16),
                [
                    [v, [vec, i8, 16], [vload, [vec, i8, 16], sp, pos]],
                    [m, i64, [vmask, xa_air_rt_w1d_html_cls(v)]],
                    [p2, i64, ['+', pos, 16]]
                ]
            )),
            al_cons('__clsw__', xa_air_rt_w1d_html_cls(w)),
            al_cons('__swar1__', xa_air_rt_w1d_html_swar([load, i64, sp, pos], nil)),
            al_cons('__swar2__', xa_air_rt_w1d_html_swar(
                [shr, [load, i64, sp, ['-', slen, 8]], [shl, ['-', ['+', pos, 8], slen], 3]],
                [[ret, ['i64->val', -8]]]
            ))
        ]
    ).

%% Emits the x86-64 vector scan `let*` body for `rt_w1x_html_special_sse` (w=16) and `rt_w1x_html_special_avx` (w=32).
% local
xa_air_rt_w1d_html_x64_body(W, W2, Vz) ->
    HitPos = case al_truthy(Vz) of
        true -> [progn, [vzeroupper], [ret, ['fix-word', [shl, ['+', pos, [ctz, m]], 3]]]];
        false -> [ret, ['fix-word', [shl, ['+', pos, [ctz, m]], 3]]]
    end,
    HitLast = case al_truthy(Vz) of
        true -> [progn, [vzeroupper], [ret, ['fix-word', [shl, ['+', last, [ctz, m]], 3]]]];
        false -> [ret, ['fix-word', [shl, ['+', last, [ctz, m]], 3]]]
    end,
    ['let*' | al_cons(xa_air_rt_w1d_html_splats(W), xa_append_fast(
    xa_air_rt_pal_ffi_sub(
        [
            [
                while,
                ['<=', ['+', pos, '__w2__'], slen],
                [
                    'let*',
                    [
                        [v0, [vec, i8, '__w__'], [vload, [vec, i8, '__w__'], sp, pos]],
                        [v1, [vec, i8, '__w__'], [vload, [vec, i8, '__w__'], sp, ['+', pos, '__w__']]],
                        [m, i64, ['or', [vmask, '__c0__'], [shl, [vmask, '__c1__'], '__w__']]]
                    ],
                    ['if', ['!=', m, 0], '__hpos__']
                ],
                ['set!', pos, ['+', pos, '__w2__']]
            ],
            [
                'if',
                ['<=', ['+', pos, '__w__'], slen],
                [
                    'let*',
                    [[v, [vec, i8, '__w__'], [vload, [vec, i8, '__w__'], sp, pos]], [m, i64, [vmask, '__cv__']]],
                    ['if', ['!=', m, 0], '__hpos__'],
                    ['set!', pos, ['+', pos, '__w__']]
                ]
            ],
            [
                'if',
                ['<', pos, slen],
                [
                    'let*',
                    [
                        [last, i64, ['-', slen, '__w__']],
                        [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                        [v, [vec, i8, '__w__'], [vload, [vec, i8, '__w__'], sp, last]],
                        [m, i64, ['and', [vmask, '__cv__'], [load, i64, hm, [shl, ['-', pos, last], 3]]]]
                    ],
                    ['if', ['!=', m, 0], '__hlast__']
                ]
            ]
        ],
        [
            al_cons('__w__', W),
            al_cons('__w2__', W2),
            al_cons('__c0__', xa_air_rt_w1d_html_cls(v0)),
            al_cons('__c1__', xa_air_rt_w1d_html_cls(v1)),
            al_cons('__cv__', xa_air_rt_w1d_html_cls(v)),
            al_cons('__hpos__', HitPos),
            al_cons('__hlast__', HitLast)
        ]
    ),
    case al_truthy(Vz) of
        true -> [[vzeroupper], [ret, ['i64->val', -8]]];
        false -> [[ret, ['i64->val', -8]]]
    end
))].

%% The 16-byte and AVX2 vector kernels of bytes-find-html-special.
% local
xa_air_rt_w1d_html_scan_b() ->
    xa_air_rt_pal_ffi_sub(
        [
            [
                routine,
                "rt_w1x_html_special_sse",
                [[sp, ptr], [pos, i64], [slen, i64]],
                '->',
                [val],
                [attrs, noguard],
                [
                    impl,
                    ['x86-64', '__sse_x64__'],
                    [
                        aarch64,
                        [
                            'let*',
                            '__splats16__',
                            [
                                while,
                                ['<=', ['+', pos, 32], slen],
                                [
                                    'let*',
                                    [
                                        [v0, [vec, i8, 16], [vload, [vec, i8, 16], sp, pos]],
                                        [v1, [vec, i8, 16], [vload, [vec, i8, 16], sp, ['+', pos, 16]]],
                                        [e0, [vec, i8, 16], '__c0__'],
                                        [e1, [vec, i8, 16], '__c1__']
                                    ],
                                    [
                                        'if',
                                        ['!=', [vred, min, [vor, e0, e1]], 0],
                                        [
                                            'let',
                                            [[m0, i64, [vmask, e0]]],
                                            ['if', ['!=', m0, 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, m0]], 3]]]],
                                            [ret, ['fix-word', [shl, ['+', ['+', pos, 16], [ctz, [vmask, e1]]], 3]]]
                                        ]
                                    ]
                                ],
                                ['set!', pos, ['+', pos, 32]]
                            ],
                            [
                                'if',
                                ['<=', ['+', pos, 16], slen],
                                [
                                    'let*',
                                    [[v, [vec, i8, 16], [vload, [vec, i8, 16], sp, pos]], [e, [vec, i8, 16], '__cv__']],
                                    ['if', ['!=', [vred, min, e], 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, [vmask, e]]], 3]]]],
                                    ['set!', pos, ['+', pos, 16]]
                                ]
                            ],
                            [
                                'if',
                                ['<', pos, slen],
                                [
                                    'let*',
                                    [
                                        [last, i64, ['-', slen, 16]],
                                        [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                                        [v, [vec, i8, 16], [vload, [vec, i8, 16], sp, last]],
                                        [m, i64, ['and', [vmask, '__cv__'], [load, i64, hm, [shl, ['-', pos, last], 3]]]]
                                    ],
                                    ['if', ['!=', m, 0], [ret, ['fix-word', [shl, ['+', last, [ctz, m]], 3]]]]
                                ]
                            ],
                            [ret, ['i64->val', -8]]
                        ]
                    ],
                    [portable, [tailcall, "rt_w1d_html_special_words", sp, pos, slen]]
                ]
            ],
            [
                routine,
                "rt_w1x_html_special_avx",
                [[sp, ptr], [pos, i64], [slen, i64]],
                '->',
                [val],
                [attrs, noguard],
                [
                    impl,
                    ['x86-64', '__avx_x64__'],
                    [windows, [tailcall, "rt_w1x_html_special_sse", sp, pos, slen]],
                    [portable, [tailcall, "rt_w1x_html_special_sse", sp, pos, slen]]
                ]
            ]
        ],
        [
            al_cons('__sse_x64__', xa_air_rt_w1d_html_x64_body(16, 32, nil)),
            al_cons('__avx_x64__', xa_air_rt_w1d_html_x64_body(32, 64, 1)),
            al_cons('__splats16__', xa_air_rt_w1d_html_splats(16)),
            al_cons('__c0__', xa_air_rt_w1d_html_cls(v0)),
            al_cons('__c1__', xa_air_rt_w1d_html_cls(v1)),
            al_cons('__cv__', xa_air_rt_w1d_html_cls(v))
        ]
    ).

%% Returns the bytes-find-html-special routines (entry, full checks, SWAR word scan, 16-byte and AVX2 kernels).
xa_air_rt_w1d_html_scan_routines() ->
    xa_air_rt_w1d_concat([xa_air_rt_w1d_html_scan_a(), xa_air_rt_w1d_html_scan_b()]).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

