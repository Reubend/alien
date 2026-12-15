% [Alien pure view (erlang) | 41 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_pal_open_flag_bit/1, xa_air_rt_pal_zeros/2, xa_air_rt_pal_concat_rev/2, xa_air_rt_pal_concat/1, xa_air_rt_pal_u64_bytes/3, xa_air_rt_pal_u64s_bytes/2, xa_air_rt_pal_data/0, xa_air_rt_pal_ext_names_loop/2, xa_air_rt_pal_import_names/0, xa_air_rt_pal_core_routines/0, xa_air_rt_pal_sync_net_routines/0, xa_air_rt_pal_compat_routines/0, xa_air_rt_pal_a64_pthread_tramp_ir/0, xa_air_rt_pal_x64_pthread_tramp_ir/0, xa_air_rt_pal_drop_fallback_tramp/2, xa_air_rt_pal_routines/0]).

%% Return the canonical PAL open-flag bit for the named flag (for cross-target translation).
xa_pal_open_flag_bit(Name) ->
    case (Name =:= "rdonly") of
        true -> 0;
        false -> case (Name =:= "wronly") of
            true -> 1;
            false -> case (Name =:= "rdwr") of
                true -> 2;
                false -> case (Name =:= "creat") of
                    true -> 4;
                    false -> case (Name =:= "trunc") of
                        true -> 8;
                        false -> case (Name =:= "append") of
                            true -> 16;
                            false -> case (Name =:= "nonblock") of
                                true -> 32;
                                false -> case (Name =:= "cloexec") of
                                    true -> 64;
                                    false -> case (Name =:= "nofollow") of
                                        true -> 128;
                                        false -> case (Name =:= "directory") of
                                            true -> 256;
                                            false -> case (Name =:= "excl") of
                                                true -> 512;
                                                false -> -1
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Build a list of n zero bytes tail-recursively for static zero-initialized AIR data buffers.
xa_air_rt_pal_zeros(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_air_rt_pal_zeros((N - 1), al_cons(0, Acc))
    end.

%% Tail-recursively flatten a list of routine lists into one list in declaration order.
xa_air_rt_pal_concat_rev(Groups, Acc) ->
    case (Groups =:= nil orelse Groups =:= []) of
        true -> Acc;
        false -> xa_air_rt_pal_concat_rev(al_cdr(Groups), xa_rev_prepend(al_car(Groups), Acc))
    end.

%% Flatten PAL routine groups preserving declaration order.
xa_air_rt_pal_concat(Groups) ->
    lists:reverse(xa_air_rt_pal_concat_rev(Groups, nil)).

%% Extract k little-endian bytes from an unsigned 64-bit integer for static table emission.
xa_air_rt_pal_u64_bytes(V, K, Acc) ->
    case (K =< 0) of
        true -> lists:reverse(Acc);
        false ->
            Q = al_div(V, 256),
            xa_air_rt_pal_u64_bytes(Q, (K - 1), al_cons((V - (Q * 256)), Acc))
    end.

%% Flatten a list of 64-bit unsigned words into contiguous little-endian raw bytes.
xa_air_rt_pal_u64s_bytes(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Bs = xa_air_rt_pal_u64_bytes(al_car(Xs), 8, nil),
            xa_air_rt_pal_u64s_bytes(al_cdr(Xs), xa_rev_prepend(Bs, Acc))
    end.

%% Return static AIR data declarations for tracked perm slabs, --lib lifecycle and library-thread state, the Darwin
%% futex table, and FFI errors. Static zero-libc ELF builds never reference (or emit) the non-string PAL globals.
xa_air_rt_pal_data() ->
    [
        [data, "rt_perm_chunk_head", "raw", 0],
        [data, "rt_lib_lifecycle_lock", "raw", 0],
        [data, "rt_lib_init_state", "raw", 0],
        [data, "rt_lib_err_active", "raw", 0],
        [data, "rt_lib_init_owner", "raw", 0],
        [data, "rt_lib_tc_count", "raw", 0],
        [data, "rt_mut_bytes_gen", "raw", 0],
        [data, "rt_lib_tc_key", "raw", 0],
        [data, "rt_lib_thr_live", "raw", 0],
        [data, "rt_lib_stopping", "raw", 0],
        [data, "rt_pool_stop", "raw", 0],
        [data, "rt_lib_orphan_msgs", "raw", 0],
        [data, "rt_has_fsgsbase", "raw", 0],
        [data, "rt_lib_pool_thr", "bytes", xa_air_rt_pal_zeros(128, nil)],
        [data, "rt_lib_init_errbuf", "bytes", xa_air_rt_pal_zeros(256, nil)],
        [data, "rt_pal_futex_table", "bytes", xa_air_rt_pal_zeros(8192, nil)],
        [data, "rt_d_sym_t", "string", "t"],
        [data, "rt_d_pal_no_avx2", "string", "ALIEN_NO_AVX2"],
        [data, "rt_d_pal_no_fma3", "string", "ALIEN_FORCE_NO_FMA3"],
        [data, "rt_d_pal_no_sse42", "string", "ALIEN_NO_SSE42"],
        [data, "rt_d_pal_no_sse41", "string", "ALIEN_NO_SSE41"],
        [data, "rt_d_pal_no_avx512", "string", "ALIEN_NO_AVX512"],
        [data, "rt_d_pal_no_sha_ni", "string", "ALIEN_NO_SHA_NI"],
        [data, "rt_d_ffi_generic_err", "string", "Alien runtime error"],
        [data, "rt_d_ffi_null_ptr", "string", "FFI: null pointer\n"],
        [data, "rt_d_ffi_int_ovf", "string", "FFI: integer out of range\n"],
        [data, "rt_d_ffi_cstr_nul", "string", "FFI: string contains interior NUL byte\n"],
        [data, "rt_d_ffi_cstr_term", "string", "FFI: unterminated C string\n"],
        [data, "rt_d_ffi_oob", "string", "FFI: length or capacity out of bounds\n"],
        [data, "rt_d_ffi_not_u8v_or_str", "string", "FFI: expected u8-vec or str\n"],
        [data, "rt_d_ffi_ptr_ovf", "string", "FFI: pointer arithmetic overflow\n"],
        [data, "rt_d_ffi_state_thread", "string", "FFI: ffi-state-get/set requires main thread\n"],
        [
            data,
            "rt_d_ffi_handle_thread",
            "string",
            "FFI: ffi-handle-* is not supported on ACR green actors or par-pool workers\n"
        ],
        [data, "rt_d_mb_revoked", "string", "mut-bytes: slice revoked after export-c return\n"],
        [data, "rt_d_mb_wrong_thr", "string", "mut-bytes: wrong thread\n"],
        [data, "rt_d_mb_cap", "string", "c-mut-bytes: too many active borrowed slices (max 64)\n"],
        [data, "rt_d_ffi_bmi2_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
        [data, "rt_d_lib_pagesz", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
        [data, "rt_d_pal_main_stk_top", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
        [data, "rt_d_pal_auxv_cache", "raw", [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]],
        [
            data,
            "rt_d_pow10_16",
            "raw",
            xa_air_rt_pal_u64s_bytes(
                [
                    4607182418800017408,
                    4621819117588971520,
                    4636737291354636288,
                    4652007308841189376,
                    4666723172467343360,
                    4681608360884174848,
                    4696837146684686336,
                    4711630319722168320,
                    4726483295884279808,
                    4741671816366391296,
                    4756540486875873280,
                    4771362005757984768,
                    4786511204640096256,
                    4801453603149578240,
                    4816244402031689728,
                    4831355200913801216
                ],
                nil
            )
        ],
        [data, "rt_d_lib_init_fail", "string", "alien_lib_init: initialization failed"],
        [
            data,
            "rt_d_lib_init_reent",
            "string",
            "alien_lib_init: re-entrant call during library initialization"
        ],
        [data, "rt_d_lib_attach_fail", "string", "alien_lib: thread TC attach failed"],
        [data, "rt_d_lib_stopping_msg", "string", "alien_lib: library is shutting down"],
        [data, "rt_d_lib_shutdown_msg", "string", "alien_lib: library has been shut down"]
    ].

%% Fast explicit-stack walk collecting deduplicated `call-ext*` C symbol names via direct pointer `eq` and a `!map`
%% seen set (zero `(str ...)`/`(sub ...)` allocations and zero O(N^2) list scans), preserving exact order.
% local
% !unique: Seen: !map
% -spec xa_air_rt_pal_ext_walk(any(), any(), map(), any()) -> any().
xa_air_rt_pal_ext_walk(Cur, Stk, Seen, Acc) ->
    case (not (is_list(Cur) andalso Cur =/= [])) of
        true -> case (Stk =:= nil orelse Stk =:= []) of
            true -> Acc;
            false -> xa_air_rt_pal_ext_walk(al_car(Stk), al_cdr(Stk), Seen, Acc)
        end;
        false -> case al_pairp(al_car(Cur)) of
            true -> F = al_car(Cur),
            H = al_car(F),
            ExtP = (al_pairp(al_cdr(F)) andalso
                ((H =:= 'call-ext-raw') orelse
                    (H =:= 'call-ext-raw-void') orelse
                    (H =:= 'call-ext') orelse
                    (H =:= 'call-ext-void') orelse
                    (H =:= 'call-ext-ty') orelse
                    (H =:= 'call-ext-raw-ty'))),
            Nm = case (not al_truthy(ExtP)) of
                true -> nil;
                false -> case is_list(al_nth(1, F)) of
                    true -> al_nth(1, F);
                    false -> case (al_pairp(al_cdr(al_cdr(F))) andalso is_list(al_nth(2, F))) of
                        true -> al_nth(2, F);
                        false -> nil
                    end
                end
            end,
            Nstk = case al_pairp(al_cdr(Cur)) of
                true -> al_cons(al_cdr(Cur), Stk);
                false -> Stk
            end,
            case (is_list(Nm) andalso (not maps:is_key(Nm, Seen))) of
                true -> xa_air_rt_pal_ext_walk(al_cdr(F), Nstk, al_put(Seen, Nm, true), al_cons(Nm, Acc));
                false ->
                    xa_air_rt_pal_ext_walk(
                        case is_atom(H) of
                            true -> al_cdr(F);
                            false -> F
                        end,
                        Nstk,
                        Seen,
                        Acc
                    )
            end;
            false -> xa_air_rt_pal_ext_walk(al_cdr(Cur), Stk, Seen, Acc)
        end
    end.

%% Seed `!map` seen-set from any pre-existing entries in `acc` for `xa-air-rt-pal-ext-names-loop`.
% local
% !unique: M: !map, -> !map
% -spec xa_air_rt_pal_seed_seen(any(), map()) -> map().
xa_air_rt_pal_seed_seen(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xa_air_rt_pal_seed_seen(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Collect every C symbol named by a call-ext form inside one PAL form tree (explicit worklist, zero recursion).
%% Untyped forms carry the symbol at index 1, the `-ty` variants at index 2 after the return type.
xa_air_rt_pal_ext_names_loop(Stk, Acc) ->
    xa_air_rt_pal_ext_walk(Stk, nil, xa_air_rt_pal_seed_seen(Acc, #{}), Acc).

%% Return the deduplicated libc/libSystem symbols the runtime itself imports (every PAL call-ext target): the
%% complete set of legitimate non-user external references of a relocatable object, also reserved from export-c.
%% Pure foreign-memory FFI/scan routines contain no `call-ext` forms and are omitted here to avoid redundant expansion.
xa_air_rt_pal_import_names() ->
    xa_air_rt_pal_ext_names_loop(
        xa_air_rt_pal_concat(
            [
                xa_air_rt_pal_vdso_resolver(),
                xa_air_rt_pal_vdso_clock(),
                xa_air_rt_pal_core_routines(),
                xa_air_rt_pal_fs_routines(),
                xa_air_rt_pal_sync_net_routines(),
                xa_air_rt_pal_compat_routines(),
                xa_air_rt_pal_mut_bytes_core(),
                xa_air_rt_pal_mut_bytes_write(),
                xa_air_rt_pal_lib_trim_routines(),
                xa_air_rt_pal_lib_routines()
            ]
        ),
        nil
    ).

%% Probe FSGSBASE and translate PAL open flags to native flag bits.
% local
xa_air_rt_pal_core_open_flags() ->
    [
        [
            routine,
            "rt_pal_init_fsgsbase",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    'x86-64-linux',
                    [
                        'let*',
                        [
                            [hw2, i64, ['call-ext-raw', "getauxval", 0, 26]],
                            [p_no_avx, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_avx2"]], 14]]],
                            [p_no_fma, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_fma3"]], 14]]],
                            [p_no_sse, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_sse42"]], 14]]],
                            [
                                no_avx,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', p_no_avx, 0],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no_avx], 0]], 49],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no_avx], 1]], 0]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                no_fma,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', p_no_fma, 0],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no_fma], 0]], 49],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no_fma], 1]], 0]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                no_sse,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', p_no_sse, 0],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no_sse], 0]], 49],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no_sse], 1]], 0]
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [
                            'store-rel',
                            i64,
                            ['i64->ptr', ['sym-addr', "rt_has_fsgsbase"]],
                            0,
                            ['if', ['!=', ['and', hw2, 2], 0], 1, 0]
                        ],
                        [
                            'if',
                            ['!=', no_sse, 0],
                            [store, i64, ['i64->ptr', ['sym-addr', "rt_has_sse42"]], 0, 2],
                            ['if', ['!=', no_avx, 0], [store, i64, ['i64->ptr', ['sym-addr', "rt_has_sse42"]], 0, 8]]
                        ],
                        [
                            'if',
                            ['and', ['==', no_avx, 0], ['==', no_fma, 0]],
                            [
                                progn,
                                ['call-void', "rt_x64_detect_avx2_fma"],
                                [
                                    'let',
                                    [
                                        [
                                            p_no_512,
                                            i64,
                                            ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_avx512"]], 14]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['==', p_no_512, 0],
                                            ['!=', [zext, i64, [load, i8, ['i64->ptr', p_no_512], 0]], 49],
                                            ['!=', [zext, i64, [load, i8, ['i64->ptr', p_no_512], 1]], 0]
                                        ],
                                        ['call-void', "rt_x64_detect_avx512vl_dq"]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[p_no_s41, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_sse41"]], 14]]]],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', p_no_s41, 0],
                                    ['!=', [zext, i64, [load, i8, ['i64->ptr', p_no_s41], 0]], 49],
                                    ['!=', [zext, i64, [load, i8, ['i64->ptr', p_no_s41], 1]], 0]
                                ],
                                ['call-void', "rt_x64_detect_sse41"]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0, 0],
                        [
                            'let',
                            [
                                [
                                    p_no_sha,
                                    i64,
                                    ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_sha_ni"]], 14]]
                                ]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', p_no_sha, 0],
                                    ['!=', [zext, i64, [load, i8, ['i64->ptr', p_no_sha], 0]], 49],
                                    ['!=', [zext, i64, [load, i8, ['i64->ptr', p_no_sha], 1]], 0]
                                ],
                                ['call-void', "rt_x64_detect_sha_ni"]
                            ]
                        ],
                        [ret]
                    ]
                ],
                [
                    'x86-64-linux-android',
                    [
                        'let*',
                        [
                            [p_no_avx, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_avx2"]], 14]]],
                            [p_no_fma, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_fma3"]], 14]]],
                            [p_no_sse, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_sse42"]], 14]]],
                            [
                                no_avx,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', p_no_avx, 0],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no_avx], 0]], 49],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no_avx], 1]], 0]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                no_fma,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', p_no_fma, 0],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no_fma], 0]], 49],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no_fma], 1]], 0]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                no_sse,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', p_no_sse, 0],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no_sse], 0]], 49],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no_sse], 1]], 0]
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', no_sse, 0],
                            [store, i64, ['i64->ptr', ['sym-addr', "rt_has_sse42"]], 0, 2],
                            ['if', ['!=', no_avx, 0], [store, i64, ['i64->ptr', ['sym-addr', "rt_has_sse42"]], 0, 8]]
                        ],
                        [
                            'if',
                            ['and', ['==', no_avx, 0], ['==', no_fma, 0]],
                            [
                                progn,
                                ['call-void', "rt_x64_detect_avx2_fma"],
                                [
                                    'let',
                                    [
                                        [
                                            p_no_512,
                                            i64,
                                            ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_avx512"]], 14]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['==', p_no_512, 0],
                                            ['!=', [zext, i64, [load, i8, ['i64->ptr', p_no_512], 0]], 49],
                                            ['!=', [zext, i64, [load, i8, ['i64->ptr', p_no_512], 1]], 0]
                                        ],
                                        ['call-void', "rt_x64_detect_avx512vl_dq"]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[p_no_s41, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_sse41"]], 14]]]],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', p_no_s41, 0],
                                    ['!=', [zext, i64, [load, i8, ['i64->ptr', p_no_s41], 0]], 49],
                                    ['!=', [zext, i64, [load, i8, ['i64->ptr', p_no_s41], 1]], 0]
                                ],
                                ['call-void', "rt_x64_detect_sse41"]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['sym-addr', "rt_has_sha_ni"]], 0, 0],
                        [
                            'let',
                            [
                                [
                                    p_no_sha,
                                    i64,
                                    ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_pal_no_sha_ni"]], 14]]
                                ]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', p_no_sha, 0],
                                    ['!=', [zext, i64, [load, i8, ['i64->ptr', p_no_sha], 0]], 49],
                                    ['!=', [zext, i64, [load, i8, ['i64->ptr', p_no_sha], 1]], 0]
                                ],
                                ['call-void', "rt_x64_detect_sha_ni"]
                            ]
                        ],
                        [ret]
                    ]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_pal_map_open_flags",
            [[pal_flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[out, i64, ['and', pal_flags, 3]]],
                [
                    impl,
                    [
                        apple,
                        ['if', ['!=', ['and', pal_flags, 4], 0], ['set!', out, ['or', out, 512]]],
                        ['if', ['!=', ['and', pal_flags, 8], 0], ['set!', out, ['or', out, 1024]]],
                        ['if', ['!=', ['and', pal_flags, 16], 0], ['set!', out, ['or', out, 8]]],
                        ['if', ['!=', ['and', pal_flags, 32], 0], ['set!', out, ['or', out, 4]]],
                        ['if', ['!=', ['and', pal_flags, 64], 0], ['set!', out, ['or', out, 16777216]]],
                        ['if', ['!=', ['and', pal_flags, 128], 0], ['set!', out, ['or', out, 256]]],
                        ['if', ['!=', ['and', pal_flags, 256], 0], ['set!', out, ['or', out, 1048576]]],
                        ['if', ['!=', ['and', pal_flags, 512], 0], ['set!', out, ['or', out, 2048]]],
                        ['if', ['!=', ['and', pal_flags, 1024], 0], ['set!', out, ['or', out, 131072]]]
                    ],
                    [
                        aarch64,
                        ['if', ['!=', ['and', pal_flags, 4], 0], ['set!', out, ['or', out, 64]]],
                        ['if', ['!=', ['and', pal_flags, 8], 0], ['set!', out, ['or', out, 512]]],
                        ['if', ['!=', ['and', pal_flags, 16], 0], ['set!', out, ['or', out, 1024]]],
                        ['if', ['!=', ['and', pal_flags, 32], 0], ['set!', out, ['or', out, 2048]]],
                        ['if', ['!=', ['and', pal_flags, 64], 0], ['set!', out, ['or', out, 524288]]],
                        ['if', ['!=', ['and', pal_flags, 128], 0], ['set!', out, ['or', out, 32768]]],
                        ['if', ['!=', ['and', pal_flags, 256], 0], ['set!', out, ['or', out, 16384]]],
                        ['if', ['!=', ['and', pal_flags, 512], 0], ['set!', out, ['or', out, 128]]],
                        ['if', ['!=', ['and', pal_flags, 1024], 0], ['set!', out, ['or', out, 256]]]
                    ],
                    [
                        portable,
                        ['if', ['!=', ['and', pal_flags, 4], 0], ['set!', out, ['or', out, 64]]],
                        ['if', ['!=', ['and', pal_flags, 8], 0], ['set!', out, ['or', out, 512]]],
                        ['if', ['!=', ['and', pal_flags, 16], 0], ['set!', out, ['or', out, 1024]]],
                        ['if', ['!=', ['and', pal_flags, 32], 0], ['set!', out, ['or', out, 2048]]],
                        ['if', ['!=', ['and', pal_flags, 64], 0], ['set!', out, ['or', out, 524288]]],
                        ['if', ['!=', ['and', pal_flags, 128], 0], ['set!', out, ['or', out, 131072]]],
                        ['if', ['!=', ['and', pal_flags, 256], 0], ['set!', out, ['or', out, 65536]]],
                        ['if', ['!=', ['and', pal_flags, 512], 0], ['set!', out, ['or', out, 128]]],
                        ['if', ['!=', ['and', pal_flags, 1024], 0], ['set!', out, ['or', out, 256]]]
                    ]
                ],
                [ret, out]
            ]
        ]
    ].

%% Normalize host errno values for guarded and raw callers.
% local
xa_air_rt_pal_core_errno() ->
    [
        [
            routine,
            "rt_pal_map_os_errno",
            [[e, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    apple,
                    ['if', ['<=', e, 0], [ret, 22]],
                    ['if', ['==', e, 11], [ret, 35]],
                    ['if', ['<', e, 35], [ret, e]],
                    ['if', ['==', e, 35], [ret, 11]],
                    ['if', ['==', e, 36], [ret, 115]],
                    ['if', ['==', e, 37], [ret, 114]],
                    ['if', ['==', e, 38], [ret, 88]],
                    ['if', ['==', e, 39], [ret, 89]],
                    ['if', ['==', e, 40], [ret, 90]],
                    ['if', ['==', e, 41], [ret, 91]],
                    ['if', ['==', e, 42], [ret, 92]],
                    ['if', ['==', e, 43], [ret, 93]],
                    ['if', ['==', e, 44], [ret, 94]],
                    ['if', ['==', e, 45], [ret, 95]],
                    ['if', ['==', e, 47], [ret, 97]],
                    ['if', ['==', e, 48], [ret, 98]],
                    ['if', ['==', e, 49], [ret, 99]],
                    ['if', ['==', e, 50], [ret, 100]],
                    ['if', ['==', e, 51], [ret, 101]],
                    ['if', ['==', e, 52], [ret, 102]],
                    ['if', ['==', e, 53], [ret, 103]],
                    ['if', ['==', e, 54], [ret, 104]],
                    ['if', ['==', e, 55], [ret, 105]],
                    ['if', ['==', e, 56], [ret, 106]],
                    ['if', ['==', e, 57], [ret, 107]],
                    ['if', ['==', e, 58], [ret, 108]],
                    ['if', ['==', e, 59], [ret, 109]],
                    ['if', ['==', e, 60], [ret, 110]],
                    ['if', ['==', e, 61], [ret, 111]],
                    ['if', ['==', e, 62], [ret, 40]],
                    ['if', ['==', e, 63], [ret, 36]],
                    ['if', ['==', e, 64], [ret, 112]],
                    ['if', ['==', e, 65], [ret, 113]],
                    ['if', ['==', e, 66], [ret, 39]],
                    ['if', ['==', e, 69], [ret, 122]],
                    ['if', ['==', e, 70], [ret, 116]],
                    ['if', ['==', e, 77], [ret, 37]],
                    ['if', ['==', e, 78], [ret, 38]],
                    ['if', ['==', e, 84], [ret, 75]],
                    ['if', ['==', e, 89], [ret, 125]],
                    ['if', ['==', e, 90], [ret, 43]],
                    ['if', ['==', e, 91], [ret, 42]],
                    ['if', ['==', e, 92], [ret, 84]],
                    ['if', ['==', e, 94], [ret, 74]],
                    ['if', ['==', e, 96], [ret, 61]],
                    ['if', ['==', e, 100], [ret, 71]],
                    ['if', ['==', e, 101], [ret, 62]],
                    ['if', ['==', e, 102], [ret, 95]],
                    [ret, 5]
                ],
                [portable, [ret, ['if', ['<=', e, 0], 22, e]]]
            ]
        ],
        [
            routine,
            "rt_pal_neg_errno",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[ep, i64, ['call-ext-raw', "__error", 0]]],
                        ['if', ['==', ep, 0], [ret, -22]],
                        [
                            'let',
                            [[e, i64, [sext, i64, [load, i32, ['i64->ptr', ep], 0]]]],
                            [ret, ['-', 0, [call, "rt_pal_map_os_errno", e]]]
                        ]
                    ]
                ],
                [
                    android,
                    [
                        'let',
                        [[ep, i64, ['call-ext-raw', "__errno", 0]]],
                        ['if', ['==', ep, 0], [ret, -22]],
                        [
                            'let',
                            [[e, i64, [sext, i64, [load, i32, ['i64->ptr', ep], 0]]]],
                            [ret, ['-', 0, ['if', ['<=', e, 0], 22, e]]]
                        ]
                    ]
                ],
                [portable, [ret, -22]]
            ]
        ],
        [
            routine,
            "rt_pal_neg_errno_raw",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[ep, i64, ['call-ext-raw', "__error", 0]]],
                        ['if', ['==', ep, 0], [ret, -22]],
                        [
                            'let',
                            [[e, i64, [sext, i64, [load, i32, ['i64->ptr', ep], 0]]]],
                            [ret, ['-', 0, [call, "rt_pal_map_os_errno", e]]]
                        ]
                    ]
                ],
                [
                    android,
                    [
                        'let',
                        [[ep, i64, ['call-ext-raw', "__errno", 0]]],
                        ['if', ['==', ep, 0], [ret, -22]],
                        [
                            'let',
                            [[e, i64, [sext, i64, [load, i32, ['i64->ptr', ep], 0]]]],
                            [ret, ['-', 0, ['if', ['<=', e, 0], 22, e]]]
                        ]
                    ]
                ],
                [portable, [ret, -22]]
            ]
        ]
    ].

%% Provide PAL mappings, page advice, protection, and JIT memory primitives.
% local
xa_air_rt_pal_core_memory() ->
    [
        [
            routine,
            "rt_pal_mmap_anon",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[m, i64, ['call-ext-raw', "mmap", 0, 0, sz, 3, 4098, -1, 0]]],
                        ['if', ['==', m, -1], [tailcall, "rt_pal_neg_errno"]],
                        [ret, m]
                    ]
                ],
                [portable, ['let', [[m, i64, [sys, mmap, 0, sz, 3, 34, -1, 0]]], [ret, m]]]
            ]
        ],
        [
            routine,
            "rt_pal_mmap_anon_raw",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[m, i64, ['call-ext-raw', "mmap", 0, 0, sz, 3, 4098, -1, 0]]],
                        ['if', ['==', m, -1], [tailcall, "rt_pal_neg_errno_raw"]],
                        [ret, m]
                    ]
                ],
                [portable, ['let', [[m, i64, [sys, mmap, 0, sz, 3, 34, -1, 0]]], [ret, m]]]
            ]
        ],
        [
            routine,
            "rt_pal_munmap",
            [[addr, i64], [sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "munmap", 0, addr, sz]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, munmap, addr, sz]]]
            ]
        ],
        [
            routine,
            "rt_pal_munmap_raw",
            [[addr, i64], [sz, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "munmap", 0, addr, sz]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno_raw"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, munmap, addr, sz]]]
            ]
        ],
        [
            routine,
            "rt_pal_mprotect",
            [[addr, i64], [sz, i64], [prot, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "mprotect", 0, addr, sz, prot]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, mprotect, addr, sz, prot]]]
            ]
        ],
        [
            routine,
            "rt_pal_madvise",
            [[addr, i64], [sz, i64], [advice, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [impl, [apple, [ret, 0]], [windows, [ret, 0]], [portable, [ret, [sys, madvise, addr, sz, advice]]]]
        ],
        [
            routine,
            "rt_pal_mlock",
            [[addr, i64], [sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [impl, [apple, [ret, -38]], [windows, [ret, -38]], [portable, [ret, [sys, mlock, addr, sz]]]]
        ],
        [
            routine,
            "rt_pal_mmap_file_ro",
            [[fd, i64], [sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[m, i64, ['call-ext-raw', "mmap", 0, 0, sz, 1, 2, fd, 0]]],
                        ['if', ['==', m, -1], [tailcall, "rt_pal_neg_errno"]],
                        [ret, m]
                    ]
                ],
                [portable, [ret, [sys, mmap, 0, sz, 1, 2, fd, 0]]]
            ]
        ],
        [
            routine,
            "rt_pal_jit_wx",
            [[write_p, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    darwin,
                    [
                        'let',
                        [[prot_on, i64, ['if', ['!=', write_p, 0], 0, 1]]],
                        ['call-ext-raw-void', "pthread_jit_write_protect_np", 0, prot_on]
                    ]
                ],
                [ios, [ret]],
                ['ios-sim', [ret]],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_pal_jit_alloc",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    darwin,
                    [
                        'let',
                        [[m, i64, ['call-ext-raw', "mmap", 0, 0, sz, 7, 6146, -1, 0]]],
                        ['if', ['==', m, -1], [tailcall, "rt_pal_neg_errno"]],
                        [ret, m]
                    ]
                ],
                [ios, [ret, -38]],
                ['ios-sim', [ret, -38]],
                [portable, [ret, [sys, mmap, 0, sz, 7, 34, -1, 0]]]
            ]
        ],
        [
            routine,
            "rt_pal_jit_write_protect",
            [[write_p, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    darwin,
                    [
                        'let',
                        [[prot_on, i64, ['if', ['!=', write_p, 0], 0, 1]]],
                        ['call-ext-raw-void', "pthread_jit_write_protect_np", 0, prot_on]
                    ]
                ],
                [ios, [ret]],
                ['ios-sim', [ret]],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_pal_jit_icache_invalidate",
            [[addr, i64], [sz, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [darwin, ['call-ext-raw-void', "sys_icache_invalidate", 0, addr, sz]],
                [ios, [ret]],
                ['ios-sim', [ret]],
                [portable, [ret]]
            ]
        ]
    ].

%% Return PAL flag translation, 4-class error normalization, and memory management routines.
xa_air_rt_pal_core_routines() ->
    _Th1 = xa_air_rt_pal_core_memory(),
    _Th2 = xa_append_fast(xa_air_rt_pal_core_errno(), _Th1),
    xa_append_fast(xa_air_rt_pal_core_open_flags(), _Th2).

%% Provide basic thread creation, handle lookup, and joins.
% local
xa_air_rt_pal_sync_net_threads() ->
    [
        [
            routine,
            "rt_pal_thread_spawn",
            [[fn_ptr, i64], [arg, i64], [out_tid, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_create", 0, out_tid, 0, fn_ptr, arg]]]]],
                        ['if', ['!=', rc, 0], [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc]]]],
                        [ret, 0]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[rc, i64, [call, "rt_clone_thread", fn_ptr, arg, out_tid, 0]]],
                        ['if', ['<', rc, 0], [ret, rc]],
                        [ret, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_spawn_thread",
            [[entry, i64], [arg, i64], [sbase, i64], [ssz, i64], [tc, i64], [counted, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [static, [tailcall, "rt_clone_thread", entry, arg, ['+', sbase, ['-', ssz, 16]], tc]],
                [
                    linux,
                    [
                        'let*',
                        [
                            [desc, i64, ['+', sbase, ['-', ssz, 64]]],
                            [dp, ptr, ['i64->ptr', desc]],
                            [attr_i, i64, ['ptr->i64', [alloca, 128]]],
                            [hout_i, i64, ['ptr->i64', [alloca, 16]]]
                        ],
                        [store, i64, dp, 0, entry],
                        [store, i64, dp, 8, arg],
                        [store, i64, dp, 16, tc],
                        [store, i64, dp, 24, ['tc-load', 'ffi-host-gs']],
                        [store, i64, ['i64->ptr', hout_i], 0, 0],
                        [
                            'let',
                            [[arc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_attr_init", 0, attr_i]]]]],
                            ['if', ['!=', arc, 0], [ret, ['-', 0, [call, "rt_pal_map_os_errno", arc]]]]
                        ],
                        [
                            'let',
                            [
                                [
                                    src,
                                    i64,
                                    [
                                        sext,
                                        i64,
                                        [
                                            trunc,
                                            i32,
                                            ['call-ext-raw', "pthread_attr_setstack", 0, attr_i, ['+', sbase, 4096], ['-', ssz, 4160]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', src, 0],
                                [
                                    progn,
                                    ['call-ext-raw-void', "pthread_attr_destroy", 0, attr_i],
                                    [ret, ['-', 0, [call, "rt_pal_map_os_errno", src]]]
                                ]
                            ]
                        ],
                        ['if', ['!=', counted, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0, 1]],
                        [
                            'let',
                            [
                                [
                                    crc,
                                    i64,
                                    [
                                        sext,
                                        i64,
                                        [
                                            trunc,
                                            i32,
                                            ['call-ext-raw', "pthread_create", 0, hout_i, attr_i, ['sym-addr', "rt_thr_pthread_start"], desc]
                                        ]
                                    ]
                                ]
                            ],
                            ['call-ext-raw-void', "pthread_attr_destroy", 0, attr_i],
                            [
                                'if',
                                ['!=', crc, 0],
                                [
                                    progn,
                                    ['if', ['!=', counted, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0, -1]],
                                    [ret, ['-', 0, [call, "rt_pal_map_os_errno", crc]]]
                                ]
                            ],
                            [ret, [load, i64, ['i64->ptr', hout_i], 0]]
                        ]
                    ]
                ],
                [
                    android,
                    [
                        'let*',
                        [
                            [hout_i, i64, ['ptr->i64', [alloca, 16]]],
                            [
                                lib_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', counted, 0],
                                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 0]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [rc, i64, 0]
                        ],
                        [store, i64, ['i64->ptr', hout_i], 0, 0],
                        ['set!', rc, [call, "rt_pal_thread_spawn_tc_opts", entry, arg, tc, hout_i, lib_p, lib_p]],
                        ['if', ['<', rc, 0], [ret, rc]],
                        [ret, [load, i64, ['i64->ptr', hout_i], 0]]
                    ]
                ],
                [portable, [tailcall, "rt_clone_thread", entry, arg, ['+', sbase, ['-', ssz, 16]], tc]]
            ]
        ],
        [
            routine,
            "rt_pal_thread_handle",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [static, [ret, [sys, gettid]]],
                [linux, [ret, ['call-ext-raw', "pthread_self", 0]]],
                [
                    apple,
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 0],
                        [ret, ['or', ['call-ext-raw', "pthread_self", 0], [shl, 1, 63]]]
                    ],
                    [ret, 0]
                ],
                [
                    android,
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 0],
                        [ret, ['or', ['call-ext-raw', "pthread_self", 0], [shl, 1, 63]]]
                    ],
                    [ret, 0]
                ],
                [portable, [ret, [sys, gettid]]]
            ]
        ],
        [
            routine,
            "rt_pal_thread_tryjoin",
            [[h, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [static, [ret, 0]],
                [
                    linux,
                    [
                        'if',
                        ['==', [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_tryjoin_np", 0, h, 0]]], 0],
                        [ret, 1]
                    ],
                    [ret, 0]
                ],
                [portable, [ret, 0]]
            ]
        ],
        [
            routine,
            "rt_pal_thread_join",
            [[h, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [linux, ['if', ['!=', h, 0], ['call-ext-raw-void', "pthread_join", 0, h, 0]], [ret]],
                [
                    android,
                    [
                        'if',
                        ['<', h, 0],
                        [progn, ['call-ext-raw-void', "pthread_join", 0, ['and', h, 9223372036854775807], 0], [ret]]
                    ],
                    ['if', ['!=', h, 0], ['call-ext-raw-void', "pthread_join", 0, h, 0]],
                    [ret]
                ],
                [
                    apple,
                    ['if', ['<', h, 0], ['call-ext-raw-void', "pthread_join", 0, ['and', h, 9223372036854775807], 0]],
                    [ret]
                ],
                [portable, [ret]]
            ]
        ]
    ].

%% Provide pthread trampoline setup, teardown, and the fail-closed fallback.
% local
xa_air_rt_pal_sync_net_trampoline() ->
    [
        [
            routine,
            "rt_pal_pthread_trampoline_prep",
            [[pkt, i64], [out_buf, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [pp, ptr, ['i64->ptr', pkt]],
                            [op, ptr, ['i64->ptr', out_buf]],
                            [entry_fn, i64, [load, i64, pp, 0]],
                            [arg, i64, [load, i64, pp, 8]],
                            [tc, i64, [load, i64, pp, 16]]
                        ],
                        ['call-ext-raw-void', "free", 0, pkt],
                        [store, i64, op, 0, entry_fn],
                        [store, i64, op, 8, arg],
                        [store, i64, op, 16, tc],
                        [store, i64, op, 24, 0],
                        [
                            'let',
                            [[slim, i64, [call, "rt_pal_stack_limit_raw"]]],
                            [store, i64, ['i64->ptr', ['+', tc, 504]], 0, slim]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 70072]], 0, 1],
                        [
                            'if',
                            ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 1],
                            [
                                'let',
                                [[key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]]],
                                ['call-ext-raw-void', "pthread_setspecific", 0, key, tc],
                                [store, i64, op, 24, 1]
                            ]
                        ],
                        [ret]
                    ]
                ],
                [
                    android,
                    [
                        'let*',
                        [
                            [pp, ptr, ['i64->ptr', pkt]],
                            [op, ptr, ['i64->ptr', out_buf]],
                            [entry_fn, i64, [load, i64, pp, 0]],
                            [arg, i64, [load, i64, pp, 8]],
                            [tc, i64, [load, i64, pp, 16]]
                        ],
                        ['call-ext-raw-void', "free", 0, pkt],
                        [store, i64, op, 0, entry_fn],
                        [store, i64, op, 8, arg],
                        [store, i64, op, 16, tc],
                        [store, i64, op, 24, 0],
                        [
                            'let',
                            [[slim, i64, [call, "rt_pal_stack_limit_raw"]]],
                            [store, i64, ['i64->ptr', ['+', tc, 504]], 0, slim]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 70072]], 0, 1],
                        [
                            'if',
                            ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 1],
                            [
                                'let',
                                [[key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]]],
                                ['call-ext-raw-void', "pthread_setspecific", 0, key, tc],
                                [store, i64, op, 24, 1]
                            ]
                        ],
                        [ret]
                    ]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_pal_pthread_trampoline_fini",
            [[tls_bound, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    apple,
                    [
                        'if',
                        ['!=', tls_bound, 0],
                        [
                            'let',
                            [[key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]]],
                            ['call-ext-raw-void', "pthread_setspecific", 0, key, 0]
                        ]
                    ],
                    [ret]
                ],
                [
                    android,
                    [
                        'if',
                        ['!=', tls_bound, 0],
                        [
                            'let',
                            [[key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]]],
                            ['call-ext-raw-void', "pthread_setspecific", 0, key, 0]
                        ]
                    ],
                    [ret]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_pal_pthread_trampoline",
            [[pkt, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [apple, ['call-ext-raw-void', "abort", 0], [ret, 0]],
                [android, ['call-ext-raw-void', "abort", 0], [ret, 0]],
                [portable, [ret, 0]]
            ]
        ]
    ].

%% Start runtime threads with a thread context and optional join handle.
% local
xa_air_rt_pal_sync_net_spawn_tc() ->
    [
        [
            routine,
            "rt_pal_thread_spawn_tc_opts",
            [[entry_fn, i64], [arg, i64], [tc, i64], [out_tid, i64], [joinable, i64], [counted, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'if',
                        [
                            'or',
                            ['==', entry_fn, ['sym-addr', "rt_pal_pthread_trampoline_prep"]],
                            ['==', entry_fn, ['sym-addr', "rt_pal_pthread_trampoline_fini"]]
                        ],
                        [ret, -22]
                    ],
                    [
                        'let',
                        [[pkt, i64, ['call-ext-raw', "malloc", 0, 32]]],
                        ['if', ['==', pkt, 0], [ret, -12]],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', pkt]]],
                            [store, i64, pp, 0, entry_fn],
                            [store, i64, pp, 8, arg],
                            [store, i64, pp, 16, tc],
                            [store, i64, pp, 24, 0]
                        ],
                        [
                            'let*',
                            [
                                [attr_i, i64, ['ptr->i64', [alloca, 64]]],
                                [rc1, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_attr_init", 0, attr_i]]]]
                            ],
                            [
                                'if',
                                ['!=', rc1, 0],
                                [progn, ['call-ext-raw-void', "free", 0, pkt], [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc1]]]]
                            ],
                            ['if', ['==', joinable, 0], ['call-ext-raw-void', "pthread_attr_setdetachstate", 0, attr_i, 2]],
                            [
                                'let',
                                [
                                    [
                                        rc2,
                                        i64,
                                        [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_attr_setstacksize", 0, attr_i, 8388608]]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', rc2, 0],
                                    [
                                        progn,
                                        ['call-ext-raw-void', "pthread_attr_destroy", 0, attr_i],
                                        ['call-ext-raw-void', "free", 0, pkt],
                                        [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc2]]]
                                    ]
                                ],
                                ['if', ['!=', counted, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0, 1]],
                                [
                                    'let',
                                    [
                                        [
                                            rc3,
                                            i64,
                                            [
                                                sext,
                                                i64,
                                                [
                                                    trunc,
                                                    i32,
                                                    [
                                                        'call-ext-raw',
                                                        "pthread_create",
                                                        0,
                                                        out_tid,
                                                        attr_i,
                                                        ['sym-addr', "rt_pal_pthread_trampoline"],
                                                        pkt
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['call-ext-raw-void', "pthread_attr_destroy", 0, attr_i],
                                    [
                                        'if',
                                        ['!=', rc3, 0],
                                        [
                                            progn,
                                            ['if', ['!=', counted, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0, -1]],
                                            ['call-ext-raw-void', "free", 0, pkt],
                                            [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc3]]]
                                        ]
                                    ],
                                    [ret, 0]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    android,
                    [
                        'if',
                        [
                            'or',
                            ['==', entry_fn, ['sym-addr', "rt_pal_pthread_trampoline_prep"]],
                            ['==', entry_fn, ['sym-addr', "rt_pal_pthread_trampoline_fini"]]
                        ],
                        [ret, -22]
                    ],
                    [
                        'let',
                        [[pkt, i64, ['call-ext-raw', "malloc", 0, 32]]],
                        ['if', ['==', pkt, 0], [ret, -12]],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', pkt]]],
                            [store, i64, pp, 0, entry_fn],
                            [store, i64, pp, 8, arg],
                            [store, i64, pp, 16, tc],
                            [store, i64, pp, 24, 0]
                        ],
                        [
                            'let*',
                            [
                                [attr_i, i64, ['ptr->i64', [alloca, 64]]],
                                [rc1, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_attr_init", 0, attr_i]]]]
                            ],
                            [
                                'if',
                                ['!=', rc1, 0],
                                [progn, ['call-ext-raw-void', "free", 0, pkt], [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc1]]]]
                            ],
                            [
                                'if',
                                ['and', ['==', joinable, 0], ['!=', entry_fn, ['sym-addr', "rt_pool_worker_entry"]]],
                                ['call-ext-raw-void', "pthread_attr_setdetachstate", 0, attr_i, 1]
                            ],
                            [
                                'let',
                                [
                                    [
                                        rc2,
                                        i64,
                                        [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_attr_setstacksize", 0, attr_i, 8388608]]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', rc2, 0],
                                    [
                                        progn,
                                        ['call-ext-raw-void', "pthread_attr_destroy", 0, attr_i],
                                        ['call-ext-raw-void', "free", 0, pkt],
                                        [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc2]]]
                                    ]
                                ],
                                ['if', ['!=', counted, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0, 1]],
                                [
                                    'let',
                                    [
                                        [
                                            rc3,
                                            i64,
                                            [
                                                sext,
                                                i64,
                                                [
                                                    trunc,
                                                    i32,
                                                    [
                                                        'call-ext-raw',
                                                        "pthread_create",
                                                        0,
                                                        out_tid,
                                                        attr_i,
                                                        ['sym-addr', "rt_pal_pthread_trampoline"],
                                                        pkt
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['call-ext-raw-void', "pthread_attr_destroy", 0, attr_i],
                                    [
                                        'if',
                                        ['!=', rc3, 0],
                                        [
                                            progn,
                                            ['if', ['!=', counted, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0, -1]],
                                            ['call-ext-raw-void', "free", 0, pkt],
                                            [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc3]]]
                                        ]
                                    ],
                                    [ret, 0]
                                ]
                            ]
                        ]
                    ]
                ],
                [portable, [ret, -38]]
            ]
        ],
        [
            routine,
            "rt_pal_thread_spawn_tc",
            [[entry_fn, i64], [arg, i64], [tc, i64], [out_tid, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_pal_thread_spawn_tc_opts", entry_fn, arg, tc, out_tid, 0, 0]
        ],
        [
            routine,
            "rt_pal_thread_spawn_tc_lib",
            [[entry_fn, i64], [arg, i64], [tc, i64], [out_tid, i64], [counted, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 0],
                        [tailcall, "rt_pal_thread_spawn_tc_opts", entry_fn, arg, tc, out_tid, 1, counted]
                    ],
                    [tailcall, "rt_pal_thread_spawn_tc_opts", entry_fn, arg, tc, out_tid, 0, 0]
                ],
                [portable, [ret, -38]]
            ]
        ]
    ].

%% Cache OS page size and initial main-stack VMA end from auxv once per process (never reset on shutdown).
% local
xa_air_rt_pal_sync_net_auxv() ->
    [
        [
            routine,
            "rt_pal_auxv_query",
            [[want_top, i64], [fp, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, 0]],
                [apple, [ret, 0]],
                [windows, [ret, 0]],
                [
                    'x86-64-linux',
                    ['if', ['==', want_top, 0], [ret, 4096]],
                    [
                        'let*',
                        [
                            [tp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_pal_main_stk_top"]]]],
                            [ctop, i64, ['load-acq', i64, tp, 0]]
                        ],
                        ['if', ['or', ['!=', ctop, 0], ['==', want_top, 2]], [ret, ctop]],
                        [
                            'let',
                            [[execfn, i64, ['call-ext-raw', "getauxval", 0, 31]]],
                            ['if', ['==', execfn, 0], [progn, ['store-rel', i64, tp, 0, 1], [ret, 1]]],
                            [
                                'if',
                                ['and', ['u>', execfn, fp], ['u<', ['-', execfn, fp], 67108864]],
                                [
                                    'let',
                                    [[p, i64, execfn], [n, i64, 0]],
                                    [
                                        while,
                                        ['and', ['<', n, 4096], ['!=', [zext, i64, [load, i8, ['i64->ptr', p], 0]], 0]],
                                        ['set!', p, ['+', p, 1]],
                                        ['set!', n, ['+', n, 1]]
                                    ],
                                    [
                                        'if',
                                        ['<', n, 4096],
                                        [
                                            'let',
                                            [['end', i64, ['+', p, 1]]],
                                            [
                                                'if',
                                                ['u<=', 'end', -4096],
                                                [
                                                    'let',
                                                    [[top, i64, ['and', ['+', 'end', 4095], -4096]]],
                                                    ['if', ['u>', top, fp], [progn, ['store-rel', i64, tp, 0, top], [ret, top]]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, 0]
                        ]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[cp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_pal_auxv_cache"]]]]],
                        [
                            'if',
                            ['==', want_top, 0],
                            ['let', [[cpg, i64, ['load-acq', i64, cp, 0]]], ['if', ['!=', cpg, 0], [ret, cpg]]],
                            [
                                'let',
                                [[ctop, i64, ['load-acq', i64, cp, 8]]],
                                ['if', ['or', ['!=', ctop, 0], ['==', want_top, 2]], [ret, ctop]]
                            ]
                        ],
                        [
                            'let',
                            [
                                [pth, ptr, [alloca, 16]],
                                [buf, ptr, [alloca, 512]],
                                [afd, i64, -4],
                                [have, i64, 0],
                                [pg, i64, 4096],
                                [execfn, i64, 0],
                                [done, i64, 0]
                            ],
                            [store, i32, pth, 0, [trunc, i32, 1869770799]],
                            [store, i32, pth, 4, [trunc, i32, 1702047587]],
                            [store, i32, pth, 8, [trunc, i32, 1630496364]],
                            [store, i32, pth, 12, [trunc, i32, 7764085]],
                            [while, ['==', afd, -4], ['set!', afd, [sys, openat, -100, ['ptr->i64', pth], 524288, 0]]],
                            [
                                'if',
                                ['<', afd, 0],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['and', ['!=', afd, -24], ['!=', afd, -23], ['!=', afd, -12]],
                                        [progn, ['store-rel', i64, cp, 0, 4096], ['if', ['!=', want_top, 0], ['store-rel', i64, cp, 8, 1]]]
                                    ],
                                    [ret, ['if', ['==', want_top, 0], 4096, 0]]
                                ]
                            ],
                            [
                                while,
                                ['==', done, 0],
                                [
                                    'let',
                                    [[nr, i64, [sys, read, afd, ['+', ['ptr->i64', buf], have], ['-', 512, have]]]],
                                    ['if', ['==', nr, -4], [continue]],
                                    ['if', ['<=', nr, 0], [break]],
                                    ['set!', have, ['+', have, nr]],
                                    [
                                        'let',
                                        [[off, i64, 0]],
                                        [
                                            while,
                                            ['<=', ['+', off, 16], have],
                                            [
                                                'let*',
                                                [
                                                    [ep, ptr, ['i64->ptr', ['+', ['ptr->i64', buf], off]]],
                                                    [at, i64, [load, i64, ep, 0]],
                                                    [av, i64, [load, i64, ep, 8]]
                                                ],
                                                ['if', ['==', at, 6], ['set!', pg, av]],
                                                ['if', ['==', at, 31], ['set!', execfn, av]],
                                                ['if', ['==', at, 0], [progn, ['set!', done, 1], [break]]]
                                            ],
                                            ['set!', off, ['+', off, 16]]
                                        ],
                                        [
                                            'if',
                                            ['==', done, 0],
                                            [
                                                'let',
                                                [['rem', i64, ['-', have, off]]],
                                                [
                                                    'if',
                                                    ['and', ['>', 'rem', 0], ['>', off, 0]],
                                                    [memcpy, buf, ['i64->ptr', ['+', ['ptr->i64', buf], off]], 'rem']
                                                ],
                                                ['set!', have, 'rem']
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['sys-void', close, afd],
                            [
                                'if',
                                ['or', ['<', pg, 4096], ['>', pg, 65536], ['!=', ['and', pg, ['-', pg, 1]], 0]],
                                ['set!', pg, 4096]
                            ],
                            ['store-rel', i64, cp, 0, pg],
                            ['if', ['==', want_top, 0], [ret, pg]],
                            ['if', ['==', execfn, 0], [progn, ['store-rel', i64, cp, 8, 1], [ret, 1]]],
                            [
                                'if',
                                ['and', ['u>', execfn, fp], ['u<', ['-', execfn, fp], 67108864]],
                                [
                                    'let',
                                    [[p, i64, execfn], [n, i64, 0]],
                                    [
                                        while,
                                        ['and', ['<', n, 4096], ['!=', [zext, i64, [load, i8, ['i64->ptr', p], 0]], 0]],
                                        ['set!', p, ['+', p, 1]],
                                        ['set!', n, ['+', n, 1]]
                                    ],
                                    [
                                        'if',
                                        ['<', n, 4096],
                                        [
                                            'let*',
                                            [['end', i64, ['+', p, 1]], [pm, i64, ['-', pg, 1]]],
                                            [
                                                'if',
                                                ['u<=', 'end', ['-', -1, pm]],
                                                [
                                                    'let',
                                                    [[top, i64, ['and', ['+', 'end', pm], ['xor', pm, -1]]]],
                                                    ['if', ['u>', top, fp], [progn, ['store-rel', i64, cp, 8, top], [ret, top]]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, 0]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Expose thread identity, stack bounds, and scheduler yield.
% local
xa_air_rt_pal_sync_net_stack_and_yield() ->
    [
        [
            routine,
            "rt_pal_tid",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [tid_i, i64, ['ptr->i64', [alloca, 8]]],
                            ['_rc', i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_threadid_np", 0, 0, tid_i]]]]
                        ],
                        [ret, [load, i64, ['i64->ptr', tid_i], 0]]
                    ]
                ],
                [portable, [ret, [sys, gettid]]]
            ]
        ],
        [
            routine,
            "rt_pal_stack_limit",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [self, i64, ['call-ext-raw', "pthread_self", 0]],
                            [top, i64, ['call-ext-raw', "pthread_get_stackaddr_np", 0, self]],
                            [sz, i64, ['call-ext-raw', "pthread_get_stacksize_np", 0, self]]
                        ],
                        ['if', ['and', ['u>', top, sz], ['u>=', sz, 131072]], [ret, ['+', ['-', top, sz], 65536]]],
                        ['if', ['and', ['u>', top, sz], ['u>=', sz, 32768]], [ret, ['+', ['-', top, sz], [shr, sz, 1]]]],
                        [ret, ['-', ['fp-get'], 524288]]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[lim, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_main_stk_limit"]], 0]]],
                        ['if', ['!=', lim, 0], [ret, lim]],
                        [ret, ['-', ['fp-get'], 6291456]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_stack_limit_raw",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    static,
                    [
                        'let',
                        [[lim, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_main_stk_limit"]], 0]]],
                        ['if', ['!=', lim, 0], [ret, lim]],
                        [ret, ['-', ['fp-get'], 524288]]
                    ]
                ],
                [
                    apple,
                    [
                        'let*',
                        [
                            [fp, i64, ['fp-get']],
                            [self, i64, ['call-ext-raw', "pthread_self", 0]],
                            [top, i64, ['call-ext-raw', "pthread_get_stackaddr_np", 0, self]],
                            [sz, i64, ['call-ext-raw', "pthread_get_stacksize_np", 0, self]]
                        ],
                        [
                            'if',
                            ['and', ['u>', top, sz], ['!=', sz, 0]],
                            [
                                'let',
                                [[base, i64, ['-', top, sz]]],
                                [
                                    'if',
                                    ['and', ['u>', fp, base], ['u<', fp, top]],
                                    [
                                        progn,
                                        ['if', ['u>=', sz, 131072], [ret, ['+', base, 65536]]],
                                        ['if', ['u>=', sz, 32768], [ret, ['+', base, [shr, sz, 1]]]]
                                    ]
                                ],
                                [ret, -1]
                            ]
                        ],
                        [ret, ['-', fp, 524288]]
                    ]
                ],
                [
                    portable,
                    [
                        'let*',
                        [[fp, i64, ['fp-get']], [ptop, i64, [call, "rt_pal_auxv_query", 2, 0]]],
                        [
                            'if',
                            [
                                'or',
                                ['==', ptop, 0],
                                ['and', ['u>', ptop, 1], ['u<', fp, ptop], ['u<', ['-', ptop, fp], 67108864]]
                            ],
                            [
                                'if',
                                ['==', [sys, gettid], [sys, getpid]],
                                [
                                    'let*',
                                    [[rlim, ptr, [alloca, 16]], [rrc, i64, [sys, prlimit64, 0, 3, 0, ['ptr->i64', rlim]]]],
                                    [
                                        'if',
                                        ['==', rrc, 0],
                                        [
                                            'let',
                                            [[slim, i64, ['and', [load, i64, rlim, 0], -4096]]],
                                            [
                                                'if',
                                                ['and', ['u>=', slim, 32768], ['u<=', slim, 67108864]],
                                                [
                                                    'let',
                                                    [[top, i64, ['if', ['u>', ptop, 1], ptop, [call, "rt_pal_auxv_query", 1, fp]]]],
                                                    [
                                                        'if',
                                                        ['and', ['u>', top, 1], ['u>', top, slim]],
                                                        [
                                                            'let',
                                                            [[bot, i64, ['-', top, slim]]],
                                                            [
                                                                'if',
                                                                ['and', ['u<', fp, top], ['u>', fp, bot]],
                                                                [ret, ['+', bot, ['if', ['u>=', slim, 131072], 65536, [shr, slim, 1]]]]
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
                        [
                            'let*',
                            [
                                [attr_i, i64, ['ptr->i64', [alloca, 64]]],
                                [addr_i, i64, ['ptr->i64', [alloca, 8]]],
                                [sz_i, i64, ['ptr->i64', [alloca, 8]]],
                                [self, i64, ['call-ext-raw', "pthread_self", 0]],
                                [rc1, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_getattr_np", 0, self, attr_i]]]]
                            ],
                            [
                                'if',
                                ['==', rc1, 0],
                                [
                                    'let',
                                    [
                                        [
                                            rc2,
                                            i64,
                                            [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_attr_getstack", 0, attr_i, addr_i, sz_i]]]
                                        ]
                                    ],
                                    ['call-ext-raw-void', "pthread_attr_destroy", 0, attr_i],
                                    [
                                        'if',
                                        ['==', rc2, 0],
                                        [
                                            'let',
                                            [[base, i64, [load, i64, ['i64->ptr', addr_i], 0]], [sz, i64, [load, i64, ['i64->ptr', sz_i], 0]]],
                                            [
                                                'if',
                                                ['and', ['!=', base, 0], ['u<=', base, ['-', -1, sz]]],
                                                [
                                                    'let*',
                                                    [['end', i64, ['+', base, sz]], [hi, i64, ['if', ['u<=', 'end', -4097], ['+', 'end', 4096], -1]]],
                                                    [
                                                        'if',
                                                        ['and', ['u>', fp, base], ['u<', fp, hi]],
                                                        [
                                                            progn,
                                                            ['if', ['u>=', sz, 131072], [ret, ['+', base, 65536]]],
                                                            ['if', ['u>=', sz, 32768], [ret, ['+', base, [shr, sz, 1]]]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [ret, -1]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, ['-', fp, 524288]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_sched_yield",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [impl, [apple, ['call-ext-raw-void', "sched_yield", 0]], [portable, ['sys-void', sched_yield]]]
        ]
    ].

%% Provide futex setup, teardown, wait, and wake across native ABIs.
% local
xa_air_rt_pal_sync_net_futex() ->
    [
        [
            routine,
            "rt_pal_futex_table_init",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[base, i64, ['sym-addr', "rt_pal_futex_table"]], [i, i64, 0]],
                        [
                            while,
                            ['<', i, 64],
                            [
                                'let*',
                                [
                                    [b, i64, ['+', base, [shl, i, 7]]],
                                    [rc1, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_mutex_init", 0, b, 0]]]]
                                ],
                                [
                                    'if',
                                    ['!=', rc1, 0],
                                    [
                                        progn,
                                        [
                                            'let',
                                            [[j, i64, ['-', i, 1]]],
                                            [
                                                while,
                                                ['>=', j, 0],
                                                [
                                                    'let',
                                                    [[bj, i64, ['+', base, [shl, j, 7]]]],
                                                    ['call-ext-raw-void', "pthread_cond_destroy", 0, ['+', bj, 64]],
                                                    ['call-ext-raw-void', "pthread_mutex_destroy", 0, bj],
                                                    [store, i64, ['i64->ptr', ['+', bj, 112]], 0, 0]
                                                ],
                                                ['set!', j, ['-', j, 1]]
                                            ]
                                        ],
                                        [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc1]]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[rc2, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_cond_init", 0, ['+', b, 64], 0]]]]],
                                    [
                                        'if',
                                        ['!=', rc2, 0],
                                        [
                                            progn,
                                            ['call-ext-raw-void', "pthread_mutex_destroy", 0, b],
                                            [
                                                'let',
                                                [[j, i64, ['-', i, 1]]],
                                                [
                                                    while,
                                                    ['>=', j, 0],
                                                    [
                                                        'let',
                                                        [[bj, i64, ['+', base, [shl, j, 7]]]],
                                                        ['call-ext-raw-void', "pthread_cond_destroy", 0, ['+', bj, 64]],
                                                        ['call-ext-raw-void', "pthread_mutex_destroy", 0, bj],
                                                        [store, i64, ['i64->ptr', ['+', bj, 112]], 0, 0]
                                                    ],
                                                    ['set!', j, ['-', j, 1]]
                                                ]
                                            ],
                                            [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc2]]]
                                        ]
                                    ]
                                ],
                                [store, i64, ['i64->ptr', ['+', b, 112]], 0, 1]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, 0]]
            ]
        ],
        [
            routine,
            "rt_pal_futex_table_destroy",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[base, i64, ['sym-addr', "rt_pal_futex_table"]], [i, i64, 0]],
                        [
                            while,
                            ['<', i, 64],
                            [
                                'let',
                                [[b, i64, ['+', base, [shl, i, 7]]]],
                                [
                                    'if',
                                    ['!=', [load, i64, ['i64->ptr', ['+', b, 112]], 0], 0],
                                    [
                                        progn,
                                        ['call-ext-raw-void', "pthread_cond_destroy", 0, ['+', b, 64]],
                                        ['call-ext-raw-void', "pthread_mutex_destroy", 0, b],
                                        [store, i64, ['i64->ptr', ['+', b, 112]], 0, 0]
                                    ]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_pal_futex_wait",
            [[addr, i64], [expected, i64], [timeout_ns, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [idx, i64, ['and', [shr, addr, 3], 63]],
                            [b, i64, ['+', ['sym-addr', "rt_pal_futex_table"], [shl, idx, 7]]],
                            [rc_lk, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_mutex_lock", 0, b]]]]
                        ],
                        ['if', ['!=', rc_lk, 0], [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc_lk]]]],
                        [
                            'let',
                            [
                                [cur, i64, [sext, i64, ['load-acq', i32, ['i64->ptr', addr], 0]]],
                                [exp32, i64, [sext, i64, [trunc, i32, expected]]]
                            ],
                            ['if', ['!=', cur, exp32], [progn, ['call-ext-raw-void', "pthread_mutex_unlock", 0, b], [ret, -11]]]
                        ],
                        [
                            'if',
                            ['<', timeout_ns, -1],
                            [progn, ['call-ext-raw-void', "pthread_mutex_unlock", 0, b], [ret, -22]]
                        ],
                        [
                            'let',
                            [[rc_w, i64, 0]],
                            [
                                'if',
                                ['==', timeout_ns, -1],
                                ['set!', rc_w, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_cond_wait", 0, ['+', b, 64], b]]]],
                                [
                                    'let*',
                                    [[ts_i, i64, ['ptr->i64', [alloca, 16]]], [ts, ptr, ['i64->ptr', ts_i]]],
                                    [store, i64, ts, 0, [sdiv, timeout_ns, 1000000000]],
                                    [store, i64, ts, 8, [srem, timeout_ns, 1000000000]],
                                    [
                                        'set!',
                                        rc_w,
                                        [
                                            sext,
                                            i64,
                                            [trunc, i32, ['call-ext-raw', "pthread_cond_timedwait_relative_np", 0, ['+', b, 64], b, ts_i]]
                                        ]
                                    ]
                                ]
                            ],
                            ['call-ext-raw-void', "pthread_mutex_unlock", 0, b],
                            ['if', ['==', rc_w, 0], [ret, 0]],
                            [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc_w]]]
                        ]
                    ]
                ],
                [
                    portable,
                    ['if', ['<', timeout_ns, -1], [ret, -22]],
                    [
                        'if',
                        ['==', timeout_ns, -1],
                        [ret, [sys, futex, addr, 128, expected, 0, 0, 0]],
                        [
                            'let*',
                            [[ts, ptr, [alloca, 16]]],
                            [store, i64, ts, 0, [sdiv, timeout_ns, 1000000000]],
                            [store, i64, ts, 8, [srem, timeout_ns, 1000000000]],
                            [ret, [sys, futex, addr, 128, expected, ['ptr->i64', ts], 0, 0]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_futex_wake",
            [[addr, i64], [count, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [idx, i64, ['and', [shr, addr, 3], 63]],
                            [b, i64, ['+', ['sym-addr', "rt_pal_futex_table"], [shl, idx, 7]]],
                            [rc_lk, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_mutex_lock", 0, b]]]]
                        ],
                        ['if', ['!=', rc_lk, 0], [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc_lk]]]],
                        [
                            'let',
                            [[rc_w, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_cond_broadcast", 0, ['+', b, 64]]]]]],
                            ['call-ext-raw-void', "pthread_mutex_unlock", 0, b],
                            ['if', ['==', rc_w, 0], [ret, 0]],
                            [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc_w]]]
                        ]
                    ]
                ],
                [portable, [ret, [sys, futex, addr, 129, count, 0, 0, 0]]]
            ]
        ]
    ].

%% Translate socket address buffers between the PAL and Darwin layouts.
% local
xa_air_rt_pal_sync_net_sockaddr() ->
    [
        [
            routine,
            "rt_pal_sockaddr_to_darwin",
            [[src, i64], [slen, i64], [dst, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['==', src, 0], ['<', slen, 2], ['>', slen, 128]], [ret, src]],
            [memcpy, ['i64->ptr', dst], ['i64->ptr', src], slen],
            [
                'let',
                [
                    [b0, i64, [zext, i64, [load, i8, ['i64->ptr', dst], 0]]],
                    [b1, i64, [zext, i64, [load, i8, ['i64->ptr', dst], 1]]]
                ],
                [
                    'if',
                    ['==', b1, 0],
                    [
                        'if',
                        ['or', ['==', b0, 1], ['==', b0, 2]],
                        [
                            progn,
                            [
                                store,
                                i8,
                                ['i64->ptr', dst],
                                0,
                                [trunc, i8, ['if', ['and', ['==', b0, 1], ['>', slen, 106]], 106, slen]]
                            ],
                            [store, i8, ['i64->ptr', dst], 1, [trunc, i8, b0]]
                        ],
                        [
                            'if',
                            ['==', b0, 10],
                            [
                                progn,
                                [store, i8, ['i64->ptr', dst], 0, [trunc, i8, slen]],
                                [store, i8, ['i64->ptr', dst], 1, [trunc, i8, 30]]
                            ]
                        ]
                    ]
                ]
            ],
            [ret, dst]
        ],
        [
            routine,
            "rt_pal_sun_path_too_long",
            [[sa, i64], [slen, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['or', ['==', sa, 0], ['<', slen, 3]], [ret, 0]],
            ['if', ['!=', [zext, i64, [load, i16, ['i64->ptr', sa], 0]], 1], [ret, 0]],
            [
                'let',
                [[n, i64, 0], [lim, i64, ['-', slen, 2]]],
                [
                    while,
                    ['<', n, lim],
                    ['if', ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', sa, 2]], n]], 0], [break]],
                    ['set!', n, ['+', n, 1]]
                ],
                [ret, ['if', ['>', n, 103], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_pal_sockaddr_len_darwin",
            [[sa, i64], [slen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['==', sa, 0], ['<', slen, 2]], [ret, slen]],
            [
                'if',
                ['and', ['==', [zext, i64, [load, i8, ['i64->ptr', sa], 1]], 1], ['>', slen, 106]],
                [ret, 106]
            ],
            [ret, slen]
        ],
        [
            routine,
            "rt_pal_sockaddr_from_darwin",
            [[addr, i64], [addrlen_ptr, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            ['if', ['==', addr, 0], [ret]],
            [
                'if',
                ['and', ['!=', addrlen_ptr, 0], ['<', [zext, i64, [load, i32, ['i64->ptr', addrlen_ptr], 0]], 2]],
                [ret]
            ],
            [
                'let',
                [[fam, i64, [zext, i64, [load, i8, ['i64->ptr', addr], 1]]]],
                ['if', ['==', fam, 30], ['set!', fam, 10]],
                [store, i16, ['i64->ptr', addr], 0, [trunc, i16, fam]]
            ],
            [ret]
        ]
    ].

%% Provide socket creation and connection setup on each native ABI.
% local
xa_air_rt_pal_sync_net_connections() ->
    [
        [
            routine,
            "rt_pal_socket",
            [[domain, i64], [stype, i64], [proto, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [ddom, i64, ['if', ['==', domain, 10], 30, domain]],
                            [base_ty, i64, ['and', stype, 255]],
                            [want_nb, b1, ['!=', ['and', stype, 2048], 0]],
                            [want_ce, b1, ['!=', ['and', stype, 524288], 0]],
                            [fd, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "socket", 0, ddom, base_ty, proto]]]]
                        ],
                        ['if', ['<', fd, 0], [tailcall, "rt_pal_neg_errno"]],
                        [
                            'let',
                            [[one_i, i64, ['ptr->i64', [alloca, 8]]]],
                            [store, i32, ['i64->ptr', one_i], 0, [trunc, i32, 1]],
                            ['call-ext-raw-void', "setsockopt", 0, fd, 65535, 4130, one_i, 4]
                        ],
                        ['if', want_ce, ['call-void', "rt_pal_fcntl_cloexec", fd]],
                        ['if', want_nb, ['call-void', "rt_pal_fcntl_nonblock", fd, 1]],
                        [ret, fd]
                    ]
                ],
                [portable, [ret, [sys, socket, domain, stype, proto]]]
            ]
        ],
        [
            routine,
            "rt_pal_bind",
            [[fd, i64], [addr, i64], [addrlen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    ['if', ['!=', [call, "rt_pal_sun_path_too_long", addr, addrlen], 0], [ret, -36]],
                    [
                        'let*',
                        [
                            [sa_i, i64, ['ptr->i64', [alloca, 128]]],
                            [p, i64, [call, "rt_pal_sockaddr_to_darwin", addr, addrlen, sa_i]],
                            [
                                rc,
                                i64,
                                [
                                    sext,
                                    i64,
                                    [trunc, i32, ['call-ext-raw', "bind", 0, fd, p, [call, "rt_pal_sockaddr_len_darwin", p, addrlen]]]
                                ]
                            ]
                        ],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, bind, fd, addr, addrlen]]]
            ]
        ],
        [
            routine,
            "rt_pal_listen",
            [[fd, i64], [backlog, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "listen", 0, fd, backlog]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, listen, fd, backlog]]]
            ]
        ],
        [
            routine,
            "rt_pal_accept",
            [[fd, i64], [addr, i64], [addrlen_ptr, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[cfd, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "accept", 0, fd, addr, addrlen_ptr]]]]],
                        ['if', ['<', cfd, 0], [tailcall, "rt_pal_neg_errno"]],
                        ['call-void', "rt_pal_sockaddr_from_darwin", addr, addrlen_ptr],
                        ['call-void', "rt_pal_fcntl_cloexec", cfd],
                        ['call-void', "rt_pal_fcntl_nonblock", cfd, ['if', ['!=', ['and', flags, 2048], 0], 1, 0]],
                        [ret, cfd]
                    ]
                ],
                [portable, [ret, [sys, accept4, fd, addr, addrlen_ptr, flags]]]
            ]
        ],
        [
            routine,
            "rt_pal_connect",
            [[fd, i64], [addr, i64], [addrlen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    ['if', ['!=', [call, "rt_pal_sun_path_too_long", addr, addrlen], 0], [ret, -36]],
                    [
                        'let*',
                        [
                            [sa_i, i64, ['ptr->i64', [alloca, 128]]],
                            [p, i64, [call, "rt_pal_sockaddr_to_darwin", addr, addrlen, sa_i]],
                            [
                                rc,
                                i64,
                                [
                                    sext,
                                    i64,
                                    [
                                        trunc,
                                        i32,
                                        ['call-ext-raw', "connect", 0, fd, p, [call, "rt_pal_sockaddr_len_darwin", p, addrlen]]
                                    ]
                                ]
                            ]
                        ],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, connect, fd, addr, addrlen]]]
            ]
        ]
    ].

%% Provide socket message I/O and map Darwin socket option numbers.
% local
xa_air_rt_pal_sync_net_messages() ->
    [
        [
            routine,
            "rt_pal_sendto",
            [[fd, i64], [buf, i64], [n, i64], [flags, i64], [addr, i64], [addrlen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    ['if', ['!=', [call, "rt_pal_sun_path_too_long", addr, addrlen], 0], [ret, -36]],
                    [
                        'let*',
                        [
                            [sa_i, i64, ['ptr->i64', [alloca, 128]]],
                            [p, i64, ['if', ['!=', addr, 0], [call, "rt_pal_sockaddr_to_darwin", addr, addrlen, sa_i], 0]],
                            [dfl0, i64, ['and', flags, -16449]],
                            [dfl, i64, ['if', ['!=', ['and', flags, 64], 0], ['or', dfl0, 128], dfl0]],
                            [dlen, i64, ['if', ['!=', p, 0], [call, "rt_pal_sockaddr_len_darwin", p, addrlen], 0]],
                            [rc, i64, ['call-ext-raw', "sendto", 0, fd, buf, n, dfl, p, dlen]]
                        ],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, rc]
                    ]
                ],
                [portable, [ret, [sys, sendto, fd, buf, n, flags, addr, addrlen]]]
            ]
        ],
        [
            routine,
            "rt_pal_sendmsg",
            [[fd, i64], [mh, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [dfl0, i64, ['and', flags, -16449]],
                            [dfl, i64, ['if', ['!=', ['and', flags, 64], 0], ['or', dfl0, 128], dfl0]],
                            [rc, i64, ['call-ext-raw', "sendmsg", 0, fd, mh, dfl]]
                        ],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, rc]
                    ]
                ],
                [portable, [ret, -38]]
            ]
        ],
        [
            routine,
            "rt_pal_recvfrom",
            [[fd, i64], [buf, i64], [n, i64], [flags, i64], [addr, i64], [addrlen_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [dfl0, i64, ['and', flags, -65]],
                            [dfl, i64, ['if', ['!=', ['and', flags, 64], 0], ['or', dfl0, 128], dfl0]],
                            [rc, i64, ['call-ext-raw', "recvfrom", 0, fd, buf, n, dfl, addr, addrlen_ptr]]
                        ],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        ['call-void', "rt_pal_sockaddr_from_darwin", addr, addrlen_ptr],
                        [ret, rc]
                    ]
                ],
                [portable, [ret, [sys, recvfrom, fd, buf, n, flags, addr, addrlen_ptr]]]
            ]
        ],
        [
            routine,
            "rt_pal_darwin_so_opt",
            [[optname, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['==', optname, 1], [ret, 1]],
            ['if', ['==', optname, 2], [ret, 4]],
            ['if', ['==', optname, 3], [ret, 4104]],
            ['if', ['==', optname, 4], [ret, 4103]],
            ['if', ['==', optname, 5], [ret, 16]],
            ['if', ['==', optname, 6], [ret, 32]],
            ['if', ['==', optname, 7], [ret, 4097]],
            ['if', ['==', optname, 8], [ret, 4098]],
            ['if', ['==', optname, 9], [ret, 8]],
            ['if', ['==', optname, 10], [ret, 256]],
            ['if', ['==', optname, 13], [ret, 4224]],
            ['if', ['==', optname, 15], [ret, 512]],
            ['if', ['==', optname, 18], [ret, 4100]],
            ['if', ['==', optname, 19], [ret, 4099]],
            ['if', ['==', optname, 20], [ret, 4102]],
            ['if', ['==', optname, 21], [ret, 4101]],
            [ret, -1]
        ]
    ].

%% Provide socket option access, name queries, shutdown, and polling.
% local
xa_air_rt_pal_sync_net_options_and_poll() ->
    [
        [
            routine,
            "rt_pal_setsockopt",
            [[fd, i64], [level, i64], [optname, i64], [optval, i64], [optlen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [
                            [dlvl, i64, ['if', ['==', level, 1], 65535, level]],
                            [dopt, i64, ['if', ['==', level, 1], [call, "rt_pal_darwin_so_opt", optname], optname]]
                        ],
                        ['if', ['<', dopt, 0], [ret, -92]],
                        ['if', ['and', ['==', level, 41], ['==', optname, 26]], ['set!', dopt, 27]],
                        [
                            'let',
                            [
                                [
                                    rc,
                                    i64,
                                    [sext, i64, [trunc, i32, ['call-ext-raw', "setsockopt", 0, fd, dlvl, dopt, optval, optlen]]]
                                ]
                            ],
                            ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                            [ret, 0]
                        ]
                    ]
                ],
                [portable, [ret, [sys, setsockopt, fd, level, optname, optval, optlen]]]
            ]
        ],
        [
            routine,
            "rt_pal_getsockopt",
            [[fd, i64], [level, i64], [optname, i64], [optval, i64], [optlen_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [
                            [dlvl, i64, ['if', ['==', level, 1], 65535, level]],
                            [dopt, i64, ['if', ['==', level, 1], [call, "rt_pal_darwin_so_opt", optname], optname]]
                        ],
                        ['if', ['<', dopt, 0], [ret, -92]],
                        ['if', ['and', ['==', level, 41], ['==', optname, 26]], ['set!', dopt, 27]],
                        [
                            'let',
                            [
                                [
                                    rc,
                                    i64,
                                    [sext, i64, [trunc, i32, ['call-ext-raw', "getsockopt", 0, fd, dlvl, dopt, optval, optlen_ptr]]]
                                ]
                            ],
                            ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                            [ret, 0]
                        ]
                    ]
                ],
                [portable, [ret, [sys, getsockopt, fd, level, optname, optval, optlen_ptr]]]
            ]
        ],
        [
            routine,
            "rt_pal_getsockname",
            [[fd, i64], [addr, i64], [addrlen_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [static, [ret, -38]],
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "getsockname", 0, fd, addr, addrlen_ptr]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        ['call-void', "rt_pal_sockaddr_from_darwin", addr, addrlen_ptr],
                        [ret, 0]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "getsockname", 0, fd, addr, addrlen_ptr]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_getpeername",
            [[fd, i64], [addr, i64], [addrlen_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [static, [ret, -38]],
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "getpeername", 0, fd, addr, addrlen_ptr]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        ['call-void', "rt_pal_sockaddr_from_darwin", addr, addrlen_ptr],
                        [ret, 0]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "getpeername", 0, fd, addr, addrlen_ptr]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_shutdown",
            [[fd, i64], [how, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "shutdown", 0, fd, how]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, shutdown, fd, how]]]
            ]
        ],
        [
            routine,
            "rt_pal_poll",
            [[fds, i64], [nfds, i64], [timeout_ms, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "poll", 0, fds, nfds, timeout_ms]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, rc]
                    ]
                ],
                [
                    portable,
                    [
                        'if',
                        ['<', timeout_ms, 0],
                        [ret, [sys, ppoll, fds, nfds, 0, 0, 8]],
                        [
                            'let',
                            [[ts, ptr, [alloca, 16]]],
                            [store, i64, ts, 0, [sdiv, timeout_ms, 1000]],
                            [store, i64, ts, 8, ['*', [srem, timeout_ms, 1000], 1000000]],
                            [ret, [sys, ppoll, fds, nfds, ['ptr->i64', ts], 0, 8]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Return PAL threading, stack bounds, Darwin 64-bucket futex parking table, and socket routines.
xa_air_rt_pal_sync_net_routines() ->
    _Th1 = xa_air_rt_pal_sync_net_options_and_poll(),
    _Th2 = xa_append_fast(xa_air_rt_pal_sync_net_messages(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_pal_sync_net_connections(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_pal_sync_net_sockaddr(), _Th3),
    _Th5 = xa_append_fast(xa_air_rt_pal_sync_net_futex(), _Th4),
    _Th6 = xa_append_fast(xa_air_rt_pal_sync_net_stack_and_yield(), _Th5),
    _Th7 = xa_append_fast(xa_air_rt_pal_sync_net_auxv(), _Th6),
    _Th8 = xa_append_fast(xa_air_rt_pal_sync_net_spawn_tc(), _Th7),
    _Th9 = xa_append_fast(xa_air_rt_pal_sync_net_trampoline(), _Th8),
    xa_append_fast(xa_air_rt_pal_sync_net_threads(), _Th9).

%% Emit the cold stock Linux ELF64 vDSO resolver. Other targets never call these helpers.
% local
xa_air_rt_pal_vdso_resolver() ->
    [
        [
            routine,
            "rt_pal_vdso_ehdr",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[p, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]]],
                ['if', ['==', p, 0], [ret, 0]],
                [while, ['!=', [load, i64, ['i64->ptr', p], 0], 0], ['set!', p, ['+', p, 8]]],
                ['set!', p, ['+', p, 8]],
                [
                    'let',
                    [[i, i64, 0]],
                    [
                        while,
                        ['<', i, 64],
                        [
                            'let',
                            [[tag, i64, [load, i64, ['i64->ptr', p], 0]]],
                            ['if', ['==', tag, 0], [ret, 0]],
                            ['if', ['==', tag, 33], [ret, [load, i64, ['i64->ptr', p], 8]]]
                        ],
                        ['set!', i, ['+', i, 1]],
                        ['set!', p, ['+', p, 16]]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_pal_vdso_copy",
            [[dst, i64], [src, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[fds, ptr, [alloca, 8]]],
                ['if', ['!=', [sys, pipe2, ['ptr->i64', fds], 524288], 0], [ret, 0]],
                [
                    'let',
                    [
                        [rd, i64, [zext, i64, [load, i32, fds, 0]]],
                        [wr, i64, [zext, i64, [load, i32, fds, 4]]],
                        [got, i64, 0]
                    ],
                    ['if', ['==', [sys, write, wr, src, n], n], ['set!', got, [sys, read, rd, dst, n]]],
                    ['sys-void', close, wr],
                    ['sys-void', close, rd],
                    [ret, ['if', ['==', got, n], 1, 0]]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_vdso_symbol",
            [[page, i64], [dyn, i64], [dynsz, i64], [loadva, i64], [filesz, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [
                    [hash, i64, -1],
                    [symtab, i64, -1],
                    [strtab, i64, -1],
                    [strsz, i64, 0],
                    [syment, i64, 0],
                    [i, i64, 0],
                    [limit, i64, ['if', ['<', filesz, 4096], filesz, 4096]]
                ],
                [
                    while,
                    ['<', i, dynsz],
                    [
                        'let*',
                        [
                            [ent, ptr, ['i64->ptr', ['+', ['+', page, dyn], i]]],
                            [tag, i64, [load, i64, ent, 0]],
                            [v, i64, [load, i64, ent, 8]],
                            [off, i64, ['if', ['u>=', v, loadva], ['-', v, loadva], -1]]
                        ],
                        ['if', ['==', tag, 0], [break]],
                        ['if', ['==', tag, 4], ['set!', hash, off]],
                        ['if', ['==', tag, 5], ['set!', strtab, off]],
                        ['if', ['==', tag, 6], ['set!', symtab, off]],
                        ['if', ['==', tag, 10], ['set!', strsz, v]],
                        ['if', ['==', tag, 11], ['set!', syment, v]]
                    ],
                    ['set!', i, ['+', i, 16]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', i, dynsz],
                        ['!=', syment, 24],
                        ['<', hash, 0],
                        ['>', hash, ['-', limit, 8]],
                        ['<', symtab, 0],
                        ['>', symtab, limit],
                        ['<', strtab, 0],
                        ['>', strtab, limit],
                        ['<=', strsz, 0],
                        ['>', strsz, ['-', limit, strtab]]
                    ],
                    [ret, 0, 0]
                ],
                [
                    'let*',
                    [
                        [h, ptr, ['i64->ptr', ['+', page, hash]]],
                        [buckets, i64, [zext, i64, [load, i32, h, 0]]],
                        [n, i64, [zext, i64, [load, i32, h, 4]]],
                        [arm, i64, ['arch-id']],
                        [
                            name,
                            i64,
                            [
                                'if',
                                ['==', arm, 1],
                                ['val->i64', [data, "rt_d_vdso_clock_a64"]],
                                ['val->i64', [data, "rt_d_vdso_clock_x64"]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<=', buckets, 0],
                            ['<=', n, 1],
                            ['>', ['*', ['+', buckets, n], 4], ['-', ['-', limit, hash], 8]],
                            ['>', ['*', n, 24], ['-', limit, symtab]]
                        ],
                        [ret, 0, 0]
                    ],
                    ['set!', i, 1],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let*',
                            [
                                [s, ptr, ['i64->ptr', ['+', ['+', page, symtab], ['*', i, 24]]]],
                                [noff, i64, [zext, i64, [load, i32, s, 0]]],
                                [info, i64, [zext, i64, [load, i8, s, 4]]],
                                [shndx, i64, [zext, i64, [load, i16, s, 6]]],
                                [va, i64, [load, i64, s, 8]],
                                [sz, i64, [load, i64, s, 16]],
                                [off, i64, ['if', ['u>=', va, loadva], ['-', va, loadva], -1]]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['or', ['==', info, 18], ['==', info, 34]],
                                    ['>', shndx, 0],
                                    ['<', shndx, 65280],
                                    ['>', off, 0],
                                    ['<', off, filesz],
                                    ['>', sz, 0],
                                    ['<=', sz, ['-', filesz, off]],
                                    ['or', ['==', arm, 0], ['==', ['and', off, 3], 0]],
                                    ['<', noff, strsz]
                                ],
                                [
                                    'let',
                                    [[ns, i64, ['+', ['+', page, strtab], noff]], [j, i64, 0]],
                                    [
                                        while,
                                        ['and', ['<', j, ['-', strsz, noff]], ['<', j, 24]],
                                        [
                                            'let',
                                            [
                                                [a, i64, [zext, i64, [load, i8, ['i64->ptr', ns], j]]],
                                                [b, i64, [zext, i64, [load, i8, ['i64->ptr', name], j]]]
                                            ],
                                            ['if', ['!=', a, b], [break]],
                                            ['if', ['==', a, 0], [ret, off, sz]]
                                        ],
                                        ['set!', j, ['+', j, 1]]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret, 0, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_vdso_lookup",
            [[base, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['or', ['<=', base, 0], ['>', base, 9223372036854710272], ['!=', ['and', base, 4095], 0]],
                [ret, 0]
            ],
            [
                'let*',
                [[bp, ptr, [alloca, 4096]], [page, i64, ['ptr->i64', bp]]],
                ['if', ['==', [call, "rt_pal_vdso_copy", page, base, 4096], 0], [ret, 0]],
                [
                    'if',
                    [
                        'or',
                        ['!=', [zext, i64, [load, i32, bp, 0]], 1179403647],
                        ['!=', [zext, i64, [load, i16, bp, 4]], 258],
                        ['!=', [zext, i64, [load, i8, bp, 6]], 1],
                        ['!=', [zext, i64, [load, i16, bp, 16]], 3],
                        ['!=', [zext, i64, [load, i16, bp, 18]], ['if', ['==', ['arch-id'], 1], 183, 62]],
                        ['!=', [zext, i64, [load, i32, bp, 20]], 1],
                        ['!=', [zext, i64, [load, i16, bp, 52]], 64],
                        ['!=', [zext, i64, [load, i16, bp, 54]], 56]
                    ],
                    [ret, 0]
                ],
                [
                    'let',
                    [
                        [phoff, i64, [load, i64, bp, 32]],
                        [n, i64, [zext, i64, [load, i16, bp, 56]]],
                        [loadva, i64, 0],
                        [filesz, i64, 0],
                        [dyn, i64, -1],
                        [dynva, i64, 0],
                        [dynsz, i64, 0],
                        [i, i64, 0]
                    ],
                    ['if', ['or', ['<', phoff, 64], ['<=', n, 0], ['>', phoff, ['-', 4096, ['*', n, 56]]]], [ret, 0]],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let*',
                            [
                                [p, ptr, ['i64->ptr', ['+', ['+', page, phoff], ['*', i, 56]]]],
                                [tag, i64, [zext, i64, [load, i32, p, 0]]],
                                [off, i64, [load, i64, p, 8]],
                                [va, i64, [load, i64, p, 16]],
                                [sz, i64, [load, i64, p, 32]]
                            ],
                            [
                                'if',
                                ['==', tag, 1],
                                [
                                    progn,
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['!=', filesz, 0],
                                            ['!=', off, 0],
                                            ['<', va, 0],
                                            ['<', sz, ['+', phoff, ['*', n, 56]]],
                                            ['>', sz, 65536],
                                            ['<', [load, i64, p, 40], sz],
                                            ['!=', [zext, i64, [load, i32, p, 4]], 5]
                                        ],
                                        [ret, 0]
                                    ],
                                    ['set!', loadva, va],
                                    ['set!', filesz, sz]
                                ]
                            ],
                            [
                                'if',
                                ['==', tag, 2],
                                [
                                    progn,
                                    ['if', ['or', ['!=', dyn, -1], ['<', off, 64], ['<=', sz, 0], ['!=', ['and', sz, 15], 0]], [ret, 0]],
                                    ['set!', dyn, off],
                                    ['set!', dynva, va],
                                    ['set!', dynsz, sz]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        'let',
                        [[limit, i64, ['if', ['<', filesz, 4096], filesz, 4096]]],
                        [
                            'if',
                            [
                                'or',
                                ['<', dyn, 0],
                                ['>', dyn, limit],
                                ['u<', dynva, loadva],
                                ['!=', ['-', dynva, loadva], dyn],
                                ['>', dynsz, ['-', limit, dyn]]
                            ],
                            [ret, 0]
                        ]
                    ],
                    [
                        'let-mv',
                        [[off, i64], [size, i64]],
                        [call, "rt_pal_vdso_symbol", page, dyn, dynsz, loadva, filesz],
                        ['if', ['==', off, 0], [ret, 0]],
                        [
                            'let',
                            [[p, i64, ['if', ['<', off, 4096], 4096, ['and', off, -4096]]]],
                            [
                                while,
                                ['<', p, ['+', off, size]],
                                ['if', ['==', [call, "rt_pal_vdso_copy", page, ['+', base, p], 1], 0], [ret, 0]],
                                ['set!', p, ['+', p, 4096]]
                            ]
                        ],
                        [ret, ['+', base, off]]
                    ]
                ]
            ]
        ]
    ].

%% Emit stock clock dispatch and its compiler-visible builtin overrides. Keep all other targets on their old paths.
% local
xa_air_rt_pal_vdso_clock() ->
    [
        [
            routine,
            "rt_pal_vdso_probe",
            [[entry, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [ret, 0]],
            [
                'let-mv',
                [[old, i64], [won, b1]],
                [cas, i64, ['i64->ptr', entry], 0, 0, -1],
                ['if', ['not', won], [ret, old]],
                [
                    'let',
                    [[fn, i64, [call, "rt_pal_vdso_lookup", [call, "rt_pal_vdso_ehdr"]]]],
                    ['store-rel', i64, ['i64->ptr', entry], 0, ['if', ['==', fn, 0], -2, fn]],
                    [ret, fn]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_vdso_gettime",
            [[clk, i64], [ts_i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [static, [tailcall, "rt_pal_vdso_gettime_raw", clk, ts_i]],
                [
                    'linux-glibc',
                    [
                        'if',
                        ['==', [sext, i64, [trunc, i32, ['call-ext-raw', "clock_gettime", 0, clk, ts_i]]], 0],
                        [ret, 0]
                    ],
                    [ret, [sys, clock_gettime, clk, ts_i]]
                ],
                [linux, [tailcall, "rt_pal_vdso_gettime_raw", clk, ts_i]],
                [portable, [ret, [sys, clock_gettime, clk, ts_i]]]
            ]
        ],
        [
            routine,
            "rt_pal_vdso_gettime_raw",
            [[clk, i64], [ts_i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    linux,
                    [
                        'let*',
                        [
                            [clo, i64, ['val->i64', [data, "rt_vdso_clock_clo"]]],
                            [entry, i64, ['+', clo, 8]],
                            [fn, i64, ['load-acq', i64, ['i64->ptr', entry], 0]]
                        ],
                        ['if', ['==', fn, 0], ['set!', fn, [call, "rt_pal_vdso_probe", entry]]],
                        [
                            'if',
                            [
                                'and',
                                ['>', fn, 0],
                                [
                                    '==',
                                    [
                                        sext,
                                        i64,
                                        [
                                            trunc,
                                            i32,
                                            ['val->i64', ['call-clo', ['i64->val', ['or', clo, 4]], ['i64->val', clk], ['i64->val', ts_i]]]
                                        ]
                                    ],
                                    0
                                ]
                            ],
                            [ret, 0]
                        ],
                        [ret, [sys, clock_gettime, clk, ts_i]]
                    ]
                ],
                [portable, [ret, [sys, clock_gettime, clk, ts_i]]]
            ]
        ],
        [
            routine,
            "rt_b_sys_time_ns",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [
                'let',
                [[tot, i64, 0]],
                [
                    impl,
                    [apple, ['set!', tot, [call, "rt_pal_clock_ns"]]],
                    [
                        linux,
                        [
                            'let',
                            [['ts-i', i64, ['ptr->i64', [alloca, 16]]]],
                            ['if', ['!=', [call, "rt_pal_vdso_gettime", 1, 'ts-i'], 0], [ret, ['fix-word', 0]]],
                            [
                                'let',
                                [[sec, i64, [load, i64, ['i64->ptr', 'ts-i'], 0]], [ns, i64, [load, i64, ['i64->ptr', 'ts-i'], 8]]],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['u>', sec, 9223372036],
                                        ['u>=', ns, 1000000000],
                                        ['and', ['==', sec, 9223372036], ['>', ns, 854775807]]
                                    ],
                                    [ret, ['fix-word', 0]]
                                ],
                                ['set!', tot, ['+', ['*', sec, 1000000000], ns]]
                            ]
                        ]
                    ],
                    [
                        portable,
                        [
                            'let*',
                            [[ts, ptr, [alloca, 16]], [rc, i64, [sys, clock_gettime, 1, ['ptr->i64', ts]]]],
                            ['if', ['<', rc, 0], [ret, ['fix-word', 0]]],
                            ['set!', tot, ['+', ['*', [load, i64, ts, 0], 1000000000], [load, i64, ts, 8]]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['and', ['>=', tot, 0], ['==', [sar, [shl, tot, 3], 3], tot]],
                    [ret, ['fix-word', [shl, tot, 3]]]
                ],
                [ret, ['call-rt', "rt_u64_to_val", tot]]
            ]
        ],
        [
            routine,
            "rt_b_sys_wall_seconds",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [
                'let',
                [['ts-i', i64, ['ptr->i64', [alloca, 16]]]],
                [store, i64, ['i64->ptr', 'ts-i'], 0, 0],
                [store, i64, ['i64->ptr', 'ts-i'], 8, 0],
                ['if', ['<', [call, "rt_pal_vdso_gettime", 0, 'ts-i'], 0], [ret, ['fix-word', -8]]],
                [
                    'let',
                    [[sec, i64, [load, i64, ['i64->ptr', 'ts-i'], 0]]],
                    [
                        'if',
                        ['and', ['>=', sec, 0], ['==', [sar, [shl, sec, 3], 3], sec]],
                        [ret, ['fix-word', [shl, sec, 3]]]
                    ],
                    [ret, ['fix-word', -8]]
                ]
            ]
        ]
    ].

%% Bridge Linux memory, open, RNG, clock, and futex calls to native APIs.
% local
xa_air_rt_pal_compat_memory_and_time() ->
    [
        [
            routine,
            "rt_pal_sys_mmap",
            [[addr, i64], [sz, i64], [prot, i64], [flags, i64], [fd, i64], [off, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[dfl, i64, ['if', ['!=', ['and', flags, 1], 0], 1, 2]]],
                        ['if', ['!=', ['and', flags, 16], 0], ['set!', dfl, ['or', dfl, 16]]],
                        ['if', ['!=', ['and', flags, 32], 0], ['set!', dfl, ['or', dfl, 4096]]],
                        [
                            'let',
                            [[m, i64, ['call-ext-raw', "mmap", 0, addr, sz, prot, dfl, fd, off]]],
                            ['if', ['==', m, -1], [tailcall, "rt_pal_neg_errno"]],
                            [ret, m]
                        ]
                    ]
                ],
                [portable, [ret, [sys, mmap, addr, sz, prot, flags, fd, off]]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_openat",
            [[dirfd, i64], [path, i64], [lfl, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[pfl, i64, ['and', lfl, 3]]],
                        ['if', ['!=', ['and', lfl, 64], 0], ['set!', pfl, ['or', pfl, 4]]],
                        ['if', ['!=', ['and', lfl, 128], 0], ['set!', pfl, ['or', pfl, 512]]],
                        ['if', ['!=', ['and', lfl, 512], 0], ['set!', pfl, ['or', pfl, 8]]],
                        ['if', ['!=', ['and', lfl, 1024], 0], ['set!', pfl, ['or', pfl, 16]]],
                        ['if', ['!=', ['and', lfl, 2048], 0], ['set!', pfl, ['or', pfl, 32]]],
                        ['if', ['!=', ['and', lfl, 524288], 0], ['set!', pfl, ['or', pfl, 64]]],
                        ['if', ['!=', ['and', lfl, 32768], 0], ['set!', pfl, ['or', pfl, 128]]],
                        ['if', ['!=', ['and', lfl, 16384], 0], ['set!', pfl, ['or', pfl, 256]]],
                        ['if', ['!=', ['and', lfl, 256], 0], ['set!', pfl, ['or', pfl, 1024]]],
                        [
                            'let*',
                            [
                                [dfd, i64, ['if', ['==', dirfd, -100], -2, dirfd]],
                                [os_fl, i64, [call, "rt_pal_map_open_flags", pfl]],
                                [fd, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "openat", 3, dfd, path, os_fl, mode]]]]
                            ],
                            ['if', ['<', fd, 0], [tailcall, "rt_pal_neg_errno"]],
                            [ret, fd]
                        ]
                    ]
                ],
                [portable, [ret, [sys, openat, dirfd, path, lfl, mode]]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_getrandom",
            [[buf, i64], [n, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_pal_getrandom", buf, n]
        ],
        [
            routine,
            "rt_pal_sys_clock_gettime",
            [[clk, i64], [ts_i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [dclk, i64, ['if', ['==', clk, 1], 6, clk]],
                            [rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "clock_gettime", 0, dclk, ts_i]]]]
                        ],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, clock_gettime, clk, ts_i]]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_nanosleep",
            [[req, i64], ['rem', i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "nanosleep", 0, req, 'rem']]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, nanosleep, req, 'rem']]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_futex",
            [[addr, i64], [op, i64], [val, i64], [ts_i, i64], [u2, i64], [v3, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cmd, i64, ['and', op, 127]]],
                [
                    'if',
                    ['or', ['==', cmd, 0], ['==', cmd, 9]],
                    [
                        'if',
                        ['==', ts_i, 0],
                        [tailcall, "rt_pal_futex_wait", addr, val, -1],
                        [
                            'let*',
                            [[tp, ptr, ['i64->ptr', ts_i]], [sec, i64, [load, i64, tp, 0]], [nsec, i64, [load, i64, tp, 8]]],
                            ['if', ['or', ['<', sec, 0], ['<', nsec, 0], ['>=', nsec, 1000000000]], [ret, -22]],
                            [
                                'let',
                                [
                                    [
                                        ns,
                                        i64,
                                        [
                                            'if',
                                            ['or', ['>', sec, 9223372036], ['and', ['==', sec, 9223372036], ['>', nsec, 854775807]]],
                                            9223372036854775807,
                                            ['+', ['*', sec, 1000000000], nsec]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', cmd, 9],
                                    [
                                        'let*',
                                        [
                                            [now_ts, i64, ['ptr->i64', [alloca, 16]]],
                                            [crc, i64, [call, "rt_pal_sys_clock_gettime", ['if', ['!=', ['and', op, 256], 0], 0, 1], now_ts]]
                                        ],
                                        ['if', ['<', crc, 0], [ret, crc]],
                                        [
                                            'let',
                                            [
                                                [
                                                    now,
                                                    i64,
                                                    ['+', ['*', [load, i64, ['i64->ptr', now_ts], 0], 1000000000], [load, i64, ['i64->ptr', now_ts], 8]]
                                                ]
                                            ],
                                            ['set!', ns, ['if', ['>', ns, now], ['-', ns, now], 0]]
                                        ]
                                    ]
                                ],
                                [tailcall, "rt_pal_futex_wait", addr, val, ns]
                            ]
                        ]
                    ]
                ],
                ['if', ['or', ['==', cmd, 1], ['==', cmd, 10]], [tailcall, "rt_pal_futex_wake", addr, val]],
                [ret, -38]
            ]
        ]
    ].

%% Bridge legacy fd, polling, and path operations to native APIs.
% local
xa_air_rt_pal_compat_fd_and_paths() ->
    [
        [
            routine,
            "rt_pal_sys_fcntl",
            [[fd, i64], [cmd, i64], [arg, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[dcmd, i64, ['if', ['==', cmd, 1030], 67, ['if', ['or', ['==', cmd, 0], ['==', cmd, 1]], cmd, -1]]]],
                        [
                            'if',
                            ['>=', dcmd, 0],
                            [
                                'let',
                                [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "fcntl", 2, fd, dcmd, arg]]]]],
                                ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                                [ret, rc]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', cmd, 2],
                        [
                            'let',
                            [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "fcntl", 2, fd, 2, ['and', arg, 1]]]]]],
                            ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                            [ret, 0]
                        ]
                    ],
                    [
                        'if',
                        ['or', ['==', cmd, 3], ['==', cmd, 4]],
                        [
                            'let',
                            [[fl, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "fcntl", 2, fd, 3]]]]],
                            ['if', ['<', fl, 0], [tailcall, "rt_pal_neg_errno"]],
                            [
                                'if',
                                ['==', cmd, 3],
                                [
                                    ret,
                                    [
                                        'or',
                                        ['and', fl, 3],
                                        ['or', ['if', ['!=', ['and', fl, 4], 0], 2048, 0], ['if', ['!=', ['and', fl, 8], 0], 1024, 0]]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [
                                        nfl,
                                        i64,
                                        [
                                            'or',
                                            ['and', fl, -13],
                                            ['or', ['if', ['!=', ['and', arg, 2048], 0], 4, 0], ['if', ['!=', ['and', arg, 1024], 0], 8, 0]]
                                        ]
                                    ],
                                    [rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "fcntl", 2, fd, 4, nfl]]]]
                                ],
                                ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                                [ret, 0]
                            ]
                        ]
                    ],
                    [ret, -22]
                ],
                [portable, [ret, [sys, fcntl, fd, cmd, arg]]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_accept4",
            [[fd, i64], [addr, i64], [addrlen, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_pal_accept", fd, addr, addrlen, flags]
        ],
        [
            routine,
            "rt_pal_sys_ppoll",
            [[fds, i64], [nfds, i64], [ts_i, i64], [sm, i64], [ssz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', ts_i, 0],
                [tailcall, "rt_pal_poll", fds, nfds, -1],
                [
                    'let*',
                    [
                        [tp, ptr, ['i64->ptr', ts_i]],
                        [ms, i64, ['+', ['*', [load, i64, tp, 0], 1000], [sdiv, [load, i64, tp, 8], 1000000]]]
                    ],
                    [tailcall, "rt_pal_poll", fds, nfds, ms]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_sys_pipe2",
            [[fds, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pipe", 0, fds]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [
                            'let',
                            [
                                [rfd, i64, [sext, i64, [load, i32, ['i64->ptr', fds], 0]]],
                                [wfd, i64, [sext, i64, [load, i32, ['i64->ptr', fds], 4]]],
                                [err, i64, 0]
                            ],
                            [
                                'if',
                                ['!=', ['and', flags, 524288], 0],
                                [
                                    progn,
                                    ['set!', err, [call, "rt_pal_fcntl_cloexec", rfd]],
                                    ['if', ['==', err, 0], ['set!', err, [call, "rt_pal_fcntl_cloexec", wfd]]]
                                ]
                            ],
                            [
                                'if',
                                ['and', ['==', err, 0], ['!=', ['and', flags, 2048], 0]],
                                [
                                    progn,
                                    ['set!', err, [call, "rt_pal_fcntl_nonblock", rfd, 1]],
                                    ['if', ['==', err, 0], ['set!', err, [call, "rt_pal_fcntl_nonblock", wfd, 1]]]
                                ]
                            ],
                            [
                                'if',
                                ['!=', err, 0],
                                [progn, ['call-void', "rt_pal_close", rfd], ['call-void', "rt_pal_close", wfd], [ret, err]]
                            ],
                            [ret, 0]
                        ]
                    ]
                ],
                [portable, [ret, [sys, pipe2, fds, flags]]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_mkdirat",
            [[dirfd, i64], [path, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_pal_mkdir", path, mode]
        ],
        [
            routine,
            "rt_pal_sys_unlinkat",
            [[dirfd, i64], [path, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [dfd, i64, ['if', ['==', dirfd, -100], -2, dirfd]],
                            [dfl, i64, ['if', ['!=', ['and', flags, 512], 0], 128, 0]],
                            [rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "unlinkat", 0, dfd, path, dfl]]]]
                        ],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, unlinkat, dirfd, path, flags]]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_renameat",
            [[d1, i64], [src, i64], [d2, i64], [dst, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_pal_rename", src, dst]
        ],
        [
            routine,
            "rt_pal_sys_readlinkat",
            [[dirfd, i64], [path, i64], [buf, i64], [buflen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_pal_readlink", path, buf, buflen]
        ],
        [
            routine,
            "rt_pal_sys_fchmod",
            [[fd, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "fchmod", 0, fd, mode]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, fchmod, fd, mode]]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_fchmodat",
            [[dirfd, i64], [path, i64], [mode, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_pal_chmod", path, mode]
        ]
    ].

%% Bridge wait, signal delivery, and descriptor calls; supply ENOSYS stubs.
% local
xa_air_rt_pal_compat_process() ->
    [
        [
            routine,
            "rt_pal_sys_wait4",
            [[pid, i64], [st_ptr, i64], [opts, i64], [ru, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "waitpid", 0, pid, st_ptr, opts]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [
                            'if',
                            ['and', ['>', rc, 0], ['!=', st_ptr, 0]],
                            [
                                'let*',
                                [[ws, i64, [zext, i64, [load, i32, ['i64->ptr', st_ptr], 0]]], [lo, i64, ['and', ws, 127]]],
                                [
                                    'if',
                                    ['==', lo, 127],
                                    [
                                        'let',
                                        [[ls, i64, [call, "rt_pal_unmap_sig", ['and', [shr, ws, 8], 255]]]],
                                        [
                                            'if',
                                            ['>', ls, 0],
                                            [store, i32, ['i64->ptr', st_ptr], 0, [trunc, i32, ['or', ['and', ws, -65281], [shl, ls, 8]]]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['!=', lo, 0],
                                        [
                                            'let',
                                            [[ls, i64, [call, "rt_pal_unmap_sig", lo]]],
                                            [
                                                'if',
                                                ['>', ls, 0],
                                                [store, i32, ['i64->ptr', st_ptr], 0, [trunc, i32, ['or', ['and', ws, -128], ls]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [ret, rc]
                    ]
                ],
                [portable, [ret, [sys, wait4, pid, st_ptr, opts, ru]]]
            ]
        ],
        [
            routine,
            "rt_pal_waitid_exited_nowait",
            [[pid, i64], [si, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "waitid", 0, 1, pid, si, 36]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, -38]]
            ]
        ],
        [
            routine,
            "rt_pal_waitid_exited_nowait_nohang",
            [[pid, i64], [si, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "waitid", 0, 1, pid, si, 37]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, -38]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_kill",
            [[pid, i64], [sig, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[dsig, i64, ['if', ['==', sig, 0], 0, [call, "rt_pal_map_sig", sig]]]],
                        ['if', ['<', dsig, 0], [ret, -22]],
                        [
                            'let',
                            [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "kill", 0, pid, dsig]]]]],
                            ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                            [ret, 0]
                        ]
                    ]
                ],
                [portable, [ret, [sys, kill, pid, sig]]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_dup3",
            [[oldfd, i64], [newfd, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "dup2", 0, oldfd, newfd]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, rc]
                    ]
                ],
                [portable, [ret, [sys, dup3, oldfd, newfd, flags]]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_ioctl",
            [[fd, i64], [req, i64], [arg, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "ioctl", 2, fd, req, arg]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, rc]
                    ]
                ],
                [portable, [ret, [sys, ioctl, fd, req, arg]]]
            ]
        ],
        [routine, "rt_pal_sys_enosys0", nil, '->', [i64], [attrs, noguard], [ret, -38]],
        [routine, "rt_pal_sys_enosys1", [[a0, i64]], '->', [i64], [attrs, noguard], [ret, -38]],
        [routine, "rt_pal_sys_enosys2", [[a0, i64], [a1, i64]], '->', [i64], [attrs, noguard], [ret, -38]],
        [
            routine,
            "rt_pal_sys_enosys3",
            [[a0, i64], [a1, i64], [a2, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_sys_enosys4",
            [[a0, i64], [a1, i64], [a2, i64], [a3, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_sys_enosys5",
            [[a0, i64], [a1, i64], [a2, i64], [a3, i64], [a4, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_sys_enosys6",
            [[a0, i64], [a1, i64], [a2, i64], [a3, i64], [a4, i64], [a5, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ]
    ].

%% Translate resource IDs, signals, masks, and sigaction layouts.
% local
xa_air_rt_pal_compat_signal_layout() ->
    [
        [
            routine,
            "rt_pal_map_rlimit_res",
            [[res, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', res, 0], [ret, 0]],
            ['if', ['==', res, 1], [ret, 1]],
            ['if', ['==', res, 2], [ret, 2]],
            ['if', ['==', res, 3], [ret, 3]],
            ['if', ['==', res, 4], [ret, 4]],
            ['if', ['==', res, 5], [ret, 5]],
            ['if', ['==', res, 6], [ret, 7]],
            ['if', ['==', res, 7], [ret, 8]],
            ['if', ['==', res, 8], [ret, 6]],
            ['if', ['==', res, 9], [ret, 5]],
            [ret, -1]
        ],
        [
            routine,
            "rt_pal_map_sig",
            [[sig, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['<', sig, 1], ['>', sig, 31]], [ret, -1]],
            ['if', ['==', sig, 7], [ret, 10]],
            ['if', ['==', sig, 10], [ret, 30]],
            ['if', ['==', sig, 12], [ret, 31]],
            ['if', ['==', sig, 16], [ret, -1]],
            ['if', ['==', sig, 17], [ret, 20]],
            ['if', ['==', sig, 18], [ret, 19]],
            ['if', ['==', sig, 19], [ret, 17]],
            ['if', ['==', sig, 20], [ret, 18]],
            ['if', ['==', sig, 23], [ret, 16]],
            ['if', ['==', sig, 29], [ret, 23]],
            ['if', ['==', sig, 30], [ret, -1]],
            ['if', ['==', sig, 31], [ret, 12]],
            [ret, sig]
        ],
        [
            routine,
            "rt_pal_unmap_sig",
            [[dsig, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['<', dsig, 1], ['>', dsig, 31]], [ret, -1]],
            ['if', ['==', dsig, 7], [ret, -1]],
            ['if', ['==', dsig, 10], [ret, 7]],
            ['if', ['==', dsig, 12], [ret, 31]],
            ['if', ['==', dsig, 16], [ret, 23]],
            ['if', ['==', dsig, 17], [ret, 19]],
            ['if', ['==', dsig, 18], [ret, 20]],
            ['if', ['==', dsig, 19], [ret, 18]],
            ['if', ['==', dsig, 20], [ret, 17]],
            ['if', ['==', dsig, 23], [ret, 29]],
            ['if', ['==', dsig, 29], [ret, -1]],
            ['if', ['==', dsig, 30], [ret, 10]],
            ['if', ['==', dsig, 31], [ret, 12]],
            [ret, dsig]
        ],
        [
            routine,
            "rt_pal_xlate_sigmask",
            [[m, i64], [dir, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[out, i64, 0], [n, i64, 1]],
                [
                    while,
                    ['<=', n, 31],
                    [
                        'if',
                        ['!=', ['and', m, [shl, 1, ['-', n, 1]]], 0],
                        [
                            'let',
                            [[t2, i64, ['if', ['==', dir, 0], [call, "rt_pal_map_sig", n], [call, "rt_pal_unmap_sig", n]]]],
                            ['if', ['>', t2, 0], ['set!', out, ['or', out, [shl, 1, ['-', t2, 1]]]]]
                        ]
                    ],
                    ['set!', n, ['+', n, 1]]
                ],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_pal_sys_sigaction",
            [[sig, i64], [act, i64], [oldact, i64], [sigsetsize, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[dsig, i64, [call, "rt_pal_map_sig", sig]]],
                        ['if', ['<', dsig, 0], [ret, -22]],
                        [
                            'let',
                            [[dact_i, i64, 0], [dold_i, i64, 0], [dact_buf, ptr, [alloca, 16]], [dold_buf, ptr, [alloca, 16]]],
                            [
                                'if',
                                ['!=', act, 0],
                                [
                                    'let*',
                                    [
                                        [ap, ptr, ['i64->ptr', act]],
                                        [h, i64, [load, i64, ap, 0]],
                                        [lf, i64, [load, i64, ap, 8]],
                                        [lm, i64, [load, i64, ap, 24]],
                                        [df, i64, 0]
                                    ],
                                    ['if', ['!=', ['and', lf, 1], 0], ['set!', df, ['or', df, 8]]],
                                    ['if', ['!=', ['and', lf, 2], 0], ['set!', df, ['or', df, 32]]],
                                    ['if', ['!=', ['and', lf, 4], 0], ['set!', df, ['or', df, 64]]],
                                    ['if', ['!=', ['and', lf, 134217728], 0], ['set!', df, ['or', df, 1]]],
                                    ['if', ['!=', ['and', lf, 268435456], 0], ['set!', df, ['or', df, 2]]],
                                    ['if', ['!=', ['and', lf, 2147483648], 0], ['set!', df, ['or', df, 4]]],
                                    ['if', ['!=', ['and', lf, 1073741824], 0], ['set!', df, ['or', df, 16]]],
                                    [store, i64, dact_buf, 0, h],
                                    [store, i32, dact_buf, 8, [trunc, i32, [call, "rt_pal_xlate_sigmask", lm, 0]]],
                                    [store, i32, dact_buf, 12, [trunc, i32, df]],
                                    ['set!', dact_i, ['ptr->i64', dact_buf]]
                                ]
                            ],
                            [
                                'if',
                                ['!=', oldact, 0],
                                [progn, [memset, dold_buf, [trunc, i8, 0], 16], ['set!', dold_i, ['ptr->i64', dold_buf]]]
                            ],
                            [
                                'let',
                                [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "sigaction", 0, dsig, dact_i, dold_i]]]]],
                                ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                                [
                                    'if',
                                    ['!=', oldact, 0],
                                    [
                                        'let*',
                                        [[op, ptr, ['i64->ptr', oldact]], [df, i64, [zext, i64, [load, i32, dold_buf, 12]]], [lf, i64, 0]],
                                        [memset, op, [trunc, i8, 0], 32],
                                        [store, i64, op, 0, [load, i64, dold_buf, 0]],
                                        ['if', ['!=', ['and', df, 8], 0], ['set!', lf, ['or', lf, 1]]],
                                        ['if', ['!=', ['and', df, 32], 0], ['set!', lf, ['or', lf, 2]]],
                                        ['if', ['!=', ['and', df, 64], 0], ['set!', lf, ['or', lf, 4]]],
                                        ['if', ['!=', ['and', df, 1], 0], ['set!', lf, ['or', lf, 134217728]]],
                                        ['if', ['!=', ['and', df, 2], 0], ['set!', lf, ['or', lf, 268435456]]],
                                        ['if', ['!=', ['and', df, 4], 0], ['set!', lf, ['or', lf, 2147483648]]],
                                        ['if', ['!=', ['and', df, 16], 0], ['set!', lf, ['or', lf, 1073741824]]],
                                        [store, i64, op, 8, lf],
                                        [store, i64, op, 24, [call, "rt_pal_xlate_sigmask", [zext, i64, [load, i32, dold_buf, 8]], 1]]
                                    ]
                                ],
                                [ret, 0]
                            ]
                        ]
                    ]
                ],
                [portable, [ret, [sys, rt_sigaction, sig, act, oldact, sigsetsize]]]
            ]
        ]
    ].

%% Bridge resource limit queries and Linux stat layouts to native APIs.
% local
xa_air_rt_pal_compat_limits_and_stat() ->
    [
        [
            routine,
            "rt_pal_sys_getrlimit",
            [[res, i64], [rlim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[dres, i64, [call, "rt_pal_map_rlimit_res", res]]],
                        ['if', ['<', dres, 0], [ret, -22]],
                        [
                            'let',
                            [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "getrlimit", 0, dres, rlim]]]]],
                            ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                            [
                                'let*',
                                [[rp, ptr, ['i64->ptr', rlim]], [cur, i64, [load, i64, rp, 0]], [mx, i64, [load, i64, rp, 8]]],
                                ['if', ['==', cur, 9223372036854775807], [store, i64, rp, 0, -1]],
                                ['if', ['==', mx, 9223372036854775807], [store, i64, rp, 8, -1]]
                            ],
                            [ret, 0]
                        ]
                    ]
                ],
                [portable, [ret, [sys, getrlimit, res, rlim]]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_prlimit64",
            [[pid, i64], [res, i64], [newlim, i64], [oldlim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    ['if', ['!=', pid, 0], [ret, -38]],
                    [
                        'let',
                        [[dres, i64, [call, "rt_pal_map_rlimit_res", res]]],
                        ['if', ['<', dres, 0], [ret, -22]],
                        [
                            'if',
                            ['!=', oldlim, 0],
                            [
                                'let',
                                [[rc1, i64, [call, "rt_pal_sys_getrlimit", res, oldlim]]],
                                ['if', ['<', rc1, 0], [ret, rc1]]
                            ]
                        ],
                        [
                            'if',
                            ['!=', newlim, 0],
                            [
                                'let*',
                                [
                                    [np, ptr, ['i64->ptr', newlim]],
                                    [dnew, ptr, [alloca, 16]],
                                    [cur, i64, [load, i64, np, 0]],
                                    [mx, i64, [load, i64, np, 8]]
                                ],
                                [store, i64, dnew, 0, ['if', ['==', cur, -1], 9223372036854775807, cur]],
                                [store, i64, dnew, 8, ['if', ['==', mx, -1], 9223372036854775807, mx]],
                                [
                                    'let',
                                    [[rc2, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "setrlimit", 0, dres, ['ptr->i64', dnew]]]]]],
                                    ['if', ['<', rc2, 0], [tailcall, "rt_pal_neg_errno"]]
                                ]
                            ]
                        ],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, prlimit64, pid, res, newlim, oldlim]]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_fstatat",
            [[dirfd, i64], [path, i64], [out_buf, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [ddirfd, i64, ['if', ['==', dirfd, -100], -2, dirfd]],
                            [dflags, i64, ['if', ['!=', ['and', flags, 256], 0], 32, 0]],
                            [sb, ptr, [alloca, 160]],
                            [sb_i, i64, ['ptr->i64', sb]],
                            [
                                use_fstat,
                                b1,
                                [
                                    'and',
                                    ['!=', ['and', flags, 4096], 0],
                                    ['or', ['==', path, 0], ['==', [zext, i64, [load, i8, ['i64->ptr', path], 0]], 0]]
                                ]
                            ],
                            [
                                rc,
                                i64,
                                [
                                    'if',
                                    use_fstat,
                                    [sext, i64, [trunc, i32, ['call-ext-raw', "fstat", 0, ddirfd, sb_i]]],
                                    [sext, i64, [trunc, i32, ['call-ext-raw', "fstatat", 0, ddirfd, path, sb_i, dflags]]]
                                ]
                            ]
                        ],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [
                            'let',
                            [[out, ptr, ['i64->ptr', out_buf]]],
                            [memset, out, [trunc, i8, 0], 128],
                            [store, i64, out, 0, [zext, i64, [load, i32, sb, 0]]],
                            [store, i64, out, 8, [load, i64, sb, 8]],
                            [store, i32, out, 16, [zext, i32, [load, i16, sb, 4]]],
                            [store, i32, out, 20, [zext, i32, [load, i16, sb, 6]]],
                            [store, i32, out, 24, [load, i32, sb, 16]],
                            [store, i32, out, 28, [load, i32, sb, 20]],
                            [store, i64, out, 48, [load, i64, sb, 96]],
                            [store, i64, out, 72, [load, i64, sb, 32]],
                            [store, i64, out, 80, [load, i64, sb, 40]],
                            [store, i64, out, 88, [load, i64, sb, 48]],
                            [store, i64, out, 96, [load, i64, sb, 56]],
                            [store, i64, out, 104, [load, i64, sb, 64]],
                            [store, i64, out, 112, [load, i64, sb, 72]],
                            [ret, 0]
                        ]
                    ]
                ],
                [portable, [ret, [sys, newfstatat, dirfd, path, out_buf, flags]]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_statx",
            [[dirfd, i64], [path, i64], [flags, i64], [mask, i64], [out_buf, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [ddirfd, i64, ['if', ['==', dirfd, -100], -2, dirfd]],
                            [dflags, i64, ['if', ['!=', ['and', flags, 256], 0], 32, 0]],
                            [sb, ptr, [alloca, 160]],
                            [sb_i, i64, ['ptr->i64', sb]],
                            [
                                use_fstat,
                                b1,
                                [
                                    'and',
                                    ['!=', ['and', flags, 4096], 0],
                                    ['or', ['==', path, 0], ['==', [zext, i64, [load, i8, ['i64->ptr', path], 0]], 0]]
                                ]
                            ],
                            [
                                rc,
                                i64,
                                [
                                    'if',
                                    use_fstat,
                                    [sext, i64, [trunc, i32, ['call-ext-raw', "fstat", 0, ddirfd, sb_i]]],
                                    [sext, i64, [trunc, i32, ['call-ext-raw', "fstatat", 0, ddirfd, path, sb_i, dflags]]]
                                ]
                            ]
                        ],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [
                            'let*',
                            [[out, ptr, ['i64->ptr', out_buf]], [sdev, i64, [zext, i64, [load, i32, sb, 0]]]],
                            [memset, out, [trunc, i8, 0], 256],
                            [store, i32, out, 0, [trunc, i32, 2047]],
                            [store, i32, out, 16, [zext, i32, [load, i16, sb, 6]]],
                            [store, i32, out, 20, [load, i32, sb, 16]],
                            [store, i32, out, 24, [load, i32, sb, 20]],
                            [store, i16, out, 28, [load, i16, sb, 4]],
                            [store, i64, out, 32, [load, i64, sb, 8]],
                            [store, i64, out, 40, [load, i64, sb, 96]],
                            [store, i64, out, 64, [load, i64, sb, 32]],
                            [store, i32, out, 72, [trunc, i32, [load, i64, sb, 40]]],
                            [store, i64, out, 80, [load, i64, sb, 80]],
                            [store, i32, out, 88, [trunc, i32, [load, i64, sb, 88]]],
                            [store, i64, out, 96, [load, i64, sb, 64]],
                            [store, i32, out, 104, [trunc, i32, [load, i64, sb, 72]]],
                            [store, i64, out, 112, [load, i64, sb, 48]],
                            [store, i32, out, 120, [trunc, i32, [load, i64, sb, 56]]],
                            [store, i32, out, 136, [trunc, i32, ['and', [shr, sdev, 24], 255]]],
                            [store, i32, out, 140, [trunc, i32, ['and', sdev, 16777215]]],
                            [ret, 0]
                        ]
                    ]
                ],
                [portable, [ret, [sys, statx, dirfd, path, flags, mask, out_buf]]]
            ]
        ]
    ].

%% Return Apple syscall compatibility bridges used when legacy Linux (sys ...) forms lower on Darwin/iOS.
xa_air_rt_pal_compat_routines() ->
    _Th1 = xa_air_rt_pal_compat_limits_and_stat(),
    _Th2 = xa_append_fast(xa_air_rt_pal_compat_signal_layout(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_pal_compat_process(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_pal_compat_fd_and_paths(), _Th3),
    xa_append_fast(xa_air_rt_pal_compat_memory_and_time(), _Th4).

%% Return the Apple AArch64 machine-level pthread start routine rt_pal_pthread_trampoline (C ABI, x0 = start
%% packet) as AArch64 ASM IR: saves x19..x30, unpacks the packet through rt_pal_pthread_trampoline_prep, sets
%% x28 = tc, x27 = [tc+16] (hp), x26 = [tc+24] (hl), x19..x22 = nil and a hard-terminated counted frame
%% ([x29] = 0, [x29-8] = 0 slots), calls entry(arg), clears the --lib TLS binding, then publishes [tc+192] = 1
%% (store-release, last: a reaper or shutdown that sees it may free the TC and delete rt_lib_tc_key) and returns NULL.
%% Appended to Apple and Android objects only (never writes TPIDR_EL0, so Bionic's thread pointer stays intact).
xa_air_rt_pal_a64_pthread_tramp_ir() ->
    [
        [lbl, "rt_pal_pthread_trampoline"],
        ['stp-pre', 29, 30, 31, -2],
        ['mov-rr', 29, 31],
        ['stp-pre', 19, 20, 31, -2],
        ['stp-pre', 21, 22, 31, -2],
        ['stp-pre', 23, 24, 31, -2],
        ['stp-pre', 25, 26, 31, -2],
        ['stp-pre', 27, 28, 31, -2],
        ['sub-i', 31, 31, 48],
        ['add-i', 1, 31, 0],
        [bl, "rt_pal_pthread_trampoline_prep"],
        ['ldr-x', 9, 31, 0],
        ['ldr-x', 0, 31, 8],
        ['ldr-x', 28, 31, 16],
        ['str-x', 28, 28, 0],
        ['ldr-x', 27, 28, 16],
        ['ldr-x', 26, 28, 24],
        [movz, 19, 7, 0],
        [movz, 20, 7, 0],
        [movz, 21, 7, 0],
        [movz, 22, 7, 0],
        ['add-i', 29, 31, 40],
        ['str-x', 31, 29, 0],
        ['stur-x', 31, 29, -8],
        [blr, 9],
        ['ldr-x', 0, 31, 24],
        [bl, "rt_pal_pthread_trampoline_fini"],
        ['ldr-x', 16, 31, 16],
        ['add-i', 16, 16, 192],
        [movz, 17, 1, 0],
        ['stlr-x', 17, 16],
        ['add-i', 31, 31, 48],
        ['ldp-post', 27, 28, 31, 2],
        ['ldp-post', 25, 26, 31, 2],
        ['ldp-post', 23, 24, 31, 2],
        ['ldp-post', 21, 22, 31, 2],
        ['ldp-post', 19, 20, 31, 2],
        ['ldp-post', 29, 30, 31, 2],
        [movz, 0, 0, 0],
        [ret]
    ].

%% Return the x86-64 Android (tc-r15) machine-level pthread start routine rt_pal_pthread_trampoline (SysV C ABI, rdi =
%% start packet) as x86-64 IR: saves rbx/rbp/r12..r15, unpacks the packet through rt_pal_pthread_trampoline_prep,
%% sets r15 = tc ([tc] = tc), r12 = [tc+16] (hp), r13 = [tc+24] (hl), rbx/r14 = nil and a terminated counted frame
%% ([rbp] = 0, [rbp-8] = 0 slots), calls entry(arg), clears the --lib TLS binding, then publishes [tc+192] = 1
%% (a plain x86-64 store is a release store; last, since a reaper or shutdown that sees it may free the TC and delete
%% rt_lib_tc_key), restores the callee-saved registers and returns NULL. Never touches %gs, FSGSBASE or arch_prctl (Bionic owns the thread's TLS).
xa_air_rt_pal_x64_pthread_tramp_ir() ->
    [
        [0, "rt_pal_pthread_trampoline"],
        [18, 3],
        [18, 5],
        [18, 12],
        [18, 13],
        [18, 14],
        [18, 15],
        [12, 4, 40],
        [1, 6, 4],
        [9, "rt_pal_pthread_trampoline_prep"],
        [2, 15, 4, 16],
        [3, 15, 0, 15],
        [2, 12, 15, 16],
        [2, 13, 15, 24],
        [4, 3, 7],
        [4, 14, 7],
        [2, 0, 4, 0],
        [2, 7, 4, 8],
        [20, 0],
        [1, 5, 4],
        [20, 0],
        [59, 0],
        [11, 4, 16],
        [2, 7, 4, 24],
        [9, "rt_pal_pthread_trampoline_fini"],
        [2, 10, 4, 16],
        [4, 11, 1],
        [3, 10, 192, 11],
        [11, 4, 40],
        [19, 15],
        [19, 14],
        [19, 13],
        [19, 12],
        [19, 5],
        [19, 3],
        [163, 0, 0],
        [21]
    ].

%% Drop the fail-closed AIR rt_pal_pthread_trampoline from a lowered runtime function list, for object writers
%% that append the machine-level trampoline (xa-air-rt-pal-a64-pthread-tramp-ir, xa-air-rt-pal-x64-pthread-tramp-ir)
%% under the same label.
xa_air_rt_pal_drop_fallback_tramp(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> case (xa_air_fn_name(al_car(Fns)) =:= "rt_pal_pthread_trampoline") of
            true -> xa_air_rt_pal_drop_fallback_tramp(al_cdr(Fns), Acc);
            false -> xa_air_rt_pal_drop_fallback_tramp(al_cdr(Fns), al_cons(al_car(Fns), Acc))
        end
    end.

%% Zero-copy borrowed mutable output slice (`c-mut-bytes` -> `mut-bytes`, subtag 96) with LIFO TC revocation.
%% Slot table at TC+74240..77311 (64 x 48B): {prev_cleanup @0, sz=1 @8, gen @16, base @24, len @32, idx @40};
%% current stack depth at TC+74224. Automatically revoked on export-c return/trap via TC[70064] (ffi-cleanup-top).
% local
xa_air_rt_pal_mut_bytes_core() ->
    [
        [
            routine,
            "rt_ffi_cmutbytes_to_val",
            [[p, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'if',
                ['or', ['<', n, 0], ['>', n, 1073741824]],
                [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_oob"]], [ret, [nil]]]
            ],
            [
                'if',
                ['>', n, 0],
                [
                    progn,
                    [
                        'if',
                        ['==', p, 0],
                        [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_null_ptr"]], [ret, [nil]]]
                    ],
                    [call, "rt_ffi_ptr_add_raw", p, n]
                ]
            ],
            [
                'let*',
                [[tc0, i64, ['tc-load', base]], [d0, i64, [load, i64, ['i64->ptr', ['+', tc0, 74224]], 0]]],
                [
                    'if',
                    ['u>=', d0, 64],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_mb_cap"]], [ret, [nil]]]
                ]
            ],
            [
                'let*',
                [
                    [obj, i64, [call, "rt_alloc", 32]],
                    [tc, i64, ['tc-load', base]],
                    [depth, i64, [load, i64, ['i64->ptr', ['+', tc, 74224]], 0]],
                    [gen, i64, 0]
                ],
                [
                    'if',
                    ['u>=', depth, 64],
                    [progn, ['call-void', "rt_ffi_trap_msg", [data, "rt_d_mb_cap"]], [ret, [nil]]]
                ],
                [
                    impl,
                    [
                        wasm32,
                        [
                            'let*',
                            [[gp, ptr, ['i64->ptr', ['sym-addr', "rt_mut_bytes_gen"]]], [g1, i64, ['+', [load, i64, gp, 0], 1]]],
                            ['if', ['==', g1, 0], ['set!', g1, 1]],
                            [store, i64, gp, 0, g1],
                            ['set!', gen, g1]
                        ]
                    ],
                    [
                        portable,
                        [
                            'let',
                            [[g1, i64, ['+', [xadd, i64, ['i64->ptr', ['sym-addr', "rt_mut_bytes_gen"]], 0, 1], 1]]],
                            [
                                'if',
                                ['==', g1, 0],
                                ['set!', g1, ['+', [xadd, i64, ['i64->ptr', ['sym-addr', "rt_mut_bytes_gen"]], 0, 1], 1]]
                            ],
                            ['set!', gen, g1]
                        ],
                        [
                            'let',
                            [[sp, ptr, ['i64->ptr', ['sym-addr', "rt_ext_bytes_state"]]]],
                            [
                                while,
                                ['==', ['and', ['load-acq', i64, sp, 0], 2], 0],
                                [
                                    'let',
                                    [[st, i64, ['load-acq', i64, sp, 0]]],
                                    [
                                        'if',
                                        ['==', ['and', st, 8], 0],
                                        ['let-mv', [['_o', i64], [ok, b1]], [cas, i64, sp, 0, st, ['or', st, 2]], ['if', ok, [break]]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [slot, i64, ['+', ['+', tc, 74240], ['*', depth, 48]]],
                        [sp, ptr, ['i64->ptr', slot]],
                        [op, ptr, ['i64->ptr', obj]]
                    ],
                    [store, i64, sp, 0, ['tc-load', 'ffi-cleanup-top']],
                    [store, i64, sp, 8, 1],
                    [store, i64, sp, 16, gen],
                    [store, i64, sp, 24, p],
                    [store, i64, sp, 32, n],
                    [store, i64, sp, 40, depth],
                    [store, i64, ['i64->ptr', ['+', tc, 74224]], 0, ['+', depth, 1]],
                    ['tc-store', 'ffi-cleanup-top', slot],
                    [store, i64, op, 0, 8288],
                    [store, i64, op, 8, depth],
                    [store, i64, op, 16, gen],
                    [store, i64, op, 24, tc],
                    [ret, ['i64->val', ['or', obj, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_mut_bytes_resolve",
            [[v, val]],
            '->',
            [i64, i64],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [progn, ['call-void', "rt_sb_cap_err"], [ret, 0, 0]]],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [progn, ['call-void', "rt_err_type"], [ret, 0, 0]]],
                [
                    'let*',
                    [[op, ptr, ['i64->ptr', ['-', w, 5]]], [sub, i64, ['and', [load, i64, op, 0], 248]]],
                    ['if', ['!=', sub, 96], [progn, ['call-void', "rt_err_type"], [ret, 0, 0]]],
                    [
                        'let',
                        [
                            [sidx, i64, [load, i64, op, 8]],
                            [gen, i64, [load, i64, op, 16]],
                            [otc, i64, [load, i64, op, 24]],
                            [tc, i64, ['tc-load', base]]
                        ],
                        [
                            'if',
                            ['!=', otc, tc],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_mb_wrong_thr"]], [ret, 0, 0]]
                        ],
                        [
                            'if',
                            ['or', ['==', gen, 0], ['u>=', sidx, 64]],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_mb_revoked"]], [ret, 0, 0]]
                        ],
                        [
                            'let',
                            [[sp, ptr, ['i64->ptr', ['+', ['+', tc, 74240], ['*', sidx, 48]]]]],
                            [
                                'if',
                                ['!=', [load, i64, sp, 16], gen],
                                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_mb_revoked"]], [ret, 0, 0]]
                            ],
                            [ret, [load, i64, sp, 24], [load, i64, sp, 32]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_mut_bytes_p",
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
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 96]
                    ],
                    [ret, [load, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0]],
                    [ret, [nil]]
                ]
            ]
        ],
        [
            routine,
            "rt_mut_bytes_len",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let-mv',
                [[base, i64], [blen, i64]],
                [call, "rt_mut_bytes_resolve", v],
                [ret, ['i64->val', [shl, blen, 3]]]
            ]
        ],
        [
            routine,
            "rt_mut_bytes_u8_at",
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
                    [call, "rt_mut_bytes_resolve", v],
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
            "rt_mut_bytes_u16_at",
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
                    [call, "rt_mut_bytes_resolve", v],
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
            "rt_mut_bytes_u32_at",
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
                    [call, "rt_mut_bytes_resolve", v],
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
            "rt_mut_bytes_i64_at",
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
                    [call, "rt_mut_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', blen, 8], ['u>', off, ['-', blen, 8]]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [tailcall, "rt_i64_to_val", [load, i64, ['i64->ptr', ['+', base, off]], 0]]
                    ]
                ]
            ]
        ]
    ].

%% Checked LE byte/u16/u32/i64 writers and bulk fill/copy on `mut-bytes` (zero heap allocation, nogc).
% local
xa_air_rt_pal_mut_bytes_write() ->
    [
        [
            routine,
            "rt_mut_bytes_set_u8",
            [[v, val], [off_v, val], [bv_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]], [bw, i64, ['val->i64', bv_v]]],
                [
                    'if',
                    ['!=', ['and', ['or', ow, bw], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_mut_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]], [bv, i64, [sar, bw, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', blen, 1], ['u>', off, ['-', blen, 1]], ['u>', bv, 255]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [store, i8, ['i64->ptr', ['+', base, off]], 0, [trunc, i8, bv]],
                        [ret, v]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_mut_bytes_set_u16",
            [[v, val], [off_v, val], [wv_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]], [ww, i64, ['val->i64', wv_v]]],
                [
                    'if',
                    ['!=', ['and', ['or', ow, ww], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_mut_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]], [wv, i64, [sar, ww, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', blen, 2], ['u>', off, ['-', blen, 2]], ['u>', wv, 65535]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [store, i16, ['i64->ptr', ['+', base, off]], 0, [trunc, i16, wv]],
                        [ret, v]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_mut_bytes_set_u32",
            [[v, val], [off_v, val], [wv_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]], [ww, i64, ['val->i64', wv_v]]],
                [
                    'if',
                    ['!=', ['and', ['or', ow, ww], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_mut_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]], [wv, i64, [sar, ww, 3]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', blen, 4], ['u>', off, ['-', blen, 4]], ['u>', wv, 4294967295]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [store, i32, ['i64->ptr', ['+', base, off]], 0, [trunc, i32, wv]],
                        [ret, v]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_mut_bytes_set_i64",
            [[v, val], [off_v, val], [wv_v, val]],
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
                    [call, "rt_mut_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]], [raw, i64, [call, "rt_val_to_raw_i64", wv_v]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', blen, 8], ['u>', off, ['-', blen, 8]]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [store, i64, ['i64->ptr', ['+', base, off]], 0, raw],
                        [ret, v]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_mut_bytes_fill",
            [[v, val], [off_v, val], [cnt_v, val], [bv_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ow, i64, ['val->i64', off_v]], [cw, i64, ['val->i64', cnt_v]], [bw, i64, ['val->i64', bv_v]]],
                [
                    'if',
                    ['!=', ['and', ['or', ow, ['or', cw, bw]], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let-mv',
                    [[base, i64], [blen, i64]],
                    [call, "rt_mut_bytes_resolve", v],
                    [
                        'let',
                        [[off, i64, [sar, ow, 3]], [cnt, i64, [sar, cw, 3]], [bv, i64, [sar, bw, 3]]],
                        [
                            'if',
                            [
                                'or',
                                ['<', off, 0],
                                ['<', cnt, 0],
                                ['u>', off, blen],
                                ['u>', cnt, ['-', blen, off]],
                                ['u>', bv, 255]
                            ],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        ['if', ['>', cnt, 0], [memset, ['i64->ptr', ['+', base, off]], [trunc, i8, bv], cnt]],
                        [ret, v]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_mut_bytes_src_resolve",
            [[src, val]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let*',
                [[sw, i64, ['val->i64', src]], [tg, i64, ['and', sw, 7]]],
                ['if', ['==', tg, 2], [ret, ['+', ['-', sw, 2], 16], [load, i64, ['i64->ptr', ['-', sw, 2]], 8]]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', sw, 5]], 0], 248]]],
                        ['if', ['==', sub, 248], [ret, ['+', ['-', sw, 5], 16], [load, i64, ['i64->ptr', ['-', sw, 5]], 8]]],
                        ['if', ['==', sub, 96], [tailcall, "rt_mut_bytes_resolve", src]],
                        ['if', ['==', sub, 64], [tailcall, "rt_ext_bytes_resolve", src]]
                    ]
                ],
                ['call-void', "rt_err_type"],
                [ret, 0, 0]
            ]
        ],
        [
            routine,
            "rt_mut_bytes_copy_from",
            [[v, val], [doff_v, val], [src, val], [soff_v, val], [cnt_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[dw, i64, ['val->i64', doff_v]], [sw, i64, ['val->i64', soff_v]], [cw, i64, ['val->i64', cnt_v]]],
                [
                    'if',
                    ['!=', ['and', ['or', dw, ['or', sw, cw]], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let-mv',
                    [[dbase, i64], [dlen, i64]],
                    [call, "rt_mut_bytes_resolve", v],
                    [
                        'let-mv',
                        [[sbase, i64], [slen, i64]],
                        [call, "rt_mut_bytes_src_resolve", src],
                        [
                            'let',
                            [[doff, i64, [sar, dw, 3]], [soff, i64, [sar, sw, 3]], [cnt, i64, [sar, cw, 3]]],
                            [
                                'if',
                                [
                                    'or',
                                    ['<', doff, 0],
                                    ['<', soff, 0],
                                    ['<', cnt, 0],
                                    ['u>', doff, dlen],
                                    ['u>', cnt, ['-', dlen, doff]],
                                    ['u>', soff, slen],
                                    ['u>', cnt, ['-', slen, soff]]
                                ],
                                [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                            ],
                            [
                                'if',
                                ['>', cnt, 0],
                                [
                                    'let',
                                    [[dp, i64, ['+', dbase, doff]], [sp, i64, ['+', sbase, soff]]],
                                    ['if', ['==', dp, sp], [ret, v]],
                                    [
                                        'if',
                                        ['and', ['u>', dp, sp], ['u<', ['-', dp, sp], cnt]],
                                        [
                                            'let',
                                            [['rem', i64, cnt]],
                                            [
                                                while,
                                                ['>=', 'rem', 8],
                                                ['set!', 'rem', ['-', 'rem', 8]],
                                                [store, i64, ['i64->ptr', ['+', dp, 'rem']], 0, [load, i64, ['i64->ptr', ['+', sp, 'rem']], 0]]
                                            ],
                                            [
                                                while,
                                                ['>', 'rem', 0],
                                                ['set!', 'rem', ['-', 'rem', 1]],
                                                [store, i8, ['i64->ptr', ['+', dp, 'rem']], 0, [load, i8, ['i64->ptr', ['+', sp, 'rem']], 0]]
                                            ]
                                        ],
                                        [memcpy, ['i64->ptr', dp], ['i64->ptr', sp], cnt]
                                    ]
                                ]
                            ],
                            [ret, v]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Pure-OSS C-FFI attached-thread RSS/VMA page trimming (`MADV_DONTNEED` / `MADV_FREE`) routines.
% local
xa_air_rt_pal_lib_trim_routines() ->
    [
        [
            routine,
            "rt_pal_madvise_dontneed_inward",
            [[lo, i64], [hi, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, 0]],
                [win64, [ret, 0]],
                [wasm32, [ret, 0]],
                [
                    apple,
                    [
                        'let*',
                        [[a, i64, ['and', ['+', lo, 65535], -65536]], [b, i64, ['and', hi, -65536]]],
                        ['if', ['or', ['u<', a, lo], ['u<=', b, a]], [ret, 0]],
                        [
                            'let',
                            [[n, i64, ['-', b, a]]],
                            ['if', ['==', [trunc, i32, ['call-ext-raw', "madvise", 0, a, n, 5]], 0], [ret, n], [ret, 0]]
                        ]
                    ]
                ],
                [
                    portable,
                    [
                        'let*',
                        [[a, i64, ['and', ['+', lo, 65535], -65536]], [b, i64, ['and', hi, -65536]]],
                        ['if', ['or', ['u<', a, lo], ['u<=', b, a]], [ret, 0]],
                        ['let', [[n, i64, ['-', b, a]]], ['if', ['==', [sys, madvise, a, n, 4], 0], [ret, n], [ret, 0]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_trim_tc_unused",
            [[tc, i64], [hp, i64], [keep_floor, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['==', tc, 0], [ret, 0]],
            [
                'let',
                [
                    [tot, i64, 0],
                    [as0, i64, [load, i64, ['i64->ptr', ['+', tc, 64]], 0]],
                    [ae, i64, [load, i64, ['i64->ptr', ['+', tc, 72]], 0]],
                    [os, i64, [load, i64, ['i64->ptr', ['+', tc, 40]], 0]],
                    [oe, i64, [load, i64, ['i64->ptr', ['+', tc, 48]], 0]],
                    [ob, i64, [load, i64, ['i64->ptr', ['+', tc, 56]], 0]],
                    [ns, i64, [load, i64, ['i64->ptr', ['+', tc, 16]], 0]],
                    [ne, i64, [load, i64, ['i64->ptr', ['+', tc, 24]], 0]]
                ],
                [
                    'let',
                    [[as, i64, ['and', as0, -2]]],
                    [
                        'if',
                        ['and', ['!=', as, 0], ['u>', ae, as]],
                        ['set!', tot, ['+', tot, [call, "rt_pal_madvise_dontneed_inward", as, ae]]]
                    ]
                ],
                [
                    'if',
                    ['and', ['!=', os, 0], ['u>=', ob, os], ['u<=', ob, oe]],
                    [
                        'let*',
                        [
                            [ofl, i64, ['+', os, keep_floor]],
                            [olo, i64, ['if', ['and', ['u>=', ofl, os], ['u>', ofl, ob]], ofl, ob]]
                        ],
                        [
                            'if',
                            ['u>', oe, olo],
                            ['set!', tot, ['+', tot, [call, "rt_pal_madvise_dontneed_inward", olo, oe]]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['and', ['!=', ns, 0], ['u>=', hp, ns], ['u<=', hp, ne]],
                    [
                        'let*',
                        [
                            [nfl, i64, ['+', ns, keep_floor]],
                            [nlo, i64, ['if', ['and', ['u>=', nfl, ns], ['u>', nfl, hp]], nfl, hp]]
                        ],
                        [
                            'if',
                            ['u>', ne, nlo],
                            ['set!', tot, ['+', tot, [call, "rt_pal_madvise_dontneed_inward", nlo, ne]]]
                        ]
                    ]
                ],
                [ret, tot]
            ]
        ],
        [
            routine,
            "rt_lib_exit_maybe_trim",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [static, [ret]],
                [win64, [ret]],
                [wasm32, [ret]],
                [
                    portable,
                    [
                        'let*',
                        [
                            [tc, i64, ['tc-load', base]],
                            [hp, i64, ['hp-get']],
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [os, i64, ['tc-load', 'old-start']],
                            [oe, i64, ['tc-load', 'old-end']],
                            [ob, i64, ['tc-load', 'old-bump']],
                            [as, i64, ['and', ['tc-load', 'old-alt-start'], -2]],
                            [ae, i64, ['tc-load', 'old-alt-end']],
                            [u_nur, i64, ['if', ['and', ['!=', ns, 0], ['u>=', hp, ns], ['u<=', hp, ne]], ['-', hp, ns], 0]],
                            [u_old, i64, ['if', ['and', ['!=', os, 0], ['u>=', ob, os], ['u<=', ob, oe]], ['-', ob, os], 0]],
                            [f_nur, i64, ['if', ['and', ['!=', ns, 0], ['u>=', hp, ns], ['u<=', hp, ne]], ['-', ne, hp], 0]],
                            [f_old, i64, ['if', ['and', ['!=', os, 0], ['u>=', ob, os], ['u<=', ob, oe]], ['-', oe, ob], 0]],
                            [f_alt, i64, ['if', ['and', ['!=', as, 0], ['u>', ae, as]], ['-', ae, as], 0]],
                            [live0, i64, ['tc-load', 'gc-bytes-live']],
                            [thr0, i64, ['if', ['u>', live0, 4611686018427387903], 4611686018427387903, [shl, live0, 1]]],
                            [thr, i64, ['if', ['u>', thr0, 8388608], thr0, 8388608]],
                            [delta_old, i64, ['if', ['u>', u_old, live0], ['-', u_old, live0], 0]],
                            [
                                delta_tot,
                                i64,
                                [
                                    'if',
                                    ['u>', u_nur, ['-', 9223372036854775807, delta_old]],
                                    9223372036854775807,
                                    ['+', u_nur, delta_old]
                                ]
                            ],
                            [need_gc, b1, ['and', ['==', ['tc-load', 'arena-depth'], 0], ['u>', delta_tot, thr]]],
                            [ep, i64, ['+', ['+', ['tc-load', 'gc-minor-cnt'], ['tc-load', 'gc-major-cnt']], 1]],
                            [
                                need_trim,
                                b1,
                                [
                                    'and',
                                    ['!=', ep, [load, i64, ['i64->ptr', ['+', tc, 70136]], 0]],
                                    ['or', ['u>', f_nur, 8388608], ['u>', f_old, 8388608], ['u>', f_alt, 8388608]]
                                ]
                            ]
                        ],
                        ['if', ['and', ['not', need_gc], ['not', need_trim]], [ret]],
                        ['if', need_gc, [progn, ['tc-store', 'is-major', 1], ['call-void', "rt_gc_run"]]],
                        [
                            'let',
                            [
                                ['_n', i64, [call, "rt_lib_trim_tc_unused", tc, ['hp-get'], 2097152]],
                                [ep2, i64, ['+', ['+', ['tc-load', 'gc-minor-cnt'], ['tc-load', 'gc-major-cnt']], 1]]
                            ],
                            [store, i64, ['i64->ptr', ['+', tc, 70136]], 0, ep2],
                            [ret]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_thread_trim",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, 0]],
                [win64, [ret, 0]],
                [wasm32, [ret, 0]],
                [
                    portable,
                    ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 1], [ret, -1]],
                    [
                        'let*',
                        [
                            [key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]],
                            [tc, i64, ['call-ext-raw', "pthread_getspecific", 0, key]]
                        ],
                        ['if', ['==', tc, 0], [ret, 0]],
                        [
                            'if',
                            [
                                'or',
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 70040]], 0], 0],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 70072]], 0], 0]
                            ],
                            [ret, -1]
                        ],
                        [
                            'let',
                            [[hp, i64, [load, i64, ['i64->ptr', ['+', tc, 70016]], 0]]],
                            [ret, [call, "rt_lib_trim_tc_unused", tc, hp, 1048576]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Return the complete list of Alien-S v2 PAL, FFI, and --lib lifecycle runtime routines.
xa_air_rt_pal_routines() ->
    xa_air_rt_pal_concat(
        [
            xa_air_rt_pal_vdso_resolver(),
            xa_air_rt_pal_vdso_clock(),
            xa_air_rt_pal_core_routines(),
            xa_air_rt_pal_fs_routines(),
            xa_air_rt_pal_sync_net_routines(),
            xa_air_rt_pal_compat_routines(),
            xa_air_rt_pal_ffi_routines(),
            xa_air_rt_pal_ffi_scan_routines(),
            xa_air_rt_pal_mut_bytes_core(),
            xa_air_rt_pal_mut_bytes_write(),
            xa_air_rt_pal_lib_trim_routines(),
            xa_air_rt_pal_lib_routines()
        ]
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

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

