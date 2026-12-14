% [Alien pure view (erlang) | 16 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_hmac_data/0, xa_air_rt_w1d_hmac_routines/0]).

%% Static error strings for invalid midstate/block arguments passed to HMAC-SHA256 and SHA-256 midstate builtins.
xa_air_rt_w1d_hmac_data() ->
    [
        [data, "rt_d_hmac_sha256_bad_st", "string", "bytes-hmac-sha256-mac: state must be 64 bytes\n"],
        [
            data,
            "rt_d_sha256_mid_bad_blk",
            "string",
            "bytes-sha256-midstate: input length must be a positive multiple of 64\n"
        ],
        [
            data,
            "rt_d_sha256_mid_bad_arg",
            "string",
            "bytes-sha256-from-midstate: invalid state, prefix, or output length\n"
        ],
        [
            data,
            "rt_d_sha256_slice_bad_arg",
            "string",
            "bytes-sha256-slice: invalid offset, length, or total size\n"
        ]
    ].

%% Precompute 64-byte opaque HMAC-SHA256 midstate `ipad_st[32] || opad_st[32]` into `out_obj + 16`, wiping scratch.
% local
xa_air_rt_w1d_hmac_init_raw_routine() ->
    [
        [
            routine,
            "rt_w1d_hmac_sha256_init_raw",
            [[kp, i64], [klen, i64], [out_obj, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [scratch, ptr, [alloca, 128]],
                    [opad, ptr, ['ptr+', scratch, 64]],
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
                        [store, i64, scratch, 0, ['xor', k0, 3906369333256140342]],
                        [store, i64, scratch, 8, ['xor', k1, 3906369333256140342]],
                        [store, i64, scratch, 16, ['xor', k2, 3906369333256140342]],
                        [store, i64, scratch, 24, ['xor', k3, 3906369333256140342]],
                        [vstore, [vec, i8, 16], scratch, 32, ip16],
                        [vstore, [vec, i8, 16], scratch, 48, ip16],
                        [store, i64, scratch, 64, ['xor', k0, 6655295901103053916]],
                        [store, i64, scratch, 72, ['xor', k1, 6655295901103053916]],
                        [store, i64, scratch, 80, ['xor', k2, 6655295901103053916]],
                        [store, i64, scratch, 88, ['xor', k3, 6655295901103053916]],
                        [vstore, [vec, i8, 16], scratch, 96, op16],
                        [vstore, [vec, i8, 16], scratch, 112, op16]
                    ],
                    [
                        'if',
                        ['>', klen, 64],
                        [
                            progn,
                            ['call-void', "rt_sha256_raw", kp, klen, ['ptr->i64', scratch]],
                            [
                                'let*',
                                [
                                    [k0, i64, [load, i64, scratch, 0]],
                                    [k1, i64, [load, i64, scratch, 8]],
                                    [k2, i64, [load, i64, scratch, 16]],
                                    [k3, i64, [load, i64, scratch, 24]],
                                    [hcp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_hmac_consts"]]]],
                                    [ip16, [vec, i8, 16], [vload, [vec, i8, 16], hcp, 0]],
                                    [op16, [vec, i8, 16], [vload, [vec, i8, 16], hcp, 16]]
                                ],
                                [store, i64, scratch, 0, ['xor', k0, 3906369333256140342]],
                                [store, i64, scratch, 8, ['xor', k1, 3906369333256140342]],
                                [store, i64, scratch, 16, ['xor', k2, 3906369333256140342]],
                                [store, i64, scratch, 24, ['xor', k3, 3906369333256140342]],
                                [vstore, [vec, i8, 16], scratch, 32, ip16],
                                [vstore, [vec, i8, 16], scratch, 48, ip16],
                                [store, i64, scratch, 64, ['xor', k0, 6655295901103053916]],
                                [store, i64, scratch, 72, ['xor', k1, 6655295901103053916]],
                                [store, i64, scratch, 80, ['xor', k2, 6655295901103053916]],
                                [store, i64, scratch, 88, ['xor', k3, 6655295901103053916]],
                                [vstore, [vec, i8, 16], scratch, 96, op16],
                                [vstore, [vec, i8, 16], scratch, 112, op16]
                            ]
                        ],
                        [
                            'let',
                            [[kptr, ptr, ['i64->ptr', kp]], [i, i64, 0]],
                            [store, i64, scratch, 0, 0],
                            [store, i64, scratch, 8, 0],
                            [store, i64, scratch, 16, 0],
                            [store, i64, scratch, 24, 0],
                            [store, i64, scratch, 32, 0],
                            [store, i64, scratch, 40, 0],
                            [store, i64, scratch, 48, 0],
                            [store, i64, scratch, 56, 0],
                            [
                                while,
                                ['<=', ['+', i, 8], klen],
                                [store, i64, scratch, i, [load, i64, kptr, i]],
                                ['set!', i, ['+', i, 8]]
                            ],
                            [while, ['<', i, klen], [store, i8, scratch, i, [load, i8, kptr, i]], ['set!', i, ['+', i, 1]]],
                            [
                                'let',
                                [[j, i64, 0]],
                                [
                                    while,
                                    ['<', j, 8],
                                    [
                                        'let',
                                        [[kw, i64, [loadx, i64, scratch, j, 8, 0]]],
                                        [storex, i64, scratch, j, 8, 0, ['xor', kw, 3906369333256140342]],
                                        [storex, i64, opad, j, 8, 0, ['xor', kw, 6655295901103053916]]
                                    ],
                                    ['set!', j, ['+', j, 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [h0p, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha_h0"]]]],
                        [h0a, [vec, i8, 16], [vload, [vec, i8, 16], h0p, 0]],
                        [h0b, [vec, i8, 16], [vload, [vec, i8, 16], h0p, 16]],
                        [op, ptr, ['i64->ptr', ['+', out_obj, 16]]]
                    ],
                    [vstore, [vec, i8, 16], op, 0, h0a],
                    [vstore, [vec, i8, 16], op, 16, h0b],
                    [vstore, [vec, i8, 16], op, 32, h0a],
                    [vstore, [vec, i8, 16], op, 48, h0b],
                    [
                        'if',
                        ['!=', shani, 0],
                        [
                            progn,
                            ['call-void', "rt_sha256_blocks_shani", op, ['ptr->i64', scratch], 1],
                            ['call-void', "rt_sha256_blocks_shani", ['ptr+', op, 32], ['+', ['ptr->i64', scratch], 64], 1]
                        ],
                        [
                            progn,
                            ['call-void', "rt_w1d_sha256_blocks_scalar", op, ['ptr->i64', scratch], 1],
                            ['call-void', "rt_w1d_sha256_blocks_scalar", ['ptr+', op, 32], ['+', ['ptr->i64', scratch], 64], 1]
                        ]
                    ]
                ],
                [
                    'let',
                    [[base, i64, ['ptr->i64', scratch]], [wi, i64, 0]],
                    [
                        while,
                        ['<', wi, 128],
                        ['store-rel', i64, ['i64->ptr', ['+', base, wi]], 0, 0],
                        ['set!', wi, ['+', wi, 8]]
                    ]
                ],
                [fence],
                [ret, ['i64->val', ['or', out_obj, 2]]]
            ]
        ]
    ].

%% Frameless tailcall entrypoint `bytes-hmac-sha256-init(key) -> str(64)` plus GC-safe slow/sandbox helper.
% local
xa_air_rt_w1d_hmac_init_builtin() ->
    [
        [
            routine,
            "rt_w1d_hmac_sha256_init_slow",
            [[key, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [
                    'let*',
                    [
                        [klen0, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', key], 2]], 8]],
                        [kcost, i64, [select, ['>', klen0, 64], klen0, 0]]
                    ],
                    ['call-void', "rt_w1d_sb_charge", ['+', 2, [shr, kcost, 6]]]
                ]
            ],
            [
                'let*',
                [
                    [out, val, [call, "rt_str_alloc", 64]],
                    [ok, i64, ['-', ['val->i64', key], 2]],
                    [klen, i64, [load, i64, ['i64->ptr', ok], 8]],
                    [oo, i64, ['-', ['val->i64', out], 2]]
                ],
                [tailcall, "rt_w1d_hmac_sha256_init_raw", ['+', ok, 16], klen, oo]
            ]
        ],
        [
            routine,
            "rt_b_bytes_hmac_sha256_init",
            [[key, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wk, i64, ['val->i64', key]]],
                ['if', ['!=', ['and', wk, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                [
                    'let*',
                    [[hp0, i64, ['hp-get']], [lim, i64, ['hl-get']], [nxt, i64, ['+', hp0, 88]]],
                    [
                        'if',
                        [
                            'or',
                            ['==', ['tc-load', sandbox], 2],
                            ['!=', ['tc-load', 'arena-depth'], 0],
                            ['u<', nxt, hp0],
                            ['u>', nxt, lim]
                        ],
                        [tailcall, "rt_w1d_hmac_sha256_init_slow", key]
                    ],
                    ['hp-set', nxt],
                    [
                        'let*',
                        [
                            [op, ptr, ['i64->ptr', hp0]],
                            [ok, i64, ['-', wk, 2]],
                            [klen, i64, [load, i64, ['i64->ptr', ok], 8]]
                        ],
                        [store, i64, op, 0, 22544],
                        [store, i64, op, 8, 64],
                        [store, i64, op, 80, 0],
                        [tailcall, "rt_w1d_hmac_sha256_init_raw", ['+', ok, 16], klen, hp0]
                    ]
                ]
            ]
        ]
    ].

%% Compute 32-byte HMAC-SHA256 tag from precomputed 64-byte midstate `stp` into `out_obj + 16`, wiping scratch.
% local
xa_air_rt_w1d_hmac_mac_raw_routine() ->
    [
        [
            routine,
            "rt_w1d_hmac_sha256_mac_raw",
            [[stp, i64], [mp, i64], [mlen, i64], [out_obj, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [scratch, ptr, [alloca, 160]],
                    [mblk, ptr, ['ptr+', scratch, 32]],
                    [sptr, ptr, ['i64->ptr', stp]],
                    [shani, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0]],
                    [pos, i64, 0]
                ],
                [vstore, [vec, i8, 16], scratch, 0, [vload, [vec, i8, 16], sptr, 0]],
                [vstore, [vec, i8, 16], scratch, 16, [vload, [vec, i8, 16], sptr, 16]],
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
                    [['rem', i64, ['-', mlen, pos]], [mptr, ptr, ['i64->ptr', ['+', mp, pos]]]],
                    [
                        'if',
                        ['>=', 'rem', 56],
                        [
                            progn,
                            [store, i64, mblk, 0, [load, i64, mptr, 0]],
                            [store, i64, mblk, 8, [load, i64, mptr, 8]],
                            [store, i64, mblk, 16, [load, i64, mptr, 16]],
                            [store, i64, mblk, 24, [load, i64, mptr, 24]],
                            [store, i64, mblk, 32, [load, i64, mptr, 32]],
                            [store, i64, mblk, 40, [load, i64, mptr, 40]],
                            [store, i64, mblk, 48, [load, i64, mptr, 48]],
                            [store, i64, mblk, 56, 0],
                            [
                                'let',
                                [[i, i64, 56]],
                                [while, ['<', i, 'rem'], [store, i8, mblk, i, [load, i8, mptr, i]], ['set!', i, ['+', i, 1]]]
                            ],
                            [store, i8, mblk, 'rem', [trunc, i8, 128]],
                            [store, i64, mblk, 64, 0],
                            [store, i64, mblk, 72, 0],
                            [store, i64, mblk, 80, 0],
                            [store, i64, mblk, 88, 0],
                            [store, i64, mblk, 96, 0],
                            [store, i64, mblk, 104, 0],
                            [store, i64, mblk, 112, 0],
                            [store, i64, mblk, 120, [bswap64, [shl, ['+', 64, mlen], 3]]],
                            [
                                'if',
                                ['!=', shani, 0],
                                ['call-void', "rt_sha256_blocks_shani", scratch, ['+', ['ptr->i64', scratch], 32], 2],
                                ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', ['ptr->i64', scratch], 32], 2]
                            ]
                        ],
                        [
                            'let',
                            [[i, i64, 0]],
                            [
                                while,
                                ['<=', ['+', i, 8], 'rem'],
                                [store, i64, mblk, i, [load, i64, mptr, i]],
                                ['set!', i, ['+', i, 8]]
                            ],
                            ['let', [[z, i64, i]], [while, ['<', z, 56], [store, i64, mblk, z, 0], ['set!', z, ['+', z, 8]]]],
                            [while, ['<', i, 'rem'], [store, i8, mblk, i, [load, i8, mptr, i]], ['set!', i, ['+', i, 1]]],
                            [store, i8, mblk, 'rem', [trunc, i8, 128]],
                            [store, i64, mblk, 56, [bswap64, [shl, ['+', 64, mlen], 3]]],
                            [
                                'if',
                                ['!=', shani, 0],
                                ['call-void', "rt_sha256_blocks_shani", scratch, ['+', ['ptr->i64', scratch], 32], 1],
                                ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', ['ptr->i64', scratch], 32], 1]
                            ]
                        ]
                    ]
                ],
                [store, i32, scratch, 32, [bswap32, [load, i32, scratch, 0]]],
                [store, i32, scratch, 36, [bswap32, [load, i32, scratch, 4]]],
                [store, i32, scratch, 40, [bswap32, [load, i32, scratch, 8]]],
                [store, i32, scratch, 44, [bswap32, [load, i32, scratch, 12]]],
                [store, i32, scratch, 48, [bswap32, [load, i32, scratch, 16]]],
                [store, i32, scratch, 52, [bswap32, [load, i32, scratch, 20]]],
                [store, i32, scratch, 56, [bswap32, [load, i32, scratch, 24]]],
                [store, i32, scratch, 60, [bswap32, [load, i32, scratch, 28]]],
                [
                    'let',
                    [[hcp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_hmac_consts"]]]]],
                    [vstore, [vec, i8, 16], scratch, 64, [vload, [vec, i8, 16], hcp, 32]],
                    [vstore, [vec, i8, 16], scratch, 80, [vload, [vec, i8, 16], hcp, 48]]
                ],
                [vstore, [vec, i8, 16], scratch, 0, [vload, [vec, i8, 16], sptr, 32]],
                [vstore, [vec, i8, 16], scratch, 16, [vload, [vec, i8, 16], sptr, 48]],
                [
                    'if',
                    ['!=', shani, 0],
                    ['call-void', "rt_sha256_blocks_shani", scratch, ['+', ['ptr->i64', scratch], 32], 1],
                    ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', ['ptr->i64', scratch], 32], 1]
                ],
                [
                    'let',
                    [[op, ptr, ['i64->ptr', ['+', out_obj, 16]]]],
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
                        ['<', wi, 160],
                        ['store-rel', i64, ['i64->ptr', ['+', base, wi]], 0, 0],
                        ['set!', wi, ['+', wi, 8]]
                    ]
                ],
                [fence],
                [ret, ['i64->val', ['or', out_obj, 2]]]
            ]
        ]
    ].

%% Frameless tailcall entrypoint `bytes-hmac-sha256-mac(state64, msg) -> str(32)` plus error and GC-safe slow helpers.
% local
xa_air_rt_w1d_hmac_mac_builtin() ->
    [
        [
            routine,
            "rt_w1d_hmac_sha256_bad_st",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_fatal_str", [data, "rt_d_hmac_sha256_bad_st"]],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_hmac_sha256_mac_slow",
            [[state64, val], [msg, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [
                    'call-void',
                    "rt_w1d_sb_charge",
                    ['+', 2, [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', msg], 2]], 8], 6]]
                ]
            ],
            [
                'let*',
                [
                    [out, val, [call, "rt_str_alloc", 32]],
                    [os, i64, ['-', ['val->i64', state64], 2]],
                    [om, i64, ['-', ['val->i64', msg], 2]],
                    [mlen, i64, [load, i64, ['i64->ptr', om], 8]],
                    [oo, i64, ['-', ['val->i64', out], 2]]
                ],
                [tailcall, "rt_w1d_hmac_sha256_mac_raw", ['+', os, 16], ['+', om, 16], mlen, oo]
            ]
        ],
        [
            routine,
            "rt_b_bytes_hmac_sha256_mac",
            [[state64, val], [msg, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', state64]], [wm, i64, ['val->i64', msg]]],
                [
                    'if',
                    ['or', ['!=', ['and', ws, 7], 2], ['!=', ['and', wm, 7], 2]],
                    [tailcall, "rt_w1d_err_not_str_val"]
                ],
                [
                    'let',
                    [[os0, i64, ['-', ws, 2]], [om0, i64, ['-', wm, 2]]],
                    ['if', ['!=', [load, i64, ['i64->ptr', os0], 8], 64], [tailcall, "rt_w1d_hmac_sha256_bad_st"]],
                    [
                        'let*',
                        [[hp0, i64, ['hp-get']], [lim, i64, ['hl-get']], [nxt, i64, ['+', hp0, 56]]],
                        [
                            'if',
                            [
                                'or',
                                ['==', ['tc-load', sandbox], 2],
                                ['!=', ['tc-load', 'arena-depth'], 0],
                                ['u<', nxt, hp0],
                                ['u>', nxt, lim]
                            ],
                            [tailcall, "rt_w1d_hmac_sha256_mac_slow", state64, msg]
                        ],
                        ['hp-set', nxt],
                        [
                            'let',
                            [[op, ptr, ['i64->ptr', hp0]], [mlen0, i64, [load, i64, ['i64->ptr', om0], 8]]],
                            [store, i64, op, 0, 14352],
                            [store, i64, op, 8, 32],
                            [store, i64, op, 48, 0],
                            [tailcall, "rt_w1d_hmac_sha256_mac_raw", ['+', os0, 16], ['+', om0, 16], mlen0, hp0]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Compress `nblks` 64-byte blocks starting from SHA-256 IV into raw 32-byte midstate `out_obj + 16`.
% local
xa_air_rt_w1d_sha256_midstate_routines() ->
    [
        [
            routine,
            "rt_w1d_sha256_mid_bad_blk",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_fatal_str", [data, "rt_d_sha256_mid_bad_blk"]],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_sha256_midstate_raw",
            [[bp, i64], [nblks, i64], [out_obj, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [h0p, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha_h0"]]]],
                    [op, ptr, ['i64->ptr', ['+', out_obj, 16]]],
                    [shani, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0]]
                ],
                [vstore, [vec, i8, 16], op, 0, [vload, [vec, i8, 16], h0p, 0]],
                [vstore, [vec, i8, 16], op, 16, [vload, [vec, i8, 16], h0p, 16]],
                [
                    'if',
                    ['!=', shani, 0],
                    ['call-void', "rt_sha256_blocks_shani", op, bp, nblks],
                    ['call-void', "rt_w1d_sha256_blocks_scalar", op, bp, nblks]
                ],
                [ret, ['i64->val', ['or', out_obj, 2]]]
            ]
        ],
        [
            routine,
            "rt_w1d_sha256_midstate_slow",
            [[blk, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [
                    'call-void',
                    "rt_w1d_sb_charge",
                    [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', blk], 2]], 8], 6]
                ]
            ],
            [
                'let*',
                [
                    [out, val, [call, "rt_str_alloc", 32]],
                    [ob, i64, ['-', ['val->i64', blk], 2]],
                    [nblks, i64, [shr, [load, i64, ['i64->ptr', ob], 8], 6]],
                    [oo, i64, ['-', ['val->i64', out], 2]]
                ],
                [tailcall, "rt_w1d_sha256_midstate_raw", ['+', ob, 16], nblks, oo]
            ]
        ],
        [
            routine,
            "rt_b_bytes_sha256_midstate",
            [[blk, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wb, i64, ['val->i64', blk]]],
                ['if', ['!=', ['and', wb, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                [
                    'let*',
                    [[ob, i64, ['-', wb, 2]], [blen, i64, [load, i64, ['i64->ptr', ob], 8]]],
                    [
                        'if',
                        ['or', ['<=', blen, 0], ['!=', ['and', blen, 63], 0]],
                        [tailcall, "rt_w1d_sha256_mid_bad_blk"]
                    ],
                    [
                        'let*',
                        [[hp0, i64, ['hp-get']], [lim, i64, ['hl-get']], [nxt, i64, ['+', hp0, 56]]],
                        [
                            'if',
                            [
                                'or',
                                ['==', ['tc-load', sandbox], 2],
                                ['!=', ['tc-load', 'arena-depth'], 0],
                                ['u<', nxt, hp0],
                                ['u>', nxt, lim]
                            ],
                            [tailcall, "rt_w1d_sha256_midstate_slow", blk]
                        ],
                        ['hp-set', nxt],
                        [
                            'let',
                            [[op, ptr, ['i64->ptr', hp0]]],
                            [store, i64, op, 0, 14352],
                            [store, i64, op, 8, 32],
                            [store, i64, op, 48, 0],
                            [tailcall, "rt_w1d_sha256_midstate_raw", ['+', ob, 16], [shr, blen, 6], hp0]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Finalize SHA-256 from precomputed 32-byte midstate over `hdr || span[mp_i64..mp_i64+mlen)` with total byte length
%% `pfx + len(hdr) + mlen`, writing `out_len` (`1..32`) bytes into `out_obj + 16` and scrubbing stack scratch.
% local
xa_air_rt_w1d_sha256_from_mid_raw_routine() ->
    [
        [
            routine,
            "rt_w1d_sha256_from_mid_raw",
            [[st_p, i64], [hdr_obj, i64], [mp_i64, i64], [mlen, i64], [pfx, i64], [out_obj, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [scratch, ptr, [alloca, 160]],
                    [mblk, ptr, ['ptr+', scratch, 32]],
                    [sptr, ptr, ['i64->ptr', st_p]],
                    [hp, ptr, ['i64->ptr', ['+', hdr_obj, 16]]],
                    [hlen, i64, [load, i64, ['i64->ptr', hdr_obj], 8]],
                    [mp, ptr, ['i64->ptr', mp_i64]],
                    [olen, i64, [load, i64, ['i64->ptr', out_obj], 8]],
                    [tot_tail, i64, ['+', hlen, mlen]],
                    [tot_bits_be, i64, [bswap64, [shl, ['+', pfx, tot_tail], 3]]],
                    [shani, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0]],
                    [wipe_n, i64, 96]
                ],
                [store, i64, scratch, 0, [load, i64, sptr, 0]],
                [store, i64, scratch, 8, [load, i64, sptr, 8]],
                [store, i64, scratch, 16, [load, i64, sptr, 16]],
                [store, i64, scratch, 24, [load, i64, sptr, 24]],
                [
                    'if',
                    ['<', tot_tail, 56],
                    [
                        progn,
                        [store, i64, mblk, 0, 0],
                        [store, i64, mblk, 8, 0],
                        [store, i64, mblk, 16, 0],
                        [store, i64, mblk, 24, 0],
                        [store, i64, mblk, 32, 0],
                        [store, i64, mblk, 40, 0],
                        [store, i64, mblk, 48, 0],
                        [
                            'let',
                            [[i, i64, 0]],
                            [
                                while,
                                ['<=', ['+', i, 8], hlen],
                                [store, i64, mblk, i, [load, i64, hp, i]],
                                ['set!', i, ['+', i, 8]]
                            ],
                            [while, ['<', i, hlen], [store, i8, mblk, i, [load, i8, hp, i]], ['set!', i, ['+', i, 1]]]
                        ],
                        [
                            'let',
                            [[j, i64, 0], [dst, ptr, ['ptr+', mblk, hlen]]],
                            [
                                while,
                                ['<=', ['+', j, 8], mlen],
                                [store, i64, dst, j, [load, i64, mp, j]],
                                ['set!', j, ['+', j, 8]]
                            ],
                            [while, ['<', j, mlen], [store, i8, dst, j, [load, i8, mp, j]], ['set!', j, ['+', j, 1]]]
                        ],
                        [store, i8, mblk, tot_tail, [trunc, i8, 128]],
                        [store, i64, mblk, 56, tot_bits_be],
                        [
                            'if',
                            ['!=', shani, 0],
                            ['call-void', "rt_sha256_blocks_shani", scratch, ['+', ['ptr->i64', scratch], 32], 1],
                            ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', ['ptr->i64', scratch], 32], 1]
                        ]
                    ],
                    [
                        'let',
                        [[fill, i64, 0], [hpos, i64, 0], [mpos, i64, 0]],
                        ['set!', wipe_n, 160],
                        [
                            'if',
                            ['>=', hlen, 64],
                            [
                                'let',
                                [[nb, i64, [shr, hlen, 6]]],
                                [
                                    'if',
                                    ['!=', shani, 0],
                                    ['call-void', "rt_sha256_blocks_shani", scratch, ['+', hdr_obj, 16], nb],
                                    ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', hdr_obj, 16], nb]
                                ],
                                ['set!', hpos, [shl, nb, 6]]
                            ]
                        ],
                        [
                            'let',
                            [[hrem, i64, ['-', hlen, hpos]], [hsrc, ptr, ['ptr+', hp, hpos]], [hi, i64, 0]],
                            [while, ['<', hi, hrem], [store, i8, mblk, hi, [load, i8, hsrc, hi]], ['set!', hi, ['+', hi, 1]]],
                            ['set!', fill, hrem]
                        ],
                        [
                            'if',
                            ['>', fill, 0],
                            [
                                'let',
                                [[need, i64, ['-', 64, fill]]],
                                [
                                    'if',
                                    ['>=', mlen, need],
                                    [
                                        'let',
                                        [[k, i64, 0], [dst, ptr, ['ptr+', mblk, fill]]],
                                        [while, ['<', k, need], [store, i8, dst, k, [load, i8, mp, k]], ['set!', k, ['+', k, 1]]],
                                        [
                                            'if',
                                            ['!=', shani, 0],
                                            ['call-void', "rt_sha256_blocks_shani", scratch, ['+', ['ptr->i64', scratch], 32], 1],
                                            ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', ['ptr->i64', scratch], 32], 1]
                                        ],
                                        ['set!', fill, 0],
                                        ['set!', mpos, need]
                                    ],
                                    [
                                        'let',
                                        [[k, i64, 0], [dst, ptr, ['ptr+', mblk, fill]]],
                                        [while, ['<', k, mlen], [store, i8, dst, k, [load, i8, mp, k]], ['set!', k, ['+', k, 1]]],
                                        ['set!', fill, ['+', fill, mlen]],
                                        ['set!', mpos, mlen]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['>=', ['-', mlen, mpos], 64],
                            [
                                'let',
                                [[nb, i64, [shr, ['-', mlen, mpos], 6]]],
                                [
                                    'if',
                                    ['!=', shani, 0],
                                    ['call-void', "rt_sha256_blocks_shani", scratch, ['+', mp_i64, mpos], nb],
                                    ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', mp_i64, mpos], nb]
                                ],
                                ['set!', mpos, ['+', mpos, [shl, nb, 6]]]
                            ]
                        ],
                        [
                            'let',
                            [[mrem, i64, ['-', mlen, mpos]], [msrc, ptr, ['ptr+', mp, mpos]], [mi, i64, 0]],
                            [
                                while,
                                ['<', mi, mrem],
                                [store, i8, mblk, ['+', fill, mi], [load, i8, msrc, mi]],
                                ['set!', mi, ['+', mi, 1]]
                            ],
                            ['set!', fill, ['+', fill, mrem]]
                        ],
                        [store, i8, mblk, fill, [trunc, i8, 128]],
                        [
                            'let',
                            [[zi, i64, ['+', fill, 1]]],
                            [
                                'if',
                                ['>=', fill, 56],
                                [
                                    progn,
                                    [while, ['<', zi, 120], [store, i8, mblk, zi, [trunc, i8, 0]], ['set!', zi, ['+', zi, 1]]],
                                    [store, i64, mblk, 120, tot_bits_be],
                                    [
                                        'if',
                                        ['!=', shani, 0],
                                        ['call-void', "rt_sha256_blocks_shani", scratch, ['+', ['ptr->i64', scratch], 32], 2],
                                        ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', ['ptr->i64', scratch], 32], 2]
                                    ]
                                ],
                                [
                                    progn,
                                    [while, ['<', zi, 56], [store, i8, mblk, zi, [trunc, i8, 0]], ['set!', zi, ['+', zi, 1]]],
                                    [store, i64, mblk, 56, tot_bits_be],
                                    [
                                        'if',
                                        ['!=', shani, 0],
                                        ['call-void', "rt_sha256_blocks_shani", scratch, ['+', ['ptr->i64', scratch], 32], 1],
                                        ['call-void', "rt_w1d_sha256_blocks_scalar", scratch, ['+', ['ptr->i64', scratch], 32], 1]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[op, ptr, ['i64->ptr', ['+', out_obj, 16]]], [wi, i64, 0]],
                    [
                        while,
                        ['<=', ['+', wi, 4], olen],
                        [store, i32, op, wi, [bswap32, [load, i32, scratch, wi]]],
                        ['set!', wi, ['+', wi, 4]]
                    ],
                    [
                        'if',
                        ['<', wi, olen],
                        [
                            progn,
                            [store, i32, mblk, 0, [bswap32, [load, i32, scratch, wi]]],
                            [
                                'let',
                                [[bi, i64, 0], ['rem', i64, ['-', olen, wi]]],
                                [
                                    while,
                                    ['<', bi, 'rem'],
                                    [store, i8, op, ['+', wi, bi], [load, i8, mblk, bi]],
                                    ['set!', bi, ['+', bi, 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[base, i64, ['ptr->i64', scratch]], [zi, i64, 0]],
                    [
                        while,
                        ['<', zi, wipe_n],
                        ['store-rel', i64, ['i64->ptr', ['+', base, zi]], 0, 0],
                        ['set!', zi, ['+', zi, 8]]
                    ]
                ],
                [fence],
                [ret, ['i64->val', ['or', out_obj, 2]]]
            ]
        ]
    ].

%% Frameless tailcall entrypoint `bytes-sha256-from-midstate(st32, hdr, msg, prefix_bytes, out_len)` plus slow/error helpers.
% local
xa_air_rt_w1d_sha256_from_mid_builtin() ->
    [
        [
            routine,
            "rt_w1d_sha256_mid_bad_arg",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_fatal_str", [data, "rt_d_sha256_mid_bad_arg"]],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_sha256_from_mid_slow",
            [[st32, val], [hdr, val], [msg, val], [pfx_v, val], [olen_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[pfx, i64, [sar, ['val->i64', pfx_v], 3]], [olen, i64, [sar, ['val->i64', olen_v], 3]]],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [
                        'let',
                        [
                            [hl, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', hdr], 2]], 8]],
                            [ml, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', msg], 2]], 8]]
                        ],
                        ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', ['+', hl, ml], 8], 6]]]
                    ]
                ],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_str_alloc", olen]],
                        [os, i64, ['-', ['val->i64', st32], 2]],
                        [oh, i64, ['-', ['val->i64', hdr], 2]],
                        [om, i64, ['-', ['val->i64', msg], 2]],
                        [ml, i64, [load, i64, ['i64->ptr', om], 8]],
                        [oo, i64, ['-', ['val->i64', out], 2]]
                    ],
                    [tailcall, "rt_w1d_sha256_from_mid_raw", ['+', os, 16], oh, ['+', om, 16], ml, pfx, oo]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_sha256_from_midstate",
            [[st32, val], [hdr, val], [msg, val], [pfx_v, val], [olen_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [
                    [ws, i64, ['val->i64', st32]],
                    [wh, i64, ['val->i64', hdr]],
                    [wm, i64, ['val->i64', msg]],
                    [wp, i64, ['val->i64', pfx_v]],
                    [wo, i64, ['val->i64', olen_v]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', ws, 7], 2], ['!=', ['and', wh, 7], 2], ['!=', ['and', wm, 7], 2]],
                    [tailcall, "rt_w1d_err_not_str_val"]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wp, 7], 0], ['!=', ['and', wo, 7], 0]],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'let*',
                    [
                        [os0, i64, ['-', ws, 2]],
                        [oh0, i64, ['-', wh, 2]],
                        [om0, i64, ['-', wm, 2]],
                        [pfx, i64, [sar, wp, 3]],
                        [olen, i64, [sar, wo, 3]],
                        [hlen, i64, [load, i64, ['i64->ptr', oh0], 8]],
                        [mlen, i64, [load, i64, ['i64->ptr', om0], 8]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', [load, i64, ['i64->ptr', os0], 8], 32],
                            ['<', pfx, 0],
                            ['!=', ['and', pfx, 63], 0],
                            ['>', pfx, 72057594037927936],
                            ['<', olen, 1],
                            ['>', olen, 32],
                            ['>', ['+', hlen, mlen], 536870912]
                        ],
                        [tailcall, "rt_w1d_sha256_mid_bad_arg"]
                    ],
                    [
                        'let*',
                        [
                            [totb, i64, ['and', ['+', olen, 24], -8]],
                            [hp0, i64, ['hp-get']],
                            [lim, i64, ['hl-get']],
                            [nxt, i64, ['+', hp0, totb]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['==', ['tc-load', sandbox], 2],
                                ['!=', ['tc-load', 'arena-depth'], 0],
                                ['u<', nxt, hp0],
                                ['u>', nxt, lim]
                            ],
                            [tailcall, "rt_w1d_sha256_from_mid_slow", st32, hdr, msg, pfx_v, olen_v]
                        ],
                        ['hp-set', nxt],
                        [
                            'let',
                            [[op, ptr, ['i64->ptr', hp0]]],
                            [store, i64, op, 0, ['or', [shl, totb, 8], 16]],
                            [store, i64, op, 8, olen],
                            [store, i64, ['i64->ptr', nxt], -8, 0],
                            [tailcall, "rt_w1d_sha256_from_mid_raw", ['+', os0, 16], oh0, ['+', om0, 16], mlen, pfx, hp0]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Frameless tailcall entrypoint `bytes-sha256-slice(hdr, data, off, slen) -> str(32)` computing zero-copy
%% SHA-256(hdr || data[off..off+slen)) via the shared SHA-NI / scalar streaming core.
% local
xa_air_rt_w1d_sha256_slice_builtin() ->
    [
        [
            routine,
            "rt_w1d_sha256_slice_bad_arg",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_fatal_str", [data, "rt_d_sha256_slice_bad_arg"]],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_sha256_slice_slow",
            [[hdr, val], [data, val], [off_v, val], [slen_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[off, i64, [sar, ['val->i64', off_v], 3]], [slen, i64, [sar, ['val->i64', slen_v], 3]]],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [
                        'let',
                        [[hl, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', hdr], 2]], 8]]],
                        ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', ['+', hl, slen], 8], 6]]]
                    ]
                ],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_str_alloc", 32]],
                        [oh, i64, ['-', ['val->i64', hdr], 2]],
                        [od, i64, ['-', ['val->i64', data], 2]],
                        [oo, i64, ['-', ['val->i64', out], 2]]
                    ],
                    [
                        tailcall,
                        "rt_w1d_sha256_from_mid_raw",
                        ['val->i64', [data, "rt_d_sha_h0"]],
                        oh,
                        ['+', ['+', od, 16], off],
                        slen,
                        0,
                        oo
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_sha256_slice",
            [[hdr, val], [data, val], [off_v, val], [slen_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [
                    [wh, i64, ['val->i64', hdr]],
                    [wd, i64, ['val->i64', data]],
                    [wo, i64, ['val->i64', off_v]],
                    [wl, i64, ['val->i64', slen_v]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wh, 7], 2], ['!=', ['and', wd, 7], 2]],
                    [tailcall, "rt_w1d_err_not_str_val"]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wo, 7], 0], ['!=', ['and', wl, 7], 0]],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'let*',
                    [
                        [oh0, i64, ['-', wh, 2]],
                        [od0, i64, ['-', wd, 2]],
                        [off, i64, [sar, wo, 3]],
                        [slen, i64, [sar, wl, 3]],
                        [hlen, i64, [load, i64, ['i64->ptr', oh0], 8]],
                        [dlen, i64, [load, i64, ['i64->ptr', od0], 8]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', off, 0],
                            ['<', slen, 0],
                            ['>', off, dlen],
                            ['>', slen, ['-', dlen, off]],
                            ['>', ['+', hlen, slen], 536870912]
                        ],
                        [tailcall, "rt_w1d_sha256_slice_bad_arg"]
                    ],
                    [
                        'let*',
                        [[hp0, i64, ['hp-get']], [lim, i64, ['hl-get']], [nxt, i64, ['+', hp0, 56]]],
                        [
                            'if',
                            [
                                'or',
                                ['==', ['tc-load', sandbox], 2],
                                ['!=', ['tc-load', 'arena-depth'], 0],
                                ['u<', nxt, hp0],
                                ['u>', nxt, lim]
                            ],
                            [tailcall, "rt_w1d_sha256_slice_slow", hdr, data, off_v, slen_v]
                        ],
                        ['hp-set', nxt],
                        [
                            'let',
                            [[op, ptr, ['i64->ptr', hp0]]],
                            [store, i64, op, 0, 14352],
                            [store, i64, op, 8, 32],
                            [store, i64, op, 48, 0],
                            [
                                tailcall,
                                "rt_w1d_sha256_from_mid_raw",
                                ['val->i64', [data, "rt_d_sha_h0"]],
                                oh0,
                                ['+', ['+', od0, 16], off],
                                slen,
                                0,
                                hp0
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Sharded MADV_DONTDUMP cache acquisition and rollback helpers for QUIC v1 packet protection SecretSlots.
%% Bundle layout in SecretSlot `h`: `aead_key(16/32) || iv(12) || hp_key(16/32)` (44 B suite 1, 76 B suites 2..3).
% local
xa_air_rt_w1d_sslot_quic_cache() ->
    [
        [
            routine,
            "rt_w1d_sslot_gcm_abort",
            [[ep, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', ep, 0], [ret]],
            [
                'let',
                [[e, ptr, ['i64->ptr', ep]]],
                ['call-void', "rt_w1d_sslot_ent_lock", e],
                ['store-rel', i64, e, 0, 0],
                ['store-rel', i64, e, 16, 0],
                [
                    'let',
                    [[u, i64, ['-', [load, i64, e, 32], 1]]],
                    [store, i64, e, 32, u],
                    ['if', ['==', u, 0], ['call-void', "rt_w1d_sslot_ent_zero", e]]
                ],
                ['call-void', "rt_w1d_sslot_ent_unlock", e]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_quic_acquire",
            [[h, i64], [suite, i64], [fl, i64], [rawbuf, ptr], [info, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [store, i64, info, 0, 0],
            [store, i64, info, 8, 0],
            [store, i64, info, 16, 0],
            ['if', ['<=', h, 0], [ret, -1]],
            [
                'let*',
                [
                    [kl, i64, ['if', ['==', suite, 1], 16, 32]],
                    [want, i64, ['+', ['+', kl, 12], kl]],
                    [calg, i64, ['+', 30, suite]],
                    [idx, i64, ['and', h, 4095]],
                    [gen, i64, [shr, h, 12]],
                    [hdr, ptr, ['i64->ptr', [call, "rt_w1d_sslot_hdr"]]],
                    [tbl, i64, ['load-acq', i64, hdr, 8]],
                    [hasc, i64, 0],
                    [x64p, i64, 0]
                ],
                [
                    impl,
                    ['x86-64', [progn, ['set!', hasc, 1], ['set!', x64p, 1]]],
                    [aarch64, ['set!', hasc, 1]],
                    [portable, ['set!', hasc, 0]]
                ],
                ['if', ['or', ['<=', gen, 0], ['==', tbl, 0]], [ret, -1]],
                [
                    'let',
                    [[sp, ptr, ['i64->ptr', ['+', tbl, [shl, idx, 7]]]]],
                    [
                        'if',
                        [
                            'and',
                            ['or', ['==', suite, 1], ['==', suite, 2]],
                            ['and', ['!=', hasc, 0], ['!=', ['and', fl, 2], 0]]
                        ],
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
                                                    [ep, i64, ['+', sbase, [shl, ['and', ['+', ['+', h, calg], k], 15], 11]]],
                                                    [e, ptr, ['i64->ptr', ep]]
                                                ],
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
                                                        'if',
                                                        ['!=', st_p, 0],
                                                        [
                                                            'if',
                                                            ['==', [load, i64, sp, 0], gen],
                                                            [progn, [store, i64, info, 0, ep], [store, i64, info, 8, 2], [ret, 1]],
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
                                                                        ['==', [load, i64, e, 8], calg],
                                                                        ['and', ['==', [load, i64, e, 24], fl], ['==', ['load-acq', i64, e, 16], 2]]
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
                                                                        [ret, 1]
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
                                        ['if', ['!=', [call, "rt_w1d_sslot_meta_len", h], want], [ret, -1]],
                                        ['call-void', "rt_w1d_sslot_mark_shard", sh],
                                        ['set!', k, 0],
                                        [
                                            while,
                                            ['<', k, 4],
                                            [
                                                'let*',
                                                [
                                                    [ep, i64, ['+', sbase, [shl, ['and', ['+', ['+', h, calg], k], 15], 11]]],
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
                                                                [[got, i64, [call, "rt_w1d_sslot_read", h, rawbuf]]],
                                                                [
                                                                    'if',
                                                                    ['and', ['==', got, want], ['==', ['load-acq', i64, sp, 0], gen]],
                                                                    [
                                                                        progn,
                                                                        ['if', ['!=', [load, i64, e, 16], 0], ['call-void', "rt_w1d_sslot_ent_zero", e]],
                                                                        [store, i64, e, 8, calg],
                                                                        [store, i64, e, 24, fl],
                                                                        [store, i64, e, 32, 1],
                                                                        [memcpy, ['ptr+', e, 40], ['ptr+', rawbuf, kl], 12],
                                                                        [
                                                                            'if',
                                                                            ['or', ['==', suite, 2], ['==', x64p, 0]],
                                                                            [memcpy, ['ptr+', e, 1600], ['ptr+', rawbuf, ['+', kl, 12]], kl]
                                                                        ],
                                                                        ['store-rel', i64, e, 16, 1],
                                                                        ['store-rel', i64, e, 0, h],
                                                                        ['call-void', "rt_w1d_sslot_ent_unlock", e],
                                                                        [store, i64, info, 0, ep],
                                                                        [store, i64, info, 8, 1],
                                                                        [store, i64, info, 16, ['ptr->i64', rawbuf]],
                                                                        [ret, 1]
                                                                    ],
                                                                    [
                                                                        progn,
                                                                        ['call-void', "rt_w1d_aead_zero_buf", rawbuf, 96],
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
                        [[bp, i64, [call, "rt_w1d_sslot_borrow", h, want, rawbuf]]],
                        ['if', ['==', bp, 0], [ret, -1]],
                        [store, i64, info, 16, bp],
                        [ret, 1]
                    ]
                ]
            ]
        ]
    ].

%% RFC 9001 Section 5 header protection (AES-128/256-ECB & ChaCha20), AEAD slow dispatch, and RFC 9000 App A.3 PN.
% local
xa_air_rt_w1d_sslot_quic_ops() ->
    [
        [
            routine,
            "rt_w1d_sslot_quic_decode_pn",
            [[largest, i64], [trunc_pn, i64], [pn_len, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [exp_pn, i64, ['+', largest, 1]],
                    [pn_win, i64, [shl, 1, [shl, pn_len, 3]]],
                    [pn_hwin, i64, [shr, pn_win, 1]],
                    [pn_mask, i64, ['-', pn_win, 1]],
                    [lim, i64, [shl, 1, 62]],
                    [cand, i64, ['or', ['and', exp_pn, ['xor', pn_mask, -1]], ['and', trunc_pn, pn_mask]]]
                ],
                [
                    'if',
                    ['and', ['<=', cand, ['-', exp_pn, pn_hwin]], ['<', cand, ['-', lim, pn_win]]],
                    [ret, ['+', cand, pn_win]]
                ],
                [
                    'if',
                    ['and', ['>', cand, ['+', exp_pn, pn_hwin]], ['>=', cand, pn_win]],
                    [ret, ['-', cand, pn_win]]
                ],
                [ret, cand]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_quic_hp",
            [[suite, i64], [fl, i64], [hpp, i64], [cep, i64], [cmode, i64], [samplep, i64], [maskp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['==', suite, 1],
                [
                    'let',
                    [[c5, i64, 0]],
                    [impl, ['x86-64', ['set!', c5, 1]], [portable, ['set!', c5, 0]]],
                    [
                        'if',
                        ['and', ['!=', ['and', fl, 2], 0], ['!=', c5, 0], ['!=', cep, 0]],
                        [
                            'let',
                            [[ctx, ptr, [alloca, 40]]],
                            [store, i64, ctx, 0, hpp],
                            [store, i64, ctx, 8, samplep],
                            [store, i64, ctx, 16, maskp],
                            [store, i64, ctx, 24, ['+', cep, 1536]],
                            [store, i64, ctx, 32, cmode],
                            [call, "rt_aead_aes128_ecb_hw", ['ptr->i64', ctx]],
                            [ret]
                        ]
                    ],
                    [
                        'let',
                        [[kp_use, i64, ['if', ['and', ['!=', cep, 0], ['==', cmode, 2]], ['+', cep, 1600], hpp]]],
                        [
                            'if',
                            ['!=', ['and', fl, 2], 0],
                            [
                                'let',
                                [[ctx, ptr, [alloca, 40]]],
                                [store, i64, ctx, 0, kp_use],
                                [store, i64, ctx, 8, samplep],
                                [store, i64, ctx, 16, maskp],
                                [store, i64, ctx, 24, 0],
                                [store, i64, ctx, 32, 0],
                                [call, "rt_aead_aes128_ecb_hw", ['ptr->i64', ctx]]
                            ],
                            [
                                progn,
                                ['call-void', "rt_w1d_aes_ecb_enc_sw_run", kp_use, 10, samplep, maskp],
                                ['call-void', "rt_w1d_aes_scrub_stack"]
                            ]
                        ]
                    ],
                    [ret]
                ]
            ],
            [
                'if',
                ['==', suite, 2],
                [
                    'let',
                    [[kp_use, i64, ['if', ['and', ['!=', cep, 0], ['==', cmode, 2]], ['+', cep, 1600], hpp]]],
                    [
                        'if',
                        ['!=', ['and', fl, 2], 0],
                        [
                            'let',
                            [[ctx, ptr, [alloca, 40]]],
                            [store, i64, ctx, 0, kp_use],
                            [store, i64, ctx, 8, samplep],
                            [store, i64, ctx, 16, maskp],
                            [store, i64, ctx, 24, 14],
                            [store, i64, ctx, 32, 0],
                            [call, "rt_aead_aes_ecb_hw", ['ptr->i64', ctx]]
                        ],
                        [
                            progn,
                            ['call-void', "rt_w1d_aes_ecb_enc_sw_run", kp_use, 14, samplep, maskp],
                            ['call-void', "rt_w1d_aes_scrub_stack"]
                        ]
                    ],
                    [ret]
                ]
            ],
            [
                'let*',
                [[ctr, i64, [zext, i64, [load, i32, ['i64->ptr', samplep], 0]]], [blk, ptr, [alloca, 64]]],
                ['call-void', "rt_w1d_chacha20_block_sw", hpp, ['+', samplep, 4], ctr, blk],
                [store, i64, ['i64->ptr', maskp], 0, [load, i64, blk, 0]],
                ['call-void', "rt_w1d_aead_zero_buf", blk, 64]
            ]
        ],
        [
            routine,
            "rt_w1d_sslot_quic_aead",
            [
                [suite, i64],
                [fl, i64],
                [kp, i64],
                [cep, i64],
                [cmode, i64],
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
            [attrs, noguard],
            [
                'if',
                ['or', ['==', suite, 1], ['==', suite, 2]],
                [
                    'let',
                    [[ctx, ptr, [alloca, 112]]],
                    [store, i64, ctx, 0, kp],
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
                        'if',
                        ['!=', ['and', fl, 2], 0],
                        [
                            'if',
                            ['==', suite, 1],
                            [ret, [call, "rt_aead_aes128_gcm_hw", ['ptr->i64', ctx]]],
                            [ret, [call, "rt_aead_aes256_gcm_hw", ['ptr->i64', ctx]]]
                        ],
                        [ret, [call, "rt_w1d_aes_gcm_sw", ctx, ['if', ['==', suite, 1], 10, 14]]]
                    ]
                ]
            ],
            [
                'if',
                ['!=', ['and', fl, 68], 0],
                [
                    'let',
                    [[ctx, ptr, [alloca, 88]]],
                    ['call-void', "rt_w1d_cc_ctx_init", ctx, kp, np, ap, alen],
                    [ret, [call, "rt_w1d_cc_aead_hw", ctx, ip, plen, op, isdec]]
                ]
            ],
            [
                'let',
                [[otk, ptr, [alloca, 64]], [ok, i64, 0]],
                ['call-void', "rt_w1d_chacha20_block_sw", kp, np, 0, otk],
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
                ],
                ['call-void', "rt_w1d_aead_zero_buf", otk, 64],
                [ret, ok]
            ]
        ]
    ].

%% Raw-pointer QUIC v1 packet seal executor (`rt_w1d_sslot_quic_seal_exec`).
% local
xa_air_rt_w1d_sslot_quic_seal_exec() ->
    [
        [
            routine,
            "rt_w1d_sslot_quic_seal_exec",
            [
                [suite, i64],
                [h, i64],
                [pn, i64],
                [pn_off, i64],
                [pn_len, i64],
                [ip, i64],
                [pt_len, i64],
                [op, i64]
            ],
            '->',
            [i64],
            [attrs, noguard, noinline],
            [
                'let*',
                [
                    [fl, i64, [call, "rt_w1d_aead_hw_flags"]],
                    [rawbuf, ptr, [alloca, 96]],
                    [info, ptr, [alloca, 24]],
                    [acq, i64, [call, "rt_w1d_sslot_quic_acquire", h, suite, fl, rawbuf, info]]
                ],
                ['if', ['<', acq, 0], [ret, -1]],
                [
                    'let*',
                    [
                        [cep, i64, [load, i64, info, 0]],
                        [cmode, i64, [load, i64, info, 8]],
                        [basep, i64, [load, i64, info, 16]],
                        [kl, i64, ['if', ['==', suite, 1], 16, 32]],
                        [kp, i64, ['if', ['==', cmode, 2], 0, basep]],
                        [ivp, i64, ['if', ['==', cmode, 2], ['+', cep, 40], ['+', basep, kl]]],
                        [hpp, i64, ['if', ['==', cmode, 2], ['+', cep, 1600], ['+', basep, ['+', kl, 12]]]],
                        [hdr_len, i64, ['+', pn_off, pn_len]],
                        [optr, ptr, ['i64->ptr', op]],
                        [iv, ptr, ['i64->ptr', ivp]],
                        [b0, i64, ['or', ['and', [zext, i64, [load, i8, optr, 0]], 252], ['-', pn_len, 1]]],
                        [nonce, ptr, [alloca, 16]],
                        [mask, ptr, [alloca, 16]],
                        [ok, i64, 0],
                        [mc, i64, 0]
                    ],
                    [store, i8, optr, 0, [trunc, i8, b0]],
                    [
                        'if',
                        ['==', pn_len, 4],
                        [store, i32, ['i64->ptr', ['+', op, pn_off]], 0, [bswap32, [trunc, i32, pn]]],
                        [
                            'let',
                            [[j, i64, 0]],
                            [
                                while,
                                ['<', j, pn_len],
                                [
                                    store,
                                    i8,
                                    ['i64->ptr', ['+', op, ['+', pn_off, j]]],
                                    0,
                                    [trunc, i8, ['and', [shr, pn, [shl, ['-', ['-', pn_len, 1], j], 3]], 255]]
                                ],
                                ['set!', j, ['+', j, 1]]
                            ]
                        ]
                    ],
                    [store, i32, nonce, 0, [load, i32, iv, 0]],
                    [
                        store,
                        i32,
                        nonce,
                        4,
                        [
                            trunc,
                            i32,
                            ['xor', [zext, i64, [load, i32, iv, 4]], [zext, i64, [bswap32, [trunc, i32, [shr, pn, 32]]]]]
                        ]
                    ],
                    [
                        store,
                        i32,
                        nonce,
                        8,
                        [trunc, i32, ['xor', [zext, i64, [load, i32, iv, 8]], [zext, i64, [bswap32, [trunc, i32, pn]]]]]
                    ],
                    [
                        'if',
                        ['and', ['or', ['==', suite, 1], ['==', suite, 2]], ['!=', ['and', fl, 2], 0]],
                        [
                            'let',
                            [[ctx, ptr, [alloca, 112]]],
                            [store, i64, ctx, 0, kp],
                            [store, i64, ctx, 8, ['ptr->i64', nonce]],
                            [store, i64, ctx, 16, op],
                            [store, i64, ctx, 24, hdr_len],
                            [store, i64, ctx, 32, ip],
                            [store, i64, ctx, 40, pt_len],
                            [store, i64, ctx, 48, ['+', op, hdr_len]],
                            [store, i64, ctx, 56, ['+', op, ['+', hdr_len, pt_len]]],
                            [store, i64, ctx, 64, 0],
                            [store, i64, ctx, 72, fl],
                            [store, i64, ctx, 80, 12],
                            [store, i64, ctx, 88, cep],
                            [store, i64, ctx, 96, cmode],
                            [store, i64, ctx, 104, 0],
                            [
                                'set!',
                                ok,
                                [
                                    'if',
                                    ['==', suite, 1],
                                    [call, "rt_aead_aes128_gcm_hw", ['ptr->i64', ctx]],
                                    [call, "rt_aead_aes256_gcm_hw", ['ptr->i64', ctx]]
                                ]
                            ]
                        ],
                        [
                            'set!',
                            ok,
                            [
                                call,
                                "rt_w1d_sslot_quic_aead",
                                suite,
                                fl,
                                kp,
                                cep,
                                cmode,
                                ['ptr->i64', nonce],
                                op,
                                hdr_len,
                                ip,
                                pt_len,
                                ['+', op, hdr_len],
                                ['+', op, ['+', hdr_len, pt_len]],
                                0
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', ok, 1],
                        [
                            'let',
                            [[b0_mask, i64, ['-', 31, ['and', [shr, b0, 3], 16]]], [c5, i64, 0]],
                            [impl, ['x86-64', ['set!', c5, 1]], [portable, ['set!', c5, 0]]],
                            [
                                'if',
                                [
                                    'and',
                                    ['==', suite, 1],
                                    ['and', ['!=', ['and', fl, 2], 0], ['and', ['!=', c5, 0], ['!=', cep, 0]]]
                                ],
                                [
                                    'let',
                                    [[ectx, ptr, [alloca, 40]]],
                                    [store, i64, ectx, 0, hpp],
                                    [store, i64, ectx, 8, ['+', op, ['+', pn_off, 4]]],
                                    [store, i64, ectx, 16, ['ptr->i64', mask]],
                                    [store, i64, ectx, 24, ['+', cep, 1536]],
                                    [store, i64, ectx, 32, cmode],
                                    [call, "rt_aead_aes128_ecb_hw", ['ptr->i64', ectx]]
                                ],
                                [
                                    'call-void',
                                    "rt_w1d_sslot_quic_hp",
                                    suite,
                                    fl,
                                    hpp,
                                    cep,
                                    cmode,
                                    ['+', op, ['+', pn_off, 4]],
                                    ['ptr->i64', mask]
                                ]
                            ],
                            [store, i8, optr, 0, [trunc, i8, ['xor', b0, ['and', [zext, i64, [load, i8, mask, 0]], b0_mask]]]],
                            [
                                'if',
                                ['==', pn_len, 4],
                                [
                                    'let',
                                    [[pptr, ptr, ['i64->ptr', ['+', op, pn_off]]]],
                                    [
                                        store,
                                        i32,
                                        pptr,
                                        0,
                                        [trunc, i32, ['xor', [zext, i64, [load, i32, pptr, 0]], [zext, i64, [load, i32, mask, 1]]]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[j, i64, 0]],
                                    [
                                        while,
                                        ['<', j, pn_len],
                                        [
                                            'let*',
                                            [
                                                [pptr, ptr, ['i64->ptr', ['+', op, ['+', pn_off, j]]]],
                                                [cur, i64, [zext, i64, [load, i8, pptr, 0]]]
                                            ],
                                            [store, i8, pptr, 0, [trunc, i8, ['xor', cur, [zext, i64, [load, i8, mask, ['+', 1, j]]]]]]
                                        ],
                                        ['set!', j, ['+', j, 1]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        impl,
                        [wasm32, [progn]],
                        [portable, ['set!', mc, [load, i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0]]]
                    ],
                    [
                        'if',
                        ['and', ['!=', cep, 0], ['or', ['!=', cmode, 2], ['!=', mc, 0]]],
                        [
                            'if',
                            ['and', ['==', cmode, 1], ['!=', ok, 1]],
                            ['call-void', "rt_w1d_sslot_gcm_abort", cep],
                            ['call-void', "rt_w1d_sslot_gcm_release", cep, cmode]
                        ]
                    ],
                    ['if', ['==', basep, ['ptr->i64', rawbuf]], ['call-void', "rt_w1d_aead_zero_buf", rawbuf, 96]],
                    ['store-rel', i64, nonce, 0, 0],
                    ['store-rel', i64, nonce, 8, 0],
                    ['store-rel', i64, mask, 0, 0],
                    ['store-rel', i64, mask, 8, 0],
                    [ret, ok]
                ]
            ]
        ]
    ].

%% Zero-allocation QUIC v1 packet seal builtin entrypoints (`secret-slot-quic-1rtt-seal-into`).
% local
xa_air_rt_w1d_sslot_quic_seal_into() ->
    [
        [
            routine,
            "rt_w1d_sslot_quic_seal_into",
            [
                [affine, i64],
                [pkt, val],
                [suitev, val],
                [hv, val],
                [pnv, val],
                [pnoffv, val],
                [pnlenv, val],
                [pt, val],
                [ptlenv, val]
            ],
            '->',
            [val],
            [
                'let',
                [
                    [dw, i64, ['val->i64', pkt]],
                    [sw, i64, ['val->i64', pt]],
                    [ws, i64, ['val->i64', suitev]],
                    [wh, i64, ['val->i64', hv]],
                    [wo, i64, ['val->i64', pnoffv]],
                    [wl, i64, ['val->i64', pnlenv]],
                    [wpl, i64, ['val->i64', ptlenv]]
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
                    ['!=', ['and', ['or', ['or', ws, wh], ['or', ['or', wo, wl], wpl]], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [pn, i64, [call, "rt_w1d_val_to_i64", pnv]],
                        [suite, i64, [sar, ws, 3]],
                        [h, i64, [sar, wh, 3]],
                        [pn_off, i64, [sar, wo, 3]],
                        [pn_len, i64, [sar, wl, 3]],
                        [pt_len, i64, [sar, wpl, 3]],
                        [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                        [srclen, i64, [load, i64, ['i64->ptr', sw], 3]],
                        [same, i64, ['if', ['==', dw, sw], 1, 0]],
                        [u32lim, i64, [shl, 1, 32]]
                    ],
                    [
                        'if',
                        ['or', ['<', suite, 1], ['>', suite, 3], ['<', pn, 0], ['>=', pn, [shl, 1, 62]]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', pn_off, 1],
                            ['<', pn_len, 1],
                            ['>', pn_len, 4],
                            ['<', pt_len, 0],
                            ['<', ['+', pn_len, pt_len], 4]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        'if',
                        ['or', ['>=', pt_len, u32lim], ['>', pn_off, ['-', dlen, pn_len]]],
                        [
                            'if',
                            ['>=', pt_len, u32lim],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_too_long"]], [ret, [nil]]],
                            [tailcall, "rt_prim_oob_val"]
                        ]
                    ],
                    [
                        'let',
                        [[hdr_len, i64, ['+', pn_off, pn_len]]],
                        [
                            'if',
                            ['>=', hdr_len, u32lim],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_too_long"]], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['or', ['<', ['-', dlen, hdr_len], 16], ['>', pt_len, ['-', ['-', dlen, hdr_len], 16]]],
                            [tailcall, "rt_prim_oob_val"]
                        ],
                        [
                            'if',
                            ['==', same, 0],
                            ['if', ['>', pt_len, srclen], [tailcall, "rt_prim_oob_val"]],
                            ['if', ['>', pt_len, ['-', srclen, hdr_len]], [tailcall, "rt_prim_oob_val"]]
                        ],
                        [
                            'let',
                            [
                                [sb, i64, ['tc-load', sandbox]],
                                [reuse, i64, 0],
                                [obj, i64, 0],
                                [dobj, i64, ['-', ['val->i64', pkt], 5]]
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
                                        ['+', 2, [shr, ['+', hdr_len, pt_len], 4]],
                                        ['if', ['==', reuse, 0], [shr, ['and', ['+', dlen, 23], -8], 6], 0]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['==', reuse, 1],
                                ['set!', obj, ['-', ['val->i64', pkt], 5]],
                                [
                                    'let',
                                    [[total, i64, ['and', ['+', dlen, 23], -8]]],
                                    ['set!', obj, [call, "rt_alloc", total]],
                                    [
                                        'let',
                                        [[dsrc, i64, ['-', ['val->i64', pkt], 5]]],
                                        [memcpy, ['i64->ptr', ['+', obj, 8]], ['i64->ptr', ['+', dsrc, 8]], ['-', total, 8]],
                                        [store, i64, ['i64->ptr', obj], 0, ['and', [load, i64, ['i64->ptr', dsrc], 0], -5]]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [res, val, ['i64->val', ['or', obj, 5]]],
                                    [ip, i64, ['+', ['+', ['val->i64', pt], 11], ['if', ['==', same, 1], hdr_len, 0]]],
                                    [op, i64, ['+', ['val->i64', res], 11]],
                                    [rc, i64, [call, "rt_w1d_sslot_quic_seal_exec", suite, h, pn, pn_off, pn_len, ip, pt_len, op]]
                                ],
                                [
                                    'if',
                                    ['!=', rc, 1],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['==', rc, 0],
                                            ['call-void', "rt_w1d_sslot_zero_bytes", ['i64->ptr', op], ['+', hdr_len, ['+', pt_len, 16]]]
                                        ],
                                        ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]],
                                        [ret, [nil]]
                                    ]
                                ],
                                [ret, res]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_quic_1rtt_seal_into",
            [[pkt, val], [suite, val], [h, val], [pn, val], [pnoff, val], [pnlen, val], [pt, val], [ptlen, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_sslot_quic_seal_into", 0, pkt, suite, h, pn, pnoff, pnlen, pt, ptlen]
        ],
        [
            routine,
            "rt_fbip_secret_slot_quic_1rtt_seal_into",
            [[pkt, val], [suite, val], [h, val], [pn, val], [pnoff, val], [pnlen, val], [pt, val], [ptlen, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_sslot_quic_seal_into", 1, pkt, suite, h, pn, pnoff, pnlen, pt, ptlen]
        ]
    ].

%% Raw-pointer QUIC v1 packet open executor (`rt_w1d_sslot_quic_open_exec`).
% local
xa_air_rt_w1d_sslot_quic_open_exec() ->
    [
        [
            routine,
            "rt_w1d_sslot_quic_open_exec",
            [[suite, i64], [h, i64], [largest, i64], [pn_off, i64], [sp, i64], [op, i64], [pkt_len, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline],
            [
                'let*',
                [
                    [fl, i64, [call, "rt_w1d_aead_hw_flags"]],
                    [rawbuf, ptr, [alloca, 96]],
                    [info, ptr, [alloca, 24]],
                    [acq, i64, [call, "rt_w1d_sslot_quic_acquire", h, suite, fl, rawbuf, info]]
                ],
                ['if', ['<', acq, 0], [ret, -1]],
                [
                    'let*',
                    [
                        [cep, i64, [load, i64, info, 0]],
                        [cmode, i64, [load, i64, info, 8]],
                        [basep, i64, [load, i64, info, 16]],
                        [kl, i64, ['if', ['==', suite, 1], 16, 32]],
                        [kp, i64, ['if', ['==', cmode, 2], 0, basep]],
                        [ivp, i64, ['if', ['==', cmode, 2], ['+', cep, 40], ['+', basep, kl]]],
                        [hpp, i64, ['if', ['==', cmode, 2], ['+', cep, 1600], ['+', basep, ['+', kl, 12]]]],
                        [nonce, ptr, [alloca, 16]],
                        [mask, ptr, [alloca, 16]],
                        [sptr, ptr, ['i64->ptr', sp]],
                        [optr, ptr, ['i64->ptr', op]],
                        [iv, ptr, ['i64->ptr', ivp]],
                        [c5, i64, 0]
                    ],
                    [impl, ['x86-64', ['set!', c5, 1]], [portable, ['set!', c5, 0]]],
                    [
                        'if',
                        [
                            'and',
                            ['==', suite, 1],
                            ['and', ['!=', ['and', fl, 2], 0], ['and', ['!=', c5, 0], ['!=', cep, 0]]]
                        ],
                        [
                            'let',
                            [[ectx, ptr, [alloca, 40]]],
                            [store, i64, ectx, 0, hpp],
                            [store, i64, ectx, 8, ['+', sp, ['+', pn_off, 4]]],
                            [store, i64, ectx, 16, ['ptr->i64', mask]],
                            [store, i64, ectx, 24, ['+', cep, 1536]],
                            [store, i64, ectx, 32, cmode],
                            [call, "rt_aead_aes128_ecb_hw", ['ptr->i64', ectx]]
                        ],
                        [
                            'call-void',
                            "rt_w1d_sslot_quic_hp",
                            suite,
                            fl,
                            hpp,
                            cep,
                            cmode,
                            ['+', sp, ['+', pn_off, 4]],
                            ['ptr->i64', mask]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [prot_b0, i64, [zext, i64, [load, i8, sptr, 0]]],
                            [b0_mask, i64, ['-', 31, ['and', [shr, prot_b0, 3], 16]]],
                            [b0, i64, ['xor', prot_b0, ['and', [zext, i64, [load, i8, mask, 0]], b0_mask]]],
                            [pn_len, i64, ['+', ['and', b0, 3], 1]],
                            [hdr_len, i64, ['+', pn_off, pn_len]],
                            [pt_len, i64, ['-', ['-', pkt_len, hdr_len], 16]],
                            [trunc_pn, i64, 0]
                        ],
                        [
                            'if',
                            ['and', ['!=', op, sp], ['>', pn_off, 1]],
                            [memcpy, ['i64->ptr', ['+', op, 1]], ['i64->ptr', ['+', sp, 1]], ['-', pn_off, 1]]
                        ],
                        [store, i8, optr, 0, [trunc, i8, b0]],
                        [
                            'if',
                            ['==', pn_len, 4],
                            [
                                'let',
                                [
                                    [
                                        pnb32,
                                        i32,
                                        [
                                            trunc,
                                            i32,
                                            [
                                                'xor',
                                                [zext, i64, [load, i32, ['i64->ptr', ['+', sp, pn_off]], 0]],
                                                [zext, i64, [load, i32, mask, 1]]
                                            ]
                                        ]
                                    ]
                                ],
                                [store, i32, ['i64->ptr', ['+', op, pn_off]], 0, pnb32],
                                ['set!', trunc_pn, [zext, i64, [bswap32, pnb32]]]
                            ],
                            [
                                'let',
                                [[j, i64, 0]],
                                [
                                    while,
                                    ['<', j, pn_len],
                                    [
                                        'let',
                                        [
                                            [
                                                pnb,
                                                i64,
                                                [
                                                    'xor',
                                                    [zext, i64, [load, i8, ['i64->ptr', ['+', sp, ['+', pn_off, j]]], 0]],
                                                    [zext, i64, [load, i8, mask, ['+', 1, j]]]
                                                ]
                                            ]
                                        ],
                                        ['set!', trunc_pn, ['or', [shl, trunc_pn, 8], pnb]],
                                        [store, i8, ['i64->ptr', ['+', op, ['+', pn_off, j]]], 0, [trunc, i8, pnb]]
                                    ],
                                    ['set!', j, ['+', j, 1]]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [full_pn, i64, [call, "rt_w1d_sslot_quic_decode_pn", largest, trunc_pn, pn_len]],
                                [ok, i64, 0],
                                [aead_ran, i64, 0],
                                [mc, i64, 0]
                            ],
                            [
                                'if',
                                ['and', ['>=', full_pn, 0], ['<', full_pn, [shl, 1, 62]]],
                                [
                                    progn,
                                    [store, i32, nonce, 0, [load, i32, iv, 0]],
                                    [
                                        store,
                                        i32,
                                        nonce,
                                        4,
                                        [
                                            trunc,
                                            i32,
                                            ['xor', [zext, i64, [load, i32, iv, 4]], [zext, i64, [bswap32, [trunc, i32, [shr, full_pn, 32]]]]]
                                        ]
                                    ],
                                    [
                                        store,
                                        i32,
                                        nonce,
                                        8,
                                        [
                                            trunc,
                                            i32,
                                            ['xor', [zext, i64, [load, i32, iv, 8]], [zext, i64, [bswap32, [trunc, i32, full_pn]]]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['and', ['or', ['==', suite, 1], ['==', suite, 2]], ['!=', ['and', fl, 2], 0]],
                                        [
                                            'let',
                                            [[ctx, ptr, [alloca, 112]]],
                                            [store, i64, ctx, 0, kp],
                                            [store, i64, ctx, 8, ['ptr->i64', nonce]],
                                            [store, i64, ctx, 16, op],
                                            [store, i64, ctx, 24, hdr_len],
                                            [store, i64, ctx, 32, ['+', sp, hdr_len]],
                                            [store, i64, ctx, 40, pt_len],
                                            [store, i64, ctx, 48, ['+', op, hdr_len]],
                                            [store, i64, ctx, 56, ['+', sp, ['+', hdr_len, pt_len]]],
                                            [store, i64, ctx, 64, 1],
                                            [store, i64, ctx, 72, fl],
                                            [store, i64, ctx, 80, 12],
                                            [store, i64, ctx, 88, cep],
                                            [store, i64, ctx, 96, cmode],
                                            [store, i64, ctx, 104, 0],
                                            [
                                                'set!',
                                                ok,
                                                [
                                                    'if',
                                                    ['==', suite, 1],
                                                    [call, "rt_aead_aes128_gcm_hw", ['ptr->i64', ctx]],
                                                    [call, "rt_aead_aes256_gcm_hw", ['ptr->i64', ctx]]
                                                ]
                                            ]
                                        ],
                                        [
                                            'set!',
                                            ok,
                                            [
                                                call,
                                                "rt_w1d_sslot_quic_aead",
                                                suite,
                                                fl,
                                                kp,
                                                cep,
                                                cmode,
                                                ['ptr->i64', nonce],
                                                op,
                                                hdr_len,
                                                ['+', sp, hdr_len],
                                                pt_len,
                                                ['+', op, hdr_len],
                                                ['+', sp, ['+', hdr_len, pt_len]],
                                                1
                                            ]
                                        ]
                                    ],
                                    ['set!', aead_ran, 1]
                                ]
                            ],
                            [
                                impl,
                                [wasm32, [progn]],
                                [portable, ['set!', mc, [load, i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0]]]
                            ],
                            [
                                'if',
                                ['and', ['!=', cep, 0], ['or', ['!=', cmode, 2], ['!=', mc, 0]]],
                                [
                                    'if',
                                    ['and', ['==', cmode, 1], ['==', aead_ran, 0]],
                                    ['call-void', "rt_w1d_sslot_gcm_abort", cep],
                                    ['call-void', "rt_w1d_sslot_gcm_release", cep, cmode]
                                ]
                            ],
                            ['if', ['==', basep, ['ptr->i64', rawbuf]], ['call-void', "rt_w1d_aead_zero_buf", rawbuf, 96]],
                            ['store-rel', i64, nonce, 0, 0],
                            ['store-rel', i64, nonce, 8, 0],
                            ['store-rel', i64, mask, 0, 0],
                            ['store-rel', i64, mask, 8, 0],
                            [
                                'if',
                                ['==', ok, 1],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', op, ['-', pkt_len, 16]]], 0, full_pn],
                                    [store, i32, ['i64->ptr', ['+', op, ['-', pkt_len, 8]]], 0, [trunc, i32, hdr_len]],
                                    [store, i32, ['i64->ptr', ['+', op, ['-', pkt_len, 4]]], 0, [trunc, i32, pt_len]],
                                    [ret, 1]
                                ]
                            ],
                            ['call-void', "rt_w1d_sslot_zero_bytes", optr, pkt_len],
                            [ret, 0]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Zero-allocation QUIC v1 packet open builtin entrypoints (`secret-slot-quic-1rtt-open-into`).
% local
xa_air_rt_w1d_sslot_quic_open_into() ->
    [
        [
            routine,
            "rt_w1d_sslot_quic_open_into",
            [
                [affine, i64],
                [dst, val],
                [suitev, val],
                [hv, val],
                [largestv, val],
                [pnoffv, val],
                [pkt, val],
                [pktlenv, val]
            ],
            '->',
            [val],
            [
                'let',
                [
                    [dw, i64, ['val->i64', dst]],
                    [sw, i64, ['val->i64', pkt]],
                    [ws, i64, ['val->i64', suitev]],
                    [wh, i64, ['val->i64', hv]],
                    [wo, i64, ['val->i64', pnoffv]],
                    [wl, i64, ['val->i64', pktlenv]]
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
                    ['!=', ['and', ['or', ['or', ws, wh], ['or', wo, wl]], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [largest, i64, [call, "rt_w1d_val_to_i64", largestv]],
                        [suite, i64, [sar, ws, 3]],
                        [h, i64, [sar, wh, 3]],
                        [pn_off, i64, [sar, wo, 3]],
                        [pkt_len, i64, [sar, wl, 3]],
                        [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                        [srclen, i64, [load, i64, ['i64->ptr', sw], 3]],
                        [u32lim, i64, [shl, 1, 32]]
                    ],
                    [
                        'if',
                        ['or', ['<', suite, 1], ['>', suite, 3], ['<', largest, -1], ['>=', largest, [shl, 1, 62]]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['or', ['<', pn_off, 1], ['<', pkt_len, 0], ['>', pkt_len, srclen], ['>', pkt_len, dlen]],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        'if',
                        ['or', ['>=', pn_off, ['-', u32lim, 4]], ['>=', pkt_len, u32lim]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_aead_too_long"]], [ret, [nil]]]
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
                            ['or', ['<', pkt_len, 21], ['>', pn_off, ['-', pkt_len, 20]]],
                            [
                                progn,
                                [
                                    'if',
                                    ['and', ['==', reuse, 1], ['>', pkt_len, 0]],
                                    ['call-void', "rt_w1d_sslot_zero_bytes", ['i64->ptr', ['+', ['val->i64', dst], 11]], pkt_len]
                                ],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'if',
                            ['==', sb, 2],
                            [
                                'call-void',
                                "rt_w1d_sb_charge",
                                [
                                    '+',
                                    ['+', 2, [shr, pkt_len, 4]],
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
                                [sp, i64, ['+', ['val->i64', pkt], 11]],
                                [op, i64, ['+', ['val->i64', res], 11]],
                                [rc, i64, [call, "rt_w1d_sslot_quic_open_exec", suite, h, largest, pn_off, sp, op, pkt_len]]
                            ],
                            ['if', ['<', rc, 0], [progn, ['call-void', "rt_fatal_str", [data, "rt_d_sslot_bad"]], [ret, [nil]]]],
                            ['if', ['==', rc, 1], [ret, res]],
                            [ret, [nil]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_secret_slot_quic_1rtt_open_into",
            [[dst, val], [suite, val], [h, val], [largest, val], [pnoff, val], [pkt, val], [pktlen, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_sslot_quic_open_into", 0, dst, suite, h, largest, pnoff, pkt, pktlen]
        ],
        [
            routine,
            "rt_fbip_secret_slot_quic_1rtt_open_into",
            [[dst, val], [suite, val], [h, val], [largest, val], [pnoff, val], [pkt, val], [pktlen, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_sslot_quic_open_into", 1, dst, suite, h, largest, pnoff, pkt, pktlen]
        ]
    ].

%% Complete keyed HMAC-SHA256, SHA-256 midstate & QUIC 1-RTT routine list merged into `xa-air-rt-w1d-routines`.
xa_air_rt_w1d_hmac_routines() ->
    xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_hmac_init_raw_routine(),
            xa_air_rt_w1d_hmac_init_builtin(),
            xa_air_rt_w1d_hmac_mac_raw_routine(),
            xa_air_rt_w1d_hmac_mac_builtin(),
            xa_air_rt_w1d_sha256_midstate_routines(),
            xa_air_rt_w1d_sha256_from_mid_raw_routine(),
            xa_air_rt_w1d_sha256_from_mid_builtin(),
            xa_air_rt_w1d_sha256_slice_builtin(),
            xa_air_rt_w1d_sslot_quic_cache(),
            xa_air_rt_w1d_sslot_quic_ops(),
            xa_air_rt_w1d_sslot_quic_seal_exec(),
            xa_air_rt_w1d_sslot_quic_seal_into(),
            xa_air_rt_w1d_sslot_quic_open_exec(),
            xa_air_rt_w1d_sslot_quic_open_into()
        ]
    ).

