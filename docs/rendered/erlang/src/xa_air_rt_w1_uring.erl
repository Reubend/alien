% [Alien pure view (erlang) | 41 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1u_data/0, xa_air_rt_w1u_lock_routine/0, xa_air_rt_w1u_unlock_routine/0, xa_air_rt_w1u_slot_addr_routine/0, xa_air_rt_w1u_fd_mmap_ro_routine/0, xa_air_rt_w1u_handle_decode_routine/0, xa_air_rt_w1u_fd_munmap_routine/0, xa_air_rt_w1u_fd_mmap_len_routine/0, xa_air_rt_w1u_check_range_routine/0, xa_air_rt_w1u_acquire_reader_routine/0, xa_air_rt_w1u_release_reader_routine/0, xa_air_rt_w1u_fd_mmap_read_u8_routine/0, xa_air_rt_w1u_fd_mmap_read_i64_routine/0, xa_air_rt_w1u_fd_mmap_read_i64_vec_routine/0, xa_air_rt_w1u_fd_mmap_read_f64_vec_routine/0, xa_air_rt_w1u_mmap_read_vec4_routine/0, xa_air_rt_w1u_fd_mmap_read_i32_vec_routine/0, xa_air_rt_w1u_fd_mmap_read_f32_vec_routine/0, xa_air_rt_w1u_uring_probe_routine/0, xa_air_rt_w1u_pwrite_fallback_routine/0, xa_air_rt_w1u_pread_fallback_routine/0, xa_air_rt_w1u_ring_setup_routine/0, xa_air_rt_w1u_ring_unmap_routine/0, xa_air_rt_w1u_uring_submit_routine/0, xa_air_rt_w1u_check_vec_routine/0, xa_air_rt_w1u_pwrite_impl_routine/0, xa_air_rt_w1u_uring_batch_pwrite_routine/0, xa_air_rt_w1u_pread_impl_routine/0, xa_air_rt_w1u_uring_batch_pread_u8_routine/0, xa_air_rt_w1u_uring_lock_routine/0, xa_air_rt_w1u_uring_unlock_routine/0, xa_air_rt_w1u_uring_slot_addr_routine/0, xa_air_rt_w1u_uring_open_routine/0, xa_air_rt_w1u_uring_close_routine/0, xa_air_rt_w1u_ring_reap_routine/0, xa_air_rt_w1u_ring_chunk_routine/0, xa_air_rt_w1u_ring_exec_mapped_routine/0, xa_air_rt_w1u_ring_acquire_exec_routine/0, xa_air_rt_w1u_uring_ring_pwrite_sync_routine/0, xa_air_rt_w1u_uring_ring_pread_u8_routine/0, xa_air_rt_w1u_routines/0]).

%% Returns static data forms for uring/mmap error strings.
%% The 8208-byte (16B-aligned for .bss) spinlock-protected slot table (rt_mmap_tab) is emitted in xa_comp_mod/xa_be_a64_prog_a.
xa_air_rt_w1u_data() ->
    [
        [data, "rt_d_w1u_bad_vec", "string", "uring: expected vec"],
        [data, "rt_d_w1u_bad_strv", "string", "uring: expected vec of strings"],
        [data, "rt_d_w1u_max_batch", "string", "uring: batch exceeds 1024 entries"]
    ].

%% Acquire the mmap slot-table spinlock (matches rt_w1s_ux_lock pattern).
xa_air_rt_w1u_lock_routine() ->
    [
        routine,
        "rt_w1u_lock",
        nil,
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[lp, ptr, ['i64->ptr', ['sym-addr', "rt_mmap_tab"]]]],
            [
                while,
                ['==', 1, 1],
                ['let-mv', [[old, i64], [ok, b1]], [cas, i64, lp, 0, 0, 1], ['if', ok, [break]]],
                ['spin-hint']
            ]
        ]
    ].

%% Release the mmap slot-table spinlock.
xa_air_rt_w1u_unlock_routine() ->
    [
        routine,
        "rt_w1u_unlock",
        nil,
        '->',
        nil,
        [attrs, noguard],
        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_mmap_tab"]], 0, 0]
    ].

%% Slot base address: rt_mmap_tab + 8 + slot_idx * 32.
xa_air_rt_w1u_slot_addr_routine() ->
    [
        routine,
        "rt_w1u_slot_addr",
        [[idx, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [ret, ['+', ['+', ['sym-addr', "rt_mmap_tab"], 8], [shl, idx, 5]]]
    ].

%% fd-mmap-ro: fstat-guarded read-only mmap into opaque handle (gen<<8|slot_idx).
xa_air_rt_w1u_fd_mmap_ro_routine() ->
    [
        routine,
        "rt_b_fd_mmap_ro",
        [[fd_v, val], [len_v, val], [off_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            [
                'or',
                ['!=', ['and', ['val->i64', fd_v], 7], 0],
                ['!=', ['and', ['val->i64', len_v], 7], 0],
                ['!=', ['and', ['val->i64', off_v], 7], 0]
            ],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [
                [fd, i64, [sar, ['val->i64', fd_v], 3]],
                [mlen, i64, [sar, ['val->i64', len_v], 3]],
                [moff, i64, [sar, ['val->i64', off_v], 3]]
            ],
            ['if', ['u>', fd, 2147483647], [ret, ['fix-word', [shl, -9, 3]]]],
            [
                'if',
                ['or', ['<=', mlen, 0], ['<', moff, 0], ['!=', ['and', moff, 4095], 0]],
                [ret, ['fix-word', [shl, -22, 3]]]
            ],
            [
                'let',
                [[st, ptr, [alloca, 48]]],
                [
                    'let',
                    [[src, i64, [call, "rt_w1s_stat_fd", fd, st]]],
                    ['if', ['!=', src, 0], [ret, ['fix-word', [shl, -22, 3]]]],
                    [
                        'let*',
                        [[st_mode, i64, [load, i64, st, 0]], [st_size, i64, [load, i64, st, 8]]],
                        [
                            'if',
                            [
                                'or',
                                ['!=', ['and', st_mode, 61440], 32768],
                                ['<=', st_size, 0],
                                ['u>', moff, st_size],
                                ['u>', mlen, ['-', st_size, moff]]
                            ],
                            [ret, ['fix-word', [shl, -22, 3]]]
                        ],
                        ['call-void', "rt_w1u_lock"],
                        [
                            'let*',
                            [[slot_idx, i64, -1], [si, i64, 0]],
                            [
                                while,
                                ['<', si, 256],
                                [
                                    'let',
                                    [[sa, i64, [call, "rt_w1u_slot_addr", si]]],
                                    ['if', ['==', [load, i64, ['i64->ptr', sa], 0], 0], [progn, ['set!', slot_idx, si], [break]]]
                                ],
                                ['set!', si, ['+', si, 1]]
                            ],
                            [
                                'if',
                                ['<', slot_idx, 0],
                                [progn, ['call-void', "rt_w1u_unlock"], [ret, ['fix-word', [shl, -24, 3]]]]
                            ],
                            [
                                'let',
                                [[sa, i64, [call, "rt_w1u_slot_addr", slot_idx]]],
                                [store, i64, ['i64->ptr', sa], 0, 1],
                                [
                                    'let',
                                    [[gen, i64, [load, i64, ['i64->ptr', sa], 16]]],
                                    ['if', ['<', gen, 1], [store, i64, ['i64->ptr', sa], 16, 1]],
                                    [
                                        'let',
                                        [[gen2, i64, ['if', ['<', gen, 1], 1, gen]]],
                                        [store, i64, ['i64->ptr', sa], 24, 0],
                                        ['call-void', "rt_w1u_unlock"],
                                        [
                                            'let',
                                            [[addr, i64, [sys, mmap, 0, mlen, 1, 2, fd, moff]]],
                                            [
                                                'if',
                                                ['<', addr, 0],
                                                [
                                                    progn,
                                                    ['call-void', "rt_w1u_lock"],
                                                    ['let', [[sa2, i64, [call, "rt_w1u_slot_addr", slot_idx]]], [store, i64, ['i64->ptr', sa2], 0, 0]],
                                                    ['call-void', "rt_w1u_unlock"],
                                                    [ret, ['fix-word', [shl, addr, 3]]]
                                                ],
                                                [
                                                    progn,
                                                    ['sys-void', madvise, addr, mlen, 3],
                                                    ['call-void', "rt_w1u_lock"],
                                                    [
                                                        'let',
                                                        [[sa3, i64, [call, "rt_w1u_slot_addr", slot_idx]]],
                                                        [store, i64, ['i64->ptr', sa3], 0, addr],
                                                        [store, i64, ['i64->ptr', sa3], 8, mlen]
                                                    ],
                                                    ['call-void', "rt_w1u_unlock"],
                                                    [ret, ['fix-word', [shl, ['or', [shl, gen2, 8], slot_idx], 3]]]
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
    ].

%% Decode and validate opaque mmap handle under lock. Returns base addr (0 if unmapped/reserved/stale).
xa_air_rt_w1u_handle_decode_routine() ->
    [
        routine,
        "rt_w1u_handle_decode",
        [[handle, i64], [out, ptr]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [[slot_idx, i64, ['and', handle, 255]], [handle_gen, i64, [shr, handle, 8]]],
            ['if', ['u>=', slot_idx, 256], [ret, 0]],
            [
                'let',
                [[sa, i64, [call, "rt_w1u_slot_addr", slot_idx]]],
                [
                    'let*',
                    [
                        [base, i64, [load, i64, ['i64->ptr', sa], 0]],
                        [mlen, i64, [load, i64, ['i64->ptr', sa], 8]],
                        [gen, i64, [load, i64, ['i64->ptr', sa], 16]]
                    ],
                    ['if', ['or', ['u<=', base, 1], ['!=', gen, handle_gen]], [ret, 0]],
                    [store, i64, out, 0, mlen],
                    [ret, base]
                ]
            ]
        ]
    ].

%% fd-munmap: validate handle, require active_readers == 0, clear slot, bump gen, munmap.
xa_air_rt_w1u_fd_munmap_routine() ->
    [
        routine,
        "rt_b_fd_munmap",
        [[handle_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        ['if', ['!=', ['and', ['val->i64', handle_v], 7], 0], [ret, ['fix-word', [shl, -22, 3]]]],
        [
            'let',
            [[handle, i64, [sar, ['val->i64', handle_v], 3]]],
            ['if', ['<=', handle, 0], [ret, ['fix-word', [shl, -22, 3]]]],
            ['call-void', "rt_w1u_lock"],
            [
                'let',
                [[info, ptr, [alloca, 8]]],
                [
                    'let',
                    [[base, i64, [call, "rt_w1u_handle_decode", handle, info]]],
                    ['if', ['==', base, 0], [progn, ['call-void', "rt_w1u_unlock"], [ret, ['fix-word', [shl, -22, 3]]]]],
                    [
                        'let*',
                        [
                            [slot_idx, i64, ['and', handle, 255]],
                            [sa, i64, [call, "rt_w1u_slot_addr", slot_idx]],
                            [readers, i64, [load, i64, ['i64->ptr', sa], 24]]
                        ],
                        [
                            'if',
                            ['!=', readers, 0],
                            [progn, ['call-void', "rt_w1u_unlock"], [ret, ['fix-word', [shl, -16, 3]]]]
                        ],
                        [
                            'let*',
                            [[mlen, i64, [load, i64, info, 0]], [old_gen, i64, [load, i64, ['i64->ptr', sa], 16]]],
                            [store, i64, ['i64->ptr', sa], 0, 0],
                            [store, i64, ['i64->ptr', sa], 8, 0],
                            [store, i64, ['i64->ptr', sa], 16, ['+', old_gen, 1]],
                            [store, i64, ['i64->ptr', sa], 24, 0],
                            ['call-void', "rt_w1u_unlock"],
                            ['let', [[rc, i64, [sys, munmap, base, mlen]]], [ret, ['fix-word', [shl, rc, 3]]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% fd-mmap-len: returns mapped byte length of handle or -EINVAL.
xa_air_rt_w1u_fd_mmap_len_routine() ->
    [
        routine,
        "rt_b_fd_mmap_len",
        [[handle_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        ['if', ['!=', ['and', ['val->i64', handle_v], 7], 0], [ret, ['fix-word', [shl, -22, 3]]]],
        [
            'let',
            [[handle, i64, [sar, ['val->i64', handle_v], 3]]],
            ['if', ['<=', handle, 0], [ret, ['fix-word', [shl, -22, 3]]]],
            ['call-void', "rt_w1u_lock"],
            [
                'let',
                [[info, ptr, [alloca, 8]]],
                [
                    'let',
                    [[base, i64, [call, "rt_w1u_handle_decode", handle, info]]],
                    ['if', ['==', base, 0], [progn, ['call-void', "rt_w1u_unlock"], [ret, ['fix-word', [shl, -22, 3]]]]],
                    [
                        'let',
                        [[mlen, i64, [load, i64, info, 0]]],
                        ['call-void', "rt_w1u_unlock"],
                        [ret, ['fix-word', [shl, mlen, 3]]]
                    ]
                ]
            ]
        ]
    ].

%% Internal: peek handle validity and bounds without holding active_readers (prevents leak across GC alloc).
xa_air_rt_w1u_check_range_routine() ->
    [
        routine,
        "rt_w1u_check_range",
        [[handle, i64], [off, i64], [nbytes, i64]],
        '->',
        [i64],
        [attrs, noguard],
        ['call-void', "rt_w1u_lock"],
        [
            'let',
            [[info, ptr, [alloca, 8]]],
            [
                'let',
                [[base, i64, [call, "rt_w1u_handle_decode", handle, info]]],
                ['if', ['==', base, 0], [progn, ['call-void', "rt_w1u_unlock"], [ret, 0]]],
                [
                    'let',
                    [[mlen, i64, [load, i64, info, 0]]],
                    ['call-void', "rt_w1u_unlock"],
                    [ret, ['if', ['or', ['u>', off, mlen], ['u>', nbytes, ['-', mlen, off]]], 0, 1]]
                ]
            ]
        ]
    ].

%% Internal: acquire reader refcount under lock, returning base (0 on failure). Writes mlen to out[0].
xa_air_rt_w1u_acquire_reader_routine() ->
    [
        routine,
        "rt_w1u_acquire_reader",
        [[handle, i64], [out, ptr]],
        '->',
        [i64],
        [attrs, noguard],
        ['call-void', "rt_w1u_lock"],
        [
            'let',
            [[base, i64, [call, "rt_w1u_handle_decode", handle, out]]],
            ['if', ['==', base, 0], [progn, ['call-void', "rt_w1u_unlock"], [ret, 0]]],
            [
                'let*',
                [
                    [slot_idx, i64, ['and', handle, 255]],
                    [sa, i64, [call, "rt_w1u_slot_addr", slot_idx]],
                    [readers, i64, [load, i64, ['i64->ptr', sa], 24]]
                ],
                [store, i64, ['i64->ptr', sa], 24, ['+', readers, 1]],
                ['call-void', "rt_w1u_unlock"],
                [ret, base]
            ]
        ]
    ].

%% Internal: release reader refcount under lock.
xa_air_rt_w1u_release_reader_routine() ->
    [
        routine,
        "rt_w1u_release_reader",
        [[handle, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let*',
            [[slot_idx, i64, ['and', handle, 255]], [sa, i64, [call, "rt_w1u_slot_addr", slot_idx]]],
            ['call-void', "rt_w1u_lock"],
            [
                'let',
                [[readers, i64, [load, i64, ['i64->ptr', sa], 24]]],
                [store, i64, ['i64->ptr', sa], 24, ['-', readers, 1]]
            ],
            ['call-void', "rt_w1u_unlock"]
        ]
    ].

%% fd-mmap-read-u8: bounds-checked copy from mapped region into fresh u8-vec (allocates before acquiring reader).
xa_air_rt_w1u_fd_mmap_read_u8_routine() ->
    [
        routine,
        "rt_b_fd_mmap_read_u8",
        [[handle_v, val], [off_v, val], [rlen_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            [
                'or',
                ['!=', ['and', ['val->i64', handle_v], 7], 0],
                ['!=', ['and', ['val->i64', off_v], 7], 0],
                ['!=', ['and', ['val->i64', rlen_v], 7], 0]
            ],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [
                [handle, i64, [sar, ['val->i64', handle_v], 3]],
                [off, i64, [sar, ['val->i64', off_v], 3]],
                [rlen, i64, [sar, ['val->i64', rlen_v], 3]]
            ],
            [
                'if',
                ['or', ['<=', handle, 0], ['<', off, 0], ['<', rlen, 0], ['u>', rlen, 67108864]],
                [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
            ],
            [
                'if',
                ['==', [call, "rt_w1u_check_range", handle, off, rlen], 0],
                [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
            ],
            [
                'let',
                [[u8v, val, [call, "rt_b_u8_vec_make", ['fix-word', [shl, rlen, 3]], ['fix-word', 0]]]],
                ['if', ['==', rlen, 0], [ret, u8v]],
                [
                    'let',
                    [[info, ptr, [alloca, 8]]],
                    [
                        'let',
                        [[base, i64, [call, "rt_w1u_acquire_reader", handle, info]]],
                        ['if', ['==', base, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                        [
                            'let',
                            [[mlen, i64, [load, i64, info, 0]]],
                            [
                                'if',
                                ['or', ['u>', off, mlen], ['u>', rlen, ['-', mlen, off]]],
                                [
                                    progn,
                                    ['call-void', "rt_w1u_release_reader", handle],
                                    ['call-void', "rt_w1s_io_err"],
                                    [ret, [nil]]
                                ]
                            ],
                            [
                                'let',
                                [[dst, i64, ['+', ['-', ['val->i64', u8v], 5], 16]]],
                                [memcpy, ['i64->ptr', dst], ['i64->ptr', ['+', base, off]], rlen],
                                [store, i64, ['i64->ptr', ['-', ['val->i64', u8v], 5]], 8, rlen],
                                ['call-void', "rt_w1u_release_reader", handle],
                                [ret, u8v]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% fd-mmap-read-i64: bounds-checked 8-byte LE i64 load returning full 64-bit value via rt_i64_to_val.
xa_air_rt_w1u_fd_mmap_read_i64_routine() ->
    [
        routine,
        "rt_b_fd_mmap_read_i64",
        [[handle_v, val], [boff_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            ['or', ['!=', ['and', ['val->i64', handle_v], 7], 0], ['!=', ['and', ['val->i64', boff_v], 7], 0]],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [[handle, i64, [sar, ['val->i64', handle_v], 3]], [boff, i64, [sar, ['val->i64', boff_v], 3]]],
            [
                'if',
                ['or', ['<=', handle, 0], ['<', boff, 0]],
                [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
            ],
            [
                'let',
                [[info, ptr, [alloca, 8]]],
                [
                    'let',
                    [[base, i64, [call, "rt_w1u_acquire_reader", handle, info]]],
                    ['if', ['==', base, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [
                        'let',
                        [[mlen, i64, [load, i64, info, 0]]],
                        [
                            'if',
                            ['or', ['u>', boff, mlen], ['u>', 8, ['-', mlen, boff]]],
                            [
                                progn,
                                ['call-void', "rt_w1u_release_reader", handle],
                                ['call-void', "rt_w1s_io_err"],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'let',
                            [[v, i64, [load, i64, ['i64->ptr', ['+', base, boff]], 0]]],
                            ['call-void', "rt_w1u_release_reader", handle],
                            [ret, [call, "rt_i64_to_val", v]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% fd-mmap-read-i64-vec: bulk copy count i64s from mapped region into fresh i64-vec.
xa_air_rt_w1u_fd_mmap_read_i64_vec_routine() ->
    [
        routine,
        "rt_b_fd_mmap_read_i64_vec",
        [[handle_v, val], [boff_v, val], [count_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            [
                'or',
                ['!=', ['and', ['val->i64', handle_v], 7], 0],
                ['!=', ['and', ['val->i64', boff_v], 7], 0],
                ['!=', ['and', ['val->i64', count_v], 7], 0]
            ],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [
                [handle, i64, [sar, ['val->i64', handle_v], 3]],
                [boff, i64, [sar, ['val->i64', boff_v], 3]],
                [count, i64, [sar, ['val->i64', count_v], 3]]
            ],
            [
                'if',
                ['or', ['<=', handle, 0], ['<', boff, 0], ['<', count, 0], ['u>', count, 8388608]],
                [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
            ],
            [
                'let',
                [[nbytes, i64, [shl, count, 3]]],
                [
                    'if',
                    ['==', [call, "rt_w1u_check_range", handle, boff, nbytes], 0],
                    [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                ],
                [
                    'let',
                    [[iv, val, [call, "rt_b_i64_vec_make", ['fix-word', [shl, count, 3]], ['fix-word', 0]]]],
                    ['if', ['==', nbytes, 0], [ret, iv]],
                    [
                        'let',
                        [[info, ptr, [alloca, 8]]],
                        [
                            'let',
                            [[base, i64, [call, "rt_w1u_acquire_reader", handle, info]]],
                            ['if', ['==', base, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                            [
                                'let',
                                [[mlen, i64, [load, i64, info, 0]]],
                                [
                                    'if',
                                    ['or', ['u>', boff, mlen], ['u>', nbytes, ['-', mlen, boff]]],
                                    [
                                        progn,
                                        ['call-void', "rt_w1u_release_reader", handle],
                                        ['call-void', "rt_w1s_io_err"],
                                        [ret, [nil]]
                                    ]
                                ],
                                [
                                    memcpy,
                                    ['i64->ptr', ['+', ['-', ['val->i64', iv], 5], 16]],
                                    ['i64->ptr', ['+', base, boff]],
                                    nbytes
                                ],
                                ['call-void', "rt_w1u_release_reader", handle],
                                [ret, iv]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% fd-mmap-read-f64-vec: bulk copy count IEEE-754 f64s from mapped region into fresh f64-vec (subtag 56).
xa_air_rt_w1u_fd_mmap_read_f64_vec_routine() ->
    [
        routine,
        "rt_b_fd_mmap_read_f64_vec",
        [[handle_v, val], [boff_v, val], [count_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            [
                'or',
                ['!=', ['and', ['val->i64', handle_v], 7], 0],
                ['!=', ['and', ['val->i64', boff_v], 7], 0],
                ['!=', ['and', ['val->i64', count_v], 7], 0]
            ],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [
                [handle, i64, [sar, ['val->i64', handle_v], 3]],
                [boff, i64, [sar, ['val->i64', boff_v], 3]],
                [count, i64, [sar, ['val->i64', count_v], 3]]
            ],
            [
                'if',
                ['or', ['<=', handle, 0], ['<', boff, 0], ['<', count, 0], ['u>', count, 8388608]],
                [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
            ],
            [
                'let',
                [[nbytes, i64, [shl, count, 3]]],
                [
                    'if',
                    ['==', [call, "rt_w1u_check_range", handle, boff, nbytes], 0],
                    [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [[totb, i64, ['+', 16, nbytes]], [p, i64, [call, "rt_alloc", totb]], [pp, ptr, ['i64->ptr', p]]],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 56]],
                    [store, i64, pp, 8, count],
                    [
                        'let',
                        [[fv, val, ['i64->val', ['or', p, 5]]]],
                        ['if', ['==', nbytes, 0], [ret, fv]],
                        [
                            'let',
                            [[info, ptr, [alloca, 8]]],
                            [
                                'let',
                                [[base, i64, [call, "rt_w1u_acquire_reader", handle, info]]],
                                ['if', ['==', base, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                                [
                                    'let',
                                    [[mlen, i64, [load, i64, info, 0]]],
                                    [
                                        'if',
                                        ['or', ['u>', boff, mlen], ['u>', nbytes, ['-', mlen, boff]]],
                                        [
                                            progn,
                                            ['call-void', "rt_w1u_release_reader", handle],
                                            ['call-void', "rt_w1s_io_err"],
                                            [ret, [nil]]
                                        ]
                                    ],
                                    [
                                        memcpy,
                                        ['i64->ptr', ['+', ['-', ['val->i64', fv], 5], 16]],
                                        ['i64->ptr', ['+', base, boff]],
                                        nbytes
                                    ],
                                    ['call-void', "rt_w1u_release_reader", handle],
                                    [ret, fv]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Shared 4-byte-element bulk mmap reader into fresh i32-vec (subtag 184) or f32-vec (subtag 88).
xa_air_rt_w1u_mmap_read_vec4_routine() ->
    [
        routine,
        "rt_w1u_mmap_read_vec4",
        [[handle_v, val], [boff_v, val], [count_v, val], [subtag, i64]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            [
                'or',
                ['!=', ['and', ['val->i64', handle_v], 7], 0],
                ['!=', ['and', ['val->i64', boff_v], 7], 0],
                ['!=', ['and', ['val->i64', count_v], 7], 0]
            ],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [
                [handle, i64, [sar, ['val->i64', handle_v], 3]],
                [boff, i64, [sar, ['val->i64', boff_v], 3]],
                [count, i64, [sar, ['val->i64', count_v], 3]]
            ],
            [
                'if',
                ['or', ['<=', handle, 0], ['<', boff, 0], ['<', count, 0], ['u>', count, 16777216]],
                [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
            ],
            [
                'let',
                [[nbytes, i64, [shl, count, 2]]],
                [
                    'if',
                    ['==', [call, "rt_w1u_check_range", handle, boff, nbytes], 0],
                    [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', ['+', 16, nbytes], 7], -8]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', p]]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], subtag]],
                    [store, i64, pp, 8, count],
                    ['if', ['>', nbytes, 0], [store, i64, ['i64->ptr', ['+', p, ['-', totb, 8]]], 0, 0]],
                    [
                        'let',
                        [[vv, val, ['i64->val', ['or', p, 5]]]],
                        ['if', ['==', nbytes, 0], [ret, vv]],
                        [
                            'let',
                            [[info, ptr, [alloca, 8]]],
                            [
                                'let',
                                [[base, i64, [call, "rt_w1u_acquire_reader", handle, info]]],
                                ['if', ['==', base, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                                [
                                    'let',
                                    [[mlen, i64, [load, i64, info, 0]]],
                                    [
                                        'if',
                                        ['or', ['u>', boff, mlen], ['u>', nbytes, ['-', mlen, boff]]],
                                        [
                                            progn,
                                            ['call-void', "rt_w1u_release_reader", handle],
                                            ['call-void', "rt_w1s_io_err"],
                                            [ret, [nil]]
                                        ]
                                    ],
                                    [
                                        memcpy,
                                        ['i64->ptr', ['+', ['-', ['val->i64', vv], 5], 16]],
                                        ['i64->ptr', ['+', base, boff]],
                                        nbytes
                                    ],
                                    ['call-void', "rt_w1u_release_reader", handle],
                                    [ret, vv]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% fd-mmap-read-i32-vec: bulk copy count little-endian i32s from mapped region into fresh i32-vec (subtag 184).
xa_air_rt_w1u_fd_mmap_read_i32_vec_routine() ->
    [
        routine,
        "rt_b_fd_mmap_read_i32_vec",
        [[handle_v, val], [boff_v, val], [count_v, val]],
        '->',
        [val],
        [tailcall, "rt_w1u_mmap_read_vec4", handle_v, boff_v, count_v, 184]
    ].

%% fd-mmap-read-f32-vec: bulk copy count IEEE-754 f32s from mapped region into fresh f32-vec (subtag 88).
xa_air_rt_w1u_fd_mmap_read_f32_vec_routine() ->
    [
        routine,
        "rt_b_fd_mmap_read_f32_vec",
        [[handle_v, val], [boff_v, val], [count_v, val]],
        '->',
        [val],
        [tailcall, "rt_w1u_mmap_read_vec4", handle_v, boff_v, count_v, 88]
    ].

%% uring-probe: test Linux io_uring availability by attempting io_uring_setup and closing.
xa_air_rt_w1u_uring_probe_routine() ->
    [
        routine,
        "rt_b_uring_probe",
        nil,
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'let',
            [[params, ptr, [alloca, 120]]],
            [memset, params, [trunc, i8, 0], 120],
            [
                'let',
                [[fd, i64, [sys, io_uring_setup, 8, ['ptr->i64', params]]]],
                [
                    'if',
                    ['>=', fd, 0],
                    [progn, ['sys-void', close, fd], [ret, ['fix-word', [shl, 1, 3]]]],
                    [ret, ['fix-word', 0]]
                ]
            ]
        ]
    ].

%% Internal: perform pwrite64 batch with EINTR/short-write loops and optional fdatasync.
xa_air_rt_w1u_pwrite_fallback_routine() ->
    [
        routine,
        "rt_w1u_pwrite_fallback",
        [[fd, i64], [n, i64], [bufs_arr, i64], [offs_arr, i64], [lens_arr, i64], [do_sync, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [[total, i64, 0], [i, i64, 0]],
            [
                while,
                ['<', i, n],
                [
                    'let*',
                    [
                        [buf, i64, [load, i64, ['i64->ptr', ['+', bufs_arr, ['*', i, 8]]], 0]],
                        [slen, i64, [load, i64, ['i64->ptr', ['+', lens_arr, ['*', i, 8]]], 0]],
                        [foff, i64, [load, i64, ['i64->ptr', ['+', offs_arr, ['*', i, 8]]], 0]],
                        [done, i64, 0]
                    ],
                    [
                        while,
                        ['<', done, slen],
                        [
                            'let',
                            [[rc, i64, [sys, pwrite64, fd, ['+', buf, done], ['-', slen, done], ['+', foff, done]]]],
                            ['if', ['==', rc, -4], [continue]],
                            ['if', ['<=', rc, 0], [ret, ['if', ['<', rc, 0], rc, -5]]],
                            ['set!', done, ['+', done, rc]]
                        ]
                    ],
                    ['set!', total, ['+', total, done]]
                ],
                ['set!', i, ['+', i, 1]]
            ],
            [
                'if',
                ['!=', do_sync, 0],
                [
                    'let',
                    [[rc, i64, -4]],
                    [while, ['==', rc, -4], ['set!', rc, [sys, fdatasync, fd]]],
                    ['if', ['<', rc, 0], [ret, rc]]
                ]
            ],
            [ret, total]
        ]
    ].

%% Internal: perform pread64 batch with EINTR/short-read loops.
xa_air_rt_w1u_pread_fallback_routine() ->
    [
        routine,
        "rt_w1u_pread_fallback",
        [[fd, i64], [n, i64], [bufs_arr, i64], [lens_arr, i64], [offs_arr, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [[i, i64, 0]],
            [
                while,
                ['<', i, n],
                [
                    'let*',
                    [
                        [buf, i64, [load, i64, ['i64->ptr', ['+', bufs_arr, ['*', i, 8]]], 0]],
                        [rlen, i64, [load, i64, ['i64->ptr', ['+', lens_arr, ['*', i, 8]]], 0]],
                        [foff, i64, [load, i64, ['i64->ptr', ['+', offs_arr, ['*', i, 8]]], 0]],
                        [done, i64, 0]
                    ],
                    [
                        while,
                        ['<', done, rlen],
                        [
                            'let',
                            [[rc, i64, [sys, pread64, fd, ['+', buf, done], ['-', rlen, done], ['+', foff, done]]]],
                            ['if', ['==', rc, -4], [continue]],
                            ['if', ['<', rc, 0], [ret, rc]],
                            ['if', ['==', rc, 0], [break]],
                            ['set!', done, ['+', done, rc]]
                        ]
                    ],
                    [store, i64, ['i64->ptr', ['+', lens_arr, ['*', i, 8]]], 0, done]
                ],
                ['set!', i, ['+', i, 1]]
            ],
            [ret, 0]
        ]
    ].

%% Internal: io_uring_setup(entries) plus its SQ ring, CQ ring and SQE array mappings. Returns the ring fd and fills the
%% 12-word info block at info, or a negative errno with nothing left open or mapped. info: [0]sqes [8]sq_entries
%% [16]sq_ring [24]sq tail|mask<<32 [32]sq array|cq head<<32 [40]cq_ring [48]cq tail|mask<<32 [56]cqes|sq head<<32
%% (ring offsets) [64]sq_ring size [72]cq_ring size [80]sqes size [88]single-mmap flag.
xa_air_rt_w1u_ring_setup_routine() ->
    [
        routine,
        "rt_w1u_ring_setup",
        [[entries, i64], [info, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [[params, ptr, [alloca, 120]]],
            [memset, params, [trunc, i8, 0], 120],
            [
                'let',
                [[ring_fd, i64, [sys, io_uring_setup, entries, ['ptr->i64', params]]]],
                ['if', ['<', ring_fd, 0], [ret, ring_fd]],
                [
                    'let*',
                    [
                        [sq_ent, i64, [zext, i64, [load, i32, params, 0]]],
                        [cq_ent, i64, [zext, i64, [load, i32, params, 4]]],
                        [smm, i64, ['and', [zext, i64, [load, i32, params, 20]], 1]],
                        [sq_arr, i64, [zext, i64, [load, i32, params, 64]]],
                        [cq_cqes, i64, [zext, i64, [load, i32, params, 100]]],
                        [ssz0, i64, ['+', sq_arr, [shl, sq_ent, 2]]],
                        [csz, i64, ['+', cq_cqes, [shl, cq_ent, 4]]],
                        [ssz, i64, ['if', ['and', ['!=', smm, 0], ['>', csz, ssz0]], csz, ssz0]],
                        [esz, i64, [shl, sq_ent, 6]],
                        [
                            sp,
                            i64,
                            [
                                'if',
                                ['or', ['==', sq_ent, 0], ['u<', cq_ent, sq_ent]],
                                -22,
                                [sys, mmap, 0, ssz, 3, 32769, ring_fd, 0]
                            ]
                        ],
                        [
                            cp,
                            i64,
                            [
                                'if',
                                ['<', sp, 0],
                                sp,
                                ['if', ['!=', smm, 0], sp, [sys, mmap, 0, csz, 3, 32769, ring_fd, 134217728]]
                            ]
                        ],
                        [ep, i64, ['if', ['<', cp, 0], cp, [sys, mmap, 0, esz, 3, 32769, ring_fd, 268435456]]]
                    ],
                    [
                        'if',
                        ['<', ep, 0],
                        [
                            progn,
                            ['if', ['and', ['>=', cp, 0], ['==', smm, 0]], ['sys-void', munmap, cp, csz]],
                            ['if', ['>=', sp, 0], ['sys-void', munmap, sp, ssz]],
                            ['sys-void', close, ring_fd],
                            [ret, ep]
                        ]
                    ],
                    [
                        'let',
                        [[o, ptr, ['i64->ptr', info]]],
                        [store, i64, o, 0, ep],
                        [store, i64, o, 8, sq_ent],
                        [store, i64, o, 16, sp],
                        [
                            store,
                            i64,
                            o,
                            24,
                            ['or', [zext, i64, [load, i32, params, 44]], [shl, [zext, i64, [load, i32, params, 48]], 32]]
                        ],
                        [store, i64, o, 32, ['or', sq_arr, [shl, [zext, i64, [load, i32, params, 80]], 32]]],
                        [store, i64, o, 40, cp],
                        [
                            store,
                            i64,
                            o,
                            48,
                            ['or', [zext, i64, [load, i32, params, 84]], [shl, [zext, i64, [load, i32, params, 88]], 32]]
                        ],
                        [store, i64, o, 56, ['or', cq_cqes, [shl, [zext, i64, [load, i32, params, 40]], 32]]],
                        [store, i64, o, 64, ssz],
                        [store, i64, o, 72, csz],
                        [store, i64, o, 80, esz],
                        [store, i64, o, 88, smm],
                        [ret, ring_fd]
                    ]
                ]
            ]
        ]
    ].

%% Internal: unmap a ring that rt_w1u_ring_setup mapped (info as it filled it) and close its fd.
xa_air_rt_w1u_ring_unmap_routine() ->
    [
        routine,
        "rt_w1u_ring_unmap",
        [[ring_fd, i64], [info, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let*',
            [
                [o, ptr, ['i64->ptr', info]],
                [ep, i64, [load, i64, o, 0]],
                [sp, i64, [load, i64, o, 16]],
                [cp, i64, [load, i64, o, 40]]
            ],
            ['if', ['>', ep, 0], ['sys-void', munmap, ep, [load, i64, o, 80]]],
            [
                'if',
                ['and', ['==', [load, i64, o, 88], 0], ['>', cp, 0]],
                ['sys-void', munmap, cp, [load, i64, o, 72]]
            ],
            ['if', ['>', sp, 0], ['sys-void', munmap, sp, [load, i64, o, 64]]],
            ['if', ['>=', ring_fd, 0], ['sys-void', close, ring_fd]]
        ]
    ].

%% Internal: one-shot io_uring batch (IORING_OP_WRITE=23 / IORING_OP_READ=22, then fdatasync when asked) on a ring set
%% up for this call alone, falling back to pwrite64/pread64 when io_uring is unavailable. rt_w1u_ring_exec_mapped
%% reaps every SQE the kernel consumed before the ring is unmapped, so no I/O on the caller's buffers outlives the call.
xa_air_rt_w1u_uring_submit_routine() ->
    [
        routine,
        "rt_w1u_uring_submit",
        [
            [fd, i64],
            [n, i64],
            [bufs_arr, i64],
            [offs_arr, i64],
            [lens_arr, i64],
            [do_sync, i64],
            [is_write, i64]
        ],
        '->',
        [i64],
        [attrs, noguard],
        ['if', ['u>', fd, 2147483647], [ret, -9]],
        [
            'let*',
            [
                [info, ptr, [alloca, 96]],
                [ring_fd, i64, [call, "rt_w1u_ring_setup", ['if', ['<', n, 8], 8, n], ['ptr->i64', info]]],
                [
                    rc,
                    i64,
                    [
                        call,
                        "rt_w1u_ring_exec_mapped",
                        ring_fd,
                        fd,
                        n,
                        bufs_arr,
                        offs_arr,
                        lens_arr,
                        do_sync,
                        is_write,
                        ['ptr->i64', info]
                    ]
                ]
            ],
            ['if', ['>=', ring_fd, 0], ['call-void', "rt_w1u_ring_unmap", ring_fd, ['ptr->i64', info]]],
            [ret, rc]
        ]
    ].

%% Check vec tag (5) and header kind (104), returning payload pointer or 0 on mismatch.
xa_air_rt_w1u_check_vec_routine() ->
    [
        routine,
        "rt_w1u_check_vec",
        [[v, val], [out, ptr]],
        '->',
        [i64],
        [attrs, noguard],
        ['if', ['!=', ['and', ['val->i64', v], 7], 5], [ret, 0]],
        [
            'let*',
            [
                [p, i64, ['-', ['val->i64', v], 5]],
                [hdr, i64, [load, i64, ['i64->ptr', p], 0]],
                [kind, i64, ['and', hdr, 248]]
            ],
            ['if', ['!=', kind, 104], [ret, 0]],
            ['let', [[n, i64, [load, i64, ['i64->ptr', p], 8]]], [store, i64, out, 0, n], [ret, ['+', p, 16]]]
        ]
    ].

%% Internal shared pwrite implementation: rh==0 uses ephemeral ring, rh!=0 uses persistent mapped ring.
%% Validates all inputs and prepares stack/mmap scratch BEFORE acquiring persistent ring busy flag.
xa_air_rt_w1u_pwrite_impl_routine() ->
    [
        routine,
        "rt_w1u_pwrite_impl",
        [[rh, i64], [fd_v, val], [bufs_v, val], [offs_v, val], [sync_v, val]],
        '->',
        [val],
        [
            'let*',
            [
                [fd, i64, [sar, ['val->i64', fd_v], 3]],
                [do_sync, i64, [sar, ['val->i64', sync_v], 3]],
                [binfo, ptr, [alloca, 8]],
                [oinfo, ptr, [alloca, 8]],
                [bufs_data, i64, [call, "rt_w1u_check_vec", bufs_v, binfo]],
                [offs_data, i64, [call, "rt_w1u_check_vec", offs_v, oinfo]]
            ],
            [
                'if',
                ['or', ['==', bufs_data, 0], ['==', offs_data, 0]],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1u_bad_vec"]], [ret, [nil]]]
            ],
            [
                'let*',
                [[bn, i64, [load, i64, binfo, 0]], [on, i64, [load, i64, oinfo, 0]]],
                [
                    'if',
                    ['!=', bn, on],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1u_bad_vec"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['u>', bn, 1024],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1u_max_batch"]], [ret, [nil]]]
                ],
                ['if', ['and', ['==', bn, 0], ['==', rh, 0]], [ret, ['fix-word', 0]]],
                [
                    'let*',
                    [
                        [small_scr, ptr, [alloca, 768]],
                        [use_mm, i64, ['if', ['>', bn, 32], 1, 0]],
                        [mm_ptr, i64, ['if', ['!=', use_mm, 0], [call, "rt_w1s_mmap_anon", 24576, 0], 0]]
                    ],
                    [
                        'if',
                        ['and', ['!=', use_mm, 0], ['<', mm_ptr, 0]],
                        [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [
                            [base_s, i64, ['if', ['!=', use_mm, 0], mm_ptr, ['ptr->i64', small_scr]]],
                            [stride, i64, ['if', ['!=', use_mm, 0], 8192, 256]],
                            [bufs_arr, i64, base_s],
                            [offs_arr, i64, ['+', base_s, stride]],
                            [lens_arr, i64, ['+', base_s, ['*', stride, 2]]],
                            [bp, i64, ['+', ['-', ['val->i64', bufs_v], 5], 16]],
                            [op, i64, ['+', ['-', ['val->i64', offs_v], 5], 16]],
                            [i, i64, 0]
                        ],
                        [
                            while,
                            ['<', i, bn],
                            [
                                'let*',
                                [
                                    [bv, val, [load, val, ['i64->ptr', bp], ['*', i, 8]]],
                                    [ov, val, [load, val, ['i64->ptr', op], ['*', i, 8]]]
                                ],
                                [
                                    'if',
                                    ['!=', ['and', ['val->i64', bv], 7], 2],
                                    [
                                        progn,
                                        ['if', ['!=', use_mm, 0], ['sys-void', munmap, mm_ptr, 24576]],
                                        ['call-void', "rt_fatal_str", [data, "rt_d_w1u_bad_strv"]],
                                        [ret, [nil]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', ['and', ['val->i64', ov], 7], 0],
                                    [
                                        progn,
                                        ['if', ['!=', use_mm, 0], ['sys-void', munmap, mm_ptr, 24576]],
                                        ['call-void', "rt_err_not_num"],
                                        [ret, [nil]]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [off_i, i64, [sar, ['val->i64', ov], 3]],
                                        [s_obj, i64, ['-', ['val->i64', bv], 2]],
                                        [s_len, i64, [load, i64, ['i64->ptr', s_obj], 8]],
                                        [s_buf, i64, ['+', s_obj, 16]]
                                    ],
                                    [
                                        'if',
                                        ['<', off_i, 0],
                                        [
                                            progn,
                                            ['if', ['!=', use_mm, 0], ['sys-void', munmap, mm_ptr, 24576]],
                                            ['call-void', "rt_w1s_io_err"],
                                            [ret, [nil]]
                                        ]
                                    ],
                                    [store, i64, ['i64->ptr', ['+', bufs_arr, ['*', i, 8]]], 0, s_buf],
                                    [store, i64, ['i64->ptr', ['+', offs_arr, ['*', i, 8]]], 0, off_i],
                                    [store, i64, ['i64->ptr', ['+', lens_arr, ['*', i, 8]]], 0, s_len]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [
                            'let',
                            [
                                [
                                    rc,
                                    i64,
                                    [
                                        'if',
                                        ['==', rh, 0],
                                        [call, "rt_w1u_uring_submit", fd, bn, bufs_arr, offs_arr, lens_arr, do_sync, 1],
                                        [call, "rt_w1u_ring_acquire_exec", rh, fd, bn, bufs_arr, offs_arr, lens_arr, do_sync, 1]
                                    ]
                                ]
                            ],
                            ['if', ['!=', use_mm, 0], ['sys-void', munmap, mm_ptr, 24576]],
                            [ret, ['fix-word', [shl, rc, 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% uring-batch-pwrite-sync: validates vec inputs, submits via real io_uring (with pwrite64 fallback).
xa_air_rt_w1u_uring_batch_pwrite_routine() ->
    [
        routine,
        "rt_b_uring_batch_pwrite_sync",
        [[fd_v, val], [bufs_v, val], [offs_v, val], [sync_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 4],
        [
            'if',
            ['or', ['!=', ['and', ['val->i64', fd_v], 7], 0], ['!=', ['and', ['val->i64', sync_v], 7], 0]],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [ret, [call, "rt_w1u_pwrite_impl", 0, fd_v, bufs_v, offs_v, sync_v]]
    ].

%% Internal shared pread implementation: rh==0 uses ephemeral ring, rh!=0 uses persistent mapped ring.
%% Pre-allocates all GC output u8-vec buffers BEFORE acquiring persistent ring busy flag (zero GC while busy=1).
xa_air_rt_w1u_pread_impl_routine() ->
    [routine, "rt_w1u_pread_impl", [[rh, i64], [fd_v, val], [lens_v, val], [offs_v, val]], '->', [val], ['let*', [
        [linfo, ptr, [alloca, 8]],
        [oinfo, ptr, [alloca, 8]],
        [lens_data, i64, [call, "rt_w1u_check_vec", lens_v, linfo]],
        [offs_data, i64, [call, "rt_w1u_check_vec", offs_v, oinfo]]
    ], [
        'if',
        ['or', ['==', lens_data, 0], ['==', offs_data, 0]],
        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1u_bad_vec"]], [ret, [nil]]]
    ], ['let*', [
        [fd, i64, [sar, ['val->i64', fd_v], 3]],
        [ln, i64, [load, i64, linfo, 0]],
        [on, i64, [load, i64, oinfo, 0]]
    ], [
        'if',
        ['!=', ln, on],
        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1u_bad_vec"]], [ret, [nil]]]
    ], [
        'if',
        ['u>', ln, 1024],
        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1u_max_batch"]], [ret, [nil]]]
    ], ['if', ['and', ['==', ln, 0], ['==', rh, 0]], [ret, [call, "rt_b_vec", 0, ['i64->ptr', 0]]]], ['let*', [[total, i64, 0], [vi, i64, 0]], [
        while,
        ['<', vi, ln],
        [
            'let*',
            [
                [lp, i64, ['+', ['-', ['val->i64', lens_v], 5], 16]],
                [op, i64, ['+', ['-', ['val->i64', offs_v], 5], 16]],
                [lv, val, [load, val, ['i64->ptr', lp], ['*', vi, 8]]],
                [ov, val, [load, val, ['i64->ptr', op], ['*', vi, 8]]]
            ],
            [
                'if',
                ['or', ['!=', ['and', ['val->i64', lv], 7], 0], ['!=', ['and', ['val->i64', ov], 7], 0]],
                [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
            ],
            [
                'let*',
                [[rlen, i64, [sar, ['val->i64', lv], 3]], [roff, i64, [sar, ['val->i64', ov], 3]]],
                [
                    'if',
                    ['or', ['<', rlen, 0], ['<', roff, 0]],
                    [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                ],
                ['set!', total, ['+', total, rlen]],
                ['if', ['u>', total, 67108864], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]]
            ]
        ],
        ['set!', vi, ['+', vi, 1]]
    ], [
        'let*',
        [
            [vtot, i64, ['+', 16, [shl, ln, 3]]],
            [vp, i64, [call, "rt_alloc", vtot]],
            [vpp, ptr, ['i64->ptr', vp]]
        ],
        [store, i64, vpp, 0, ['or', [shl, vtot, 8], 104]],
        [store, i64, vpp, 8, ln],
        [
            'let',
            [[ni, i64, 0]],
            [
                while,
                ['<', ni, ln],
                [store, val, vpp, ['+', 16, ['*', ni, 8]], [nil]],
                ['set!', ni, ['+', ni, 1]]
            ]
        ],
        [
            'let',
            [[out_v, val, ['i64->val', ['or', vp, 5]]]],
            [
                'let',
                [[ai, i64, 0]],
                [
                    while,
                    ['<', ai, ln],
                    [
                        'let*',
                        [
                            [lp2, i64, ['+', ['-', ['val->i64', lens_v], 5], 16]],
                            [lv2, val, [load, val, ['i64->ptr', lp2], ['*', ai, 8]]],
                            [rlen2, i64, [sar, ['val->i64', lv2], 3]],
                            [u8v, val, [call, "rt_b_u8_vec_make", ['fix-word', [shl, rlen2, 3]], ['fix-word', 0]]],
                            [out_p, i64, ['+', ['-', ['val->i64', out_v], 5], 16]],
                            [slot_addr, i64, ['+', out_p, ['*', ai, 8]]]
                        ],
                        [store, val, ['i64->ptr', slot_addr], 0, u8v],
                        ['call-void', "rt_rem_slot", slot_addr, ['val->i64', u8v]]
                    ],
                    ['set!', ai, ['+', ai, 1]]
                ]
            ],
            [
                'let*',
                [
                    [small_scr, ptr, [alloca, 768]],
                    [use_mm, i64, ['if', ['>', ln, 32], 1, 0]],
                    [mm_ptr, i64, ['if', ['!=', use_mm, 0], [call, "rt_w1s_mmap_anon", 24576, 0], 0]]
                ],
                [
                    'if',
                    ['and', ['!=', use_mm, 0], ['<', mm_ptr, 0]],
                    [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [base_s, i64, ['if', ['!=', use_mm, 0], mm_ptr, ['ptr->i64', small_scr]]],
                        [stride, i64, ['if', ['!=', use_mm, 0], 8192, 256]],
                        [bufs_arr, i64, base_s],
                        [lens_arr, i64, ['+', base_s, stride]],
                        [offs_arr, i64, ['+', base_s, ['*', stride, 2]]],
                        [bi, i64, 0]
                    ],
                    [
                        while,
                        ['<', bi, ln],
                        [
                            'let*',
                            [
                                [out_p, i64, ['+', ['-', ['val->i64', out_v], 5], 16]],
                                [u8v, val, [load, val, ['i64->ptr', out_p], ['*', bi, 8]]],
                                [dst, i64, ['+', ['-', ['val->i64', u8v], 5], 16]],
                                [lp3, i64, ['+', ['-', ['val->i64', lens_v], 5], 16]],
                                [op3, i64, ['+', ['-', ['val->i64', offs_v], 5], 16]],
                                [lv3, val, [load, val, ['i64->ptr', lp3], ['*', bi, 8]]],
                                [ov3, val, [load, val, ['i64->ptr', op3], ['*', bi, 8]]],
                                [rlen3, i64, [sar, ['val->i64', lv3], 3]],
                                [roff3, i64, [sar, ['val->i64', ov3], 3]]
                            ],
                            [store, i64, ['i64->ptr', ['+', bufs_arr, ['*', bi, 8]]], 0, dst],
                            [store, i64, ['i64->ptr', ['+', lens_arr, ['*', bi, 8]]], 0, rlen3],
                            [store, i64, ['i64->ptr', ['+', offs_arr, ['*', bi, 8]]], 0, roff3]
                        ],
                        ['set!', bi, ['+', bi, 1]]
                    ],
                    [
                        'let',
                        [
                            [
                                rc,
                                i64,
                                [
                                    'if',
                                    ['==', rh, 0],
                                    [call, "rt_w1u_uring_submit", fd, ln, bufs_arr, offs_arr, lens_arr, 0, 0],
                                    [call, "rt_w1u_ring_acquire_exec", rh, fd, ln, bufs_arr, offs_arr, lens_arr, 0, 0]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['<', rc, 0],
                            [
                                progn,
                                ['if', ['!=', use_mm, 0], ['sys-void', munmap, mm_ptr, 24576]],
                                ['call-void', "rt_w1s_io_err"],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'let',
                            [[ui, i64, 0]],
                            [
                                while,
                                ['<', ui, ln],
                                [
                                    'let*',
                                    [
                                        [out_p2, i64, ['+', ['-', ['val->i64', out_v], 5], 16]],
                                        [u8v2, val, [load, val, ['i64->ptr', out_p2], ['*', ui, 8]]],
                                        [actual, i64, [load, i64, ['i64->ptr', ['+', lens_arr, ['*', ui, 8]]], 0]]
                                    ],
                                    [store, i64, ['i64->ptr', ['-', ['val->i64', u8v2], 5]], 8, actual]
                                ],
                                ['set!', ui, ['+', ui, 1]]
                            ]
                        ],
                        ['if', ['!=', use_mm, 0], ['sys-void', munmap, mm_ptr, 24576]],
                        [
                            'let',
                            [[si, i64, 0]],
                            [
                                while,
                                ['<', si, ln],
                                [
                                    'let*',
                                    [
                                        [out_p3, i64, ['+', ['-', ['val->i64', out_v], 5], 16]],
                                        [u8v3, val, [load, val, ['i64->ptr', out_p3], ['*', si, 8]]],
                                        [obj3, i64, ['-', ['val->i64', u8v3], 5]],
                                        [act, i64, [load, i64, ['i64->ptr', obj3], 8]],
                                        [totb, i64, ['and', ['+', ['+', 16, act], 7], -8]]
                                    ],
                                    [
                                        'if',
                                        ['!=', totb, [shr, [load, i64, ['i64->ptr', obj3], 0], 8]],
                                        [
                                            'let*',
                                            [[p, i64, [call, "rt_alloc", totb]], [pp, ptr, ['i64->ptr', p]]],
                                            [store, i64, pp, 0, ['or', [shl, totb, 8], 248]],
                                            [store, i64, pp, 8, act],
                                            [
                                                'if',
                                                ['>', act, 0],
                                                [
                                                    progn,
                                                    [store, i64, pp, ['-', totb, 8], 0],
                                                    [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', ['+', ['-', ['val->i64', u8v3], 5], 16]], act]
                                                ]
                                            ],
                                            [
                                                'let',
                                                [
                                                    [nv, val, ['i64->val', ['or', p, 5]]],
                                                    [slot_addr, i64, ['+', ['+', ['-', ['val->i64', out_v], 5], 16], ['*', si, 8]]]
                                                ],
                                                ['call-void', "rt_rem_slot", slot_addr, ['val->i64', nv]]
                                            ]
                                        ]
                                    ]
                                ],
                                ['set!', si, ['+', si, 1]]
                            ]
                        ],
                        [ret, out_v]
                    ]
                ]
            ]
        ]
    ]]]]].

%% uring-batch-pread-u8: GC-safe batch pread via real io_uring (with pread64 fallback).
xa_air_rt_w1u_uring_batch_pread_u8_routine() ->
    [
        routine,
        "rt_b_uring_batch_pread_u8",
        [[fd_v, val], [lens_v, val], [offs_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            ['!=', ['and', ['val->i64', fd_v], 7], 0],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [ret, [call, "rt_w1u_pread_impl", 0, fd_v, lens_v, offs_v]]
    ].

%% Acquire the uring slot-table spinlock.
xa_air_rt_w1u_uring_lock_routine() ->
    [
        routine,
        "rt_w1u_uring_lock",
        nil,
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[lp, ptr, ['i64->ptr', ['sym-addr', "rt_uring_tab"]]]],
            [
                while,
                ['==', 1, 1],
                ['let-mv', [[old, i64], [ok, b1]], [cas, i64, lp, 0, 0, 1], ['if', ok, [break]]],
                ['spin-hint']
            ]
        ]
    ].

%% Release the uring slot-table spinlock.
xa_air_rt_w1u_uring_unlock_routine() ->
    [
        routine,
        "rt_w1u_uring_unlock",
        nil,
        '->',
        nil,
        [attrs, noguard],
        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_uring_tab"]], 0, 0]
    ].

%% Uring slot base address: rt_uring_tab + 8 + slot * 128.
xa_air_rt_w1u_uring_slot_addr_routine() ->
    [
        routine,
        "rt_w1u_uring_slot_addr",
        [[idx, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [ret, ['+', ['+', ['sym-addr', "rt_uring_tab"], 8], [shl, idx, 7]]]
    ].

%% uring-open: set up and mmap a persistent io_uring ring once (with transparent fallback on ENOSYS/EPERM).
%% Slot layout (128B): [0]state [8]gen [16]busy [24]ring_fd (-1: pwrite64/pread64 fallback) [32..120] the
%% rt_w1u_ring_setup info block (all zero for a fallback slot).
xa_air_rt_w1u_uring_open_routine() ->
    [
        routine,
        "rt_b_uring_open",
        [[entries_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            ['!=', ['and', ['val->i64', entries_v], 7], 0],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let',
            [[entries, i64, [sar, ['val->i64', entries_v], 3]]],
            ['if', ['or', ['<', entries, 1], ['>', entries, 1024]], [ret, ['fix-word', [shl, -22, 3]]]],
            ['call-void', "rt_w1u_uring_lock"],
            [
                'let*',
                [[slot_idx, i64, -1], [si, i64, 0]],
                [
                    while,
                    ['<', si, 64],
                    [
                        'let',
                        [[sa, i64, [call, "rt_w1u_uring_slot_addr", si]]],
                        ['if', ['==', [load, i64, ['i64->ptr', sa], 0], 0], [progn, ['set!', slot_idx, si], [break]]]
                    ],
                    ['set!', si, ['+', si, 1]]
                ],
                [
                    'if',
                    ['<', slot_idx, 0],
                    [progn, ['call-void', "rt_w1u_uring_unlock"], [ret, ['fix-word', [shl, -24, 3]]]]
                ],
                [
                    'let*',
                    [
                        [sa, i64, [call, "rt_w1u_uring_slot_addr", slot_idx]],
                        [new_gen, i64, ['+', [load, i64, ['i64->ptr', sa], 8], 1]]
                    ],
                    [store, i64, ['i64->ptr', sa], 0, 1],
                    [store, i64, ['i64->ptr', sa], 8, new_gen],
                    [store, i64, ['i64->ptr', sa], 16, 0],
                    ['call-void', "rt_w1u_uring_unlock"],
                    [
                        'let',
                        [[info, ptr, [alloca, 96]]],
                        [memset, info, [trunc, i8, 0], 96],
                        [
                            'let',
                            [[ring_fd, i64, [call, "rt_w1u_ring_setup", entries, ['ptr->i64', info]]]],
                            ['call-void', "rt_w1u_uring_lock"],
                            [
                                'let',
                                [[sa2, i64, [call, "rt_w1u_uring_slot_addr", slot_idx]], [k, i64, 0]],
                                [store, i64, ['i64->ptr', sa2], 24, ['if', ['<', ring_fd, 0], -1, ring_fd]],
                                [
                                    while,
                                    ['<', k, 96],
                                    [store, i64, ['i64->ptr', ['+', sa2, 32]], k, [load, i64, info, k]],
                                    ['set!', k, ['+', k, 8]]
                                ],
                                [store, i64, ['i64->ptr', sa2], 0, 2],
                                ['call-void', "rt_w1u_uring_unlock"],
                                [ret, ['fix-word', [shl, ['or', [shl, new_gen, 8], slot_idx], 3]]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% uring-close: transition state=3 (closing), wait for busy==0, preserve gen, unmap/close outside lock.
xa_air_rt_w1u_uring_close_routine() ->
    [
        routine,
        "rt_b_uring_close",
        [[handle_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            ['!=', ['and', ['val->i64', handle_v], 7], 0],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let',
            [[handle, i64, [sar, ['val->i64', handle_v], 3]]],
            ['if', ['<=', handle, 0], [ret, ['fix-word', [shl, -22, 3]]]],
            [
                'let*',
                [[slot_idx, i64, ['and', handle, 255]], [handle_gen, i64, [shr, handle, 8]]],
                ['if', ['u>=', slot_idx, 64], [ret, ['fix-word', [shl, -22, 3]]]],
                ['call-void', "rt_w1u_uring_lock"],
                [
                    'let*',
                    [
                        [sa, i64, [call, "rt_w1u_uring_slot_addr", slot_idx]],
                        [state, i64, [load, i64, ['i64->ptr', sa], 0]],
                        [gen, i64, [load, i64, ['i64->ptr', sa], 8]]
                    ],
                    [
                        'if',
                        ['or', ['!=', state, 2], ['!=', gen, handle_gen]],
                        [progn, ['call-void', "rt_w1u_uring_unlock"], [ret, ['fix-word', [shl, -22, 3]]]]
                    ],
                    [store, i64, ['i64->ptr', sa], 0, 3],
                    ['call-void', "rt_w1u_uring_unlock"],
                    [
                        while,
                        ['==', 1, 1],
                        ['call-void', "rt_w1u_uring_lock"],
                        ['if', ['==', [load, i64, ['i64->ptr', sa], 16], 0], [break]],
                        ['call-void', "rt_w1u_uring_unlock"],
                        ['spin-hint']
                    ],
                    [
                        'let*',
                        [[ring_fd, i64, [load, i64, ['i64->ptr', sa], 24]], [info, ptr, [alloca, 96]], [k, i64, 0]],
                        [
                            while,
                            ['<', k, 96],
                            [store, i64, info, k, [load, i64, ['i64->ptr', ['+', sa, 32]], k]],
                            [store, i64, ['i64->ptr', ['+', sa, 32]], k, 0],
                            ['set!', k, ['+', k, 8]]
                        ],
                        [store, i64, ['i64->ptr', sa], 0, 0],
                        [store, i64, ['i64->ptr', sa], 16, 0],
                        [store, i64, ['i64->ptr', sa], 24, 0],
                        ['call-void', "rt_w1u_uring_unlock"],
                        ['call-void', "rt_w1u_ring_unmap", ring_fd, ['ptr->i64', info]],
                        [ret, ['fix-word', 0]]
                    ]
                ]
            ]
        ]
    ].

%% Internal: drain every posted CQE into the chunk described by cx (layout at rt_w1u_ring_chunk). A CQE whose user_data
%% is not an unreaped ring position of this chunk is consumed but never credited and fails the batch with -EIO. A
%% credited write finishes a short completion with pwrite64; a read finishes a short read before EOF with pread64 and
%% stores its final length. Ring counters are u32, so the head wraps modulo 2^32.
xa_air_rt_w1u_ring_reap_routine() ->
    [
        routine,
        "rt_w1u_ring_reap",
        [[rp, i64], [cxp, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let*',
            [
                [r, ptr, ['i64->ptr', rp]],
                [cx, ptr, ['i64->ptr', cxp]],
                [cq_ptr, i64, [load, i64, r, 40]],
                [pcq1, i64, [load, i64, r, 48]],
                [head_p, ptr, ['i64->ptr', ['+', cq_ptr, [shr, [load, i64, r, 32], 32]]]],
                [cqes, i64, ['+', cq_ptr, ['and', [load, i64, r, 56], 4294967295]]],
                [cq_msk, i64, [zext, i64, [load, i32, ['i64->ptr', ['+', cq_ptr, [shr, pcq1, 32]]], 0]]],
                [
                    cq_tl,
                    i64,
                    [zext, i64, ['load-acq', i32, ['i64->ptr', ['+', cq_ptr, ['and', pcq1, 4294967295]]], 0]]
                ],
                [cq_hd, i64, [zext, i64, [load, i32, head_p, 0]]],
                [fd, i64, [load, i64, cx, 0]],
                [is_write, i64, [load, i64, cx, 8]],
                [pos0, i64, [load, i64, cx, 40]],
                [cnt, i64, [load, i64, cx, 48]]
            ],
            [
                while,
                ['!=', cq_hd, cq_tl],
                [
                    'let*',
                    [
                        [cqe, ptr, ['i64->ptr', ['+', cqes, [shl, ['and', cq_hd, cq_msk], 4]]]],
                        [ud, i64, [load, i64, cqe, 0]],
                        [res, i64, [sext, i64, [load, i32, cqe, 8]]],
                        [rel, i64, ['and', ['-', ud, pos0], 4294967295]]
                    ],
                    [
                        'if',
                        ['or', ['u>', ud, 4294967295], ['u>=', rel, cnt]],
                        ['if', ['==', [load, i64, cx, 72], 0], [store, i64, cx, 72, -5]],
                        [
                            'let*',
                            [
                                [bit_p, ptr, ['i64->ptr', ['+', ['+', cxp, 80], [shl, [shr, rel, 6], 3]]]],
                                [bit, i64, [shl, 1, ['and', rel, 63]]]
                            ],
                            [
                                'if',
                                ['!=', ['and', [load, i64, bit_p, 0], bit], 0],
                                ['if', ['==', [load, i64, cx, 72], 0], [store, i64, cx, 72, -5]],
                                [
                                    'let*',
                                    [
                                        [slot, i64, [shl, rel, 3]],
                                        [want, i64, [load, i64, ['i64->ptr', ['+', [load, i64, cx, 32], slot]], 0]],
                                        [buf, i64, [load, i64, ['i64->ptr', ['+', [load, i64, cx, 16], slot]], 0]],
                                        [foff, i64, [load, i64, ['i64->ptr', ['+', [load, i64, cx, 24], slot]], 0]],
                                        [done, i64, res]
                                    ],
                                    [store, i64, bit_p, 0, ['or', [load, i64, bit_p, 0], bit]],
                                    [store, i64, cx, 56, ['+', [load, i64, cx, 56], 1]],
                                    [
                                        'if',
                                        ['<', res, 0],
                                        ['if', ['==', [load, i64, cx, 72], 0], [store, i64, cx, 72, res]],
                                        [
                                            'if',
                                            ['!=', is_write, 0],
                                            [
                                                progn,
                                                [
                                                    while,
                                                    ['<', done, want],
                                                    [
                                                        'let',
                                                        [[wrc, i64, [sys, pwrite64, fd, ['+', buf, done], ['-', want, done], ['+', foff, done]]]],
                                                        ['if', ['==', wrc, -4], [continue]],
                                                        [
                                                            'if',
                                                            ['<=', wrc, 0],
                                                            [
                                                                progn,
                                                                ['if', ['==', [load, i64, cx, 72], 0], [store, i64, cx, 72, ['if', ['<', wrc, 0], wrc, -5]]],
                                                                [break]
                                                            ]
                                                        ],
                                                        ['set!', done, ['+', done, wrc]]
                                                    ]
                                                ],
                                                [store, i64, cx, 64, ['+', [load, i64, cx, 64], done]]
                                            ],
                                            [
                                                progn,
                                                [
                                                    'if',
                                                    ['>', res, 0],
                                                    [
                                                        while,
                                                        ['<', done, want],
                                                        [
                                                            'let',
                                                            [[rrc, i64, [sys, pread64, fd, ['+', buf, done], ['-', want, done], ['+', foff, done]]]],
                                                            ['if', ['==', rrc, -4], [continue]],
                                                            [
                                                                'if',
                                                                ['<', rrc, 0],
                                                                [progn, ['if', ['==', [load, i64, cx, 72], 0], [store, i64, cx, 72, rrc]], [break]]
                                                            ],
                                                            ['if', ['==', rrc, 0], [break]],
                                                            ['set!', done, ['+', done, rrc]]
                                                        ]
                                                    ]
                                                ],
                                                [store, i64, ['i64->ptr', ['+', [load, i64, cx, 32], slot]], 0, done]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                ['set!', cq_hd, ['and', ['+', cq_hd, 1], 4294967295]]
            ],
            ['store-rel', i32, head_p, 0, [trunc, i32, cq_hd]]
        ]
    ].

%% Internal: publish one chunk at the kernel's SQ head and settle it, so it never leaves a published SQE or I/O in
%% flight. user_data is the SQE's ring position, so only this chunk's CQEs are credited. Consumption is read from the
%% kernel SQ head, not trusted from the io_uring_enter count: a short submission is resubmitted, EINTR/EAGAIN/ENOMEM/
%% EBUSY or no progress is retried up to 16 times, and any other submit error (or an exhausted budget) stops submission
%% and withdraws the unconsumed SQEs (tail = head). A failed wait backs off 1 ms and waits again, since the buffers stay
%% the kernel's until every consumed SQE is reaped. Returns bytes written (writes), 0 (reads) or the first error.
%% cx: [0]fd [8]is_write [16]bufs [24]offs [32]lens (this chunk's slices) [40]first ring position [48]count [56]reaped
%% [64]bytes written [72]first error [80..208) reaped bitmap (count <= 1024).
xa_air_rt_w1u_ring_chunk_routine() ->
    [
        routine,
        "rt_w1u_ring_chunk",
        [[ring_fd, i64], [rp, i64], [cxp, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [
                [r, ptr, ['i64->ptr', rp]],
                [cx, ptr, ['i64->ptr', cxp]],
                [sqes_ptr, i64, [load, i64, r, 0]],
                [sq_ptr, i64, [load, i64, r, 16]],
                [tail_p, ptr, ['i64->ptr', ['+', sq_ptr, ['and', [load, i64, r, 24], 4294967295]]]],
                [head_p, ptr, ['i64->ptr', ['+', sq_ptr, [shr, [load, i64, r, 56], 32]]]],
                [
                    sq_mask,
                    i64,
                    [zext, i64, [load, i32, ['i64->ptr', ['+', sq_ptr, [shr, [load, i64, r, 24], 32]]], 0]]
                ],
                [sq_arr, i64, ['+', sq_ptr, ['and', [load, i64, r, 32], 4294967295]]],
                [fd, i64, [load, i64, cx, 0]],
                [op_code, i64, ['if', ['!=', [load, i64, cx, 8], 0], 23, 22]],
                [bufs, i64, [load, i64, cx, 16]],
                [offs, i64, [load, i64, cx, 24]],
                [lens, i64, [load, i64, cx, 32]],
                [cnt, i64, [load, i64, cx, 48]],
                [pos0, i64, [zext, i64, ['load-acq', i32, head_p, 0]]],
                [ci, i64, 0],
                [tries, i64, 0],
                [stop, i64, 0],
                [ts, ptr, [alloca, 16]]
            ],
            [store, i64, cx, 40, pos0],
            [store, i64, cx, 56, 0],
            [store, i64, cx, 64, 0],
            [store, i64, cx, 72, 0],
            [memset, ['i64->ptr', ['+', cxp, 80]], [trunc, i8, 0], 128],
            [store, i64, ts, 0, 0],
            [store, i64, ts, 8, 1000000],
            [
                while,
                ['<', ci, cnt],
                [
                    'let*',
                    [
                        [pos, i64, ['and', ['+', pos0, ci], 4294967295]],
                        [idx, i64, ['and', pos, sq_mask]],
                        [sqe, ptr, ['i64->ptr', ['+', sqes_ptr, [shl, idx, 6]]]]
                    ],
                    [memset, sqe, [trunc, i8, 0], 64],
                    [store, i8, sqe, 0, [trunc, i8, op_code]],
                    [store, i32, sqe, 4, [trunc, i32, fd]],
                    [store, i64, sqe, 8, [load, i64, ['i64->ptr', ['+', offs, [shl, ci, 3]]], 0]],
                    [store, i64, sqe, 16, [load, i64, ['i64->ptr', ['+', bufs, [shl, ci, 3]]], 0]],
                    [store, i32, sqe, 24, [trunc, i32, [load, i64, ['i64->ptr', ['+', lens, [shl, ci, 3]]], 0]]],
                    [store, i64, sqe, 32, pos],
                    [store, i32, ['i64->ptr', ['+', sq_arr, [shl, idx, 2]]], 0, [trunc, i32, idx]]
                ],
                ['set!', ci, ['+', ci, 1]]
            ],
            ['store-rel', i32, tail_p, 0, [trunc, i32, ['+', pos0, cnt]]],
            [
                while,
                ['==', 1, 1],
                [
                    'let*',
                    [
                        [done0, i64, ['and', ['-', [zext, i64, ['load-acq', i32, head_p, 0]], pos0], 4294967295]],
                        [reaped0, i64, [load, i64, cx, 56]],
                        [inflight, i64, ['-', done0, reaped0]],
                        [to_sub, i64, ['if', ['==', stop, 0], ['-', cnt, done0], 0]]
                    ],
                    ['if', ['and', ['<=', inflight, 0], ['==', to_sub, 0]], [break]],
                    [
                        'let',
                        [
                            [
                                erc,
                                i64,
                                [
                                    sys,
                                    io_uring_enter,
                                    ring_fd,
                                    to_sub,
                                    ['if', ['>', to_sub, 0], ['-', cnt, reaped0], inflight],
                                    1,
                                    0,
                                    0
                                ]
                            ]
                        ],
                        ['call-void', "rt_w1u_ring_reap", rp, cxp],
                        [
                            'if',
                            ['>', to_sub, 0],
                            [
                                'if',
                                [
                                    'or',
                                    ['!=', ['and', ['-', [zext, i64, ['load-acq', i32, head_p, 0]], pos0], 4294967295], done0],
                                    ['!=', [load, i64, cx, 56], reaped0]
                                ],
                                ['set!', tries, 0],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['<', tries, 16],
                                        ['or', ['>=', erc, 0], ['==', erc, -4], ['==', erc, -11], ['==', erc, -12], ['==', erc, -16]]
                                    ],
                                    [progn, ['set!', tries, ['+', tries, 1]], ['sys-void', sched_yield]],
                                    [
                                        progn,
                                        ['set!', stop, 1],
                                        ['if', ['==', [load, i64, cx, 72], 0], [store, i64, cx, 72, ['if', ['<', erc, 0], erc, -11]]]
                                    ]
                                ]
                            ],
                            ['if', ['and', ['<', erc, 0], ['!=', erc, -4]], ['sys-void', nanosleep, ['ptr->i64', ts], 0]]
                        ]
                    ]
                ]
            ],
            [
                'let',
                [[khead, i64, [zext, i64, ['load-acq', i32, head_p, 0]]], [err, i64, [load, i64, cx, 72]]],
                ['store-rel', i32, tail_p, 0, [trunc, i32, khead]],
                [ret, ['if', ['<', err, 0], err, [load, i64, cx, 64]]]
            ]
        ]
    ].

%% Internal: run a batch on a mapped ring (rp: rt_w1u_ring_setup info block) in chunks of at most min(sq_entries, 1024)
%% SQEs, each settled by rt_w1u_ring_chunk, so a failed io_uring_enter leaves neither a stale SQE for the next batch
%% nor I/O in flight on the caller's buffers. ring_fd<0 falls back to pwrite64/pread64. Returns bytes written (writes),
%% 0 (reads) or a negative errno.
xa_air_rt_w1u_ring_exec_mapped_routine() ->
    [
        routine,
        "rt_w1u_ring_exec_mapped",
        [
            [ring_fd, i64],
            [fd, i64],
            [n, i64],
            [bufs_arr, i64],
            [offs_arr, i64],
            [lens_arr, i64],
            [do_sync, i64],
            [is_write, i64],
            [rp, i64]
        ],
        '->',
        [i64],
        [attrs, noguard],
        ['if', ['u>', fd, 2147483647], [ret, -9]],
        [
            'if',
            ['<', ring_fd, 0],
            [
                ret,
                [
                    'if',
                    ['!=', is_write, 0],
                    [call, "rt_w1u_pwrite_fallback", fd, n, bufs_arr, offs_arr, lens_arr, do_sync],
                    [call, "rt_w1u_pread_fallback", fd, n, bufs_arr, lens_arr, offs_arr]
                ]
            ]
        ],
        [
            'let*',
            [
                [sq_entries, i64, [load, i64, ['i64->ptr', rp], 8]],
                [max_chunk, i64, ['if', ['u>', sq_entries, 1024], 1024, sq_entries]],
                [cx, ptr, [alloca, 208]],
                [total, i64, 0],
                [err_rc, i64, 0],
                [base_i, i64, 0]
            ],
            ['if', ['<=', max_chunk, 0], [ret, -22]],
            [store, i64, cx, 0, fd],
            [store, i64, cx, 8, is_write],
            [
                while,
                ['and', ['<', base_i, n], ['==', err_rc, 0]],
                [
                    'let*',
                    [[chunk, i64, ['-', n, base_i]], [cnt, i64, ['if', ['u>', chunk, max_chunk], max_chunk, chunk]]],
                    [store, i64, cx, 16, ['+', bufs_arr, [shl, base_i, 3]]],
                    [store, i64, cx, 24, ['+', offs_arr, [shl, base_i, 3]]],
                    [store, i64, cx, 32, ['+', lens_arr, [shl, base_i, 3]]],
                    [store, i64, cx, 48, cnt],
                    [
                        'let',
                        [[rc, i64, [call, "rt_w1u_ring_chunk", ring_fd, rp, ['ptr->i64', cx]]]],
                        ['if', ['<', rc, 0], ['set!', err_rc, rc], ['set!', total, ['+', total, rc]]]
                    ],
                    ['set!', base_i, ['+', base_i, cnt]]
                ]
            ],
            ['if', ['<', err_rc, 0], [ret, err_rc]],
            [
                'if',
                ['and', ['!=', is_write, 0], ['!=', do_sync, 0]],
                [
                    'let',
                    [[frc, i64, -4]],
                    [while, ['==', frc, -4], ['set!', frc, [sys, fdatasync, fd]]],
                    ['if', ['<', frc, 0], [ret, frc]]
                ]
            ],
            [ret, ['if', ['!=', is_write, 0], total, 0]]
        ]
    ].

%% Internal: validate handle & gen, acquire busy=1 (rejecting -EBUSY if busy), execute mapped ring, release busy=0.
%% noguard: zero GC allocations and zero traps can ever occur while busy==1!
xa_air_rt_w1u_ring_acquire_exec_routine() ->
    [
        routine,
        "rt_w1u_ring_acquire_exec",
        [
            [rh, i64],
            [fd, i64],
            [n, i64],
            [bufs_arr, i64],
            [offs_arr, i64],
            [lens_arr, i64],
            [do_sync, i64],
            [is_write, i64]
        ],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [[slot_idx, i64, ['and', rh, 255]], [handle_gen, i64, [shr, rh, 8]]],
            ['if', ['or', ['<=', rh, 0], ['u>=', slot_idx, 64]], [ret, -22]],
            ['call-void', "rt_w1u_uring_lock"],
            [
                'let*',
                [
                    [sa, i64, [call, "rt_w1u_uring_slot_addr", slot_idx]],
                    [state, i64, [load, i64, ['i64->ptr', sa], 0]],
                    [gen, i64, [load, i64, ['i64->ptr', sa], 8]]
                ],
                [
                    'if',
                    ['or', ['!=', state, 2], ['!=', gen, handle_gen]],
                    [progn, ['call-void', "rt_w1u_uring_unlock"], [ret, -22]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', sa], 16], 0],
                    [progn, ['call-void', "rt_w1u_uring_unlock"], [ret, -16]]
                ],
                ['if', ['==', n, 0], [progn, ['call-void', "rt_w1u_uring_unlock"], [ret, 0]]],
                [store, i64, ['i64->ptr', sa], 16, 1],
                [
                    'let',
                    [[ring_fd, i64, [load, i64, ['i64->ptr', sa], 24]]],
                    ['call-void', "rt_w1u_uring_unlock"],
                    [
                        'let',
                        [
                            [
                                rc,
                                i64,
                                [
                                    call,
                                    "rt_w1u_ring_exec_mapped",
                                    ring_fd,
                                    fd,
                                    n,
                                    bufs_arr,
                                    offs_arr,
                                    lens_arr,
                                    do_sync,
                                    is_write,
                                    ['+', sa, 32]
                                ]
                            ]
                        ],
                        ['call-void', "rt_w1u_uring_lock"],
                        [store, i64, ['i64->ptr', sa], 16, 0],
                        ['call-void', "rt_w1u_uring_unlock"],
                        [ret, rc]
                    ]
                ]
            ]
        ]
    ].

%% uring-ring-pwrite-sync: submit batch writes directly on a persistent mapped io_uring ring handle.
xa_air_rt_w1u_uring_ring_pwrite_sync_routine() ->
    [
        routine,
        "rt_b_uring_ring_pwrite_sync",
        [[rh_v, val], [fd_v, val], [bufs_v, val], [offs_v, val], [sync_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 4],
        [
            'if',
            [
                'or',
                ['!=', ['and', ['val->i64', rh_v], 7], 0],
                ['!=', ['and', ['val->i64', fd_v], 7], 0],
                ['!=', ['and', ['val->i64', sync_v], 7], 0]
            ],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let',
            [[rh, i64, [sar, ['val->i64', rh_v], 3]]],
            ['if', ['<=', rh, 0], [ret, ['fix-word', [shl, -22, 3]]]],
            [ret, [call, "rt_w1u_pwrite_impl", rh, fd_v, bufs_v, offs_v, sync_v]]
        ]
    ].

%% uring-ring-pread-u8: submit batch reads directly on a persistent mapped io_uring ring handle.
xa_air_rt_w1u_uring_ring_pread_u8_routine() ->
    [
        routine,
        "rt_b_uring_ring_pread_u8",
        [[rh_v, val], [fd_v, val], [lens_v, val], [offs_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            ['or', ['!=', ['and', ['val->i64', rh_v], 7], 0], ['!=', ['and', ['val->i64', fd_v], 7], 0]],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let',
            [[rh, i64, [sar, ['val->i64', rh_v], 3]]],
            ['if', ['<=', rh, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
            [ret, [call, "rt_w1u_pread_impl", rh, fd_v, lens_v, offs_v]]
        ]
    ].

%% Assembles all uring/mmap routines for the runtime linker.
xa_air_rt_w1u_routines() ->
    [
        xa_air_rt_w1u_lock_routine(),
        xa_air_rt_w1u_unlock_routine(),
        xa_air_rt_w1u_slot_addr_routine(),
        xa_air_rt_w1u_fd_mmap_ro_routine(),
        xa_air_rt_w1u_handle_decode_routine(),
        xa_air_rt_w1u_fd_munmap_routine(),
        xa_air_rt_w1u_fd_mmap_len_routine(),
        xa_air_rt_w1u_check_range_routine(),
        xa_air_rt_w1u_acquire_reader_routine(),
        xa_air_rt_w1u_release_reader_routine(),
        xa_air_rt_w1u_fd_mmap_read_u8_routine(),
        xa_air_rt_w1u_fd_mmap_read_i64_routine(),
        xa_air_rt_w1u_fd_mmap_read_i64_vec_routine(),
        xa_air_rt_w1u_fd_mmap_read_f64_vec_routine(),
        xa_air_rt_w1u_mmap_read_vec4_routine(),
        xa_air_rt_w1u_fd_mmap_read_i32_vec_routine(),
        xa_air_rt_w1u_fd_mmap_read_f32_vec_routine(),
        xa_air_rt_w1u_uring_probe_routine(),
        xa_air_rt_w1u_pwrite_fallback_routine(),
        xa_air_rt_w1u_pread_fallback_routine(),
        xa_air_rt_w1u_ring_setup_routine(),
        xa_air_rt_w1u_ring_unmap_routine(),
        xa_air_rt_w1u_uring_submit_routine(),
        xa_air_rt_w1u_check_vec_routine(),
        xa_air_rt_w1u_pwrite_impl_routine(),
        xa_air_rt_w1u_uring_batch_pwrite_routine(),
        xa_air_rt_w1u_pread_impl_routine(),
        xa_air_rt_w1u_uring_batch_pread_u8_routine(),
        xa_air_rt_w1u_uring_lock_routine(),
        xa_air_rt_w1u_uring_unlock_routine(),
        xa_air_rt_w1u_uring_slot_addr_routine(),
        xa_air_rt_w1u_uring_open_routine(),
        xa_air_rt_w1u_uring_close_routine(),
        xa_air_rt_w1u_ring_reap_routine(),
        xa_air_rt_w1u_ring_chunk_routine(),
        xa_air_rt_w1u_ring_exec_mapped_routine(),
        xa_air_rt_w1u_ring_acquire_exec_routine(),
        xa_air_rt_w1u_uring_ring_pwrite_sync_routine(),
        xa_air_rt_w1u_uring_ring_pread_u8_routine()
    ].

