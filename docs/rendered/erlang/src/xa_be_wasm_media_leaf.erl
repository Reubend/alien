% [Alien pure view (erlang) | 153 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xa_be_wasm_media_leaf_rec/2, xa_be_wasm_diet_neg_selftest_cli/0, xa_be_wasm_gd_adt_slow_ok_p/13, xa_be_wasm_gd_pred_counts/4, xa_be_wasm_dm_load_jump/2, xa_be_wasm_dm_rt_jump/2, xa_be_wasm_gd_match2_blks/10, xa_be_wasm_diet_diamonds_fns/2, xa_be_wasm_gd_prune_merge/10, xa_be_wasm_lh_innermost_p/3, xa_be_wasm_lh_match_vpair/14, xa_be_wasm_lh_collect_all_blks/12, xa_be_wasm_lh_commit_v/9, xa_be_wasm_lh_plan_loop/24, xa_be_wasm_lh_merge_map/3, xa_be_wasm_ghoist_emit_guard/4, xa_be_wasm_scfg_emit_guarded_loop/13, xa_be_wasm_airl_fixture_cli/0, xa_be_wasm_slot_of/2, xa_be_wasm_slot_pre/3, xa_be_wasm_set_pre/5, xa_be_wasm_set_from_local/4, xa_be_wasm_edge_copy_opt/5, xa_be_wasm_post_color_peep/1, xa_be_wasm_peep_sleb/3, xa_be_wasm_peep_i64and_ne0/2, xa_be_wasm_peep_ext_z/2, xa_be_wasm_peep_if_br/3, xa_be_wasm_peep_brif0_br/4, xa_be_wasm_peep_dead_blocks/1, xa_be_wasm_mul_ovf_fast/4, xa_be_wasm_ovf_fast/5, xa_be_wasm_vlh_i64_ty_p/1, xa_be_wasm_vlh_plan/6, xa_be_wasm_vlh_emit_guard/4, xa_be_wasm_vmem_addr_unck/6, xa_be_wasm_vlh_merge_skip/3, xa_be_wasm_emit_vmem/7, xa_be_wasm_emit_slot_op/6, xa_be_wasm_f32_exact_bits/1]).

%% Emit a 0xFD-prefixed SIMD128 memory instruction with `(align, offset)` memarg.
% local
xa_r4w_vmem(Sub, Align, Off, Acc) ->
    xa_obj_wasm_uleb(Off, xa_obj_wasm_uleb(Align, xa_obj_wasm_simd(Sub, Acc))).

%% Emit `v128.load align=0 offset=off`.
% local
xa_r4w_vld(Off, Acc) ->
    xa_r4w_vmem(0, 0, Off, Acc).

%% Emit `v128.store align=0 offset=off`.
% local
xa_r4w_vst(Off, Acc) ->
    xa_r4w_vmem(11, 0, Off, Acc).

%% Emit `i8x16.shuffle` with 16 lane-index immediate bytes.
% local
xa_r4w_shuf(Lanes, Acc) ->
    xa_obj_wasm_simd_bytes(13, Lanes, Acc).

%% Emit `v128.const` with 16 raw immediate bytes.
% local
xa_r4w_vconst(Bs, Acc) ->
    xa_obj_wasm_simd_bytes(12, Bs, Acc).

%% Emit `v128.const` all-zero vector.
% local
xa_r4w_vzero(Acc) ->
    xa_r4w_vconst([0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0], Acc).

%% Emit `local.set dst (i32.wrap_i64 (local.get src))`.
% local
xa_r4w_wrap(Src, Dst, Acc) ->
    xa_be_wasm_asm(Acc, lget(Src), op(167), lset(Dst)).

%% Emit `local.set loc (i32.add (local.get loc) (i32.const imm))`.
% local
xa_r4w_add32(Loc, Imm, Acc) ->
    xa_be_wasm_asm(Acc, lget(Loc), i32(Imm), op(106), lset(Loc)).

%% Emit `if ((local.tee loc (i32.sub (local.get loc) step)) > 0) br_if 0`.
% local
xa_r4w_loop_dec(Loc, Step, Acc) ->
    xa_be_wasm_asm(Acc, lget(Loc), i32(Step), op(107), ltee(Loc), i32(0), op(74), xa_obj_wasm_br_if(0)).

%% Emit a list of `n` repeated valtype bytes onto `acc`.
% local
xa_r4w_rep(N, Vt, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_r4w_rep(al_wrap((N - 1)), Vt, al_cons(Vt, Acc))
    end.

%% Emit one 16B/iter SIMD128 byte-op loop for `rt_r4_byte_op_hw` (locals: 6=dp, 7=ap, 8=bp, 9=rem, 11=va, 12=vb, 13=vone).
% local
xa_r4w_byte_op_loop(Kind, Acc) ->
    A0 = xa_be_wasm_asm(Acc, xa_obj_wasm_loop(64), lget(6), lget(7), xa_r4w_vld(0), lget(8), xa_r4w_vld(0)),
    A1 = case (Kind =:= 0) of
        true -> xa_obj_wasm_simd(110, A0);
        false -> case (Kind =:= 1) of
            true -> xa_obj_wasm_simd(113, A0);
            false -> case (Kind =:= 2) of
                true -> xa_be_wasm_asm(
                    A0,
                    lset(12),
                    lset(11),
                    lget(11),
                    lget(12),
                    xa_obj_wasm_simd(123),
                    lget(11),
                    lget(12),
                    xa_obj_wasm_simd(81),
                    lget(13),
                    xa_obj_wasm_simd(78),
                    xa_obj_wasm_simd(113)
                );
                false -> case (Kind =:= 3) of
                    true -> xa_be_wasm_asm(
                        A0,
                        lset(12),
                        lset(11),
                        lget(11),
                        lget(12),
                        xa_obj_wasm_simd(121),
                        lget(11),
                        lget(12),
                        xa_obj_wasm_simd(119),
                        xa_obj_wasm_simd(113)
                    );
                    false -> case (Kind =:= 4) of
                        true -> xa_obj_wasm_simd(119, A0);
                        false -> xa_obj_wasm_simd(121, A0)
                    end
                end
            end
        end
    end,
    xa_be_wasm_asm(
        A1,
        xa_r4w_vst(0),
        xa_r4w_add32(6, 16),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(8, 16),
        xa_r4w_loop_dec(9, 16),
        end_()
    ).

%% Emit `rt_r4_byte_op_hw(op, dst, a, b, cnt16, mode) -> 0` using 16B/iter SIMD128 ops 0..5.
% local
xa_r4w_byte_op_rec() ->
    Body = xa_be_wasm_asm(
        nil,
        xa_r4w_wrap(1, 6),
        xa_r4w_wrap(2, 7),
        xa_r4w_wrap(3, 8),
        xa_r4w_wrap(4, 9),
        xa_r4w_wrap(0, 10),
        lget(10),
        op(69),
        nil,
        xa_r4w_byte_op_loop(0),
        else_(),
        lget(10),
        i32(1),
        op(70),
        nil,
        xa_r4w_byte_op_loop(1),
        else_(),
        lget(10),
        i32(2),
        op(70),
        nil,
        i32(1),
        xa_obj_wasm_simd(15),
        lset(13),
        xa_r4w_byte_op_loop(2),
        else_(),
        lget(10),
        i32(3),
        op(70),
        nil,
        xa_r4w_byte_op_loop(3),
        else_(),
        lget(10),
        i32(4),
        op(70),
        nil,
        xa_r4w_byte_op_loop(4),
        else_(),
        xa_r4w_byte_op_loop(5),
        end_(),
        end_(),
        end_(),
        end_(),
        end_(),
        i64(0)
    ),
    ["rt_r4_byte_op_hw", xa_r4w_rep(6, 126, nil), [126], [127, 127, 127, 127, 127, 123, 123, 123], Body].

%% Pack one 3-bit swizzle lane `k` (0..3) from local 7 (`perm`) into locals 9 (`idx4`) and 10 (`or4`).
% local
xa_r4w_swizzle_lane(K, Acc) ->
    Sh = al_wrap((K * 3)),
    Bsh = al_wrap((K * 8)),
    xa_be_wasm_asm(
        Acc,
        lget(7),
        i32(Sh),
        op(118),
        i32(7),
        op(113),
        ltee(11),
        i32(4),
        op(72),
        nil,
        lget(11),
        else_(),
        i32(255),
        end_(),
        i32(Bsh),
        op(116),
        lget(9),
        op(114),
        lset(9),
        lget(11),
        i32(5),
        op(70),
        nil,
        lget(10),
        i32(255),
        i32(Bsh),
        op(116),
        op(114),
        lset(10),
        end_()
    ).

%% Emit `rt_r4_swizzle4_hw(dst, src, perm, cnt_px4, mode) -> 0` using `i8x16.swizzle` + `v128.or` at 4 px/iter.
% local
xa_r4w_swizzle4_rec() ->
    Body = xa_be_wasm_asm(
        nil,
        xa_r4w_wrap(0, 5),
        xa_r4w_wrap(1, 6),
        xa_r4w_wrap(2, 7),
        xa_r4w_wrap(3, 8),
        xa_r4w_swizzle_lane(0),
        xa_r4w_swizzle_lane(1),
        xa_r4w_swizzle_lane(2),
        xa_r4w_swizzle_lane(3),
        lget(9),
        xa_obj_wasm_simd(17),
        xa_r4w_vconst([0, 0, 0, 0, 4, 4, 4, 4, 8, 8, 8, 8, 12, 12, 12, 12]),
        xa_obj_wasm_simd(112),
        lset(12),
        lget(10),
        xa_obj_wasm_simd(17),
        lset(13),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(6),
        xa_r4w_vld(0),
        lget(12),
        xa_obj_wasm_simd(14),
        lget(13),
        xa_obj_wasm_simd(80),
        xa_r4w_vst(0),
        xa_r4w_add32(5, 16),
        xa_r4w_add32(6, 16),
        xa_r4w_loop_dec(8, 4),
        end_(),
        i64(0)
    ),
    [
        "rt_r4_swizzle4_hw",
        xa_r4w_rep(5, 126, nil),
        [126],
        [127, 127, 127, 127, 127, 127, 127, 123, 123],
        Body
    ].

%% Emit the 2-channel 16-pixel deinterleave loop onto `acc` (6=d0, 7=d1, 10=sp, 11=rem, 14=v0, 15=v1).
% local
xa_r4w_deint2_loop(Acc) ->
    xa_be_wasm_asm(
        Acc,
        xa_obj_wasm_loop(64),
        lget(10),
        xa_r4w_vld(0),
        lset(14),
        lget(10),
        xa_r4w_vld(16),
        lset(15),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30]),
        xa_r4w_vst(0),
        lget(7),
        lget(14),
        lget(15),
        xa_r4w_shuf([1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31]),
        xa_r4w_vst(0),
        xa_r4w_add32(6, 16),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(10, 32),
        xa_r4w_loop_dec(11, 16),
        end_()
    ).

%% Emit the 3-channel 16-pixel deinterleave loop onto `acc` (6..8=d0..d2, 10=sp, 11=rem, 14..16=v0..v2).
% local
xa_r4w_deint3_loop(Acc) ->
    xa_be_wasm_asm(
        Acc,
        xa_obj_wasm_loop(64),
        lget(10),
        xa_r4w_vld(0),
        lset(14),
        lget(10),
        xa_r4w_vld(16),
        lset(15),
        lget(10),
        xa_r4w_vld(32),
        lset(16),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([0, 3, 6, 9, 12, 15, 18, 21, 24, 27, 30, 0, 0, 0, 0, 0]),
        lget(16),
        xa_r4w_shuf([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 17, 20, 23, 26, 29]),
        xa_r4w_vst(0),
        lget(7),
        lget(14),
        lget(15),
        xa_r4w_shuf([1, 4, 7, 10, 13, 16, 19, 22, 25, 28, 31, 0, 0, 0, 0, 0]),
        lget(16),
        xa_r4w_shuf([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 18, 21, 24, 27, 30]),
        xa_r4w_vst(0),
        lget(8),
        lget(14),
        lget(15),
        xa_r4w_shuf([2, 5, 8, 11, 14, 17, 20, 23, 26, 29, 0, 0, 0, 0, 0, 0]),
        lget(16),
        xa_r4w_shuf([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 16, 19, 22, 25, 28, 31]),
        xa_r4w_vst(0),
        xa_r4w_add32(6, 16),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(8, 16),
        xa_r4w_add32(10, 48),
        xa_r4w_loop_dec(11, 16),
        end_()
    ).

%% Emit the 4-channel 16-pixel deinterleave loop onto `acc` (6..9=d0..d3, 10=sp, 11=rem, 14..21=v0..v3,t0..t3).
% local
xa_r4w_deint4_loop(Acc) ->
    Lo8 = [0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23],
    Hi8 = [8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31],
    G01 = [0, 4, 8, 12, 16, 20, 24, 28, 1, 5, 9, 13, 17, 21, 25, 29],
    G23 = [2, 6, 10, 14, 18, 22, 26, 30, 3, 7, 11, 15, 19, 23, 27, 31],
    xa_be_wasm_asm(
        Acc,
        xa_obj_wasm_loop(64),
        lget(10),
        xa_r4w_vld(0),
        lset(14),
        lget(10),
        xa_r4w_vld(16),
        lset(15),
        lget(10),
        xa_r4w_vld(32),
        lset(16),
        lget(10),
        xa_r4w_vld(48),
        lset(17),
        lget(14),
        lget(15),
        xa_r4w_shuf(G01),
        lset(18),
        lget(16),
        lget(17),
        xa_r4w_shuf(G01),
        lset(19),
        lget(14),
        lget(15),
        xa_r4w_shuf(G23),
        lset(20),
        lget(16),
        lget(17),
        xa_r4w_shuf(G23),
        lset(21),
        lget(6),
        lget(18),
        lget(19),
        xa_r4w_shuf(Lo8),
        xa_r4w_vst(0),
        lget(7),
        lget(18),
        lget(19),
        xa_r4w_shuf(Hi8),
        xa_r4w_vst(0),
        lget(8),
        lget(20),
        lget(21),
        xa_r4w_shuf(Lo8),
        xa_r4w_vst(0),
        lget(9),
        lget(20),
        lget(21),
        xa_r4w_shuf(Hi8),
        xa_r4w_vst(0),
        xa_r4w_add32(6, 16),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(8, 16),
        xa_r4w_add32(9, 16),
        xa_r4w_add32(10, 64),
        xa_r4w_loop_dec(11, 16),
        end_()
    ).

%% Emit `rt_r4_deinterleave_hw(dst, dstr, src, ch, cnt16, mode) -> 0` using `i8x16.shuffle` at 16 px/iter.
% local
xa_r4w_deinterleave_rec() ->
    Body = xa_be_wasm_asm(
        nil,
        xa_r4w_wrap(0, 6),
        xa_r4w_wrap(1, 13),
        xa_r4w_wrap(2, 10),
        xa_r4w_wrap(3, 12),
        xa_r4w_wrap(4, 11),
        lget(6),
        lget(13),
        op(106),
        ltee(7),
        lget(13),
        op(106),
        ltee(8),
        lget(13),
        op(106),
        lset(9),
        lget(12),
        i32(2),
        op(70),
        nil,
        xa_r4w_deint2_loop(),
        else_(),
        lget(12),
        i32(3),
        op(70),
        nil,
        xa_r4w_deint3_loop(),
        else_(),
        xa_r4w_deint4_loop(),
        end_(),
        end_(),
        i64(0)
    ),
    [
        "rt_r4_deinterleave_hw",
        xa_r4w_rep(6, 126, nil),
        [126],
        xa_r4w_rep(8, 127, xa_r4w_rep(8, 123, nil)),
        Body
    ].

%% Emit the 2-channel 16-pixel interleave loop onto `acc` (6=dp, 7=s0, 8=s1, 11=rem, 14=c0, 15=c1).
% local
xa_r4w_int2_loop(Acc) ->
    xa_be_wasm_asm(
        Acc,
        xa_obj_wasm_loop(64),
        lget(7),
        xa_r4w_vld(0),
        lset(14),
        lget(8),
        xa_r4w_vld(0),
        lset(15),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23]),
        xa_r4w_vst(0),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([8, 24, 9, 25, 10, 26, 11, 27, 12, 28, 13, 29, 14, 30, 15, 31]),
        xa_r4w_vst(16),
        xa_r4w_add32(6, 32),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(8, 16),
        xa_r4w_loop_dec(11, 16),
        end_()
    ).

%% Emit the 3-channel 16-pixel interleave loop onto `acc` (6=dp, 7..9=s0..s2, 11=rem, 14..16=c0..c2).
% local
xa_r4w_int3_loop(Acc) ->
    xa_be_wasm_asm(
        Acc,
        xa_obj_wasm_loop(64),
        lget(7),
        xa_r4w_vld(0),
        lset(14),
        lget(8),
        xa_r4w_vld(0),
        lset(15),
        lget(9),
        xa_r4w_vld(0),
        lset(16),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([0, 16, 0, 1, 17, 0, 2, 18, 0, 3, 19, 0, 4, 20, 0, 5]),
        lget(16),
        xa_r4w_shuf([0, 1, 16, 3, 4, 17, 6, 7, 18, 9, 10, 19, 12, 13, 20, 15]),
        xa_r4w_vst(0),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([21, 0, 6, 22, 0, 7, 23, 0, 8, 24, 0, 9, 25, 0, 10, 26]),
        lget(16),
        xa_r4w_shuf([0, 21, 2, 3, 22, 5, 6, 23, 8, 9, 24, 11, 12, 25, 14, 15]),
        xa_r4w_vst(16),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([0, 11, 27, 0, 12, 28, 0, 13, 29, 0, 14, 30, 0, 15, 31, 0]),
        lget(16),
        xa_r4w_shuf([26, 1, 2, 27, 4, 5, 28, 7, 8, 29, 10, 11, 30, 13, 14, 31]),
        xa_r4w_vst(32),
        xa_r4w_add32(6, 48),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(8, 16),
        xa_r4w_add32(9, 16),
        xa_r4w_loop_dec(11, 16),
        end_()
    ).

%% Emit the 4-channel 16-pixel interleave loop onto `acc` (6=dp, 7..10=s0..s3, 11=rem, 14..21=c0..c3,t0..t3).
% local
xa_r4w_int4_loop(Acc) ->
    Z0 = [0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23],
    Z1 = [8, 24, 9, 25, 10, 26, 11, 27, 12, 28, 13, 29, 14, 30, 15, 31],
    W0 = [0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23],
    W1 = [8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31],
    xa_be_wasm_asm(
        Acc,
        xa_obj_wasm_loop(64),
        lget(7),
        xa_r4w_vld(0),
        lset(14),
        lget(8),
        xa_r4w_vld(0),
        lset(15),
        lget(9),
        xa_r4w_vld(0),
        lset(16),
        lget(10),
        xa_r4w_vld(0),
        lset(17),
        lget(14),
        lget(15),
        xa_r4w_shuf(Z0),
        lset(18),
        lget(14),
        lget(15),
        xa_r4w_shuf(Z1),
        lset(19),
        lget(16),
        lget(17),
        xa_r4w_shuf(Z0),
        lset(20),
        lget(16),
        lget(17),
        xa_r4w_shuf(Z1),
        lset(21),
        lget(6),
        lget(18),
        lget(20),
        xa_r4w_shuf(W0),
        xa_r4w_vst(0),
        lget(6),
        lget(18),
        lget(20),
        xa_r4w_shuf(W1),
        xa_r4w_vst(16),
        lget(6),
        lget(19),
        lget(21),
        xa_r4w_shuf(W0),
        xa_r4w_vst(32),
        lget(6),
        lget(19),
        lget(21),
        xa_r4w_shuf(W1),
        xa_r4w_vst(48),
        xa_r4w_add32(6, 64),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(8, 16),
        xa_r4w_add32(9, 16),
        xa_r4w_add32(10, 16),
        xa_r4w_loop_dec(11, 16),
        end_()
    ).

%% Emit `rt_r4_interleave_hw(dst, src, sstr, ch, cnt16, mode) -> 0` using `i8x16.shuffle` at 16 px/iter.
% local
xa_r4w_interleave_rec() ->
    Body = xa_be_wasm_asm(
        nil,
        xa_r4w_wrap(0, 6),
        xa_r4w_wrap(1, 7),
        xa_r4w_wrap(2, 13),
        xa_r4w_wrap(3, 12),
        xa_r4w_wrap(4, 11),
        lget(7),
        lget(13),
        op(106),
        ltee(8),
        lget(13),
        op(106),
        ltee(9),
        lget(13),
        op(106),
        lset(10),
        lget(12),
        i32(2),
        op(70),
        nil,
        xa_r4w_int2_loop(),
        else_(),
        lget(12),
        i32(3),
        op(70),
        nil,
        xa_r4w_int3_loop(),
        else_(),
        xa_r4w_int4_loop(),
        end_(),
        end_(),
        i64(0)
    ),
    [
        "rt_r4_interleave_hw",
        xa_r4w_rep(6, 126, nil),
        [126],
        xa_r4w_rep(8, 127, xa_r4w_rep(8, 123, nil)),
        Body
    ].

%% Emit the 7-stride 16B lane loader for `rt_r4_macc_u8_hw` (12=cur_p, 13=stk, 23=v, 27=t0, 28=t1).
% local
xa_r4w_macc_load(Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(13),
        i32(1),
        op(70),
        nil,
        lget(12),
        xa_r4w_vld(0),
        lset(23),
        xa_r4w_add32(12, 16),
        else_(),
        lget(13),
        i32(-4),
        op(70),
        nil,
        lget(12),
        xa_r4w_vld(0),
        ltee(27),
        lget(27),
        xa_r4w_shuf([0, 0, 2, 2, 4, 4, 6, 6, 8, 8, 10, 10, 12, 12, 14, 14]),
        lset(23),
        xa_r4w_add32(12, 16),
        else_(),
        lget(13),
        i32(-2),
        op(70),
        nil,
        lget(12),
        xa_r4w_vmem(93, 0, 0),
        ltee(27),
        lget(27),
        xa_r4w_shuf([0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7]),
        lset(23),
        xa_r4w_add32(12, 8),
        else_(),
        lget(13),
        op(69),
        nil,
        lget(12),
        xa_r4w_vmem(7, 0, 0),
        lset(23),
        else_(),
        lget(13),
        i32(2),
        op(70),
        nil,
        lget(12),
        xa_r4w_vld(0),
        lget(12),
        xa_r4w_vld(16),
        xa_r4w_shuf([0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30]),
        lset(23),
        xa_r4w_add32(12, 32),
        else_(),
        lget(13),
        i32(3),
        op(70),
        nil,
        lget(12),
        xa_r4w_vld(0),
        lget(12),
        xa_r4w_vld(16),
        xa_r4w_shuf([0, 3, 6, 9, 12, 15, 18, 21, 24, 27, 30, 0, 0, 0, 0, 0]),
        lget(12),
        xa_r4w_vld(32),
        xa_r4w_shuf([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 17, 20, 23, 26, 29]),
        lset(23),
        xa_r4w_add32(12, 48),
        else_(),
        lget(12),
        xa_r4w_vld(0),
        lget(12),
        xa_r4w_vld(16),
        xa_r4w_shuf([0, 4, 8, 12, 16, 20, 24, 28, 0, 0, 0, 0, 0, 0, 0, 0]),
        lset(27),
        lget(12),
        xa_r4w_vld(32),
        lget(12),
        xa_r4w_vld(48),
        xa_r4w_shuf([0, 4, 8, 12, 16, 20, 24, 28, 0, 0, 0, 0, 0, 0, 0, 0]),
        lset(28),
        lget(27),
        lget(28),
        xa_r4w_shuf([0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23]),
        lset(23),
        xa_r4w_add32(12, 64),
        end_(),
        end_(),
        end_(),
        end_(),
        end_(),
        end_()
    ).

%% Emit `acc_loc = i32x4.add(acc_loc, i32x4.mul(extend(src_loc), vc))` for one quarter of 16 bytes.
% local
xa_r4w_macc_q(AccLoc, SrcLoc, ExtOp, Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(AccLoc),
        lget(SrcLoc),
        xa_obj_wasm_simd(ExtOp),
        lget(24),
        xa_obj_wasm_simd(181),
        xa_obj_wasm_simd(174),
        lset(AccLoc)
    ).

%% Emit `rt_r4_macc_u8_hw(dst, ptrs, spec, cnt16, mode) -> 0` with exact 32-bit SIMD128 accumulation at 16 B/iter.
% local
xa_r4w_macc_u8_rec() ->
    Body = xa_be_wasm_asm(
        nil,
        xa_r4w_wrap(0, 5),
        xa_r4w_wrap(1, 6),
        xa_r4w_wrap(2, 7),
        xa_r4w_wrap(3, 8),
        lget(6),
        mem(40, 2, 0),
        lset(14),
        lget(6),
        mem(40, 2, 8),
        lset(15),
        lget(6),
        mem(40, 2, 16),
        lset(16),
        lget(6),
        mem(40, 2, 24),
        lset(17),
        lget(7),
        mem(40, 2, 0),
        lset(9),
        lget(7),
        mem(40, 2, 80),
        xa_obj_wasm_simd(17),
        lset(18),
        lget(7),
        mem(40, 2, 88),
        lset(10),
        xa_obj_wasm_loop(64),
        lget(18),
        lset(19),
        lget(18),
        lset(20),
        lget(18),
        lset(21),
        lget(18),
        lset(22),
        i32(0),
        lset(11),
        xa_obj_wasm_loop(64),
        lget(11),
        op(69),
        nil,
        lget(14),
        else_(),
        lget(11),
        i32(1),
        op(70),
        nil,
        lget(15),
        else_(),
        lget(11),
        i32(2),
        op(70),
        nil,
        lget(16),
        else_(),
        lget(17),
        end_(),
        end_(),
        end_(),
        lset(12),
        lget(7),
        lget(11),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 48),
        lset(13),
        xa_r4w_macc_load(),
        lget(11),
        op(69),
        nil,
        lget(12),
        lset(14),
        else_(),
        lget(11),
        i32(1),
        op(70),
        nil,
        lget(12),
        lset(15),
        else_(),
        lget(11),
        i32(2),
        op(70),
        nil,
        lget(12),
        lset(16),
        else_(),
        lget(12),
        lset(17),
        end_(),
        end_(),
        end_(),
        lget(7),
        lget(11),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 16),
        xa_obj_wasm_simd(17),
        lset(24),
        lget(23),
        xa_obj_wasm_simd(137),
        lset(25),
        lget(23),
        xa_obj_wasm_simd(138),
        lset(26),
        xa_r4w_macc_q(19, 25, 169),
        xa_r4w_macc_q(20, 25, 170),
        xa_r4w_macc_q(21, 26, 169),
        xa_r4w_macc_q(22, 26, 170),
        lget(11),
        i32(1),
        op(106),
        ltee(11),
        lget(9),
        op(72),
        xa_obj_wasm_br_if(0),
        end_(),
        lget(5),
        lget(19),
        lget(10),
        xa_obj_wasm_simd(172),
        lget(20),
        lget(10),
        xa_obj_wasm_simd(172),
        xa_obj_wasm_simd(133),
        lget(21),
        lget(10),
        xa_obj_wasm_simd(172),
        lget(22),
        lget(10),
        xa_obj_wasm_simd(172),
        xa_obj_wasm_simd(133),
        xa_obj_wasm_simd(102),
        xa_r4w_vst(0),
        xa_r4w_add32(5, 16),
        xa_r4w_loop_dec(8, 16),
        end_(),
        i64(0)
    ),
    [
        "rt_r4_macc_u8_hw",
        xa_r4w_rep(5, 126, nil),
        [126],
        xa_r4w_rep(13, 127, xa_r4w_rep(11, 123, nil)),
        Body
    ].

%% Finalize one 64-bit accumulator lane of `rt_r4_resample_h_hw` and store clamped i32 at `[dp + off]`.
% local
xa_r4w_rh_store_lane(Vloc, Lane, Off, Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(6),
        lget(Vloc),
        xa_obj_wasm_simd_lane(29, Lane),
        lset(19),
        lget(13),
        nil,
        lget(19),
        i64(8),
        op(134),
        lget(17),
        op(124),
        lget(18),
        op(128),
        else_(),
        lget(19),
        lget(17),
        op(124),
        lget(18),
        op(135),
        end_(),
        ltee(19),
        i64(-2147483648),
        op(83),
        nil,
        i64(-2147483648),
        else_(),
        lget(19),
        i64(2147483647),
        op(85),
        nil,
        i64(2147483647),
        else_(),
        lget(19),
        end_(),
        end_(),
        op(167),
        mem(54, 2, Off)
    ).

%% Emit `rt_r4_resample_h_hw(dst16, src, tidx, tw, toff, params) -> 0` using exact 64-bit `i64x2.extmul` (ch == 4).
% local
xa_r4w_resample_h_rec() ->
    Body = xa_be_wasm_asm(
        nil,
        xa_r4w_wrap(0, 6),
        xa_r4w_wrap(1, 7),
        xa_r4w_wrap(2, 8),
        xa_r4w_wrap(3, 9),
        xa_r4w_wrap(4, 10),
        xa_r4w_wrap(5, 11),
        lget(11),
        mem(40, 2, 0),
        lset(12),
        lget(11),
        mem(40, 2, 16),
        lset(13),
        lget(11),
        mem(41, 3, 24),
        lset(17),
        lget(11),
        mem(41, 3, 32),
        lset(18),
        i32(0),
        lset(14),
        xa_obj_wasm_block(64),
        xa_obj_wasm_loop(64),
        lget(14),
        lget(12),
        op(78),
        xa_obj_wasm_br_if(1),
        lget(10),
        lget(14),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 0),
        lset(15),
        lget(10),
        lget(14),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 8),
        lset(16),
        xa_r4w_vzero(),
        lset(20),
        xa_r4w_vzero(),
        lset(21),
        xa_obj_wasm_block(64),
        xa_obj_wasm_loop(64),
        lget(15),
        lget(16),
        op(78),
        xa_obj_wasm_br_if(1),
        lget(7),
        lget(8),
        lget(15),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 0),
        i32(2),
        op(116),
        op(106),
        xa_r4w_vmem(92, 0, 0),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(169),
        lset(22),
        lget(9),
        lget(15),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 0),
        xa_obj_wasm_simd(17),
        lset(23),
        lget(20),
        lget(22),
        lget(23),
        xa_obj_wasm_simd(220),
        xa_obj_wasm_simd(206),
        lset(20),
        lget(21),
        lget(22),
        lget(23),
        xa_obj_wasm_simd(221),
        xa_obj_wasm_simd(206),
        lset(21),
        xa_r4w_add32(15, 1),
        br(0),
        end_(),
        end_(),
        xa_r4w_rh_store_lane(20, 0, 0),
        xa_r4w_rh_store_lane(20, 1, 4),
        xa_r4w_rh_store_lane(21, 0, 8),
        xa_r4w_rh_store_lane(21, 1, 12),
        xa_r4w_add32(6, 16),
        xa_r4w_add32(14, 1),
        br(0),
        end_(),
        end_(),
        i64(0)
    ),
    [
        "rt_r4_resample_h_hw",
        xa_r4w_rep(6, 126, nil),
        [126],
        xa_r4w_rep(11, 127, xa_r4w_rep(3, 126, xa_r4w_rep(4, 123, nil))),
        Body
    ].

%% Finalize one 64-bit accumulator lane of `rt_r4_resample_v16_hw` and store clamped u8 at `[dp + off]`.
% local
xa_r4w_rv_store_lane(Vloc, Lane, Off, Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(6),
        lget(Vloc),
        xa_obj_wasm_simd_lane(29, Lane),
        lget(19),
        op(124),
        lset(21),
        lget(14),
        nil,
        lget(21),
        i64(0),
        op(87),
        nil,
        i64(0),
        else_(),
        lget(21),
        lget(20),
        op(128),
        end_(),
        else_(),
        lget(21),
        lget(20),
        op(135),
        end_(),
        ltee(21),
        i64(0),
        op(83),
        nil,
        i64(0),
        else_(),
        lget(21),
        i64(255),
        op(85),
        nil,
        i64(255),
        else_(),
        lget(21),
        end_(),
        end_(),
        op(167),
        mem(58, 0, Off)
    ).

%% Emit `rt_r4_resample_v16_hw(dst, hbuf, hstr, tidx, tw, desc) -> 0` using exact 64-bit `i64x2.extmul` at 4 B/iter.
% local
xa_r4w_resample_v16_rec() ->
    Body = xa_be_wasm_asm(
        nil,
        xa_r4w_wrap(0, 6),
        xa_r4w_wrap(1, 7),
        xa_r4w_wrap(2, 8),
        xa_r4w_wrap(3, 9),
        xa_r4w_wrap(4, 10),
        xa_r4w_wrap(5, 11),
        lget(11),
        mem(40, 2, 8),
        lset(12),
        lget(11),
        mem(40, 2, 16),
        lset(18),
        lget(11),
        mem(40, 2, 24),
        lset(17),
        lget(11),
        mem(40, 2, 32),
        lset(13),
        lget(11),
        mem(40, 2, 40),
        lset(14),
        lget(11),
        mem(41, 3, 48),
        lset(19),
        lget(11),
        mem(41, 3, 56),
        lset(20),
        i32(0),
        lset(15),
        xa_obj_wasm_block(64),
        xa_obj_wasm_loop(64),
        lget(15),
        lget(12),
        op(78),
        xa_obj_wasm_br_if(1),
        lget(18),
        lset(16),
        xa_r4w_vzero(),
        lset(22),
        xa_r4w_vzero(),
        lset(23),
        xa_obj_wasm_block(64),
        xa_obj_wasm_loop(64),
        lget(16),
        lget(17),
        op(78),
        xa_obj_wasm_br_if(1),
        lget(7),
        lget(9),
        lget(16),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 0),
        lget(13),
        op(107),
        lget(8),
        op(108),
        lget(15),
        op(106),
        i32(2),
        op(116),
        op(106),
        xa_r4w_vld(0),
        lset(24),
        lget(10),
        lget(16),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 0),
        xa_obj_wasm_simd(17),
        lset(25),
        lget(22),
        lget(24),
        lget(25),
        xa_obj_wasm_simd(220),
        xa_obj_wasm_simd(206),
        lset(22),
        lget(23),
        lget(24),
        lget(25),
        xa_obj_wasm_simd(221),
        xa_obj_wasm_simd(206),
        lset(23),
        xa_r4w_add32(16, 1),
        br(0),
        end_(),
        end_(),
        xa_r4w_rv_store_lane(22, 0, 0),
        xa_r4w_rv_store_lane(22, 1, 1),
        xa_r4w_rv_store_lane(23, 0, 2),
        xa_r4w_rv_store_lane(23, 1, 3),
        xa_r4w_add32(6, 4),
        xa_r4w_add32(15, 4),
        br(0),
        end_(),
        end_(),
        i64(0)
    ),
    [
        "rt_r4_resample_v16_hw",
        xa_r4w_rep(6, 126, nil),
        [126],
        xa_r4w_rep(13, 127, xa_r4w_rep(3, 126, xa_r4w_rep(4, 123, nil))),
        Body
    ].

%% Returns true when nm is a registered Wasm32 R4 or R5 media leaf routine name.
% local
xa_be_wasm_media_leaf_known_p(Nm) ->
    ((Nm =:= "rt_r4_byte_op_hw") orelse
        (Nm =:= "rt_r4_swizzle4_hw") orelse
        (Nm =:= "rt_r4_deinterleave_hw") orelse
        (Nm =:= "rt_r4_interleave_hw") orelse
        (Nm =:= "rt_r4_macc_u8_hw") orelse
        (Nm =:= "rt_r4_resample_h_hw") orelse
        (Nm =:= "rt_r4_resample_v16_hw") orelse
        (Nm =:= "rt_r5_png_unfilter_hw") orelse
        (Nm =:= "rt_r5_vp8l_xform_hw") orelse
        (Nm =:= "rt_r5_idct8x8_hw") orelse
        (Nm =:= "rt_r5_fdct8x8_hw") orelse
        (Nm =:= "rt_r5_vp8_lpf_hw")).

%% Dispatch Wasm32 SIMD128 R4/R5 media leaf routines and `rt_media_hw_probe`; fails closed on any unregistered
%% rt_r4_* / rt_r5_* leaf name even under --wasm-no-simd, and returns nil for known leaves when --wasm-no-simd is set.
xa_be_wasm_media_leaf_rec(Nm, Ns) ->
    case (Nm =:= "rt_media_hw_probe") of
        true -> [
            Nm,
            [126],
            [126],
            nil,
            xa_obj_wasm_i64_const(
                case al_truthy(Ns) of
                    true -> 0;
                    false -> 1
                end,
                nil
            )
        ];
        false -> case (Nm =:= "rt_w1x_fill64") of
            true -> xa_be_wasm_fill64_rec(Ns);
            false -> case (is_list(Nm) andalso
                (al_len(Nm) >= 6) andalso
                (al_truthy(string_eq_at(Nm, 0, "rt_r4_")) orelse al_truthy(string_eq_at(Nm, 0, "rt_r5_"))) andalso
                (not al_truthy(xa_be_wasm_media_leaf_known_p(Nm)))) of
                true -> error(("xa-be-wasm-media-leaf-rec: unknown wasm media leaf " ++ Nm));
                false -> case al_truthy(Ns) of
                    true -> nil;
                    false -> case (Nm =:= "rt_r4_byte_op_hw") of
                        true -> xa_r4w_byte_op_rec();
                        false -> case (Nm =:= "rt_r4_swizzle4_hw") of
                            true -> xa_r4w_swizzle4_rec();
                            false -> case (Nm =:= "rt_r4_deinterleave_hw") of
                                true -> xa_r4w_deinterleave_rec();
                                false -> case (Nm =:= "rt_r4_interleave_hw") of
                                    true -> xa_r4w_interleave_rec();
                                    false -> case (Nm =:= "rt_r4_macc_u8_hw") of
                                        true -> xa_r4w_macc_u8_rec();
                                        false -> case (Nm =:= "rt_r4_resample_h_hw") of
                                            true -> xa_r4w_resample_h_rec();
                                            false -> case (Nm =:= "rt_r4_resample_v16_hw") of
                                                true -> xa_r4w_resample_v16_rec();
                                                false -> xa_be_wasm_r5_media_leaf_rec(Nm)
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

%% AIR fixture (part A) with negative diamond/bounds/strbuf/veclen counterexamples that MUST NOT outline.
% local
xa_be_wasm_diet_neg_fixture_a() ->
    [
        'air-module',
        wasmdietnega,
        [
            func,
            neg_stricter_bounds,
            [[v, val]],
            '->',
            [val],
            [attrs, [effects, read, write, alloc, move, hp, trap, 'div', noreturn], [caps]],
            [
                block,
                entry,
                [[v, val]],
                ['=', [c1, val], ['h.const', [i, 1]]],
                ['=', [w, i64], ['l.val.bits', v]],
                ['=', [tg, i64], ['l.and', w, [i, 7]]],
                ['=', [is5, b1], ['l.eq', tg, [i, 5]]],
                [br, is5, bsub, bc]
            ],
            [
                block,
                bsub,
                nil,
                ['=', [h, i64], ['l.load', [type, i64], v, [i, -5]]],
                ['=', [s, i64], ['l.and', h, [i, 248]]],
                ['=', [i104, b1], ['l.eq', s, [i, 104]]],
                [br, i104, bt, bc]
            ],
            [
                block,
                bt,
                nil,
                ['=', [ln, i64], ['l.load', [type, i64], v, [i, 3]]],
                ['=', [ok, b1], ['l.ult', [i, 2], ln]],
                [br, ok, bld, btr]
            ],
            [block, bld, nil, ['=', [r, val], ['l.load', [type, val], v, [i, 19]]], [jump, bj, r]],
            [block, btr, nil, [trap, [sym, bounds]]],
            [block, bc, nil, ['=', [r2, val], ['call.rt', [sym, rt_b_vec_ref], v, c1]], [jump, bj, r2]],
            [block, bj, [[res, val]], [ret, res]]
        ],
        [
            func,
            neg_k1_unrel,
            [[v, val], [p, b1]],
            '->',
            [val],
            [attrs, [effects, read, write, alloc, move, hp, trap, 'div', noreturn], [caps]],
            [block, entry, [[v, val], [p, b1]], ['=', [c1, val], ['h.const', [i, 1]]], [br, p, bld, bc]],
            [block, bld, nil, ['=', [r, val], ['l.load', [type, val], v, [i, 19]]], [jump, bj, r]],
            [block, bc, nil, ['=', [r2, val], ['call.rt', [sym, rt_b_vec_ref], v, c1]], [jump, bj, r2]],
            [block, bj, [[res, val]], [ret, res]]
        ],
        [
            func,
            neg_veclen_2arg,
            [[v, val], [ex, i64]],
            '->',
            [val],
            [attrs, [effects, read], [caps]],
            [
                block,
                entry,
                [[v, val], [ex, i64]],
                ['=', [h, i64], ['l.load', [type, i64], v, [i, -5]]],
                ['=', [s, i64], ['l.and', h, [i, 248]]],
                ['=', [i104, b1], ['l.eq', s, [i, 104]]],
                [br, i104, b104, braw]
            ],
            [
                block,
                b104,
                nil,
                ['=', [d0, i64], ['l.load', [type, i64], v, [i, 3]]],
                ['=', [d1, i64], ['l.shl', d0, [i, 3]]],
                ['=', [d2, val], ['l.fix.word', d1]],
                [jump, bj, d2, ex]
            ],
            [
                block,
                braw,
                nil,
                ['=', [e0, i64], ['l.shr', h, [i, 8]]],
                ['=', [e1, i64], ['l.sub', e0, [i, 8]]],
                ['=', [e2, val], ['l.fix.word', e1]],
                [jump, bj, e2, ex]
            ],
            [block, bj, [[res, val], [y, i64]], [ret, res]]
        ],
        [
            func,
            neg_sb_extra,
            [[sb, val], [x, val]],
            '->',
            [val],
            [attrs, [effects, read, write, alloc, move, hp, trap, 'div', noreturn], [caps]],
            [
                block,
                entry,
                [[sb, val], [x, val]],
                ['=', [s0, i64], ['l.tc.load', [type, i64], [sym, sandbox]]],
                ['=', [c0, b1], ['l.ne', s0, [i, 2]]],
                [br, c0, bw, bc]
            ],
            [
                block,
                bw,
                nil,
                ['=', [vw, i64], ['l.val.bits', sb]],
                ['=', [ob, i64], ['l.sub', vw, [i, 5]]],
                ['=', [ow, i64], ['call.rt', [sym, rt_w1d_vec_writable], ob]],
                ['=', [cw, b1], ['l.ne', ow, [i, 0]]],
                [br, cw, bcap, bc]
            ],
            [
                block,
                bcap,
                nil,
                ['=', [nr, i64], ['l.load', [type, i64], sb, [i, 3]]],
                ['=', [cp, i64], ['l.load', [type, i64], sb, [i, 11]]],
                ['=', [cc, b1], ['l.ult', nr, cp]],
                [br, cc, bst, bc]
            ],
            [
                block,
                bst,
                nil,
                ['=', [b8, i8], ['l.trunc', [type, i8], [i, 99]]],
                ['l.storex', [type, i8], sb, nr, [i, 1], [i, 19], b8],
                ['=', [n1, i64], ['l.add', nr, [i, 1]]],
                ['l.store', [type, i64], sb, [i, 3], n1],
                [jump, bj, sb]
            ],
            [
                block,
                bc,
                nil,
                ['=', [r, val], ['call.rt', [sym, rt_fbip_strbuf_push_byte], sb, x]],
                [jump, bj, r]
            ],
            [block, bj, [[res, val]], [ret, res]]
        ],
        [
            func,
            neg_sb_nonpwf,
            [[sb, val], [x, val]],
            '->',
            [val],
            [attrs, [effects, read, write, alloc, move, hp, trap, 'div', noreturn], [caps]],
            [
                block,
                entry,
                [[sb, val], [x, val]],
                ['=', [s0, i64], ['l.tc.load', [type, i64], [sym, sandbox]]],
                ['=', [c0, b1], ['l.ne', s0, [i, 2]]],
                [br, c0, bw, bc]
            ],
            [
                block,
                bw,
                nil,
                ['=', [vw, i64], ['l.val.bits', sb]],
                ['=', [ob, i64], ['l.sub', vw, [i, 5]]],
                ['=', [ow, i64], ['call.rt', [sym, rt_w1d_vec_writable], ob]],
                ['=', [cw, b1], ['l.ne', ow, [i, 0]]],
                [br, cw, bcap, bc]
            ],
            [
                block,
                bcap,
                nil,
                ['=', [nr, i64], ['l.load', [type, i64], sb, [i, 3]]],
                ['=', [cp, i64], ['l.load', [type, i64], sb, [i, 11]]],
                ['=', [cc, b1], ['l.ult', nr, cp]],
                [br, cc, bst, bc]
            ],
            [
                block,
                bst,
                nil,
                ['=', [xw, i64], ['l.val.bits', x]],
                ['=', [rv, i64], ['l.sar', xw, [i, 3]]],
                ['=', [b8, i8], ['l.trunc', [type, i8], rv]],
                ['l.storex', [type, i8], sb, nr, [i, 1], [i, 19], b8],
                ['=', [n1, i64], ['l.add', nr, [i, 1]]],
                ['l.store', [type, i64], sb, [i, 3], n1],
                [jump, bj, sb, [i, 42]]
            ],
            [
                block,
                bc,
                nil,
                ['=', [r, val], ['call.rt', [sym, rt_fbip_strbuf_push_byte], sb, x]],
                [jump, bj, r, [i, 0]]
            ],
            [block, bj, [[res, val], [liveflag, i64]], [ret, res]]
        ],
        [
            func,
            neg_veclen_shared_braw,
            [[v, val], [p, b1]],
            '->',
            [val],
            [attrs, [effects, read, 'div'], [caps]],
            [
                block,
                entry,
                [[v, val], [p, b1]],
                ['=', [h, i64], ['l.load', [type, i64], v, [i, -5]]],
                ['=', [s, i64], ['l.and', h, [i, 248]]],
                ['=', [i104, b1], ['l.eq', s, [i, 104]]],
                [br, i104, b104, braw]
            ],
            [
                block,
                b104,
                nil,
                ['=', [d0, i64], ['l.load', [type, i64], v, [i, 3]]],
                ['=', [d1, i64], ['l.shl', d0, [i, 3]]],
                ['=', [d2, val], ['l.fix.word', d1]],
                [jump, bj, d2]
            ],
            [
                block,
                braw,
                nil,
                ['=', [e0, i64], ['l.shr', h, [i, 8]]],
                ['=', [e1, i64], ['l.sub', e0, [i, 8]]],
                ['=', [e2, val], ['l.fix.word', e1]],
                [jump, bj, e2]
            ],
            [block, bj, [[res, val]], [br, p, bret, braw]],
            [block, bret, nil, [ret, res]]
        ]
    ].

%% AIR fixture (part B) with negative match2/ADT/const-ret counterexamples and valid positive patterns.
% local
xa_be_wasm_diet_neg_fixture_b() ->
    [
        'air-module',
        wasmdietnegb,
        [data, str_rt, string, "Runtime type error"],
        [data, str_ma, string, "corrupted ADT arity"],
        [data, str_mf, string, "Match failure"],
        [
            func,
            neg_match2_esc,
            [[v, val], [vl, val]],
            '->',
            [val],
            [attrs, [effects, read, write, alloc, move, hp, trap, 'div', noreturn], [caps]],
            [
                block,
                entry,
                [[v, val], [vl, val]],
                ['=', [lb, i64], ['l.val.bits', vl]],
                ['=', [c0, b1], ['l.ge', lb, [i, 8]]],
                [br, c0, brt, bmf]
            ],
            [block, brt, nil, ['=', [r, val], ['call.rt', [sym, rt_wasm_vref0], v]], [jump, bt, r]],
            [
                block,
                bt,
                [[tp, val]],
                ['=', [eb, i64], ['l.val.bits', tp]],
                ['=', [ce0, b1], ['l.eq', eb, [i, 80]]],
                [br, ce0, ch0, cx1]
            ],
            [block, ch0, nil, ['=', [ci0, b1], ['l.eq', lb, [i, 16]]], [br, ci0, a0, bma]],
            [block, cx1, nil, ['=', [xi1, b1], ['l.eq', eb, [i, 88]]], [br, xi1, ch1, bmf]],
            [block, ch1, nil, ['=', [ci1, b1], ['l.eq', lb, [i, 16]]], [br, ci1, a1, bma]],
            [block, a0, nil, [ret, tp]],
            [block, a1, nil, [ret, v]],
            [block, bma, nil, ['=', [em, val], ['h.const', [data, str_ma]]], [trap, [sym, user], em]],
            [block, bmf, nil, ['=', [ef, val], ['h.const', [data, str_mf]]], [trap, [sym, user], ef]]
        ],
        [
            func,
            neg_adt_inv,
            [[a, val]],
            '->',
            [val],
            [attrs, [effects, read, write, alloc, move, hp, trap, 'div', noreturn], [caps]],
            [
                block,
                entry,
                [[a, val]],
                ['=', [l0, i64], ['l.val.bits', a]],
                ['=', [l1, i64], ['l.and', l0, [i, 7]]],
                ['=', [l2, b1], ['l.eq', l1, [i, 5]]],
                [br, l2, lb0, els1]
            ],
            [
                block,
                lb0,
                nil,
                ['=', [l3, i64], ['l.load', [type, i64], a, [i, -5]]],
                ['=', [l4, i64], ['l.and', l3, [i, 248]]],
                ['=', [l5, b1], ['l.eq', l4, [i, 104]]],
                [br, l5, and2, els1]
            ],
            [
                block,
                and2,
                nil,
                ['=', [l8, i64], ['l.load', [type, i64], a, [i, 3]]],
                ['=', [c8, b1], ['l.ge', l8, [i, 1]]],
                [br, c8, and4, els1]
            ],
            [
                block,
                and4,
                nil,
                ['=', [v10, val], ['l.load', [type, val], a, [i, 11]]],
                ['=', [l11, i64], ['l.val.bits', v10]],
                ['=', [l12, i64], ['l.and', l11, [i, 7]]],
                ['=', [c11, b1], ['l.eq', l12, [i, 0]]],
                [br, c11, and6, lb3]
            ],
            [block, and6, nil, ['=', [c14, b1], ['l.ge', l11, [i, 80]]], [br, c14, and7, [lb4, c11]]],
            [block, and7, nil, ['=', [c16, b1], ['l.lt', l11, [i, 96]]], [br, c16, ok, [lb4, c11]]],
            [block, lb3, nil, ['=', [l18, b1], ['l.eq', l12, [i, 6]]], [br, l18, and8, els1]],
            [block, lb4, [[l19, b1]], [br, l19, and8, els1]],
            [block, and8, nil, ['=', [v19, val], ['h.const', [i, 10]]], [br, c11, lb5, lb6]],
            [block, lb5, nil, ['=', [l26, b1], ['l.ge', l11, [i, 80]]], [br, l26, and9, els1]],
            [
                block,
                lb6,
                nil,
                ['=', [l27, val], ['call.rt', [sym, rt_b_ge], v10, v19]],
                ['=', [l28, i64], ['l.val.bits', l27]],
                ['=', [l29, b1], ['l.ne', l28, [i, 7]]],
                [br, l29, and9, els1]
            ],
            [
                block,
                and9,
                nil,
                ['=', [v21, val], ['h.const', [i, 12]]],
                ['=', [l30, i64], ['l.val.bits', v10]],
                ['=', [l31, i64], ['l.and', l30, [i, 7]]],
                ['=', [l32, b1], ['l.eq', l31, [i, 0]]],
                [br, l32, lb8, lb9]
            ],
            [block, lb8, nil, ['=', [l33, b1], ['l.lt', l30, [i, 96]]], [br, l33, ok, els1]],
            [
                block,
                lb9,
                nil,
                ['=', [l34, val], ['call.rt', [sym, rt_b_lt], v10, v21]],
                ['=', [l35, i64], ['l.val.bits', l34]],
                ['=', [l36, b1], ['l.eq', l35, [i, 7]]],
                [br, l36, ok, els1]
            ],
            [block, ok, nil, [ret, a]],
            [block, els1, nil, ['=', [er, val], ['h.const', [data, str_rt]]], [trap, [sym, user], er]]
        ],
        [
            func,
            neg_constret_coll,
            [[p, b1]],
            '->',
            [val],
            [attrs, [effects, read, write, alloc, move, hp, trap, 'div', noreturn], [caps]],
            [block, entry, [[p, b1]], [br, p, b0, b1]],
            [
                block,
                b0,
                nil,
                ['=', [x0, val], ['h.const', [sym, 'a,s:b']]],
                ['=', [x1, val], ['h.const', [sym, c]]],
                ['=', [r0, val], ['call.rt', [sym, rt_alloc_vec2_wasm], x0, x1]],
                [ret, r0]
            ],
            [
                block,
                b1,
                nil,
                ['=', [y0, val], ['h.const', [sym, a]]],
                ['=', [y1, val], ['h.const', [sym, 'b,s:c']]],
                ['=', [r1, val], ['call.rt', [sym, rt_alloc_vec2_wasm], y0, y1]],
                [ret, r1]
            ]
        ],
        [
            func,
            pos_constret_same,
            [[p, b1]],
            '->',
            [val],
            [attrs, [effects], [caps]],
            [block, entry, [[p, b1]], [br, p, b0, b1]],
            [block, b0, nil, ['=', [x0, val], ['h.const', [i, 7]]], [ret, x0]],
            [block, b1, nil, ['=', [x1, val], ['h.const', [i, 7]]], [ret, x1]]
        ],
        [
            func,
            pos_match2_ok,
            [[v, val], [vl, val]],
            '->',
            [val],
            [attrs, [effects, read, write, alloc, move, hp, trap, 'div', noreturn], [caps]],
            [
                block,
                entry,
                [[v, val], [vl, val]],
                ['=', [lb, i64], ['l.val.bits', vl]],
                ['=', [c0, b1], ['l.ge', lb, [i, 8]]],
                [br, c0, brt, bmf]
            ],
            [block, brt, nil, ['=', [r, val], ['call.rt', [sym, rt_wasm_vref0], v]], [jump, bt, r]],
            [
                block,
                bt,
                [[tp, val]],
                ['=', [eb, i64], ['l.val.bits', tp]],
                ['=', [ce0, b1], ['l.eq', eb, [i, 80]]],
                [br, ce0, ch0, cx1]
            ],
            [block, ch0, nil, ['=', [ci0, b1], ['l.eq', lb, [i, 16]]], [br, ci0, a0, bma]],
            [block, cx1, nil, ['=', [xi1, b1], ['l.eq', eb, [i, 88]]], [br, xi1, ch1, bmf]],
            [block, ch1, nil, ['=', [ci1, b1], ['l.eq', lb, [i, 16]]], [br, ci1, a1, bma]],
            [block, a0, nil, [ret, v]],
            [block, a1, nil, [ret, vl]],
            [block, bma, nil, ['=', [em, val], ['h.const', [data, str_ma]]], [trap, [sym, user], em]],
            [block, bmf, nil, ['=', [ef, val], ['h.const', [data, str_mf]]], [trap, [sym, user], ef]]
        ],
        [
            func,
            neg_match2_shared_ch0,
            [[v, val], [vl, val], [p, b1]],
            '->',
            [val],
            [attrs, [effects, read, write, alloc, move, hp, trap, 'div', noreturn], [caps]],
            [
                block,
                entry,
                [[v, val], [vl, val], [p, b1]],
                ['=', [lb, i64], ['l.val.bits', vl]],
                ['=', [c0, b1], ['l.ge', lb, [i, 8]]],
                [br, c0, brt, bmf]
            ],
            [block, brt, nil, ['=', [r, val], ['call.rt', [sym, rt_wasm_vref0], v]], [jump, bt, r]],
            [
                block,
                bt,
                [[tp, val]],
                ['=', [eb, i64], ['l.val.bits', tp]],
                ['=', [ce0, b1], ['l.eq', eb, [i, 80]]],
                [br, ce0, ch0, cx1]
            ],
            [block, ch0, nil, ['=', [ci0, b1], ['l.eq', lb, [i, 16]]], [br, ci0, a0, bma]],
            [block, cx1, nil, ['=', [xi1, b1], ['l.eq', eb, [i, 88]]], [br, xi1, ch1, bmf]],
            [block, ch1, nil, ['=', [ci1, b1], ['l.eq', lb, [i, 16]]], [br, ci1, a1, bma]],
            [block, a0, nil, [br, p, a1, ch0]],
            [block, a1, nil, [ret, vl]],
            [block, bma, nil, ['=', [em, val], ['h.const', [data, str_ma]]], [trap, [sym, user], em]],
            [block, bmf, nil, ['=', [ef, val], ['h.const', [data, str_mf]]], [trap, [sym, user], ef]]
        ],
        [
            func,
            pos_match2_coll,
            [[v, val], [vl, val], ['__wm2a_0', val], ['__wm2f_0', val], ['__wm2r_0', val], ['__wm2c_0', val]],
            '->',
            [val],
            [attrs, [effects, read, write, alloc, move, hp, trap, 'div', noreturn], [caps]],
            [
                block,
                entry,
                [[v, val], [vl, val], ['__wm2a_0', val], ['__wm2f_0', val], ['__wm2r_0', val], ['__wm2c_0', val]],
                ['=', [lb, i64], ['l.val.bits', vl]],
                ['=', [c0, b1], ['l.ge', lb, [i, 8]]],
                [br, c0, brt, bmf]
            ],
            [block, brt, nil, ['=', [r, val], ['call.rt', [sym, rt_wasm_vref0], v]], [jump, bt, r]],
            [
                block,
                bt,
                [[tp, val]],
                ['=', [eb, i64], ['l.val.bits', tp]],
                ['=', [ce0, b1], ['l.eq', eb, [i, 80]]],
                [br, ce0, ch0, cx1]
            ],
            [block, ch0, nil, ['=', [ci0, b1], ['l.eq', lb, [i, 16]]], [br, ci0, a0, bma]],
            [block, cx1, nil, ['=', [xi1, b1], ['l.eq', eb, [i, 88]]], [br, xi1, ch1, bmf]],
            [block, ch1, nil, ['=', [ci1, b1], ['l.eq', lb, [i, 16]]], [br, ci1, a1, bma]],
            [block, a0, nil, [ret, '__wm2a_0']],
            [block, a1, nil, [ret, '__wm2r_0']],
            [block, bma, nil, ['=', [em, val], ['h.const', [data, str_ma]]], [trap, [sym, user], em]],
            [block, bmf, nil, ['=', [ef, val], ['h.const', [data, str_mf]]], [trap, [sym, user], ef]]
        ]
    ].

%% Return true iff AIR function `fn` contains a `call.rt` to `callee`.
% local
xa_be_wasm_diet_fn_calls_p(Fn, Callee) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blks),
    xa_be_wasm_diet_blks_call_p(Blks, 0, Nb, Callee).

%% Scan `blks[bi..nb-1]` for a `call.rt` to `callee`.
% local
xa_be_wasm_diet_blks_call_p(Blks, Bi, Nb, Callee) ->
    case (Bi >= Nb) of
        true -> nil;
        false ->
            Is = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            Ni = xa_air_v_ninsts(Is),
            case al_truthy(xa_be_wasm_diet_insts_call_p(Is, 0, Ni, Callee)) of
                true -> true;
                false -> xa_be_wasm_diet_blks_call_p(Blks, al_wrap((Bi + 1)), Nb, Callee)
            end
    end.

%% Scan `insts[i..ni-1]` for a `call.rt` to `callee`.
% local
xa_be_wasm_diet_insts_call_p(Insts, I, Ni, Callee) ->
    case (I >= Ni) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            A = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "call.rt") andalso
                (is_list(A) andalso A =/= []) andalso
                (xa_air_v_op_tag(al_car(A)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(A))) =:= Callee)) of
                true -> true;
                false -> xa_be_wasm_diet_insts_call_p(Insts, al_wrap((I + 1)), Ni, Callee)
            end
    end.

%% Normalize internal `"user_str"` traps back to `"user"` across `blks[bi..nb-1]` for post-diet AIR verification.
% local
xa_be_wasm_diet_norm_ustr_blks(Blks, Bi, Nb, Acc) ->
    case (Bi >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Tm = xa_air_blk_term(B),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "trap")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            Ntm = case ((xa_list_len(Ta) =:= 2) andalso (al_str(xa_air_v_op_arg1(al_car(Ta))) =:= "user_str")) of
                true ->
                    xa_air_mk_term(
                        "trap",
                        [['imm-sym', "user"], al_nth(1, Ta)],
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    );
                false -> Tm
            end,
            xa_be_wasm_diet_norm_ustr_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(B),
                    xa_air_blk_name(B),
                    xa_air_blk_params(B),
                    xa_air_blk_insts(B),
                    Ntm,
                    xa_air_blk_attrs(B)
                ), Acc)
            )
    end.

%% Normalize `"user_str"` traps across all functions in `fns` for post-diet AIR verification.
% local
xa_be_wasm_diet_norm_ustr_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Bs = xa_air_fn_blocks(Fn),
            xa_be_wasm_diet_norm_ustr_fns(
                al_cdr(Fns),
                al_cons(xa_air_mk_fn(
                    xa_air_fn_name(Fn),
                    xa_air_fn_params(Fn),
                    xa_air_fn_rets(Fn),
                    xa_air_fn_effects(Fn),
                    xa_air_fn_caps(Fn),
                    xa_be_wasm_diet_norm_ustr_blks(Bs, 0, xa_air_v_nblks(Bs), nil),
                    xa_air_fn_valtbl(Fn),
                    xa_air_fn_valord(Fn),
                    xa_air_fn_blkidx(Fn),
                    xa_air_fn_attrs(Fn)
                ), Acc)
            )
    end.

%% Verify post-diet AIR module `m` with `xa-air-verify-mod-opts` after normalizing internal `user_str` traps.
% local
xa_be_wasm_diet_verify_post(M) ->
    M1 = xa_air_mk_mod(
        xa_air_mod_name(M),
        xa_air_mod_data(M),
        xa_be_wasm_diet_norm_ustr_fns(xa_air_mod_funcs(M), nil),
        xa_air_mod_attrs(M)
    ),
    Chk = xa_air_verify_mod_opts(M1, true),
    case al_truthy(al_car(Chk)) of
        true -> true;
        false -> error(("post-diet AIR verify failed: " ++ xa_air_drv_join_errs(al_nth(1, Chk), "")))
    end.

%% CLI self-test (`alien-compiler --call xa-be-wasm-diet-neg-selftest-cli`) verifying all negative diamond/guard/dedup
%% counterexamples stay un-rewritten and positive rewrites pass `xa-air-verify-mod-opts` post-diet.
% !caps: (!io !try)
xa_be_wasm_diet_neg_selftest_cli() ->
    Pa = xa_air_parse_mod(xa_be_wasm_diet_neg_fixture_a()),
    Ma = case al_truthy(xa_air_err_p(Pa)) of
        true -> error(al_cdr(Pa));
        false -> al_cdr(Pa)
    end,
    Ca = xa_air_verify_mod_opts(Ma, true),
    _A0 = case al_truthy(al_car(Ca)) of
        true -> true;
        false -> error(xa_air_drv_join_errs(al_nth(1, Ca), ""))
    end,
    Pb = xa_air_parse_mod(xa_be_wasm_diet_neg_fixture_b()),
    Mb0 = case al_truthy(xa_air_err_p(Pb)) of
        true -> error(al_cdr(Pb));
        false -> al_cdr(Pb)
    end,
    Cb = xa_air_verify_mod_opts(Mb0, true),
    _B0 = case al_truthy(al_car(Cb)) of
        true -> true;
        false -> error(xa_air_drv_join_errs(al_nth(1, Cb), ""))
    end,
    Dmb = xa_air_build_data_map_loop(xa_air_mod_data(Mb0), #{}),
    Mb = xa_be_wasm_spec_print_mod(Mb0, Dmb),
    TdCmp = [nil, nil, nil, nil, nil, nil, nil, nil, al_put(#{}, "compact", true)],
    TdDbg = [nil, nil, nil, nil, nil, nil, nil, nil, al_put(al_put(#{}, "compact", true), "dbg", true)],
    Oa = xa_be_wasm_spec_f64_mod(Ma, nil, TdCmp),
    Ob = xa_be_wasm_spec_f64_mod(Mb, nil, TdCmp),
    Obd = xa_be_wasm_spec_f64_mod(Mb, nil, TdDbg),
    _V1 = xa_be_wasm_diet_verify_post(Oa),
    _V2 = xa_be_wasm_diet_verify_post(Ob),
    _V3 = xa_be_wasm_diet_verify_post(Obd),
    Fa = xa_air_mod_funcs(Oa),
    Fb = xa_air_mod_funcs(Ob),
    Fbd = xa_air_mod_funcs(Obd),
    Ok = case (not al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(0, Fa), "rt_wasm_vref1"))) of
        true ->
            case (not al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(1, Fa), "rt_wasm_vref1"))) of
                true ->
                    case (not al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(2, Fa), "rt_b_vec_len"))) of
                        true ->
                            case (xa_air_v_nblks(xa_air_fn_blocks(al_nth(3, Fa))) =:= 6) of
                                true ->
                                    case (xa_air_v_nblks(xa_air_fn_blocks(al_nth(4, Fa))) =:= 6) of
                                        true ->
                                            case (not al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(5, Fa), "rt_b_vec_len"))) of
                                                true ->
                                                    case (not al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(0, Fb), "rt_wasm_match_adt2"))) of
                                                        true ->
                                                            case (not al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(1, Fb), "rt_wasm_chk_adt"))) of
                                                                true ->
                                                                    case (xa_air_v_nblks(xa_air_fn_blocks(al_nth(2, Fb))) =:= 3) of
                                                                        true ->
                                                                            case (xa_air_v_nblks(xa_air_fn_blocks(al_nth(3, Fb))) =:= 2) of
                                                                                true ->
                                                                                    case (xa_air_v_nblks(xa_air_fn_blocks(al_nth(3, Fbd))) =:= 3) of
                                                                                        true ->
                                                                                            case al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(4, Fb), "rt_wasm_match_adt2")) of
                                                                                                true ->
                                                                                                    case (not al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(5, Fb), "rt_wasm_match_adt2"))) of
                                                                                                        true ->
                                                                                                            xa_be_wasm_diet_fn_calls_p(al_nth(6, Fb), "rt_wasm_match_adt2");
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case al_truthy(Ok) of
        true ->
            print("[PASS] wasm compact diet negative/positive + post-diet AIR verify self-test"),
            0;
        false -> error("wasm compact diet negative/positive assertion failed")
    end.

%% Verify a 0-param non-handler 1-inst compare-and-branch block `(= (c b1) (op (var lhs) (imm-i imm))) ; (br c ok err)`.
% local
xa_be_wasm_gd_adt_cmp_br_p(Blk, Op, Lhs, Imm, Ok, Err, Uc) ->
    case ((Blk =:= nil orelse Blk =:= []) orelse
        al_pairp(xa_air_blk_params(Blk)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
        (not (xa_air_v_ninsts(xa_air_blk_insts(Blk)) =:= 1))) of
        true -> nil;
        false ->
            I0 = xa_air_v_inst_at(xa_air_blk_insts(Blk), 0),
            C = xa_be_wasm_gd_dst(I0),
            A0 = xa_air_inst_args(I0),
            Tm = xa_air_blk_term(Blk),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            case al_truthy(C) of
                true ->
                    ((maps:get(C, Uc, nil) =:= 1) andalso
                        (al_str(xa_air_inst_op(I0)) =:= Op) andalso
                        (xa_list_len(A0) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, A0)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, A0)) =:= Lhs) andalso
                        (xa_air_v_op_tag(al_nth(1, A0)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, A0)) =:= Imm) andalso
                        (xa_list_len(Ta) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, Ta)) =:= C) andalso
                        (al_nth(1, al_nth(1, Ta)) =:= Ok) andalso
                        al_null(al_nth(2, al_nth(1, Ta))) andalso
                        (al_nth(1, al_nth(2, Ta)) =:= Err) andalso
                        al_null(al_nth(2, al_nth(2, Ta))));
                false -> nil
            end
    end.

%% Return dst name when `ins` is a single-use `(= (d val) (h.const (i k)))`, else nil.
% local
xa_be_wasm_gd_hconst_i(Ins, K, Uc) ->
    Hd = xa_be_wasm_gd_dst(Ins),
    Ha = xa_air_inst_args(Ins),
    case (al_truthy(Hd) andalso
        (maps:get(Hd, Uc, nil) =:= 1) andalso
        (al_str(xa_air_inst_op(Ins)) =:= "h.const") andalso
        (xa_list_len(Ha) =:= 1) andalso
        (xa_air_v_op_tag(al_car(Ha)) =:= 'imm-i') andalso
        (xa_air_v_op_arg1(al_car(Ha)) =:= K)) of
        true -> Hd;
        false -> nil
    end.

%% Verify a 0-param non-handler BigInt compare block (`[h.const k-imm]; call.rt rnm a0 a1; l.val.bits; l.ne 7; br ok err`).
% local
xa_be_wasm_gd_adt_rt_br_p(Blk, Rnm, A0, A1, KImm, Ok, Err, Uc) ->
    Is = case (Blk =:= nil orelse Blk =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(Blk)
    end,
    Ni = case (Is =:= nil orelse Is =:= []) of
        true -> 0;
        false -> xa_air_v_ninsts(Is)
    end,
    Off = case (A1 =:= nil orelse A1 =:= []) of
        true -> 1;
        false -> 0
    end,
    case ((Blk =:= nil orelse Blk =:= []) orelse
        al_pairp(xa_air_blk_params(Blk)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
        (not (Ni =:= al_wrap((3 + Off))))) of
        true -> nil;
        false ->
            Kv = case (Off =:= 0) of
                true -> A1;
                false -> xa_be_wasm_gd_hconst_i(xa_air_v_inst_at(Is, 0), KImm, Uc)
            end,
            I0 = xa_air_v_inst_at(Is, Off),
            I1 = xa_air_v_inst_at(Is, al_wrap((Off + 1))),
            I2 = xa_air_v_inst_at(Is, al_wrap((Off + 2))),
            R = xa_be_wasm_gd_dst(I0),
            W = xa_be_wasm_gd_dst(I1),
            C = xa_be_wasm_gd_dst(I2),
            G0 = xa_air_inst_args(I0),
            G1 = xa_air_inst_args(I1),
            G2 = xa_air_inst_args(I2),
            Tm = xa_air_blk_term(Blk),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            case al_truthy(Kv) of
                true ->
                    case al_truthy(R) of
                        true ->
                            case al_truthy(W) of
                                true ->
                                    case al_truthy(C) of
                                        true ->
                                            ((maps:get(R, Uc, nil) =:= 1) andalso
                                                (maps:get(W, Uc, nil) =:= 1) andalso
                                                (maps:get(C, Uc, nil) =:= 1) andalso
                                                (al_str(xa_air_inst_op(I0)) =:= "call.rt") andalso
                                                (xa_list_len(G0) =:= 3) andalso
                                                (xa_air_v_op_tag(al_nth(0, G0)) =:= 'imm-sym') andalso
                                                (al_str(xa_air_v_op_arg1(al_nth(0, G0))) =:= Rnm) andalso
                                                (xa_air_v_op_tag(al_nth(1, G0)) =:= var) andalso
                                                (xa_air_v_op_arg1(al_nth(1, G0)) =:= A0) andalso
                                                (xa_air_v_op_tag(al_nth(2, G0)) =:= var) andalso
                                                (xa_air_v_op_arg1(al_nth(2, G0)) =:= Kv) andalso
                                                (al_str(xa_air_inst_op(I1)) =:= "l.val.bits") andalso
                                                (xa_list_len(G1) =:= 1) andalso
                                                (xa_air_v_op_tag(al_car(G1)) =:= var) andalso
                                                (xa_air_v_op_arg1(al_car(G1)) =:= R) andalso
                                                (al_str(xa_air_inst_op(I2)) =:= "l.ne") andalso
                                                (xa_list_len(G2) =:= 2) andalso
                                                (xa_air_v_op_tag(al_nth(0, G2)) =:= var) andalso
                                                (xa_air_v_op_arg1(al_nth(0, G2)) =:= W) andalso
                                                (xa_air_v_op_tag(al_nth(1, G2)) =:= 'imm-i') andalso
                                                (xa_air_v_op_arg1(al_nth(1, G2)) =:= 7) andalso
                                                (xa_list_len(Ta) =:= 3) andalso
                                                (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                                                (xa_air_v_op_arg1(al_nth(0, Ta)) =:= C) andalso
                                                (al_nth(1, al_nth(1, Ta)) =:= Ok) andalso
                                                al_null(al_nth(2, al_nth(1, Ta))) andalso
                                                (al_nth(1, al_nth(2, Ta)) =:= Err) andalso
                                                al_null(al_nth(2, al_nth(2, Ta))));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Verify upper-bound tail `b14 -> {b15, blt} -> {ok, err}` of the ADT slow BigInt range check (sunk or unsunk `h.const`).
% local
xa_be_wasm_gd_adt_hi_ok_p(B14, Tv, HiW, Ok, Err, Bmap, Uc) ->
    Ni = case (B14 =:= nil orelse B14 =:= []) of
        true -> -1;
        false -> xa_air_v_ninsts(xa_air_blk_insts(B14))
    end,
    case ((B14 =:= nil orelse B14 =:= []) orelse
        al_pairp(xa_air_blk_params(B14)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B14), "handler")) orelse
        ((not (Ni =:= 4)) andalso (not (Ni =:= 3)))) of
        true -> nil;
        false ->
            Is = xa_air_blk_insts(B14),
            Off = case (Ni =:= 4) of
                true -> 1;
                false -> 0
            end,
            HiK = (HiW bsr 3),
            V21 = case (Off =:= 0) of
                true -> nil;
                false -> xa_be_wasm_gd_hconst_i(xa_air_v_inst_at(Is, 0), HiK, Uc)
            end,
            N1 = xa_air_v_inst_at(Is, Off),
            N2 = xa_air_v_inst_at(Is, al_wrap((Off + 1))),
            N3 = xa_air_v_inst_at(Is, al_wrap((Off + 2))),
            W14 = xa_be_wasm_gd_dst(N1),
            T14 = xa_be_wasm_gd_dst(N2),
            C14 = xa_be_wasm_gd_dst(N3),
            A1 = xa_air_inst_args(N1),
            A2 = xa_air_inst_args(N2),
            A3 = xa_air_inst_args(N3),
            Tm = xa_air_blk_term(B14),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            case ((Off =:= 0) orelse al_truthy(V21)) of
                true ->
                    case al_truthy(W14) of
                        true ->
                            case al_truthy(T14) of
                                true ->
                                    case al_truthy(C14) of
                                        true ->
                                            case (maps:get(W14, Uc, nil) =:= 2) of
                                                true ->
                                                    case (maps:get(T14, Uc, nil) =:= 1) of
                                                        true ->
                                                            case (maps:get(C14, Uc, nil) =:= 1) of
                                                                true ->
                                                                    case (al_str(xa_air_inst_op(N1)) =:= "l.val.bits") of
                                                                        true ->
                                                                            case (xa_list_len(A1) =:= 1) of
                                                                                true ->
                                                                                    case (xa_air_v_op_tag(al_car(A1)) =:= var) of
                                                                                        true ->
                                                                                            case (xa_air_v_op_arg1(al_car(A1)) =:= Tv) of
                                                                                                true ->
                                                                                                    case (al_str(xa_air_inst_op(N2)) =:= "l.and") of
                                                                                                        true ->
                                                                                                            case (xa_list_len(A2) =:= 2) of
                                                                                                                true ->
                                                                                                                    case (xa_air_v_op_tag(al_nth(0, A2)) =:= var) of
                                                                                                                        true ->
                                                                                                                            case (xa_air_v_op_arg1(al_nth(0, A2)) =:= W14) of
                                                                                                                                true ->
                                                                                                                                    case (xa_air_v_op_tag(al_nth(1, A2)) =:= 'imm-i') of
                                                                                                                                        true ->
                                                                                                                                            case (xa_air_v_op_arg1(al_nth(1, A2)) =:= 7) of
                                                                                                                                                true ->
                                                                                                                                                    case (al_str(xa_air_inst_op(N3)) =:= "l.eq") of
                                                                                                                                                        true ->
                                                                                                                                                            case (xa_list_len(A3) =:= 2) of
                                                                                                                                                                true ->
                                                                                                                                                                    case (xa_air_v_op_tag(al_nth(0, A3)) =:= var) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case (xa_air_v_op_arg1(al_nth(0, A3)) =:= T14) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case (xa_air_v_op_tag(al_nth(1, A3)) =:= 'imm-i') of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case (xa_air_v_op_arg1(al_nth(1, A3)) =:= 0) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case (xa_list_len(Ta) =:= 3) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case (xa_air_v_op_arg1(al_nth(0, Ta)) =:= C14) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            case al_null(al_nth(2, al_nth(1, Ta))) of
                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                    case al_null(al_nth(2, al_nth(2, Ta))) of
                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                            case al_truthy(xa_be_wasm_gd_adt_cmp_br_p(
                                                                                                                                                                                                                                                maps:get(al_nth(1, al_nth(1, Ta)), Bmap, nil),
                                                                                                                                                                                                                                                "l.lt",
                                                                                                                                                                                                                                                W14,
                                                                                                                                                                                                                                                HiW,
                                                                                                                                                                                                                                                Ok,
                                                                                                                                                                                                                                                Err,
                                                                                                                                                                                                                                                Uc
                                                                                                                                                                                                                                            )) of
                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                    xa_be_wasm_gd_adt_rt_br_p(
                                                                                                                                                                                                                                                        maps:get(al_nth(1, al_nth(2, Ta)), Bmap, nil),
                                                                                                                                                                                                                                                        "rt_b_lt",
                                                                                                                                                                                                                                                        Tv,
                                                                                                                                                                                                                                                        V21,
                                                                                                                                                                                                                                                        HiK,
                                                                                                                                                                                                                                                        Ok,
                                                                                                                                                                                                                                                        Err,
                                                                                                                                                                                                                                                        Uc
                                                                                                                                                                                                                                                    );
                                                                                                                                                                                                                                                false -> nil
                                                                                                                                                                                                                                            end;
                                                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                                                    end;
                                                                                                                                                                                                                                false -> nil
                                                                                                                                                                                                                            end;
                                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                                    end;
                                                                                                                                                                                                                false -> nil
                                                                                                                                                                                                            end;
                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                    end;
                                                                                                                                                                                                false -> nil
                                                                                                                                                                                            end;
                                                                                                                                                                                        false -> nil
                                                                                                                                                                                    end;
                                                                                                                                                                                false -> nil
                                                                                                                                                                            end;
                                                                                                                                                                        false -> nil
                                                                                                                                                                    end;
                                                                                                                                                                false -> nil
                                                                                                                                                            end;
                                                                                                                                                        false -> nil
                                                                                                                                                    end;
                                                                                                                                                false -> nil
                                                                                                                                            end;
                                                                                                                                        false -> nil
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Verify `b_a13 -> {b12, bge} -> b14 -> {b15, blt}` tail of ADT slow BigInt range check (sunk or unsunk `h.const`).
% local
xa_be_wasm_gd_adt_a13_ok_p(BA13, CseCt, Tv, Tb, Ta, Ct0, LoW, HiW, Ok, Err, Bmap, Uc) ->
    Ni = case (BA13 =:= nil orelse BA13 =:= []) of
        true -> -1;
        false -> xa_air_v_ninsts(xa_air_blk_insts(BA13))
    end,
    Base = case al_truthy(CseCt) of
        true -> 0;
        false -> 1
    end,
    Sunk = (Ni =:= Base),
    case ((BA13 =:= nil orelse BA13 =:= []) orelse
        al_pairp(xa_air_blk_params(BA13)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(BA13), "handler")) orelse
        ((not al_truthy(Sunk)) andalso (not (Ni =:= al_wrap((Base + 1)))))) of
        true -> nil;
        false ->
            Is = xa_air_blk_insts(BA13),
            LoK = (LoW bsr 3),
            V19 = case al_truthy(Sunk) of
                true -> nil;
                false -> xa_be_wasm_gd_hconst_i(xa_air_v_inst_at(Is, 0), LoK, Uc)
            end,
            Tm3 = xa_air_blk_term(BA13),
            T3a = case ((not (Tm3 =:= nil orelse Tm3 =:= [])) andalso (al_str(xa_air_term_op(Tm3)) =:= "br")) of
                true -> xa_air_term_args(Tm3);
                false -> nil
            end,
            BcOk = case al_truthy(CseCt) of
                true ->
                    ((xa_list_len(T3a) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, T3a)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, T3a)) =:= Ct0));
                false ->
                    K1 = xa_air_v_inst_at(
                        Is,
                        case al_truthy(Sunk) of
                            true -> 0;
                            false -> 1
                        end
                    ),
                    Ck = xa_be_wasm_gd_dst(K1),
                    Ka1 = xa_air_inst_args(K1),
                    case al_truthy(Ck) of
                        true ->
                            ((maps:get(Ck, Uc, nil) =:= 1) andalso
                                (al_str(xa_air_inst_op(K1)) =:= "l.eq") andalso
                                (xa_list_len(Ka1) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, Ka1)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, Ka1)) =:= Ta) andalso
                                (xa_air_v_op_tag(al_nth(1, Ka1)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(1, Ka1)) =:= 0) andalso
                                (xa_list_len(T3a) =:= 3) andalso
                                (xa_air_v_op_tag(al_nth(0, T3a)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, T3a)) =:= Ck));
                        false -> nil
                    end
            end,
            case (al_truthy(BcOk) andalso
                (al_truthy(Sunk) orelse al_truthy(V19)) andalso
                al_null(al_nth(2, al_nth(1, T3a))) andalso
                al_null(al_nth(2, al_nth(2, T3a)))) of
                true ->
                    B12 = maps:get(al_nth(1, al_nth(1, T3a)), Bmap, nil),
                    Bge = maps:get(al_nth(1, al_nth(2, T3a)), Bmap, nil),
                    T12 = case ((not (B12 =:= nil orelse B12 =:= [])) andalso
                        (not al_null(xa_air_blk_term(B12))) andalso
                        (al_str(xa_air_term_op(xa_air_blk_term(B12))) =:= "br")) of
                        true -> xa_air_term_args(xa_air_blk_term(B12));
                        false -> nil
                    end,
                    B14Nm = case (xa_list_len(T12) =:= 3) of
                        true -> al_nth(1, al_nth(1, T12));
                        false -> nil
                    end,
                    case (not (B14Nm =:= nil orelse B14Nm =:= [])) of
                        true ->
                            case al_truthy(xa_be_wasm_gd_adt_cmp_br_p(B12, "l.ge", Tb, LoW, B14Nm, Err, Uc)) of
                                true ->
                                    case al_truthy(xa_be_wasm_gd_adt_rt_br_p(Bge, "rt_b_ge", Tv, V19, LoK, B14Nm, Err, Uc)) of
                                        true ->
                                            xa_be_wasm_gd_adt_hi_ok_p(maps:get(B14Nm, Bmap, nil), Tv, HiW, Ok, Err, Bmap, Uc);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Verify every block, operand, truth conversion, and use-count in the ADT slow BigInt range check
%% (`b_big -> [b_j ->] b_a13 -> {b12, bge} -> b14 -> {b15, blt}`) across both CSE'd `ct0` and block-local `b1` shapes.
xa_be_wasm_gd_adt_slow_ok_p(BBig, BJ, BjNm, Tv, Tb, Ta, Ct0, LoW, HiW, Ok, Err, Bmap, Uc) ->
    case ((BBig =:= nil orelse BBig =:= []) orelse
        (BJ =:= nil orelse BJ =:= []) orelse
        al_pairp(xa_air_blk_params(BBig)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(BBig), "handler")) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(BJ), "handler")) orelse
        (not (xa_air_v_ninsts(xa_air_blk_insts(BBig)) =:= 1))) of
        true -> nil;
        false ->
            CseCt = (maps:get(Ct0, Uc, nil) =:= 4),
            J0 = xa_air_v_inst_at(xa_air_blk_insts(BBig), 0),
            J0d = xa_be_wasm_gd_dst(J0),
            Ja0 = xa_air_inst_args(J0),
            Tm1 = xa_air_blk_term(BBig),
            Tm1Op = case (Tm1 =:= nil orelse Tm1 =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm1))
            end,
            T1a = case (Tm1 =:= nil orelse Tm1 =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm1)
            end,
            Tm2 = xa_air_blk_term(BJ),
            T2a = case ((not (Tm2 =:= nil orelse Tm2 =:= [])) andalso (al_str(xa_air_term_op(Tm2)) =:= "br")) of
                true -> xa_air_term_args(Tm2);
                false -> nil
            end,
            Bjp = xa_air_blk_params(BJ),
            Bjni = xa_air_v_ninsts(xa_air_blk_insts(BJ)),
            JRes = case al_truthy(CseCt) of
                true -> case ((xa_list_len(Bjp) =:= 1) andalso
                    (Bjni =:= 0) andalso
                    (maps:get(al_car(al_car(Bjp)), Uc, nil) =:= 1) andalso
                    (xa_list_len(T2a) =:= 3) andalso
                    (xa_air_v_op_tag(al_nth(0, T2a)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(0, T2a)) =:= al_car(al_car(Bjp))) andalso
                    al_null(al_nth(2, al_nth(1, T2a))) andalso
                    (al_nth(1, al_nth(2, T2a)) =:= Err) andalso
                    al_null(al_nth(2, al_nth(2, T2a)))) of
                    true -> al_cons(al_nth(1, al_nth(1, T2a)), 2);
                    false -> nil
                end;
                false -> case ((Bjp =:= nil orelse Bjp =:= []) andalso (Bjni =:= 1)) of
                    true -> M1 = xa_be_wasm_dm_eq_br(BJ, Ta, 0, Uc),
                    case (M1 =:= nil orelse M1 =:= []) of
                        true -> nil;
                        false -> case (al_nth(2, M1) =:= xa_air_blk_name(BBig)) of
                            true -> al_cons(al_nth(1, M1), 4);
                            false -> al_cons(BjNm, 3)
                        end
                    end;
                    false -> case ((Bjp =:= nil orelse Bjp =:= []) andalso (Bjni =:= 2)) of
                        true -> al_cons(BjNm, 3);
                        false -> nil
                    end
                end
            end,
            A13Nm = case (JRes =:= nil orelse JRes =:= []) of
                true -> nil;
                false -> al_car(JRes)
            end,
            Tm1Ok = case (not (JRes =:= nil orelse JRes =:= [])) of
                true ->
                    case (maps:get(Ta, Uc, nil) =:= al_cdr(JRes)) of
                        true ->
                            case al_truthy(J0d) of
                                true ->
                                    case (maps:get(J0d, Uc, nil) =:= 1) of
                                        true ->
                                            case (al_str(xa_air_inst_op(J0)) =:= "l.eq") of
                                                true ->
                                                    case (xa_list_len(Ja0) =:= 2) of
                                                        true ->
                                                            case (xa_air_v_op_tag(al_nth(0, Ja0)) =:= var) of
                                                                true ->
                                                                    case (xa_air_v_op_arg1(al_nth(0, Ja0)) =:= Ta) of
                                                                        true ->
                                                                            case (xa_air_v_op_tag(al_nth(1, Ja0)) =:= 'imm-i') of
                                                                                true ->
                                                                                    case (xa_air_v_op_arg1(al_nth(1, Ja0)) =:= 6) of
                                                                                        true ->
                                                                                            case case al_truthy(CseCt) of
                                                                                                true ->
                                                                                                    ((Tm1Op =:= "jump") andalso
                                                                                                        (xa_list_len(T1a) =:= 1) andalso
                                                                                                        (al_car(al_car(T1a)) =:= 'blk-ref') andalso
                                                                                                        (al_nth(1, al_car(T1a)) =:= BjNm) andalso
                                                                                                        (xa_list_len(al_nth(2, al_car(T1a))) =:= 1) andalso
                                                                                                        (xa_air_v_op_tag(al_car(al_nth(2, al_car(T1a)))) =:= var) andalso
                                                                                                        (xa_air_v_op_arg1(al_car(al_nth(2, al_car(T1a)))) =:= J0d));
                                                                                                false -> nil
                                                                                            end of
                                                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                                _ ->
                                                                                                    ((Tm1Op =:= "br") andalso
                                                                                                        (xa_list_len(T1a) =:= 3) andalso
                                                                                                        (xa_air_v_op_tag(al_nth(0, T1a)) =:= var) andalso
                                                                                                        (xa_air_v_op_arg1(al_nth(0, T1a)) =:= J0d) andalso
                                                                                                        (al_nth(1, al_nth(1, T1a)) =:= A13Nm) andalso
                                                                                                        al_null(al_nth(2, al_nth(1, T1a))) andalso
                                                                                                        (al_nth(1, al_nth(2, T1a)) =:= Err) andalso
                                                                                                        al_null(al_nth(2, al_nth(2, T1a))))
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case al_truthy(Tm1Ok) of
                true ->
                    xa_be_wasm_gd_adt_a13_ok_p(
                        maps:get(A13Nm, Bmap, nil),
                        CseCt,
                        Tv,
                        Tb,
                        Ta,
                        Ct0,
                        LoW,
                        HiW,
                        Ok,
                        Err,
                        Bmap,
                        Uc
                    );
                false -> nil
            end
    end.

%% Increment incoming edge counts in `m` for every `(blk-ref tgt ...)` operand in terminator args `ops`.
% local
xa_be_wasm_gd_pred_ops(Ops, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false ->
            X = al_car(Ops),
            case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= 'blk-ref')) of
                true -> Tn = al_nth(1, X),
                C = maps:get(Tn, M, nil),
                xa_be_wasm_gd_pred_ops(
                    al_cdr(Ops),
                    al_put(M, Tn, case (C =:= nil orelse C =:= []) of
                        true -> 1;
                        false -> al_wrap((C + 1))
                    end)
                );
                false -> case ((is_list(X) andalso X =/= []) andalso
                    (al_car(X) =:= 'sw-arm') andalso
                    al_pairp(al_nth(2, X)) andalso
                    (al_car(al_nth(2, X)) =:= 'blk-ref')) of
                    true -> Tn_1 = al_nth(1, al_nth(2, X)),
                    C_1 = maps:get(Tn_1, M, nil),
                    xa_be_wasm_gd_pred_ops(
                        al_cdr(Ops),
                        al_put(M, Tn_1, case (C_1 =:= nil orelse C_1 =:= []) of
                            true -> 1;
                            false -> al_wrap((C_1 + 1))
                        end)
                    );
                    false -> xa_be_wasm_gd_pred_ops(al_cdr(Ops), M)
                end
            end
    end.

%% Count incoming terminator edge references for every block across `blks[bi..nb-1]`.
xa_be_wasm_gd_pred_counts(Blks, Bi, Nb, M) ->
    case (Bi >= Nb) of
        true -> M;
        false ->
            Tm = xa_air_blk_term(xa_air_v_blk_at(Blks, Bi)),
            xa_be_wasm_gd_pred_counts(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> M;
                    false -> xa_be_wasm_gd_pred_ops(xa_air_term_args(Tm), M)
                end
            )
    end.

%% Match a 0-param 1-inst non-handler jump block `(= (r val) (l.load (type val) v (i off))) ; (jump j r)` with `uc[r]==1`.
xa_be_wasm_dm_load_jump(Blk, Uc) ->
    case ((Blk =:= nil orelse Blk =:= []) orelse
        al_pairp(xa_air_blk_params(Blk)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
        (not (xa_air_v_ninsts(xa_air_blk_insts(Blk)) =:= 1))) of
        true -> nil;
        false ->
            I0 = xa_air_v_inst_at(xa_air_blk_insts(Blk), 0),
            Dn = xa_be_wasm_gd_dst(I0),
            A0 = xa_air_inst_args(I0),
            Tm = xa_air_blk_term(Blk),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "jump")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            case (al_truthy(Dn) andalso
                (maps:get(Dn, Uc, nil) =:= 1) andalso
                (al_str(xa_air_inst_op(I0)) =:= "l.load") andalso
                (xa_list_len(A0) =:= 3) andalso
                (xa_air_v_op_arg1(al_nth(0, A0)) =:= "val") andalso
                (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, A0)) =:= 'imm-i') andalso
                (xa_list_len(Ta) =:= 1) andalso
                (al_car(al_car(Ta)) =:= 'blk-ref') andalso
                (xa_list_len(al_nth(2, al_car(Ta))) =:= 1) andalso
                (xa_air_v_op_tag(al_car(al_nth(2, al_car(Ta)))) =:= var) andalso
                (xa_air_v_op_arg1(al_car(al_nth(2, al_car(Ta)))) =:= Dn)) of
                true -> [xa_air_v_op_arg1(al_nth(1, A0)), xa_air_v_op_arg1(al_nth(2, A0)), al_nth(1, al_car(Ta))];
                false -> nil
            end
    end.

%% Match a 0-param non-handler jump block `(= (r val) (call.rt (sym rnm) args...)) ; (jump j r [(i 0)])` with `uc[r]==1`,
%% allowing a cold-sunk single-use `(= (kv val) (h.const (i 1)))` prefix feeding `rt_b_vec_ref` (dropped by `rt_wasm_vref1`).
xa_be_wasm_dm_rt_jump(Blk, Uc) ->
    Is = case (Blk =:= nil orelse Blk =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(Blk)
    end,
    Ni = case (Is =:= nil orelse Is =:= []) of
        true -> 0;
        false -> xa_air_v_ninsts(Is)
    end,
    H1 = case (Ni =:= 2) of
        true -> xa_be_wasm_gd_hconst_i(xa_air_v_inst_at(Is, 0), 1, Uc);
        false -> nil
    end,
    case ((Blk =:= nil orelse Blk =:= []) orelse
        al_pairp(xa_air_blk_params(Blk)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
        ((not (Ni =:= 1)) andalso (not al_truthy(H1)))) of
        true -> nil;
        false ->
            I0 = xa_air_v_inst_at(
                Is,
                case al_truthy(H1) of
                    true -> 1;
                    false -> 0
                end
            ),
            Dn = xa_be_wasm_gd_dst(I0),
            A0 = xa_air_inst_args(I0),
            Tm = xa_air_blk_term(Blk),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "jump")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            Ja = case ((xa_list_len(Ta) =:= 1) andalso (al_car(al_car(Ta)) =:= 'blk-ref')) of
                true -> al_nth(2, al_car(Ta));
                false -> nil
            end,
            Ex = case (is_list(Ja) andalso Ja =/= []) of
                true -> al_cdr(Ja);
                false -> nil
            end,
            case (al_truthy(Dn) andalso
                (maps:get(Dn, Uc, nil) =:= 1) andalso
                (al_str(xa_air_inst_op(I0)) =:= "call.rt") andalso
                (is_list(A0) andalso A0 =/= []) andalso
                (xa_air_v_op_tag(al_car(A0)) =:= 'imm-sym') andalso
                ((not al_truthy(H1)) orelse
                    ((al_str(xa_air_v_op_arg1(al_car(A0))) =:= "rt_b_vec_ref") andalso
                        (xa_list_len(A0) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(2, A0)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(2, A0)) =:= H1))) andalso
                (is_list(Ja) andalso Ja =/= []) andalso
                (xa_air_v_op_tag(al_car(Ja)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(Ja)) =:= Dn) andalso
                ((Ex =:= nil orelse Ex =:= []) orelse
                    (al_null(al_cdr(Ex)) andalso
                        (xa_air_v_op_tag(al_car(Ex)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_car(Ex)) =:= 0)))) of
                true -> [al_str(xa_air_v_op_arg1(al_car(A0))), al_cdr(A0), al_nth(1, al_car(Ta)), Ex];
                false -> nil
            end
    end.

%% Match a 0-param non-handler 1-inst `l.eq` branch block `(= (c b1) (l.eq (var lhs) (imm-i imm))) ; (br c t f)` with `uc[c]==1`.
% local
xa_be_wasm_dm_eq_br(Blk, Lhs, Imm, Uc) ->
    case ((Blk =:= nil orelse Blk =:= []) orelse
        al_pairp(xa_air_blk_params(Blk)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
        (not (xa_air_v_ninsts(xa_air_blk_insts(Blk)) =:= 1))) of
        true -> nil;
        false ->
            I0 = xa_air_v_inst_at(xa_air_blk_insts(Blk), 0),
            C = xa_be_wasm_gd_dst(I0),
            A0 = xa_air_inst_args(I0),
            Tm = xa_air_blk_term(Blk),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            case (al_truthy(C) andalso
                (maps:get(C, Uc, nil) =:= 1) andalso
                (al_str(xa_air_inst_op(I0)) =:= "l.eq") andalso
                (xa_list_len(A0) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A0)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A0)) =:= Lhs) andalso
                (xa_air_v_op_tag(al_nth(1, A0)) =:= 'imm-i') andalso
                ((Imm =:= nil orelse Imm =:= []) orelse (xa_air_v_op_arg1(al_nth(1, A0)) =:= Imm)) andalso
                (xa_list_len(Ta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Ta)) =:= C) andalso
                al_null(al_nth(2, al_nth(1, Ta))) andalso
                al_null(al_nth(2, al_nth(2, Ta)))) of
                true -> [xa_air_v_op_arg1(al_nth(1, A0)), al_nth(1, al_nth(1, Ta)), al_nth(1, al_nth(2, Ta))];
                false -> nil
            end
    end.

%% Match a 2-arm 1-field ADT dispatch starting at `b` with zero escaping defs and single-predecessor `bt`.
%% Returns `(list v-op vlen-op t0-imm t1-imm ma-str mf-str arm0 arm1)` or nil.
% local
xa_be_wasm_gd_match2_check(Is, Ni, Ta, Entry, Bmap, Uc, InCnt) ->
    case ((Ni < 2) orelse
        (not (xa_list_len(Ta) =:= 3)) orelse
        (not (xa_air_v_op_tag(al_nth(0, Ta)) =:= var)) orelse
        (not al_null(al_nth(2, al_nth(1, Ta)))) orelse
        (not al_null(al_nth(2, al_nth(2, Ta))))) of
        true -> nil;
        false ->
            I0 = xa_air_v_inst_at(Is, al_wrap((Ni - 2))),
            I1 = xa_air_v_inst_at(Is, al_wrap((Ni - 1))),
            Lb = xa_be_wasm_gd_dst(I0),
            C0 = xa_be_wasm_gd_dst(I1),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            Rt0Nm = al_nth(1, al_nth(1, Ta)),
            ErrNm = al_nth(1, al_nth(2, Ta)),
            Rt0 = xa_be_wasm_dm_rt_jump(maps:get(Rt0Nm, Bmap, nil), Uc),
            Mf = xa_be_wasm_gd_err_str(maps:get(ErrNm, Bmap, nil)),
            BtNm = case (Rt0 =:= nil orelse Rt0 =:= []) of
                true -> nil;
                false -> al_nth(2, Rt0)
            end,
            Bt = case (al_truthy(Lb) andalso
                al_truthy(C0) andalso
                al_truthy(Rt0) andalso
                al_truthy(Mf) andalso
                (maps:get(Lb, Uc, nil) =:= 3) andalso
                (maps:get(C0, Uc, nil) =:= 1) andalso
                (al_str(xa_air_inst_op(I0)) =:= "l.val.bits") andalso
                (xa_list_len(A0) =:= 1) andalso
                (xa_air_v_op_tag(al_car(A0)) =:= var) andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.ge") andalso
                (xa_list_len(A1) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A1)) =:= Lb) andalso
                (xa_air_v_op_tag(al_nth(1, A1)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, A1)) =:= 8) andalso
                (xa_air_v_op_arg1(al_nth(0, Ta)) =:= C0) andalso
                (al_nth(0, Rt0) =:= "rt_wasm_vref0") andalso
                (xa_list_len(al_nth(1, Rt0)) =:= 1) andalso
                (xa_air_v_op_tag(al_car(al_nth(1, Rt0))) =:= var) andalso
                al_null(al_nth(3, Rt0)) andalso
                (not (Rt0Nm =:= Entry)) andalso
                (maps:get(Rt0Nm, InCnt, nil) =:= 1) andalso
                (not (BtNm =:= Entry)) andalso
                (maps:get(BtNm, InCnt, nil) =:= 1)) of
                true -> maps:get(BtNm, Bmap, nil);
                false -> nil
            end,
            case ((not (Bt =:= nil orelse Bt =:= [])) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Bt), "handler"))) andalso
                (xa_list_len(xa_air_blk_params(Bt)) =:= 1) andalso
                (xa_air_v_ninsts(xa_air_blk_insts(Bt)) =:= 2) andalso
                (not al_null(xa_air_blk_term(Bt))) andalso
                (al_str(xa_air_term_op(xa_air_blk_term(Bt))) =:= "br")) of
                true ->
                    Tp = al_car(al_car(xa_air_blk_params(Bt))),
                    Tis = xa_air_blk_insts(Bt),
                    Tta = xa_air_term_args(xa_air_blk_term(Bt)),
                    T0 = xa_air_v_inst_at(Tis, 0),
                    T1 = xa_air_v_inst_at(Tis, 1),
                    Eb = xa_be_wasm_gd_dst(T0),
                    Ce0 = xa_be_wasm_gd_dst(T1),
                    Ta0 = xa_air_inst_args(T0),
                    Ta1 = xa_air_inst_args(T1),
                    BtOk = case al_truthy(Eb) of
                        true ->
                            case al_truthy(Ce0) of
                                true ->
                                    ((maps:get(Tp, Uc, nil) =:= 1) andalso
                                        (maps:get(Eb, Uc, nil) =:= 2) andalso
                                        (maps:get(Ce0, Uc, nil) =:= 1) andalso
                                        (al_str(xa_air_inst_op(T0)) =:= "l.val.bits") andalso
                                        (xa_list_len(Ta0) =:= 1) andalso
                                        (xa_air_v_op_tag(al_car(Ta0)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_car(Ta0)) =:= Tp) andalso
                                        (al_str(xa_air_inst_op(T1)) =:= "l.eq") andalso
                                        (xa_list_len(Ta1) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, Ta1)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Ta1)) =:= Eb) andalso
                                        (xa_air_v_op_tag(al_nth(1, Ta1)) =:= 'imm-i') andalso
                                        (xa_list_len(Tta) =:= 3) andalso
                                        (xa_air_v_op_tag(al_nth(0, Tta)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Tta)) =:= Ce0) andalso
                                        al_null(al_nth(2, al_nth(1, Tta))) andalso
                                        al_null(al_nth(2, al_nth(2, Tta))));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Ch0Nm = case al_truthy(BtOk) of
                        true -> al_nth(1, al_nth(1, Tta));
                        false -> nil
                    end,
                    Cx1Nm = case al_truthy(BtOk) of
                        true -> al_nth(1, al_nth(2, Tta));
                        false -> nil
                    end,
                    MCh0 = case (al_truthy(BtOk) andalso (not (Ch0Nm =:= Entry)) andalso (maps:get(Ch0Nm, InCnt, nil) =:= 1)) of
                        true -> xa_be_wasm_dm_eq_br(maps:get(Ch0Nm, Bmap, nil), Lb, 16, Uc);
                        false -> nil
                    end,
                    MCx1 = case ((not (MCh0 =:= nil orelse MCh0 =:= [])) andalso
                        (not (Cx1Nm =:= Entry)) andalso
                        (maps:get(Cx1Nm, InCnt, nil) =:= 1)) of
                        true -> xa_be_wasm_dm_eq_br(maps:get(Cx1Nm, Bmap, nil), Eb, nil, Uc);
                        false -> nil
                    end,
                    Ch1Nm = case ((not (MCx1 =:= nil orelse MCx1 =:= [])) andalso (al_nth(2, MCx1) =:= ErrNm)) of
                        true -> al_nth(1, MCx1);
                        false -> nil
                    end,
                    MCh1 = case ((not (Ch1Nm =:= nil orelse Ch1Nm =:= [])) andalso
                        (not (Ch1Nm =:= Entry)) andalso
                        (maps:get(Ch1Nm, InCnt, nil) =:= 1)) of
                        true -> xa_be_wasm_dm_eq_br(maps:get(Ch1Nm, Bmap, nil), Lb, 16, Uc);
                        false -> nil
                    end,
                    Ma0 = case (MCh0 =:= nil orelse MCh0 =:= []) of
                        true -> nil;
                        false -> xa_be_wasm_gd_err_str(maps:get(al_nth(2, MCh0), Bmap, nil))
                    end,
                    Ma1 = case (MCh1 =:= nil orelse MCh1 =:= []) of
                        true -> nil;
                        false -> xa_be_wasm_gd_err_str(maps:get(al_nth(2, MCh1), Bmap, nil))
                    end,
                    case (al_truthy(Ma0) andalso (Ma1 =:= Ma0)) of
                        true ->
                            Arm0 = al_nth(1, MCh0),
                            Arm1 = al_nth(1, MCh1),
                            case ((Arm0 =:= Rt0Nm) orelse
                                (Arm0 =:= BtNm) orelse
                                (Arm0 =:= Ch0Nm) orelse
                                (Arm0 =:= Cx1Nm) orelse
                                (Arm0 =:= Ch1Nm) orelse
                                (Arm1 =:= Rt0Nm) orelse
                                (Arm1 =:= BtNm) orelse
                                (Arm1 =:= Ch0Nm) orelse
                                (Arm1 =:= Cx1Nm) orelse
                                (Arm1 =:= Ch1Nm)) of
                                true -> nil;
                                false ->
                                    [
                                        al_car(al_nth(1, Rt0)),
                                        al_car(A0),
                                        xa_air_v_op_arg1(al_nth(1, Ta1)),
                                        al_nth(0, MCx1),
                                        Ma0,
                                        Mf,
                                        Arm0,
                                        Arm1
                                    ]
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Collapse 2-arm 1-field ADT `match` (`l.val.bits vlen; l.ge 8 -> rt_wasm_vref0 -> ==t0/==16 | ==t1/==16`)
%% into one `rt_wasm_match_adt2` call across `blks[bi..nb-1]`.
xa_be_wasm_gd_match2_blks(Blks, Bi, Nb, Entry, Bmap, Uc, InCnt, Vt, Nid, Acc) ->
    case (Bi >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Vt, Nid];
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Is = xa_air_blk_insts(B),
            Ni = xa_air_v_ninsts(Is),
            Tm = xa_air_blk_term(B),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            M2 = case (Ta =:= nil orelse Ta =:= []) of
                true -> nil;
                false -> xa_be_wasm_gd_match2_check(Is, Ni, Ta, Entry, Bmap, Uc, InCnt)
            end,
            case (M2 =:= nil orelse M2 =:= []) of
                true ->
                    xa_be_wasm_gd_match2_blks(
                        Blks,
                        al_wrap((Bi + 1)),
                        Nb,
                        Entry,
                        Bmap,
                        Uc,
                        InCnt,
                        Vt,
                        Nid,
                        al_cons(B, Acc)
                    );
                false ->
                    Tsrc = xa_air_term_src(Tm),
                    Vma = al_car(xa_be_wasm_gd_fresh("__wm2a_", Vt, Uc, Nid)),
                    Vmf = al_car(xa_be_wasm_gd_fresh("__wm2f_", Vt, Uc, Nid)),
                    Vr = al_car(xa_be_wasm_gd_fresh("__wm2r_", Vt, Uc, Nid)),
                    Vc = al_car(xa_be_wasm_gd_fresh("__wm2c_", Vt, Uc, Nid)),
                    P0 = xa_be_wasm_gd_prefix_rev(Is, 0, al_wrap((Ni - 2)), nil),
                    P1 = [xa_air_mk_inst([[Vc, "b1"]], "l.ne", [[var, Vr], ['imm-i', 0]], nil, Tsrc, nil) | [xa_air_mk_inst(
    [[Vr, "i64"]],
    "call.rt",
    [
        ['imm-sym', "rt_wasm_match_adt2"],
        al_nth(0, M2),
        al_nth(1, M2),
        ['imm-i', al_nth(2, M2)],
        ['imm-i', al_nth(3, M2)],
        [var, Vma],
        [var, Vmf]
    ],
    nil,
    Tsrc,
    nil
) | [xa_air_mk_inst([[Vmf, "val"]], "h.const", [['imm-data', al_nth(5, M2)]], nil, Tsrc, nil) | al_cons(xa_air_mk_inst([[Vma, "val"]], "h.const", [['imm-data', al_nth(4, M2)]], nil, Tsrc, nil), P0)]]],
                    Vt1 = al_put(al_put(al_put(al_put(Vt, Vma, [Vma, "val", nil]), Vmf, [Vmf, "val", nil]), Vr, [Vr, "i64", nil]), Vc, [Vc, "b1", nil]),
                    xa_be_wasm_gd_match2_blks(
                        Blks,
                        al_wrap((Bi + 1)),
                        Nb,
                        Entry,
                        Bmap,
                        Uc,
                        InCnt,
                        Vt1,
                        al_wrap((Nid + 1)),
                        al_cons(xa_air_mk_blk(
                            xa_air_blk_id(B),
                            xa_air_blk_name(B),
                            xa_air_blk_params(B),
                            xa_air_list_to_vec(lists:reverse(P1)),
                            xa_air_mk_term(
                                "br",
                                [[var, Vc], ['blk-ref', al_nth(6, M2), nil], ['blk-ref', al_nth(7, M2), nil]],
                                Tsrc,
                                nil
                            ),
                            xa_air_blk_attrs(B)
                        ), Acc)
                    )
            end
    end.

%% Scan `insts[i..n-1]` collecting `h.const (i k)` (`icm`), `l.load -5` (`hdrm`), `l.and 248` (`subm`),
%% `l.eq 104` (`s104m`), `l.val.bits` (`vbitsm`), `l.sar 3` of `val.bits` (`usarm`), and `l.fix.word` (`fixm`).
% local
xa_be_wasm_dm_scan_insts(Insts, I, N, Icm, Hdrm, Subm, S104m, Vbitsm, Usarm, Fixm) ->
    case (I >= N) of
        true -> [Icm, Hdrm, Subm, S104m, Vbitsm, Usarm, Fixm];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Dn = xa_be_wasm_gd_dst(Ins),
            A = xa_air_inst_args(Ins),
            Icm1 = case (al_truthy(Dn) andalso
                (Op =:= "h.const") andalso
                (xa_list_len(A) =:= 1) andalso
                (xa_air_v_op_tag(al_car(A)) =:= 'imm-i') andalso
                is_number(xa_air_v_op_arg1(al_car(A)))) of
                true -> al_put(Icm, Dn, xa_air_v_op_arg1(al_car(A)));
                false -> Icm
            end,
            Hdrm1 = case (al_truthy(Dn) andalso
                (Op =:= "l.load") andalso
                (xa_list_len(A) =:= 3) andalso
                (xa_air_v_op_arg1(al_nth(0, A)) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, A)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, A)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, A)) =:= -5)) of
                true -> al_put(Hdrm, Dn, xa_air_v_op_arg1(al_nth(1, A)));
                false -> Hdrm
            end,
            Subm1 = case (al_truthy(Dn) andalso
                (Op =:= "l.and") andalso
                (xa_list_len(A) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, A)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, A)) =:= 248)) of
                true ->
                    V = maps:get(xa_air_v_op_arg1(al_nth(0, A)), Hdrm1, nil),
                    case (V =:= nil orelse V =:= []) of
                        true -> Subm;
                        false -> al_put(Subm, Dn, V)
                    end;
                false -> Subm
            end,
            S104m1 = case (al_truthy(Dn) andalso
                (Op =:= "l.eq") andalso
                (xa_list_len(A) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, A)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, A)) =:= 104)) of
                true ->
                    V_1 = maps:get(xa_air_v_op_arg1(al_nth(0, A)), Subm1, nil),
                    case (V_1 =:= nil orelse V_1 =:= []) of
                        true -> S104m;
                        false -> al_put(S104m, Dn, V_1)
                    end;
                false -> S104m
            end,
            Vbitsm1 = case (al_truthy(Dn) andalso
                (Op =:= "l.val.bits") andalso
                (xa_list_len(A) =:= 1) andalso
                (xa_air_v_op_tag(al_car(A)) =:= var)) of
                true -> al_put(Vbitsm, Dn, xa_air_v_op_arg1(al_car(A)));
                false -> Vbitsm
            end,
            Usarm1 = case (al_truthy(Dn) andalso
                (Op =:= "l.sar") andalso
                (xa_list_len(A) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, A)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, A)) =:= 3)) of
                true ->
                    V_2 = maps:get(xa_air_v_op_arg1(al_nth(0, A)), Vbitsm1, nil),
                    case (V_2 =:= nil orelse V_2 =:= []) of
                        true -> Usarm;
                        false -> al_put(Usarm, Dn, V_2)
                    end;
                false -> Usarm
            end,
            Fixm1 = case (al_truthy(Dn) andalso
                (Op =:= "l.fix.word") andalso
                (xa_list_len(A) =:= 1) andalso
                (xa_air_v_op_tag(al_car(A)) =:= var)) of
                true -> al_put(Fixm, Dn, xa_air_v_op_arg1(al_car(A)));
                false -> Fixm
            end,
            xa_be_wasm_dm_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Icm1,
                Hdrm1,
                Subm1,
                S104m1,
                Vbitsm1,
                Usarm1,
                Fixm1
            )
    end.

%% Collect `(list icm hdrm subm s104m vbitsm usarm fixm)` across blocks `blks[bi..nb-1]`.
% local
xa_be_wasm_dm_scan_blks(Blks, Bi, Nb, Icm, Hdrm, Subm, S104m, Vbitsm, Usarm, Fixm) ->
    case (Bi >= Nb) of
        true -> [Icm, Hdrm, Subm, S104m, Vbitsm, Usarm, Fixm];
        false ->
            Is = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            R = xa_be_wasm_dm_scan_insts(Is, 0, xa_air_v_ninsts(Is), Icm, Hdrm, Subm, S104m, Vbitsm, Usarm, Fixm),
            xa_be_wasm_dm_scan_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                al_nth(4, R),
                al_nth(5, R),
                al_nth(6, R)
            )
    end.

%% Match `b_104` / `b_raw` blocks of a `vec-len` diamond for `v` -> `j` with exact 1-arg joins and no escaping defs.
% local
xa_be_wasm_dm_veclen_arms_p(B104, Braw, V, Hv, J, Uc) ->
    case ((B104 =:= nil orelse B104 =:= []) orelse
        (Braw =:= nil orelse Braw =:= []) orelse
        al_pairp(xa_air_blk_params(B104)) orelse
        al_pairp(xa_air_blk_params(Braw)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B104), "handler")) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Braw), "handler")) orelse
        (not (xa_air_v_ninsts(xa_air_blk_insts(B104)) =:= 3)) orelse
        (not (xa_air_v_ninsts(xa_air_blk_insts(Braw)) =:= 3))) of
        true -> nil;
        false ->
            Is1 = xa_air_blk_insts(B104),
            Tm1 = xa_air_blk_term(B104),
            Is2 = xa_air_blk_insts(Braw),
            Tm2 = xa_air_blk_term(Braw),
            P0 = xa_air_v_inst_at(Is1, 0),
            P1 = xa_air_v_inst_at(Is1, 1),
            P2 = xa_air_v_inst_at(Is1, 2),
            Q0 = xa_air_v_inst_at(Is2, 0),
            Q1 = xa_air_v_inst_at(Is2, 1),
            Q2 = xa_air_v_inst_at(Is2, 2),
            D0 = xa_be_wasm_gd_dst(P0),
            D1 = xa_be_wasm_gd_dst(P1),
            D2 = xa_be_wasm_gd_dst(P2),
            E0 = xa_be_wasm_gd_dst(Q0),
            E1 = xa_be_wasm_gd_dst(Q1),
            E2 = xa_be_wasm_gd_dst(Q2),
            T1a = case ((not (Tm1 =:= nil orelse Tm1 =:= [])) andalso (al_str(xa_air_term_op(Tm1)) =:= "jump")) of
                true -> xa_air_term_args(Tm1);
                false -> nil
            end,
            T2a = case ((not (Tm2 =:= nil orelse Tm2 =:= [])) andalso (al_str(xa_air_term_op(Tm2)) =:= "jump")) of
                true -> xa_air_term_args(Tm2);
                false -> nil
            end,
            case al_truthy(D0) of
                true ->
                    case al_truthy(D1) of
                        true ->
                            case al_truthy(D2) of
                                true ->
                                    case al_truthy(E0) of
                                        true ->
                                            case al_truthy(E1) of
                                                true ->
                                                    case al_truthy(E2) of
                                                        true ->
                                                            ((maps:get(D0, Uc, nil) =:= 1) andalso
                                                                (maps:get(D1, Uc, nil) =:= 1) andalso
                                                                (maps:get(D2, Uc, nil) =:= 1) andalso
                                                                (maps:get(E0, Uc, nil) =:= 1) andalso
                                                                (maps:get(E1, Uc, nil) =:= 1) andalso
                                                                (maps:get(E2, Uc, nil) =:= 1) andalso
                                                                (al_str(xa_air_inst_op(P0)) =:= "l.load") andalso
                                                                (xa_list_len(xa_air_inst_args(P0)) =:= 3) andalso
                                                                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(P0))) =:= "i64") andalso
                                                                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(P0))) =:= var) andalso
                                                                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(P0))) =:= V) andalso
                                                                (xa_air_v_op_tag(al_nth(2, xa_air_inst_args(P0))) =:= 'imm-i') andalso
                                                                (xa_air_v_op_arg1(al_nth(2, xa_air_inst_args(P0))) =:= 3) andalso
                                                                (al_str(xa_air_inst_op(P1)) =:= "l.shl") andalso
                                                                (xa_list_len(xa_air_inst_args(P1)) =:= 2) andalso
                                                                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(P1))) =:= var) andalso
                                                                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(P1))) =:= D0) andalso
                                                                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(P1))) =:= 'imm-i') andalso
                                                                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(P1))) =:= 3) andalso
                                                                (al_str(xa_air_inst_op(P2)) =:= "l.fix.word") andalso
                                                                (xa_list_len(xa_air_inst_args(P2)) =:= 1) andalso
                                                                (xa_air_v_op_tag(al_car(xa_air_inst_args(P2))) =:= var) andalso
                                                                (xa_air_v_op_arg1(al_car(xa_air_inst_args(P2))) =:= D1) andalso
                                                                (xa_list_len(T1a) =:= 1) andalso
                                                                (al_car(al_car(T1a)) =:= 'blk-ref') andalso
                                                                (al_nth(1, al_car(T1a)) =:= J) andalso
                                                                (xa_list_len(al_nth(2, al_car(T1a))) =:= 1) andalso
                                                                (xa_air_v_op_tag(al_car(al_nth(2, al_car(T1a)))) =:= var) andalso
                                                                (xa_air_v_op_arg1(al_car(al_nth(2, al_car(T1a)))) =:= D2) andalso
                                                                (al_str(xa_air_inst_op(Q0)) =:= "l.shr") andalso
                                                                (xa_list_len(xa_air_inst_args(Q0)) =:= 2) andalso
                                                                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Q0))) =:= var) andalso
                                                                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Q0))) =:= Hv) andalso
                                                                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Q0))) =:= 'imm-i') andalso
                                                                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Q0))) =:= 8) andalso
                                                                (al_str(xa_air_inst_op(Q1)) =:= "l.sub") andalso
                                                                (xa_list_len(xa_air_inst_args(Q1)) =:= 2) andalso
                                                                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Q1))) =:= var) andalso
                                                                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Q1))) =:= E0) andalso
                                                                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Q1))) =:= 'imm-i') andalso
                                                                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Q1))) =:= 8) andalso
                                                                (al_str(xa_air_inst_op(Q2)) =:= "l.fix.word") andalso
                                                                (xa_list_len(xa_air_inst_args(Q2)) =:= 1) andalso
                                                                (xa_air_v_op_tag(al_car(xa_air_inst_args(Q2))) =:= var) andalso
                                                                (xa_air_v_op_arg1(al_car(xa_air_inst_args(Q2))) =:= E1) andalso
                                                                (xa_list_len(T2a) =:= 1) andalso
                                                                (al_car(al_car(T2a)) =:= 'blk-ref') andalso
                                                                (al_nth(1, al_car(T2a)) =:= J) andalso
                                                                (xa_list_len(al_nth(2, al_car(T2a))) =:= 1) andalso
                                                                (xa_air_v_op_tag(al_car(al_nth(2, al_car(T2a)))) =:= var) andalso
                                                                (xa_air_v_op_arg1(al_car(al_nth(2, al_car(T2a)))) =:= E2));
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Return byte width (`1`/`2`/`4`/`8`) for the 4 FBIP strbuf scalar push runtime helpers, else 0.
% local
xa_be_wasm_dm_sbpush_width(Rnm) ->
    case (Rnm =:= "rt_fbip_strbuf_push_byte") of
        true -> 1;
        false -> case (Rnm =:= "rt_fbip_strbuf_push_u16") of
            true -> 2;
            false -> case (Rnm =:= "rt_fbip_strbuf_push_u32") of
                true -> 4;
                false -> case (Rnm =:= "rt_fbip_strbuf_push_u64") of
                    true -> 8;
                    false -> 0
                end
            end
        end
    end.

%% Verify `sis[0..r-end-1]` computes `raw-op == sar(val.bits(xv), 3)` with zero extra instructions or escaping defs.
% local
xa_be_wasm_dm_sbpush_raw_p(Sis, REnd, RawOp, Xv, Xc, Uc, Vbitsm, Usarm, Fixm) ->
    case (REnd =:= 0) of
        true -> (((xa_air_v_op_tag(RawOp) =:= 'imm-i') andalso
                (not (Xc =:= nil orelse Xc =:= [])) andalso
                (xa_air_v_op_arg1(RawOp) =:= Xc)) orelse
            ((xa_air_v_op_tag(RawOp) =:= var) andalso
                (maps:get(xa_air_v_op_arg1(RawOp), Usarm, nil) =:= Xv)));
        false -> case (REnd =:= 1) of
            true -> I0 = xa_air_v_inst_at(Sis, 0),
            Rv = xa_be_wasm_gd_dst(I0),
            A0 = xa_air_inst_args(I0),
            case al_truthy(Rv) of
                true ->
                    case (maps:get(Rv, Uc, nil) =:= 1) of
                        true ->
                            case (xa_air_v_op_tag(RawOp) =:= var) of
                                true ->
                                    case (xa_air_v_op_arg1(RawOp) =:= Rv) of
                                        true ->
                                            case (al_str(xa_air_inst_op(I0)) =:= "l.sar") of
                                                true ->
                                                    case (xa_list_len(A0) =:= 2) of
                                                        true ->
                                                            case (xa_air_v_op_tag(al_nth(0, A0)) =:= var) of
                                                                true ->
                                                                    case al_truthy(begin
                                                                        Xw = xa_air_v_op_arg1(al_nth(0, A0)),
                                                                        ((maps:get(Xw, Vbitsm, nil) =:= Xv) orelse (maps:get(Xv, Fixm, nil) =:= Xw))
                                                                    end) of
                                                                        true ->
                                                                            ((xa_air_v_op_tag(al_nth(1, A0)) =:= 'imm-i') andalso (xa_air_v_op_arg1(al_nth(1, A0)) =:= 3));
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case (REnd =:= 2) of
                true -> I0_1 = xa_air_v_inst_at(Sis, 0),
                I1 = xa_air_v_inst_at(Sis, 1),
                Xw_1 = xa_be_wasm_gd_dst(I0_1),
                Rv_1 = xa_be_wasm_gd_dst(I1),
                A0_1 = xa_air_inst_args(I0_1),
                A1 = xa_air_inst_args(I1),
                case al_truthy(Xw_1) of
                    true ->
                        case al_truthy(Rv_1) of
                            true ->
                                ((maps:get(Xw_1, Uc, nil) =:= 1) andalso
                                    (maps:get(Rv_1, Uc, nil) =:= 1) andalso
                                    (xa_air_v_op_tag(RawOp) =:= var) andalso
                                    (xa_air_v_op_arg1(RawOp) =:= Rv_1) andalso
                                    (al_str(xa_air_inst_op(I0_1)) =:= "l.val.bits") andalso
                                    (xa_list_len(A0_1) =:= 1) andalso
                                    (xa_air_v_op_tag(al_car(A0_1)) =:= var) andalso
                                    (xa_air_v_op_arg1(al_car(A0_1)) =:= Xv) andalso
                                    (al_str(xa_air_inst_op(I1)) =:= "l.sar") andalso
                                    (xa_list_len(A1) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                                    (xa_air_v_op_arg1(al_nth(0, A1)) =:= Xw_1) andalso
                                    (xa_air_v_op_tag(al_nth(1, A1)) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(al_nth(1, A1)) =:= 3));
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Verify every instruction, store width/address/payload, length bump, and join edge of fast strbuf store block `bst`.
% local
xa_be_wasm_dm_sbpush_store_p(Bst, Sb, Xv, Nr, Endr, K, J, Ex, Uc, Icm, Vbitsm, Usarm, Fixm) ->
    case ((Bst =:= nil orelse Bst =:= []) orelse
        al_pairp(xa_air_blk_params(Bst)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Bst), "handler"))) of
        true -> nil;
        false ->
            Sis = xa_air_blk_insts(Bst),
            Sni = xa_air_v_ninsts(Sis),
            Stm = xa_air_blk_term(Bst),
            Sta = case ((not (Stm =:= nil orelse Stm =:= [])) andalso (al_str(xa_air_term_op(Stm)) =:= "jump")) of
                true -> xa_air_term_args(Stm);
                false -> nil
            end,
            Ja = case ((xa_list_len(Sta) =:= 1) andalso
                (al_car(al_car(Sta)) =:= 'blk-ref') andalso
                (al_nth(1, al_car(Sta)) =:= J)) of
                true -> al_nth(2, al_car(Sta));
                false -> nil
            end,
            JaOk = case (is_list(Ja) andalso Ja =/= []) of
                true ->
                    case (xa_air_v_op_tag(al_car(Ja)) =:= var) of
                        true ->
                            case (xa_air_v_op_arg1(al_car(Ja)) =:= Sb) of
                                true ->
                                    case (Ex =:= nil orelse Ex =:= []) of
                                        true -> al_null(al_cdr(Ja));
                                        false ->
                                            ((xa_list_len(Ja) =:= 2) andalso
                                                (xa_air_v_op_tag(al_nth(1, Ja)) =:= 'imm-i') andalso
                                                (xa_air_v_op_arg1(al_nth(1, Ja)) =:= 1))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            StLen = case (al_truthy(JaOk) andalso (Sni >= 2)) of
                true -> xa_air_v_inst_at(Sis, al_wrap((Sni - 1)));
                false -> nil
            end,
            La = case (StLen =:= nil orelse StLen =:= []) of
                true -> nil;
                false -> xa_air_inst_args(StLen)
            end,
            N1 = case ((not (StLen =:= nil orelse StLen =:= [])) andalso
                al_null(xa_air_inst_dsts(StLen)) andalso
                (al_str(xa_air_inst_op(StLen)) =:= "l.store") andalso
                (xa_list_len(La) =:= 4) andalso
                (xa_air_v_op_arg1(al_nth(0, La)) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, La)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, La)) =:= Sb) andalso
                (xa_air_v_op_tag(al_nth(2, La)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, La)) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(3, La)) =:= var)) of
                true -> xa_air_v_op_arg1(al_nth(3, La));
                false -> nil
            end,
            Si = case (N1 =:= nil orelse N1 =:= []) of
                true -> -1;
                false -> case ((not (Endr =:= nil orelse Endr =:= [])) andalso
                    (N1 =:= Endr) andalso
                    (maps:get(Nr, Uc, nil) =:= 2) andalso
                    (maps:get(Endr, Uc, nil) =:= 2)) of
                    true -> al_wrap((Sni - 2));
                    false -> case ((Sni >= 3) andalso
                        (maps:get(Nr, Uc, nil) =:= 3) andalso
                        ((Endr =:= nil orelse Endr =:= []) orelse (maps:get(Endr, Uc, nil) =:= 1))) of
                        true -> Ai = xa_air_v_inst_at(Sis, al_wrap((Sni - 2))),
                        Aa = xa_air_inst_args(Ai),
                        case ((xa_be_wasm_gd_dst(Ai) =:= N1) andalso
                            (maps:get(N1, Uc, nil) =:= 1) andalso
                            (al_str(xa_air_inst_op(Ai)) =:= "l.add") andalso
                            (xa_list_len(Aa) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, Aa)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(0, Aa)) =:= Nr) andalso
                            (xa_air_v_op_tag(al_nth(1, Aa)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(1, Aa)) =:= K)) of
                            true -> al_wrap((Sni - 3));
                            false -> -1
                        end;
                        false -> -1
                    end
                end
            end,
            Sty = case (K =:= 1) of
                true -> "i8";
                false -> case (K =:= 2) of
                    true -> "i16";
                    false -> case (K =:= 4) of
                        true -> "i32";
                        false -> "i64"
                    end
                end
            end,
            StV = case (Si >= 0) of
                true -> xa_air_v_inst_at(Sis, Si);
                false -> nil
            end,
            Va = case (StV =:= nil orelse StV =:= []) of
                true -> nil;
                false -> xa_air_inst_args(StV)
            end,
            case ((not (StV =:= nil orelse StV =:= [])) andalso
                al_null(xa_air_inst_dsts(StV)) andalso
                (al_str(xa_air_inst_op(StV)) =:= "l.storex") andalso
                (xa_list_len(Va) =:= 6) andalso
                (xa_air_v_op_arg1(al_nth(0, Va)) =:= Sty) andalso
                (xa_air_v_op_tag(al_nth(1, Va)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, Va)) =:= Sb) andalso
                (xa_air_v_op_tag(al_nth(2, Va)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(2, Va)) =:= Nr) andalso
                (xa_air_v_op_tag(al_nth(3, Va)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(3, Va)) =:= 1) andalso
                (xa_air_v_op_tag(al_nth(4, Va)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(4, Va)) =:= 19)) of
                true ->
                    Vop = al_nth(5, Va),
                    Xc = maps:get(Xv, Icm, nil),
                    case (K =:= 8) of
                        true -> xa_be_wasm_dm_sbpush_raw_p(Sis, Si, Vop, Xv, Xc, Uc, Vbitsm, Usarm, Fixm);
                        false -> case ((Si =:= 0) andalso
                            (xa_air_v_op_tag(Vop) =:= 'imm-i') andalso
                            (not (Xc =:= nil orelse Xc =:= []))) of
                            true -> Mask = case (K =:= 1) of
                                true -> 255;
                                false -> case (K =:= 2) of
                                    true -> 65535;
                                    false -> 4294967295
                                end
                            end,
                            ((xa_air_v_op_arg1(Vop) band Mask) =:= (Xc band Mask));
                            false -> case (Si >= 1) of
                                true -> Ti = xa_air_v_inst_at(Sis, al_wrap((Si - 1))),
                                Tr = xa_be_wasm_gd_dst(Ti),
                                Ta = xa_air_inst_args(Ti),
                                case al_truthy(Tr) of
                                    true ->
                                        case (maps:get(Tr, Uc, nil) =:= 1) of
                                            true ->
                                                case (xa_air_v_op_tag(Vop) =:= var) of
                                                    true ->
                                                        case (xa_air_v_op_arg1(Vop) =:= Tr) of
                                                            true ->
                                                                case (al_str(xa_air_inst_op(Ti)) =:= "l.trunc") of
                                                                    true ->
                                                                        case (xa_list_len(Ta) =:= 2) of
                                                                            true ->
                                                                                case (xa_air_v_op_arg1(al_nth(0, Ta)) =:= Sty) of
                                                                                    true ->
                                                                                        xa_be_wasm_dm_sbpush_raw_p(Sis, al_wrap((Si - 1)), al_nth(1, Ta), Xv, Xc, Uc, Vbitsm, Usarm, Fixm);
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end
                    end;
                false -> nil
            end
    end.

%% Verify ownership probe block `bw` (`[val.bits sb;] sub 5; rt_w1d_vec_writable; ne 0; br bcap bc`); return `bcap-nm` or nil.
% local
xa_be_wasm_dm_sbpush_own(Bw, BcNm, Sb, Uc, Vbitsm) ->
    Wni = case ((Bw =:= nil orelse Bw =:= []) orelse
        al_pairp(xa_air_blk_params(Bw)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Bw), "handler"))) of
        true -> -1;
        false -> xa_air_v_ninsts(xa_air_blk_insts(Bw))
    end,
    case ((not (Wni =:= 3)) andalso (not (Wni =:= 4))) of
        true -> nil;
        false ->
            Wis = xa_air_blk_insts(Bw),
            O = al_wrap((Wni - 3)),
            W0 = xa_air_v_inst_at(Wis, 0),
            Wsub = xa_air_v_inst_at(Wis, O),
            Wcall = xa_air_v_inst_at(Wis, al_wrap((O + 1))),
            Wne = xa_air_v_inst_at(Wis, al_wrap((O + 2))),
            Dsub = xa_be_wasm_gd_dst(Wsub),
            Dcall = xa_be_wasm_gd_dst(Wcall),
            Dne = xa_be_wasm_gd_dst(Wne),
            Asub = xa_air_inst_args(Wsub),
            Acall = xa_air_inst_args(Wcall),
            Ane = xa_air_inst_args(Wne),
            Wtm = xa_air_blk_term(Bw),
            Wta = case ((not (Wtm =:= nil orelse Wtm =:= [])) andalso (al_str(xa_air_term_op(Wtm)) =:= "br")) of
                true -> xa_air_term_args(Wtm);
                false -> nil
            end,
            VwOk = case (Wni =:= 4) of
                true ->
                    D0 = xa_be_wasm_gd_dst(W0),
                    A0 = xa_air_inst_args(W0),
                    case al_truthy(D0) of
                        true ->
                            ((maps:get(D0, Uc, nil) =:= 1) andalso
                                (al_str(xa_air_inst_op(W0)) =:= "l.val.bits") andalso
                                (xa_list_len(A0) =:= 1) andalso
                                (xa_air_v_op_tag(al_car(A0)) =:= var) andalso
                                (xa_air_v_op_arg1(al_car(A0)) =:= Sb) andalso
                                (xa_air_v_op_tag(al_nth(0, Asub)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, Asub)) =:= D0));
                        false -> nil
                    end;
                false ->
                    ((xa_air_v_op_tag(al_nth(0, Asub)) =:= var) andalso
                        (maps:get(xa_air_v_op_arg1(al_nth(0, Asub)), Vbitsm, nil) =:= Sb))
            end,
            case (al_truthy(VwOk) andalso
                al_truthy(Dsub) andalso
                al_truthy(Dcall) andalso
                al_truthy(Dne) andalso
                (maps:get(Dsub, Uc, nil) =:= 1) andalso
                (maps:get(Dcall, Uc, nil) =:= 1) andalso
                (maps:get(Dne, Uc, nil) =:= 1) andalso
                (al_str(xa_air_inst_op(Wsub)) =:= "l.sub") andalso
                (xa_list_len(Asub) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(1, Asub)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, Asub)) =:= 5) andalso
                (al_str(xa_air_inst_op(Wcall)) =:= "call.rt") andalso
                (xa_list_len(Acall) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Acall)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, Acall))) =:= "rt_w1d_vec_writable") andalso
                (xa_air_v_op_tag(al_nth(1, Acall)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, Acall)) =:= Dsub) andalso
                (al_str(xa_air_inst_op(Wne)) =:= "l.ne") andalso
                (xa_list_len(Ane) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Ane)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Ane)) =:= Dcall) andalso
                (xa_air_v_op_tag(al_nth(1, Ane)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, Ane)) =:= 0) andalso
                (xa_list_len(Wta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Wta)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Wta)) =:= Dne) andalso
                al_null(al_nth(2, al_nth(1, Wta))) andalso
                (al_nth(1, al_nth(2, Wta)) =:= BcNm) andalso
                al_null(al_nth(2, al_nth(2, Wta)))) of
                true -> al_nth(1, al_nth(1, Wta));
                false -> nil
            end
    end.

%% Verify full `bw -> bcap -> bst -> jump j (sb [1])` body of a `strbuf-push-{byte,u16,u32,u64}` diamond; return `bcap-nm` or nil.
% local
xa_be_wasm_dm_sbpush_body(BwNm, BcNm, K, Sb, Xv, J, Ex, Bmap, Uc, Icm, Vbitsm, Usarm, Fixm) ->
    Jb = maps:get(J, Bmap, nil),
    Jps = case (Jb =:= nil orelse Jb =:= []) of
        true -> nil;
        false -> xa_air_blk_params(Jb)
    end,
    JpOk = case (not (Jb =:= nil orelse Jb =:= [])) of
        true ->
            case (Ex =:= nil orelse Ex =:= []) of
                true -> (xa_list_len(Jps) =:= 1);
                false ->
                    case (xa_list_len(Jps) =:= 2) of
                        true ->
                            case (al_nth(1, al_nth(1, Jps)) =:= "i64") of
                                true ->
                                    string_eq_at(al_car(al_nth(1, Jps)), 0, "pwf_");
                                false -> nil
                            end;
                        false -> nil
                    end
            end;
        false -> nil
    end,
    BcapNm = case al_truthy(JpOk) of
        true -> xa_be_wasm_dm_sbpush_own(maps:get(BwNm, Bmap, nil), BcNm, Sb, Uc, Vbitsm);
        false -> nil
    end,
    Bc = case (BcapNm =:= nil orelse BcapNm =:= []) of
        true -> nil;
        false -> maps:get(BcapNm, Bmap, nil)
    end,
    Cni = case ((Bc =:= nil orelse Bc =:= []) orelse
        al_pairp(xa_air_blk_params(Bc)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Bc), "handler"))) of
        true -> -1;
        false -> xa_air_v_ninsts(xa_air_blk_insts(Bc))
    end,
    WantCni = case (K =:= 1) of
        true -> 3;
        false -> 4
    end,
    case (not (Cni =:= WantCni)) of
        true -> nil;
        false ->
            Cis = xa_air_blk_insts(Bc),
            C0 = xa_air_v_inst_at(Cis, 0),
            C1 = xa_air_v_inst_at(Cis, 1),
            Nr = xa_be_wasm_gd_dst(C0),
            Cap = xa_be_wasm_gd_dst(C1),
            A0 = xa_air_inst_args(C0),
            A1 = xa_air_inst_args(C1),
            Ctm = xa_air_blk_term(Bc),
            Cta = case ((not (Ctm =:= nil orelse Ctm =:= [])) andalso (al_str(xa_air_term_op(Ctm)) =:= "br")) of
                true -> xa_air_term_args(Ctm);
                false -> nil
            end,
            HdrOk = case al_truthy(Nr) of
                true ->
                    case al_truthy(Cap) of
                        true ->
                            ((maps:get(Cap, Uc, nil) =:= 1) andalso
                                (al_str(xa_air_inst_op(C0)) =:= "l.load") andalso
                                (xa_list_len(A0) =:= 3) andalso
                                (xa_air_v_op_arg1(al_nth(0, A0)) =:= "i64") andalso
                                (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(1, A0)) =:= Sb) andalso
                                (xa_air_v_op_tag(al_nth(2, A0)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(2, A0)) =:= 3) andalso
                                (al_str(xa_air_inst_op(C1)) =:= "l.load") andalso
                                (xa_list_len(A1) =:= 3) andalso
                                (xa_air_v_op_arg1(al_nth(0, A1)) =:= "i64") andalso
                                (xa_air_v_op_tag(al_nth(1, A1)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(1, A1)) =:= Sb) andalso
                                (xa_air_v_op_tag(al_nth(2, A1)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(2, A1)) =:= 11) andalso
                                (xa_list_len(Cta) =:= 3) andalso
                                (xa_air_v_op_tag(al_nth(0, Cta)) =:= var) andalso
                                al_null(al_nth(2, al_nth(1, Cta))) andalso
                                (al_nth(1, al_nth(2, Cta)) =:= BcNm) andalso
                                al_null(al_nth(2, al_nth(2, Cta))));
                        false -> nil
                    end;
                false -> nil
            end,
            CapRes = case (not al_truthy(HdrOk)) of
                true -> nil;
                false -> case (K =:= 1) of
                    true -> C2 = xa_air_v_inst_at(Cis, 2),
                    Cc = xa_be_wasm_gd_dst(C2),
                    A2 = xa_air_inst_args(C2),
                    case (al_truthy(Cc) andalso
                        (maps:get(Cc, Uc, nil) =:= 1) andalso
                        (xa_air_v_op_arg1(al_nth(0, Cta)) =:= Cc) andalso
                        (al_str(xa_air_inst_op(C2)) =:= "l.ult") andalso
                        (xa_list_len(A2) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, A2)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, A2)) =:= Nr) andalso
                        (xa_air_v_op_tag(al_nth(1, A2)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, A2)) =:= Cap)) of
                        true -> [true];
                        false -> nil
                    end;
                    false -> C2_1 = xa_air_v_inst_at(Cis, 2),
                    C3 = xa_air_v_inst_at(Cis, 3),
                    Endr = xa_be_wasm_gd_dst(C2_1),
                    Cc_1 = xa_be_wasm_gd_dst(C3),
                    A2_1 = xa_air_inst_args(C2_1),
                    A3 = xa_air_inst_args(C3),
                    case (al_truthy(Endr) andalso
                        al_truthy(Cc_1) andalso
                        (maps:get(Cc_1, Uc, nil) =:= 1) andalso
                        (xa_air_v_op_arg1(al_nth(0, Cta)) =:= Cc_1) andalso
                        (al_str(xa_air_inst_op(C2_1)) =:= "l.add") andalso
                        (xa_list_len(A2_1) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, A2_1)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, A2_1)) =:= Nr) andalso
                        (xa_air_v_op_tag(al_nth(1, A2_1)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, A2_1)) =:= K) andalso
                        (al_str(xa_air_inst_op(C3)) =:= "l.ule") andalso
                        (xa_list_len(A3) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, A3)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, A3)) =:= Endr) andalso
                        (xa_air_v_op_tag(al_nth(1, A3)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, A3)) =:= Cap)) of
                        true -> al_cons(true, Endr);
                        false -> nil
                    end
                end
            end,
            case ((not (CapRes =:= nil orelse CapRes =:= [])) andalso
                al_truthy(xa_be_wasm_dm_sbpush_store_p(
                    maps:get(al_nth(1, al_nth(1, Cta)), Bmap, nil),
                    Sb,
                    Xv,
                    Nr,
                    al_cdr(CapRes),
                    K,
                    J,
                    Ex,
                    Uc,
                    Icm,
                    Vbitsm,
                    Usarm,
                    Fixm
                ))) of
                true -> BcapNm;
                false -> nil
            end
    end.

%% True when `i0`/`i1` are `sv = l.tc.load sandbox; cv = l.ne sv 2` with `cv == cn` and single uses.
% local
xa_be_wasm_dm_sandbox_pair_p(I0, I1, Cn, Uc) ->
    Sv = xa_be_wasm_gd_dst(I0),
    Cv = xa_be_wasm_gd_dst(I1),
    A0 = xa_air_inst_args(I0),
    A1 = xa_air_inst_args(I1),
    case al_truthy(Sv) of
        true ->
            case al_truthy(Cv) of
                true ->
                    ((Cv =:= Cn) andalso
                        (maps:get(Sv, Uc, nil) =:= 1) andalso
                        (maps:get(Cv, Uc, nil) =:= 1) andalso
                        (al_str(xa_air_inst_op(I0)) =:= "l.tc.load") andalso
                        (xa_list_len(A0) =:= 2) andalso
                        (xa_air_v_op_arg1(al_nth(0, A0)) =:= "i64") andalso
                        (xa_air_v_op_tag(al_nth(1, A0)) =:= 'imm-sym') andalso
                        (al_str(xa_air_v_op_arg1(al_nth(1, A0))) =:= "sandbox") andalso
                        (al_str(xa_air_inst_op(I1)) =:= "l.ne") andalso
                        (xa_list_len(A1) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, A1)) =:= Sv) andalso
                        (xa_air_v_op_tag(al_nth(1, A1)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, A1)) =:= 2));
                false -> nil
            end;
        false -> nil
    end.

%% Match direct `(l.tc.load sandbox; l.ne 2; br bw bc)` or `pwf` `(l.eq pwf_* 0; br pwfb bcap)` strbuf-push diamond.
% local
xa_be_wasm_dm_match_sbpush(Insts, Ni, Cn, T1, F1, Bmap, Uc, Icm, Vbitsm, Usarm, Fixm) ->
    Rtj = xa_be_wasm_dm_rt_jump(maps:get(F1, Bmap, nil), Uc),
    K1 = case (Rtj =:= nil orelse Rtj =:= []) of
        true -> 0;
        false -> xa_be_wasm_dm_sbpush_width(al_nth(0, Rtj))
    end,
    case ((Ni >= 2) andalso
        (K1 > 0) andalso
        (xa_list_len(al_nth(1, Rtj)) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(0, al_nth(1, Rtj))) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, al_nth(1, Rtj))) =:= var) andalso
        al_truthy(xa_be_wasm_dm_sandbox_pair_p(
            xa_air_v_inst_at(Insts, al_wrap((Ni - 2))),
            xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
            Cn,
            Uc
        )) andalso
        (not al_null(xa_be_wasm_dm_sbpush_body(
            T1,
            F1,
            K1,
            xa_air_v_op_arg1(al_nth(0, al_nth(1, Rtj))),
            xa_air_v_op_arg1(al_nth(1, al_nth(1, Rtj))),
            al_nth(2, Rtj),
            al_nth(3, Rtj),
            Bmap,
            Uc,
            Icm,
            Vbitsm,
            Usarm,
            Fixm
        )))) of
        true -> al_cons(2, Rtj);
        false -> case ((Ni >= 1) andalso
            al_truthy(begin
                I0 = xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
                Pv = xa_be_wasm_gd_dst(I0),
                A0 = xa_air_inst_args(I0),
                Pwfb = maps:get(T1, Bmap, nil),
                case al_truthy(Pv) of
                    true ->
                        case (Pv =:= Cn) of
                            true ->
                                case (maps:get(Pv, Uc, nil) =:= 1) of
                                    true ->
                                        case (al_str(xa_air_inst_op(I0)) =:= "l.eq") of
                                            true ->
                                                case (xa_list_len(A0) =:= 2) of
                                                    true ->
                                                        case (xa_air_v_op_tag(al_nth(0, A0)) =:= var) of
                                                            true ->
                                                                case al_truthy(string_eq_at(xa_air_v_op_arg1(al_nth(0, A0)), 0, "pwf_")) of
                                                                    true ->
                                                                        ((xa_air_v_op_tag(al_nth(1, A0)) =:= 'imm-i') andalso
                                                                            (xa_air_v_op_arg1(al_nth(1, A0)) =:= 0) andalso
                                                                            (not (Pwfb =:= nil orelse Pwfb =:= [])) andalso
                                                                            al_null(xa_air_blk_params(Pwfb)) andalso
                                                                            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Pwfb), "handler"))) andalso
                                                                            (xa_air_v_ninsts(xa_air_blk_insts(Pwfb)) =:= 2) andalso
                                                                            (not al_null(xa_air_blk_term(Pwfb))) andalso
                                                                            (al_str(xa_air_term_op(xa_air_blk_term(Pwfb))) =:= "br"));
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end)) of
            true -> Pwfb_1 = maps:get(T1, Bmap, nil),
            Pta = xa_air_term_args(xa_air_blk_term(Pwfb_1)),
            P0 = xa_air_v_inst_at(xa_air_blk_insts(Pwfb_1), 0),
            P1 = xa_air_v_inst_at(xa_air_blk_insts(Pwfb_1), 1),
            Pcn = case ((xa_list_len(Pta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Pta)) =:= var) andalso
                al_null(al_nth(2, al_nth(1, Pta))) andalso
                al_null(al_nth(2, al_nth(2, Pta)))) of
                true -> xa_air_v_op_arg1(al_nth(0, Pta));
                false -> nil
            end,
            Rtj2 = case (Pcn =:= nil orelse Pcn =:= []) of
                true -> nil;
                false -> xa_be_wasm_dm_rt_jump(maps:get(al_nth(1, al_nth(2, Pta)), Bmap, nil), Uc)
            end,
            K2 = case (Rtj2 =:= nil orelse Rtj2 =:= []) of
                true -> 0;
                false -> xa_be_wasm_dm_sbpush_width(al_nth(0, Rtj2))
            end,
            case ((K2 > 0) andalso
                (xa_list_len(al_nth(1, Rtj2)) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, al_nth(1, Rtj2))) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, al_nth(1, Rtj2))) =:= var) andalso
                al_truthy(xa_be_wasm_dm_sandbox_pair_p(P0, P1, Pcn, Uc)) andalso
                (xa_be_wasm_dm_sbpush_body(
                    al_nth(1, al_nth(1, Pta)),
                    al_nth(1, al_nth(2, Pta)),
                    K2,
                    xa_air_v_op_arg1(al_nth(0, al_nth(1, Rtj2))),
                    xa_air_v_op_arg1(al_nth(1, al_nth(1, Rtj2))),
                    al_nth(2, Rtj2),
                    al_nth(3, Rtj2),
                    Bmap,
                    Uc,
                    Icm,
                    Vbitsm,
                    Usarm,
                    Fixm
                ) =:= F1)) of
                true -> al_cons(1, Rtj2);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Verify bounds-check block `bt` (`lr = l.load i64 v 3; bc = (k < lr); br bc load_blk trap_bounds`) for exact index `k >= 0`.
% local
xa_be_wasm_dm_bounds_blk_p(Bt, V, K, J, Bmap, Uc) ->
    case ((Bt =:= nil orelse Bt =:= []) orelse
        al_pairp(xa_air_blk_params(Bt)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Bt), "handler")) orelse
        (not (xa_air_v_ninsts(xa_air_blk_insts(Bt)) =:= 2))) of
        true -> nil;
        false ->
            Bis = xa_air_blk_insts(Bt),
            B0 = xa_air_v_inst_at(Bis, 0),
            B1 = xa_air_v_inst_at(Bis, 1),
            Lr = xa_be_wasm_gd_dst(B0),
            Bc = xa_be_wasm_gd_dst(B1),
            A0 = xa_air_inst_args(B0),
            A1 = xa_air_inst_args(B1),
            Op1 = al_str(xa_air_inst_op(B1)),
            CmpOk = ((xa_list_len(A1) =:= 2) andalso
                ((((Op1 =:= "l.ult") orelse (Op1 =:= "l.lt")) andalso
                        (xa_air_v_op_tag(al_nth(0, A1)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(0, A1)) =:= K) andalso
                        (xa_air_v_op_tag(al_nth(1, A1)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, A1)) =:= Lr)) orelse
                    (((Op1 =:= "l.ugt") orelse (Op1 =:= "l.gt")) andalso
                        (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, A1)) =:= Lr) andalso
                        (xa_air_v_op_tag(al_nth(1, A1)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, A1)) =:= K)))),
            Btm = xa_air_blk_term(Bt),
            Bta = case ((not (Btm =:= nil orelse Btm =:= [])) andalso (al_str(xa_air_term_op(Btm)) =:= "br")) of
                true -> xa_air_term_args(Btm);
                false -> nil
            end,
            Lj1 = case ((xa_list_len(Bta) =:= 3) andalso
                al_null(al_nth(2, al_nth(1, Bta))) andalso
                al_null(al_nth(2, al_nth(2, Bta)))) of
                true -> xa_be_wasm_dm_load_jump(maps:get(al_nth(1, al_nth(1, Bta)), Bmap, nil), Uc);
                false -> nil
            end,
            Eb = case (Lj1 =:= nil orelse Lj1 =:= []) of
                true -> nil;
                false -> maps:get(al_nth(1, al_nth(2, Bta)), Bmap, nil)
            end,
            case al_truthy(Lr) of
                true ->
                    case al_truthy(Bc) of
                        true ->
                            case al_truthy(CmpOk) of
                                true ->
                                    ((maps:get(Lr, Uc, nil) =:= 1) andalso
                                        (maps:get(Bc, Uc, nil) =:= 1) andalso
                                        (al_str(xa_air_inst_op(B0)) =:= "l.load") andalso
                                        (xa_list_len(A0) =:= 3) andalso
                                        (xa_air_v_op_arg1(al_nth(0, A0)) =:= "i64") andalso
                                        (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(1, A0)) =:= V) andalso
                                        (xa_air_v_op_tag(al_nth(2, A0)) =:= 'imm-i') andalso
                                        (xa_air_v_op_arg1(al_nth(2, A0)) =:= 3) andalso
                                        (xa_air_v_op_tag(al_nth(0, Bta)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Bta)) =:= Bc) andalso
                                        (not (Lj1 =:= nil orelse Lj1 =:= [])) andalso
                                        (al_nth(0, Lj1) =:= V) andalso
                                        (al_nth(1, Lj1) =:= al_wrap((11 + al_wrap((8 * K))))) andalso
                                        (al_nth(2, Lj1) =:= J) andalso
                                        (not (Eb =:= nil orelse Eb =:= [])) andalso
                                        al_null(xa_air_blk_params(Eb)) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Eb), "handler"))) andalso
                                        (xa_air_v_ninsts(xa_air_blk_insts(Eb)) =:= 0) andalso
                                        (not al_null(xa_air_blk_term(Eb))) andalso
                                        (al_str(xa_air_term_op(xa_air_blk_term(Eb))) =:= "trap") andalso
                                        (xa_list_len(xa_air_term_args(xa_air_blk_term(Eb))) =:= 1) andalso
                                        (al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(xa_air_blk_term(Eb))))) =:= "bounds"));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Verify `b120 -> b152 -> {braw-nm, bc-nm}` raw-struct subtag dispatch on `sv`; return `braw-nm` or nil.
% local
xa_be_wasm_dm_raw_sub_chain(F1, Sv, BcNm, Bmap, Uc) ->
    M120 = xa_be_wasm_dm_eq_br(maps:get(F1, Bmap, nil), Sv, 120, Uc),
    case (M120 =:= nil orelse M120 =:= []) of
        true -> nil;
        false ->
            BrawNm = al_nth(1, M120),
            M152 = xa_be_wasm_dm_eq_br(maps:get(al_nth(2, M120), Bmap, nil), Sv, 152, Uc),
            case ((not (M152 =:= nil orelse M152 =:= [])) andalso
                (al_nth(1, M152) =:= BrawNm) andalso
                (al_nth(2, M152) =:= BcNm)) of
                true -> BrawNm;
                false -> nil
            end
    end.

%% Match full `tag==5 -> sub==104[/120/152] -> [bounds] -> load` vs `cold rt_b_vec_ref` / `rt_b_vec_len`; return `(list rnm args j nil)` or nil.
% local
xa_be_wasm_dm_match_tag5_vec(V, BsubNm, BcNm, Bmap, Uc, Icm) ->
    Rtj = xa_be_wasm_dm_rt_jump(maps:get(BcNm, Bmap, nil), Uc),
    Rnm = case (Rtj =:= nil orelse Rtj =:= []) of
        true -> "";
        false -> al_nth(0, Rtj)
    end,
    Ra = case (Rtj =:= nil orelse Rtj =:= []) of
        true -> nil;
        false -> al_nth(1, Rtj)
    end,
    J = case (Rtj =:= nil orelse Rtj =:= []) of
        true -> nil;
        false -> al_nth(2, Rtj)
    end,
    Bsub = maps:get(BsubNm, Bmap, nil),
    case ((Rtj =:= nil orelse Rtj =:= []) orelse
        (not al_null(al_nth(3, Rtj))) orelse
        (Bsub =:= nil orelse Bsub =:= []) orelse
        al_pairp(xa_air_blk_params(Bsub)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Bsub), "handler")) orelse
        (not (xa_air_v_ninsts(xa_air_blk_insts(Bsub)) =:= 3)) orelse
        al_null(xa_air_blk_term(Bsub)) orelse
        (not (al_str(xa_air_term_op(xa_air_blk_term(Bsub))) =:= "br")) orelse
        (not (is_list(Ra) andalso Ra =/= [])) orelse
        (not (xa_air_v_op_tag(al_car(Ra)) =:= var)) orelse
        (not (xa_air_v_op_arg1(al_car(Ra)) =:= V))) of
        true -> nil;
        false ->
            Is = xa_air_blk_insts(Bsub),
            Ta = xa_air_term_args(xa_air_blk_term(Bsub)),
            I0 = xa_air_v_inst_at(Is, 0),
            I1 = xa_air_v_inst_at(Is, 1),
            I2 = xa_air_v_inst_at(Is, 2),
            Hv = xa_be_wasm_gd_dst(I0),
            Sv = xa_be_wasm_gd_dst(I1),
            C1 = xa_be_wasm_gd_dst(I2),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            A2 = xa_air_inst_args(I2),
            OkHdr = case al_truthy(Hv) of
                true ->
                    case al_truthy(Sv) of
                        true ->
                            case al_truthy(C1) of
                                true ->
                                    ((maps:get(C1, Uc, nil) =:= 1) andalso
                                        (al_str(xa_air_inst_op(I0)) =:= "l.load") andalso
                                        (xa_list_len(A0) =:= 3) andalso
                                        (xa_air_v_op_arg1(al_nth(0, A0)) =:= "i64") andalso
                                        (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(1, A0)) =:= V) andalso
                                        (xa_air_v_op_tag(al_nth(2, A0)) =:= 'imm-i') andalso
                                        (xa_air_v_op_arg1(al_nth(2, A0)) =:= -5) andalso
                                        (al_str(xa_air_inst_op(I1)) =:= "l.and") andalso
                                        (xa_list_len(A1) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, A1)) =:= Hv) andalso
                                        (xa_air_v_op_tag(al_nth(1, A1)) =:= 'imm-i') andalso
                                        (xa_air_v_op_arg1(al_nth(1, A1)) =:= 248) andalso
                                        (al_str(xa_air_inst_op(I2)) =:= "l.eq") andalso
                                        (xa_list_len(A2) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, A2)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, A2)) =:= Sv) andalso
                                        (xa_air_v_op_tag(al_nth(1, A2)) =:= 'imm-i') andalso
                                        (xa_air_v_op_arg1(al_nth(1, A2)) =:= 104) andalso
                                        (xa_list_len(Ta) =:= 3) andalso
                                        (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Ta)) =:= C1) andalso
                                        al_null(al_nth(2, al_nth(1, Ta))) andalso
                                        al_null(al_nth(2, al_nth(2, Ta))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            T1 = case al_truthy(OkHdr) of
                true -> al_nth(1, al_nth(1, Ta));
                false -> nil
            end,
            F1 = case al_truthy(OkHdr) of
                true -> al_nth(1, al_nth(2, Ta));
                false -> nil
            end,
            case (not al_truthy(OkHdr)) of
                true -> nil;
                false -> case ((Rnm =:= "rt_b_vec_len") andalso
                    (xa_list_len(Ra) =:= 1) andalso
                    (maps:get(Hv, Uc, nil) =:= 2) andalso
                    (maps:get(Sv, Uc, nil) =:= 3)) of
                    true -> BrawNm = xa_be_wasm_dm_raw_sub_chain(F1, Sv, BcNm, Bmap, Uc),
                    case ((not (BrawNm =:= nil orelse BrawNm =:= [])) andalso
                        al_truthy(xa_be_wasm_dm_veclen_arms_p(maps:get(T1, Bmap, nil), maps:get(BrawNm, Bmap, nil), V, Hv, J, Uc))) of
                        true -> Rtj;
                        false -> nil
                    end;
                    false -> case ((Rnm =:= "rt_b_vec_ref") andalso
                        (xa_list_len(Ra) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(1, Ra)) =:= var)) of
                        true -> K0 = maps:get(xa_air_v_op_arg1(al_nth(1, Ra)), Icm, nil),
                        K = case ((not (K0 =:= nil orelse K0 =:= [])) andalso (K0 >= 0)) of
                            true -> K0;
                            false -> nil
                        end,
                        Bt = maps:get(T1, Bmap, nil),
                        Lj0 = case (K =:= nil orelse K =:= []) of
                            true -> nil;
                            false -> xa_be_wasm_dm_load_jump(Bt, Uc)
                        end,
                        TOk = case (not (K =:= nil orelse K =:= [])) of
                            true ->
                                case ((not (Lj0 =:= nil orelse Lj0 =:= [])) andalso
                                    (al_nth(0, Lj0) =:= V) andalso
                                    (al_nth(1, Lj0) =:= al_wrap((11 + al_wrap((8 * K))))) andalso
                                    (al_nth(2, Lj0) =:= J)) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_be_wasm_dm_bounds_blk_p(Bt, V, K, J, Bmap, Uc)
                                end;
                            false -> nil
                        end,
                        case (not al_truthy(TOk)) of
                            true -> nil;
                            false -> case ((F1 =:= BcNm) andalso (maps:get(Hv, Uc, nil) =:= 1) andalso (maps:get(Sv, Uc, nil) =:= 1)) of
                                true -> case (K =:= 1) of
                                    true -> ["rt_wasm_vref1", [al_car(Ra)], J, nil];
                                    false -> Rtj
                                end;
                                false -> case ((K =:= 0) andalso (maps:get(Hv, Uc, nil) =:= 1) andalso (maps:get(Sv, Uc, nil) =:= 3)) of
                                    true -> BrawNm_1 = xa_be_wasm_dm_raw_sub_chain(F1, Sv, BcNm, Bmap, Uc),
                                    Ljr = case (BrawNm_1 =:= nil orelse BrawNm_1 =:= []) of
                                        true -> nil;
                                        false -> xa_be_wasm_dm_load_jump(maps:get(BrawNm_1, Bmap, nil), Uc)
                                    end,
                                    case ((not (Ljr =:= nil orelse Ljr =:= [])) andalso
                                        (al_nth(0, Ljr) =:= V) andalso
                                        (al_nth(1, Ljr) =:= 3) andalso
                                        (al_nth(2, Ljr) =:= J)) of
                                        true -> Rtj;
                                        false -> nil
                                    end;
                                    false -> nil
                                end
                            end
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Prefix length before `cn`: drops a trailing single-use `(= (cn b1) (l.eq sv 104))` left by AIR-L local-b1 GVN.
% local
xa_be_wasm_dm_trim_cn(Insts, Ni, Cn, Uc) ->
    case ((Ni >= 1) andalso
        (xa_be_wasm_gd_dst(xa_air_v_inst_at(Insts, al_wrap((Ni - 1)))) =:= Cn) andalso
        (maps:get(Cn, Uc, nil) =:= 1)) of
        true -> al_wrap((Ni - 1));
        false -> Ni
    end.

%% Construct rewritten block ending with `(= (rv val) (call.rt (sym rnm) args...))` and `(jump (blk-ref j (rv . extra)))`.
% local
xa_be_wasm_dm_mk_blk(B, P0, Rv, Rnm, Args, J, Ex, Tsrc) ->
    P1 = al_cons(xa_air_mk_inst([[Rv, "val"]], "call.rt", al_cons(['imm-sym', Rnm], Args), nil, Tsrc, nil), P0),
    xa_air_mk_blk(
        xa_air_blk_id(B),
        xa_air_blk_name(B),
        xa_air_blk_params(B),
        xa_air_list_to_vec(lists:reverse(P1)),
        xa_air_mk_term("jump", [['blk-ref', J, al_cons([var, Rv], Ex)]], Tsrc, nil),
        xa_air_blk_attrs(B)
    ).

%% Pass 1 of diamond outlining: collapse fast `vref`/`vref0`, full `vec-ref`/`vec-len`, and `strbuf-push-*` diamonds.
% local
xa_be_wasm_dm_pass1(Blks, Bi, Nb, Bmap, Uc, Icm, S104m, Vbitsm, Usarm, Fixm, Vt, Nid, Acc) ->
    case (Bi >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Vt, Nid];
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            Ni = xa_air_v_ninsts(Insts),
            Tm = xa_air_blk_term(B),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            BrOk = ((xa_list_len(Ta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                al_null(al_nth(2, al_nth(1, Ta))) andalso
                al_null(al_nth(2, al_nth(2, Ta)))),
            Cn = case al_truthy(BrOk) of
                true -> xa_air_v_op_arg1(al_nth(0, Ta));
                false -> nil
            end,
            T1 = case al_truthy(BrOk) of
                true -> al_nth(1, al_nth(1, Ta));
                false -> nil
            end,
            F1 = case al_truthy(BrOk) of
                true -> al_nth(1, al_nth(2, Ta));
                false -> nil
            end,
            Tsrc = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_src(Tm)
            end,
            Sbm = case al_truthy(BrOk) of
                true -> xa_be_wasm_dm_match_sbpush(Insts, Ni, Cn, T1, F1, Bmap, Uc, Icm, Vbitsm, Usarm, Fixm);
                false -> nil
            end,
            Tt = case (al_truthy(BrOk) andalso (Sbm =:= nil orelse Sbm =:= [])) of
                true -> xa_be_wasm_gd_tag_tail(Insts, Ni);
                false -> nil
            end,
            T5m = case ((not (Tt =:= nil orelse Tt =:= [])) andalso
                (al_nth(3, Tt) =:= Cn) andalso
                (al_nth(4, Tt) =:= 5)) of
                true -> xa_be_wasm_dm_match_tag5_vec(al_nth(0, Tt), T1, F1, Bmap, Uc, Icm);
                false -> nil
            end,
            Lj1 = case (al_truthy(BrOk) andalso
                (Sbm =:= nil orelse Sbm =:= []) andalso
                (T5m =:= nil orelse T5m =:= [])) of
                true -> xa_be_wasm_dm_load_jump(maps:get(T1, Bmap, nil), Uc);
                false -> nil
            end,
            Rtj = case (not (Lj1 =:= nil orelse Lj1 =:= [])) of
                true -> xa_be_wasm_dm_rt_jump(maps:get(F1, Bmap, nil), Uc);
                false -> nil
            end,
            Lj2 = case ((not (Lj1 =:= nil orelse Lj1 =:= [])) andalso (Rtj =:= nil orelse Rtj =:= [])) of
                true -> xa_be_wasm_dm_load_jump(maps:get(F1, Bmap, nil), Uc);
                false -> nil
            end,
            Fr = xa_be_wasm_gd_fresh("__wdm_", Vt, Uc, Nid),
            Rv = al_car(Fr),
            Nid1 = al_cdr(Fr),
            case (not (Sbm =:= nil orelse Sbm =:= [])) of
                true -> xa_be_wasm_dm_pass1(
                    Blks,
                    al_wrap((Bi + 1)),
                    Nb,
                    Bmap,
                    Uc,
                    Icm,
                    S104m,
                    Vbitsm,
                    Usarm,
                    Fixm,
                    al_put(Vt, Rv, [Rv, "val", nil]),
                    Nid1,
                    al_cons(xa_be_wasm_dm_mk_blk(
                        B,
                        xa_be_wasm_gd_prefix_rev(Insts, 0, al_wrap((Ni - al_nth(0, Sbm))), nil),
                        Rv,
                        al_nth(1, Sbm),
                        al_nth(2, Sbm),
                        al_nth(3, Sbm),
                        al_nth(4, Sbm),
                        Tsrc
                    ), Acc)
                );
                false -> case (not (T5m =:= nil orelse T5m =:= [])) of
                    true -> P0 = xa_be_wasm_gd_keep_tail(
                        Insts,
                        Ni,
                        al_nth(1, Tt),
                        al_nth(2, Tt),
                        al_nth(3, Tt),
                        Uc,
                        xa_be_wasm_gd_prefix_rev(Insts, 0, al_wrap((Ni - 3)), nil)
                    ),
                    xa_be_wasm_dm_pass1(
                        Blks,
                        al_wrap((Bi + 1)),
                        Nb,
                        Bmap,
                        Uc,
                        Icm,
                        S104m,
                        Vbitsm,
                        Usarm,
                        Fixm,
                        al_put(Vt, Rv, [Rv, "val", nil]),
                        Nid1,
                        al_cons(xa_be_wasm_dm_mk_blk(B, P0, Rv, al_nth(0, T5m), al_nth(1, T5m), al_nth(2, T5m), nil, Tsrc), Acc)
                    );
                    false -> case ((not (Lj1 =:= nil orelse Lj1 =:= [])) andalso
                        (not (Rtj =:= nil orelse Rtj =:= [])) andalso
                        al_null(al_nth(3, Rtj)) andalso
                        (maps:get(Cn, S104m, nil) =:= al_nth(0, Lj1)) andalso
                        (al_nth(0, Rtj) =:= "rt_b_vec_ref") andalso
                        (xa_list_len(al_nth(1, Rtj)) =:= 2) andalso
                        (xa_air_v_op_tag(al_car(al_nth(1, Rtj))) =:= var) andalso
                        (xa_air_v_op_arg1(al_car(al_nth(1, Rtj))) =:= al_nth(0, Lj1)) andalso
                        (al_nth(2, Rtj) =:= al_nth(2, Lj1)) andalso
                        (xa_air_v_op_tag(al_nth(1, al_nth(1, Rtj))) =:= var) andalso
                        al_truthy(begin
                            K = maps:get(xa_air_v_op_arg1(al_nth(1, al_nth(1, Rtj))), Icm, nil),
                            ((not (K =:= nil orelse K =:= [])) andalso
                                (K >= 1) andalso
                                (al_nth(1, Lj1) =:= al_wrap((11 + al_wrap((8 * K))))))
                        end)) of
                        true -> K_1 = maps:get(xa_air_v_op_arg1(al_nth(1, al_nth(1, Rtj))), Icm, nil),
                        xa_be_wasm_dm_pass1(
                            Blks,
                            al_wrap((Bi + 1)),
                            Nb,
                            Bmap,
                            Uc,
                            Icm,
                            S104m,
                            Vbitsm,
                            Usarm,
                            Fixm,
                            al_put(Vt, Rv, [Rv, "val", nil]),
                            Nid1,
                            al_cons(xa_be_wasm_dm_mk_blk(
                                B,
                                xa_be_wasm_gd_prefix_rev(Insts, 0, xa_be_wasm_dm_trim_cn(Insts, Ni, Cn, Uc), nil),
                                Rv,
                                case (K_1 =:= 1) of
                                    true -> "rt_wasm_vref1";
                                    false -> "rt_b_vec_ref"
                                end,
                                case (K_1 =:= 1) of
                                    true -> [al_car(al_nth(1, Rtj))];
                                    false -> al_nth(1, Rtj)
                                end,
                                al_nth(2, Lj1),
                                nil,
                                Tsrc
                            ), Acc)
                        );
                        false -> case ((not (Lj1 =:= nil orelse Lj1 =:= [])) andalso
                            (not (Lj2 =:= nil orelse Lj2 =:= [])) andalso
                            (al_nth(0, Lj1) =:= maps:get(Cn, S104m, nil)) andalso
                            (al_nth(0, Lj2) =:= al_nth(0, Lj1)) andalso
                            (al_nth(2, Lj1) =:= al_nth(2, Lj2)) andalso
                            (al_nth(1, Lj1) =:= 11) andalso
                            (al_nth(1, Lj2) =:= 3)) of
                            true -> xa_be_wasm_dm_pass1(
                                Blks,
                                al_wrap((Bi + 1)),
                                Nb,
                                Bmap,
                                Uc,
                                Icm,
                                S104m,
                                Vbitsm,
                                Usarm,
                                Fixm,
                                al_put(Vt, Rv, [Rv, "val", nil]),
                                Nid1,
                                al_cons(xa_be_wasm_dm_mk_blk(
                                    B,
                                    xa_be_wasm_gd_prefix_rev(Insts, 0, xa_be_wasm_dm_trim_cn(Insts, Ni, Cn, Uc), nil),
                                    Rv,
                                    "rt_wasm_vref0",
                                    [[var, al_nth(0, Lj1)]],
                                    al_nth(2, Lj1),
                                    nil,
                                    Tsrc
                                ), Acc)
                            );
                            false -> xa_be_wasm_dm_pass1(
                                Blks,
                                al_wrap((Bi + 1)),
                                Nb,
                                Bmap,
                                Uc,
                                Icm,
                                S104m,
                                Vbitsm,
                                Usarm,
                                Fixm,
                                Vt,
                                Nid,
                                al_cons(B, Acc)
                            )
                        end
                    end
                end
            end
    end.

%% Pass 2 of diamond outlining: collapse known-vec `sub == 104` `vec-len` diamonds once `is104` has no external uses.
% local
xa_be_wasm_dm_pass2(Blks, Bi, Nb, Entry, Bmap, Uc, InCnt, Vt, Nid, Acc) ->
    case (Bi >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Vt, Nid];
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            Ni = xa_air_v_ninsts(Insts),
            Tm = xa_air_blk_term(B),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            Hit = case ((Ni >= 3) andalso
                (xa_list_len(Ta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                al_null(al_nth(2, al_nth(1, Ta))) andalso
                al_null(al_nth(2, al_nth(2, Ta)))) of
                true ->
                    I0 = xa_air_v_inst_at(Insts, al_wrap((Ni - 3))),
                    I1 = xa_air_v_inst_at(Insts, al_wrap((Ni - 2))),
                    I2 = xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
                    Hv = xa_be_wasm_gd_dst(I0),
                    Sv = xa_be_wasm_gd_dst(I1),
                    C1 = xa_be_wasm_gd_dst(I2),
                    A0 = xa_air_inst_args(I0),
                    A1 = xa_air_inst_args(I1),
                    A2 = xa_air_inst_args(I2),
                    BrawNm = al_nth(1, al_nth(2, Ta)),
                    B104 = maps:get(al_nth(1, al_nth(1, Ta)), Bmap, nil),
                    Braw = maps:get(BrawNm, Bmap, nil),
                    J = case ((not (B104 =:= nil orelse B104 =:= [])) andalso
                        (not al_null(xa_air_blk_term(B104))) andalso
                        (al_str(xa_air_term_op(xa_air_blk_term(B104))) =:= "jump")) of
                        true -> al_nth(1, al_car(xa_air_term_args(xa_air_blk_term(B104))));
                        false -> nil
                    end,
                    case (al_truthy(Hv) andalso
                        al_truthy(Sv) andalso
                        al_truthy(C1) andalso
                        al_truthy(J) andalso
                        (xa_air_v_op_arg1(al_nth(0, Ta)) =:= C1) andalso
                        (not (BrawNm =:= Entry)) andalso
                        (maps:get(BrawNm, InCnt, nil) =:= 1) andalso
                        (maps:get(Hv, Uc, nil) =:= 2) andalso
                        (maps:get(Sv, Uc, nil) =:= 1) andalso
                        (maps:get(C1, Uc, nil) =:= 1) andalso
                        (al_str(xa_air_inst_op(I0)) =:= "l.load") andalso
                        (xa_list_len(A0) =:= 3) andalso
                        (xa_air_v_op_arg1(al_nth(0, A0)) =:= "i64") andalso
                        (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(2, A0)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(2, A0)) =:= -5) andalso
                        (al_str(xa_air_inst_op(I1)) =:= "l.and") andalso
                        (xa_list_len(A1) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, A1)) =:= Hv) andalso
                        (xa_air_v_op_tag(al_nth(1, A1)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, A1)) =:= 248) andalso
                        (al_str(xa_air_inst_op(I2)) =:= "l.eq") andalso
                        (xa_list_len(A2) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, A2)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, A2)) =:= Sv) andalso
                        (xa_air_v_op_tag(al_nth(1, A2)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, A2)) =:= 104) andalso
                        al_truthy(xa_be_wasm_dm_veclen_arms_p(B104, Braw, xa_air_v_op_arg1(al_nth(1, A0)), Hv, J, Uc))) of
                        true -> al_cons(xa_air_v_op_arg1(al_nth(1, A0)), J);
                        false -> nil
                    end;
                false -> nil
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true ->
                    Fr = xa_be_wasm_gd_fresh("__wdm_", Vt, Uc, Nid),
                    Rv = al_car(Fr),
                    xa_be_wasm_dm_pass2(
                        Blks,
                        al_wrap((Bi + 1)),
                        Nb,
                        Entry,
                        Bmap,
                        Uc,
                        InCnt,
                        al_put(Vt, Rv, [Rv, "val", nil]),
                        al_cdr(Fr),
                        al_cons(xa_be_wasm_dm_mk_blk(
                            B,
                            xa_be_wasm_gd_prefix_rev(Insts, 0, al_wrap((Ni - 3)), nil),
                            Rv,
                            "rt_b_vec_len",
                            [[var, al_car(Hit)]],
                            al_cdr(Hit),
                            nil,
                            xa_air_term_src(Tm)
                        ), Acc)
                    );
                false -> xa_be_wasm_dm_pass2(Blks, al_wrap((Bi + 1)), Nb, Entry, Bmap, Uc, InCnt, Vt, Nid, al_cons(B, Acc))
            end
    end.

%% Apply compact Wasm32 fast/slow diamond outlining across all functions in `fns`.
xa_be_wasm_diet_diamonds_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Blks0 = xa_air_fn_blocks(Fn),
            Nb = xa_air_v_nblks(Blks0),
            xa_be_wasm_diet_diamonds_fns(
                al_cdr(Fns),
                al_cons(case (Nb =< 1) of
                    true -> Fn;
                    false ->
                        Sc0 = xa_be_wasm_gd_scan_blks(Blks0, 0, Nb, #{}, #{}),
                        Dm0 = xa_be_wasm_dm_scan_blks(Blks0, 0, Nb, #{}, #{}, #{}, #{}, #{}, #{}, #{}),
                        Vt0 = begin
                            V = xa_air_fn_valtbl(Fn),
                            case (V =:= nil orelse V =:= []) of
                                true -> #{};
                                false -> V
                            end
                        end,
                        R1 = xa_be_wasm_dm_pass1(
                            Blks0,
                            0,
                            Nb,
                            al_car(Sc0),
                            al_cdr(Sc0),
                            al_nth(0, Dm0),
                            al_nth(3, Dm0),
                            al_nth(4, Dm0),
                            al_nth(5, Dm0),
                            al_nth(6, Dm0),
                            Vt0,
                            0,
                            nil
                        ),
                        Blks1 = al_nth(0, R1),
                        Sc1 = xa_be_wasm_gd_scan_blks(Blks1, 0, Nb, #{}, #{}),
                        In1 = xa_be_wasm_gd_pred_counts(Blks1, 0, Nb, #{}),
                        Entry = xa_air_blk_name(xa_air_v_blk_at(Blks1, 0)),
                        R2 = xa_be_wasm_dm_pass2(
                            Blks1,
                            0,
                            Nb,
                            Entry,
                            al_car(Sc1),
                            al_cdr(Sc1),
                            In1,
                            al_nth(1, R1),
                            al_nth(2, R1),
                            nil
                        ),
                        xa_air_mk_fn(
                            xa_air_fn_name(Fn),
                            xa_air_fn_params(Fn),
                            xa_air_fn_rets(Fn),
                            xa_air_fn_effects(Fn),
                            xa_air_fn_caps(Fn),
                            al_nth(0, R2),
                            al_nth(1, R2),
                            xa_air_fn_valord(Fn),
                            xa_air_fn_blkidx(Fn),
                            xa_air_fn_attrs(Fn)
                        )
                end, Acc)
            )
    end.

%% Merge linear jump chain starting from `head-b` (currently at `cur-b`) into `(cons merged-blk consumed-set)`.
% local
xa_be_wasm_gd_merge_chain(HeadB, CurB, Entry, Bmap, InCnt, Emitted, Consumed, Irev) ->
    Tm = xa_air_blk_term(CurB),
    Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "jump")) of
        true -> xa_air_term_args(Tm);
        false -> nil
    end,
    Tn = case ((xa_list_len(Ta) =:= 1) andalso
        (al_car(al_car(Ta)) =:= 'blk-ref') andalso
        al_null(al_nth(2, al_car(Ta)))) of
        true -> al_nth(1, al_car(Ta));
        false -> nil
    end,
    Tb = case ((not (Tn =:= nil orelse Tn =:= [])) andalso
        (not (Tn =:= Entry)) andalso
        (not (Tn =:= xa_air_blk_name(CurB))) andalso
        (not (Tn =:= xa_air_blk_name(HeadB))) andalso
        al_null(maps:get(Tn, Emitted, nil)) andalso
        al_null(maps:get(Tn, Consumed, nil)) andalso
        (maps:get(Tn, InCnt, nil) =:= 1)) of
        true -> maps:get(Tn, Bmap, nil);
        false -> nil
    end,
    case ((not (Tb =:= nil orelse Tb =:= [])) andalso
        al_null(xa_air_blk_params(Tb)) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Tb), "handler")))) of
        true ->
            Tis = xa_air_blk_insts(Tb),
            Irev1 = xa_be_wasm_gd_prefix_rev(Tis, 0, xa_air_v_ninsts(Tis), Irev),
            xa_be_wasm_gd_merge_chain(HeadB, Tb, Entry, Bmap, InCnt, Emitted, al_put(Consumed, Tn, true), Irev1);
        false ->
            al_cons(xa_air_mk_blk(
    xa_air_blk_id(HeadB),
    xa_air_blk_name(HeadB),
    xa_air_blk_params(HeadB),
    xa_air_list_to_vec(lists:reverse(Irev)),
    Tm,
    xa_air_blk_attrs(HeadB)
), Consumed)
    end.

%% Filter `blks[bi..nb-1]` to reachable non-consumed blocks and merge single-predecessor jump chains.
xa_be_wasm_gd_prune_merge(Blks, Bi, Nb, Entry, Reach, Bmap, InCnt, Emitted, Consumed, Acc) ->
    case (Bi >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Bn = xa_air_blk_name(B),
            case (al_null(maps:get(Bn, Reach, nil)) orelse (not al_null(maps:get(Bn, Consumed, nil)))) of
                true ->
                    xa_be_wasm_gd_prune_merge(
                        Blks,
                        al_wrap((Bi + 1)),
                        Nb,
                        Entry,
                        Reach,
                        Bmap,
                        InCnt,
                        Emitted,
                        Consumed,
                        Acc
                    );
                false ->
                    Is = xa_air_blk_insts(B),
                    Pr = xa_be_wasm_gd_merge_chain(
                        B,
                        B,
                        Entry,
                        Bmap,
                        InCnt,
                        al_put(Emitted, Bn, true),
                        Consumed,
                        xa_be_wasm_gd_prefix_rev(Is, 0, xa_air_v_ninsts(Is), nil)
                    ),
                    xa_be_wasm_gd_prune_merge(
                        Blks,
                        al_wrap((Bi + 1)),
                        Nb,
                        Entry,
                        Reach,
                        Bmap,
                        InCnt,
                        al_put(Emitted, Bn, true),
                        al_cdr(Pr),
                        al_cons(al_car(Pr), Acc)
                    )
            end
    end.

%% True when no other loop header in `hs` lies strictly inside `(lh, le]`.
xa_be_wasm_lh_innermost_p(Hs, Lh, Le) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> true;
        false -> case ((al_car(Hs) > Lh) andalso (al_car(Hs) =< Le)) of
            true -> nil;
            false -> xa_be_wasm_lh_innermost_p(al_cdr(Hs), Lh, Le)
        end
    end.

%% Try to match a fused 2x128-bit `v.load`/`v.store` pair at `(bi, ii)` against loop counter `iv-nm`, updating `cands`.
xa_be_wasm_lh_match_vpair(Insts, Ii, N, Bi, IsBody, IvNm, Defs, Hpm, InvMap, Valtbl, Aff, Sar3, VpPos, Cands) ->
    Key = al_wrap((al_wrap((Bi * 4294967296)) + Ii)),
    case ((al_wrap((Ii + 1)) >= N) orelse
        (VpPos =:= nil orelse VpPos =:= []) orelse
        al_null(maps:get(Key, VpPos, nil))) of
        true -> nil;
        false ->
            Ins0 = xa_air_v_inst_at(Insts, Ii),
            Ins1 = xa_air_v_inst_at(Insts, al_wrap((Ii + 1))),
            Op0 = al_str(xa_air_inst_op(Ins0)),
            Op1 = al_str(xa_air_inst_op(Ins1)),
            case (not ((Op0 =:= Op1) andalso ((Op0 =:= "v.load") orelse (Op0 =:= "v.store")))) of
                true -> nil;
                false ->
                    A0 = xa_air_inst_args(Ins0),
                    A1 = xa_air_inst_args(Ins1),
                    Bop0 = al_nth(1, A0),
                    Oop0 = al_nth(2, A0),
                    Bop1 = al_nth(1, A1),
                    Oop1 = al_nth(2, A1),
                    V128Ok = case (Op0 =:= "v.load") of
                        true ->
                            case al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins0))))) of
                                true ->
                                    xa_be_wasm_v128_ty_p(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins1))));
                                false -> nil
                            end;
                        false ->
                            case al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_op_type(al_nth(3, A0), Valtbl))) of
                                true ->
                                    xa_be_wasm_v128_ty_p(xa_air_v_op_type(al_nth(3, A1), Valtbl));
                                false -> nil
                            end
                    end,
                    case (not (al_truthy(V128Ok) andalso
                        (Bop0 =:= Bop1) andalso
                        (xa_air_v_op_tag(Bop0) =:= var) andalso
                        (xa_air_v_op_tag(Oop0) =:= var) andalso
                        (xa_air_v_op_tag(Oop1) =:= var))) of
                        true -> nil;
                        false ->
                            Bsym = xa_air_v_op_arg1(Bop0),
                            Bnm = al_str(Bsym),
                            Onm0 = al_str(xa_air_v_op_arg1(Oop0)),
                            Onm1 = al_str(xa_air_v_op_arg1(Oop1)),
                            M0 = xa_be_wasm_lh_match_idx(Onm0, 1, 0, IvNm, Aff, Sar3),
                            M1 = xa_be_wasm_lh_match_idx(Onm1, 1, 0, IvNm, Aff, Sar3),
                            case ((not (M0 =:= nil orelse M0 =:= [])) andalso
                                (not (M1 =:= nil orelse M1 =:= [])) andalso
                                (al_car(M0) == al_car(M1)) andalso
                                (al_cdr(M1) == (al_cdr(M0) + 16)) andalso
                                al_truthy(xa_be_wasm_lh_inv_p(Bnm, Defs, Hpm, InvMap))) of
                                true ->
                                    Sh = al_car(M0),
                                    K = al_cdr(M0),
                                    E = (K + 32),
                                    Ck = (Bnm ++ (bytes_byte(0) ++ ("1:" ++ al_str(Sh)))),
                                    Prev = maps:get(Ck, Cands, nil),
                                    Ent = case (Prev =:= nil orelse Prev =:= []) of
                                        true -> [Bsym, 1, Sh, K, E, nil, IsBody, [Key]];
                                        false ->
                                            [
                                                Bsym,
                                                1,
                                                Sh,
                                                case (K < al_nth(3, Prev)) of
                                                    true -> K;
                                                    false -> al_nth(3, Prev)
                                                end,
                                                case (E > al_nth(4, Prev)) of
                                                    true -> E;
                                                    false -> al_nth(4, Prev)
                                                end,
                                                al_nth(5, Prev),
                                                case al_nth(6, Prev) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsBody end,
                                                al_cons(Key, al_nth(7, Prev))
                                            ]
                                    end,
                                    al_put(Cands, Ck, Ent);
                                false -> nil
                            end
                    end
            end
    end.

%% Collect all eligible `l.loadx`/`l.storex`/32B-`vpair` candidates across blocks `bi..le` for guarded hoisting.
xa_be_wasm_lh_collect_all_blks(Blks, Bi, Le, IvNm, Defs, Hpm, InvMap, Valtbl, Aff, Sar3, VpPos, Cands) ->
    case (Bi > Le) of
        true -> Cands;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            C2 = xa_be_wasm_lh_collect_insts(
                Insts,
                0,
                xa_air_v_ninsts(Insts),
                Bi,
                true,
                IvNm,
                Defs,
                Hpm,
                InvMap,
                Valtbl,
                Aff,
                Sar3,
                VpPos,
                Cands
            ),
            xa_be_wasm_lh_collect_all_blks(
                Blks,
                al_wrap((Bi + 1)),
                Le,
                IvNm,
                Defs,
                Hpm,
                InvMap,
                Valtbl,
                Aff,
                Sar3,
                VpPos,
                C2
            )
    end.

%% Commit valid candidate spans from `cands` into `(list skip vp-skip hoist-list)` for a loop.
xa_be_wasm_lh_commit_v(Cks, Cands, IvSym, LimOp, Step, LeP, Skip, VpSkip, Hacc) ->
    case (Cks =:= nil orelse Cks =:= []) of
        true -> [Skip, VpSkip, Hacc];
        false ->
            E = maps:get(al_car(Cks), Cands, nil),
            Lo = al_nth(3, E),
            Hi = al_nth(4, E),
            case (al_truthy(al_nth(6, E)) andalso
                (Lo >= -2147483648) andalso
                (Hi =< 2147483647) andalso
                ((Hi - Lo) =< 4096) andalso
                (Hi > Lo)) of
                true ->
                    xa_be_wasm_lh_commit_v(
                        al_cdr(Cks),
                        Cands,
                        IvSym,
                        LimOp,
                        Step,
                        LeP,
                        xa_be_wasm_lh_mark_skip(al_nth(5, E), Skip),
                        xa_be_wasm_lh_mark_skip(al_nth(7, E), VpSkip),
                        al_cons([al_nth(0, E), IvSym, LimOp, al_nth(1, E), al_nth(2, E), Step, Lo, Hi, LeP], Hacc)
                    );
                false -> xa_be_wasm_lh_commit_v(al_cdr(Cks), Cands, IvSym, LimOp, Step, LeP, Skip, VpSkip, Hacc)
            end
    end.

%% Plan Mode 1 (trapping preheader) or Mode 2 (non-trapping guarded fast/slow split) hoisting for one validated loop.
xa_be_wasm_lh_plan_loop(Blks, Lh, Le, BodyBi, Bidx, AllHs, IvSym, IvNm, LimNorm, Step, LeP, TrapOk, Ninsts, Defs, Hpm, InvMap, Valtbl, Aff, Sar3, VpPos, Skip, VpSkip, Lhoist, Ghoist) ->
    Cm1 = case al_truthy(TrapOk) of
        true ->
            C1 = xa_be_wasm_lh_collect_chain(
                Blks,
                BodyBi,
                Lh,
                Le,
                Bidx,
                IvNm,
                Defs,
                Hpm,
                InvMap,
                Valtbl,
                Aff,
                xa_be_wasm_lh_sar3_zero(maps:keys(Sar3), Sar3, #{}),
                VpPos,
                #{}
            ),
            xa_be_wasm_lh_commit_v(maps:keys(C1), C1, IvSym, LimNorm, Step, LeP, Skip, VpSkip, nil);
        false -> nil
    end,
    case ((not (Cm1 =:= nil orelse Cm1 =:= [])) andalso (not al_null(al_nth(2, Cm1)))) of
        true -> [al_nth(0, Cm1), al_nth(1, Cm1), al_put(Lhoist, Lh, al_nth(2, Cm1)), Ghoist];
        false -> case (al_truthy(xa_be_wasm_lh_innermost_p(AllHs, Lh, Le)) andalso (Ninsts =< 80)) of
            true -> C2 = xa_be_wasm_lh_collect_all_blks(
                Blks,
                al_wrap((Lh + 1)),
                Le,
                IvNm,
                Defs,
                Hpm,
                InvMap,
                Valtbl,
                Aff,
                Sar3,
                VpPos,
                #{}
            ),
            Cm2 = xa_be_wasm_lh_commit_v(maps:keys(C2), C2, IvSym, LimNorm, Step, LeP, #{}, #{}, nil),
            case al_null(al_nth(2, Cm2)) of
                true -> [Skip, VpSkip, Lhoist, Ghoist];
                false -> [Skip, VpSkip, Lhoist, al_put(Ghoist, Lh, [al_nth(2, Cm2), al_nth(0, Cm2), al_nth(1, Cm2)])]
            end;
            false -> [Skip, VpSkip, Lhoist, Ghoist]
        end
    end.

%% Merge all keys `ks` from map `src` into map `dst` (with value `t`).
xa_be_wasm_lh_merge_map(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false ->
            K = al_car(Ks),
            xa_be_wasm_lh_merge_map(
                al_cdr(Ks),
                Src,
                case al_null(maps:get(K, Src, nil)) of
                    true -> Dst;
                    false -> al_put(Dst, K, true)
                end
            )
    end.

%% Emit non-trapping `oob_lo | oob_hi` check for one entry in `hlst` (`tb` holds precomputed `iv_max`).
% local
xa_be_wasm_ghoist_emit_one_chk(Ent, IvOp, Tb, Fx, Mc, Acc, FirstP) ->
    BaseOp = [var, al_nth(0, Ent)],
    Sc = al_nth(3, Ent),
    Sh = al_nth(4, Ent),
    Lo = al_nth(6, Ent),
    Span = (al_nth(7, Ent) - Lo),
    R0 = xa_be_wasm_op(BaseOp, 126, nil, Fx, Mc, Acc),
    R1 = xa_be_wasm_op(IvOp, 126, nil, Fx, al_cdr(R0), al_car(R0)),
    A1 = begin
        _Th1 = xa_be_wasm_lhoist_scale(Sc, Sh, al_car(R1)),
        _Th2 = xa_obj_wasm_op(124, _Th1),
        _Th3 = xa_obj_wasm_i64_const((Lo - 4096), _Th2),
        _Th4 = xa_obj_wasm_op(124, _Th3),
        xa_be_wasm_chk_limit_fx(Span, Fx, _Th4)
    end,
    A1b = case al_truthy(FirstP) of
        true -> A1;
        false -> xa_obj_wasm_op(114, A1)
    end,
    R2 = xa_be_wasm_op(BaseOp, 126, nil, Fx, al_cdr(R1), A1b),
    A2 = begin
        _Th1_1 = xa_obj_wasm_local_get(Tb, al_car(R2)),
        _Th2_1 = xa_be_wasm_lhoist_scale(Sc, Sh, _Th1_1),
        _Th3_1 = xa_obj_wasm_op(124, _Th2_1),
        _Th4_1 = xa_obj_wasm_i64_const((Lo - 4096), _Th3_1),
        _Th5 = xa_obj_wasm_op(124, _Th4_1),
        _Th6 = xa_be_wasm_chk_limit_fx(Span, Fx, _Th5),
        xa_obj_wasm_op(114, _Th6)
    end,
    al_cons(A2, al_cdr(R2)).

%% Emit OR-ed OOB checks for every hoisted span in `hlst`, leaving `0` iff all spans are in `[4096, g_memlim)`.
% local
xa_be_wasm_ghoist_emit_chks(Hlst, IvOp, Tb, Fx, Mc, Acc, FirstP) ->
    case (Hlst =:= nil orelse Hlst =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            R = xa_be_wasm_ghoist_emit_one_chk(al_car(Hlst), IvOp, Tb, Fx, Mc, Acc, FirstP),
            xa_be_wasm_ghoist_emit_chks(al_cdr(Hlst), IvOp, Tb, Fx, al_cdr(R), al_car(R), nil)
    end.

%% Emit non-trapping preheader boolean guard (`i32` 1 = all hoisted spans safe for fast loop, 0 = run slow fallback).
xa_be_wasm_ghoist_emit_guard(Hlst, Fx, Mc, Acc) ->
    E0 = al_car(Hlst),
    IvOp = [var, al_nth(1, E0)],
    LimOp = al_nth(2, E0),
    Step = al_nth(5, E0),
    LeP = al_nth(8, E0),
    IsImm = (xa_air_v_op_tag(LimOp) =:= 'imm-i'),
    Tb = maps:get("tb", Fx, nil),
    R0 = xa_be_wasm_op(IvOp, 126, nil, Fx, Mc, Acc),
    R1 = xa_be_wasm_op(LimOp, 126, nil, Fx, al_cdr(R0), al_car(R0)),
    A1 = xa_obj_wasm_op(
        case al_truthy(LeP) of
            true -> 87;
            false -> 83
        end,
        al_car(R1)
    ),
    R2 = xa_be_wasm_op(IvOp, 126, nil, Fx, al_cdr(R1), A1),
    A2 = begin
        _Th1 = al_car(R2),
        _Th2 = xa_obj_wasm_i64_const(-34359738368, _Th1),
        _Th3 = xa_obj_wasm_op(89, _Th2),
        xa_obj_wasm_op(113, _Th3)
    end,
    R3 = case al_truthy(IsImm) of
        true -> al_cons(A2, al_cdr(R2));
        false ->
            Rl = xa_be_wasm_op(LimOp, 126, nil, Fx, al_cdr(R2), A2),
            al_cons(begin
    _Th1_1 = al_car(Rl),
    _Th2_1 = xa_obj_wasm_i64_const(34359738368, _Th1_1),
    _Th3_1 = xa_obj_wasm_op(87, _Th2_1),
    xa_obj_wasm_op(113, _Th3_1)
end, al_cdr(Rl))
    end,
    AIf = xa_obj_wasm_if(127, al_car(R3)),
    Rmx = xa_be_wasm_lhoist_push_ivmax(IvOp, LimOp, Step, LeP, Fx, al_cdr(R3), AIf),
    Amx = xa_obj_wasm_local_set(Tb, al_car(Rmx)),
    Rc = xa_be_wasm_ghoist_emit_chks(Hlst, IvOp, Tb, Fx, al_cdr(Rmx), Amx, true),
    AEnd = begin
        _Th1_2 = al_car(Rc),
        _Th2_2 = xa_obj_wasm_op(69, _Th1_2),
        _Th3_2 = xa_obj_wasm_else(_Th2_2),
        _Th4 = xa_obj_wasm_i32_const(0, _Th3_2),
        xa_obj_wasm_end(_Th4)
    end,
    al_cons(AEnd, al_cdr(Rc)).

%% Emit blocks `cur..end-bi` inside an already-opened innermost `(loop 64)`, preserving `lstack` and `inlif`.
% local
xa_be_wasm_scfg_emit_range(Blks, Cur, HdrBi, EndBi, Nlbl, Inlif, Iskip, Lstack, Fx, Mc, Acc) ->
    case (Cur > EndBi) of
        true -> [Lstack, Acc, Mc];
        false -> case (not al_null(maps:get(Cur, Iskip, nil))) of
            true -> xa_be_wasm_scfg_emit_range(
                Blks,
                al_wrap((Cur + 1)),
                HdrBi,
                EndBi,
                Nlbl,
                Inlif,
                Iskip,
                Lstack,
                Fx,
                Mc,
                Acc
            );
            false -> CloseB = ((Cur > HdrBi) andalso
                (is_list(Lstack) andalso Lstack =/= []) andalso
                (al_car(al_car(Lstack)) =:= blk) andalso
                (al_cdr(al_car(Lstack)) =:= Cur)),
            _Chk = case ((Cur > HdrBi) andalso (not al_null(maps:get(Cur, Nlbl, nil))) andalso (not al_truthy(CloseB))) of
                true -> error("xa-be-wasm: misaligned structured block label in guarded loop");
                false -> true
            end,
            Ls1 = case al_truthy(CloseB) of
                true -> al_cdr(Lstack);
                false -> Lstack
            end,
            A1 = case al_truthy(CloseB) of
                true -> xa_obj_wasm_end(Acc);
                false -> Acc
            end,
            Fx1 = al_put(al_put(Fx, "lstack", Ls1), "cur-bi", Cur),
            Il = maps:get(Cur, Inlif, nil),
            R = case (Il =:= nil orelse Il =:= []) of
                true -> xa_be_wasm_emit_blk(xa_air_v_blk_at(Blks, Cur), Cur, Fx1, Mc, A1);
                false -> xa_be_wasm_scfg_emit_inlif(Blks, Cur, Il, Fx1, Mc, A1)
            end,
            xa_be_wasm_scfg_emit_range(
                Blks,
                al_wrap((Cur + 1)),
                HdrBi,
                EndBi,
                Nlbl,
                Inlif,
                Iskip,
                Ls1,
                Fx,
                al_cdr(R),
                al_car(R)
            )
        end
    end.

%% Emit one innermost `(loop 64 ... end)` for `bi..le` with label stack `ls-base` and function context `fx`.
%% Map `iv-nm` and all zero-offset affine copy aliases of `iv-nm` in `aff` to `tiv32` in `bm`.
% local
xa_be_wasm_hoist_iv_aliases(Ks, Aff, IvNm, Tiv32, Bm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Bm;
        false ->
            K = al_car(Ks),
            Ap = maps:get(K, Aff, nil),
            xa_be_wasm_hoist_iv_aliases(
                al_cdr(Ks),
                Aff,
                IvNm,
                Tiv32,
                case ((not (Ap =:= nil orelse Ap =:= [])) andalso (al_car(Ap) =:= IvNm) andalso (al_cdr(Ap) == 0)) of
                    true -> al_put(Bm, K, Tiv32);
                    false -> Bm
                end
            )
    end.

%% Hoist up to 2 unique loop-invariant base pointers from `hlst` into `tb32a`/`tb32b` before entering a fast loop.
% local
xa_be_wasm_hoist_b32_bases(Hlst, Slots, Bm, Fx, Mc, Acc) ->
    case ((Hlst =:= nil orelse Hlst =:= []) orelse (Slots =:= nil orelse Slots =:= [])) of
        true -> [Bm, Acc, Mc];
        false ->
            Bsym = al_nth(0, al_car(Hlst)),
            Bnm = al_str(Bsym),
            case (not al_null(maps:get(Bnm, Bm, nil))) of
                true -> xa_be_wasm_hoist_b32_bases(al_cdr(Hlst), Slots, Bm, Fx, Mc, Acc);
                false ->
                    R = xa_be_wasm_op([var, Bsym], 126, nil, Fx, Mc, Acc),
                    A1 = xa_obj_wasm_local_set(al_car(Slots), xa_obj_wasm_op(167, al_car(R))),
                    xa_be_wasm_hoist_b32_bases(
                        al_cdr(Hlst),
                        al_cdr(Slots),
                        al_put(Bm, Bnm, al_car(Slots)),
                        Fx,
                        al_cdr(R),
                        A1
                    )
            end
    end.

% local
xa_be_wasm_scfg_emit_inner_loop(Blks, Bi, Le, Nlbl, Stgts, Inlif, Iskip, LsBase, Fx, Mc, Acc, IvSym) ->
    Ls2 = al_cons(al_cons(loop, Bi), LsBase),
    A2 = xa_obj_wasm_loop(64, Acc),
    IvR = case ((not (IvSym =:= nil orelse IvSym =:= [])) andalso (not al_null(maps:get("tiv32", Fx, nil)))) of
        true ->
            R = xa_be_wasm_op([var, IvSym], 126, nil, Fx, Mc, A2),
            al_cons(xa_obj_wasm_local_set(maps:get("tiv32", Fx, nil), xa_obj_wasm_op(167, al_car(R))), al_cdr(R));
        false -> al_cons(A2, Mc)
    end,
    Opn = xa_be_wasm_scfg_open_blks(maps:get(Bi, Stgts, nil), Ls2, al_car(IvR)),
    Rr = xa_be_wasm_scfg_emit_range(
        Blks,
        Bi,
        Bi,
        Le,
        Nlbl,
        Inlif,
        Iskip,
        al_car(Opn),
        Fx,
        al_cdr(IvR),
        al_cdr(Opn)
    ),
    LsEnd = al_nth(0, Rr),
    case ((is_list(LsEnd) andalso LsEnd =/= []) andalso
        (al_car(al_car(LsEnd)) =:= loop) andalso
        (al_cdr(al_car(LsEnd)) =:= Bi)) of
        true -> al_cons(xa_obj_wasm_end(al_nth(1, Rr)), al_nth(2, Rr));
        false -> error("xa-be-wasm: misaligned inner loop close in guarded split")
    end.

%% Emit a Mode 2 non-trapping guarded fast/slow loop split for innermost loop `bi..le` and close any outer loops at `le`.
xa_be_wasm_scfg_emit_guarded_loop(Blks, Bi, Le, Lend, Nlbl, Stgts, Inlif, Iskip, Gh, Ls1, Fx, Mc, Acc) ->
    Hlst = al_nth(0, Gh),
    Fskip = al_nth(1, Gh),
    Fvp = al_nth(2, Gh),
    Gr = xa_be_wasm_ghoist_emit_guard(Hlst, Fx, Mc, Acc),
    LsIf = al_cons(al_cons(guard, Bi), Ls1),
    AIf = xa_obj_wasm_if(64, al_car(Gr)),
    Sk0 = begin
        S = maps:get("mchk-skip", Fx, nil),
        case (S =:= nil orelse S =:= []) of
            true -> #{};
            false -> S
        end
    end,
    SkFast = xa_be_wasm_lh_merge_map(maps:keys(Fskip), Fskip, Sk0),
    Vp0 = begin
        Sp = maps:get("mchk-span", Fx, nil),
        V = case (Sp =:= nil orelse Sp =:= []) of
            true -> nil;
            false -> maps:get("vp-skip", Sp, nil)
        end,
        case (V =:= nil orelse V =:= []) of
            true -> #{};
            false -> V
        end
    end,
    VpFast = xa_be_wasm_lh_merge_map(maps:keys(Fvp), Fvp, Vp0),
    CanB32 = (al_null(maps:get("b32-map", Fx, nil)) andalso
        (not al_null(maps:get("tb32a", Fx, nil))) andalso
        (is_list(Hlst) andalso Hlst =/= [])),
    Hb = case al_truthy(CanB32) of
        true ->
            xa_be_wasm_hoist_b32_bases(
                Hlst,
                [maps:get("tb32a", Fx, nil), maps:get("tb32b", Fx, nil)],
                #{},
                Fx,
                al_cdr(Gr),
                AIf
            );
        false -> [nil, AIf, al_cdr(Gr)]
    end,
    IvSym = case al_truthy(CanB32) of
        true -> al_nth(1, al_car(Hlst));
        false -> nil
    end,
    Aff0 = begin
        Sp_1 = maps:get("mchk-span", Fx, nil),
        case (Sp_1 =:= nil orelse Sp_1 =:= []) of
            true -> nil;
            false -> maps:get("aff", Sp_1, nil)
        end
    end,
    Bm1 = case (al_truthy(CanB32) andalso
        (not (IvSym =:= nil orelse IvSym =:= [])) andalso
        (not al_null(maps:get("tiv32", Fx, nil)))) of
        true ->
            Bm0 = al_put(al_nth(0, Hb), al_str(IvSym), maps:get("tiv32", Fx, nil)),
            case (Aff0 =:= nil orelse Aff0 =:= []) of
                true -> Bm0;
                false -> xa_be_wasm_hoist_iv_aliases(maps:keys(Aff0), Aff0, al_str(IvSym), maps:get("tiv32", Fx, nil), Bm0)
            end;
        false -> al_nth(0, Hb)
    end,
    FxFast0 = al_put(al_put(Fx, "mchk-skip", SkFast), "vp-skip", VpFast),
    FxFast = case (not (Bm1 =:= nil orelse Bm1 =:= [])) of
        true -> al_put(FxFast0, "b32-map", Bm1);
        false -> FxFast0
    end,
    SimdM = case (al_truthy(CanB32) andalso
        (not al_truthy(xa_be_wasm_o(Mc, "no-simd"))) andalso
        (not al_truthy(xa_be_wasm_o(Mc, "compact")))) of
        true -> xa_be_wasm_f64x2_match_dist(Blks, Bi, Le, IvSym, Bm1, FxFast);
        false -> nil
    end,
    PreR = case (SimdM =:= nil orelse SimdM =:= []) of
        true -> al_cons(al_nth(1, Hb), al_nth(2, Hb));
        false -> xa_be_wasm_emit_f64x2_dist_preloop(SimdM, FxFast, al_nth(2, Hb), al_nth(1, Hb))
    end,
    Rf = xa_be_wasm_scfg_emit_inner_loop(
        Blks,
        Bi,
        Le,
        Nlbl,
        Stgts,
        Inlif,
        Iskip,
        LsIf,
        FxFast,
        al_cdr(PreR),
        al_car(PreR),
        IvSym
    ),
    Rs = xa_be_wasm_scfg_emit_inner_loop(
        Blks,
        Bi,
        Le,
        Nlbl,
        Stgts,
        Inlif,
        Iskip,
        LsIf,
        Fx,
        al_cdr(Rf),
        xa_obj_wasm_else(al_car(Rf)),
        nil
    ),
    AEnd = xa_obj_wasm_end(al_car(Rs)),
    Cl = xa_be_wasm_scfg_close_loops(Le, Lend, Ls1, AEnd),
    [al_car(Cl), al_cdr(Cl), al_cdr(Rs)].

%% Compile one AIR-L fixture function with `mc` and type index `ti`, returning `(list ti locals body)`.
% local
xa_be_wasm_airl_fx_fn(Fn, Ti, Mc) ->
    Fx = xa_be_wasm_mk_fx(Fn, nil, nil, nil, Mc),
    R = xa_be_wasm_emit_body(Fn, Fx, Mc),
    Pv = xa_be_wasm_param_vts(xa_air_fn_params(Fn), nil),
    Rv = xa_be_wasm_res_vts(xa_air_fn_rets(Fn)),
    Pp = xa_obj_wasm_pp_body(
        lists:reverse(al_car(R)),
        xa_list_len(Pv),
        lists:reverse(maps:get("ltypes", Fx, nil)),
        Rv,
        0
    ),
    Rm = al_put(al_put(#{}, 0, 0), 1, 1),
    [Ti, al_nth(2, Pp), xa_obj_wasm_pp_fix(al_nth(0, Pp), Rm, al_nth(3, Pp), nil)].

%% Compile all AIR-L fixture functions `fs` starting at type `ti` / func `fi`, collecting types, bodies, exports, names.
% local
xa_be_wasm_airl_fx_loop(Fs, Ti, Fi, Mc, Tys, Fns, Exps, Nms) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> [lists:reverse(Tys), lists:reverse(Fns), lists:reverse(Exps), lists:reverse(Nms)];
        false ->
            Fn = al_car(Fs),
            Nm = al_str(xa_air_fn_name(Fn)),
            Pv = xa_be_wasm_param_vts(xa_air_fn_params(Fn), nil),
            Rv = xa_be_wasm_res_vts(xa_air_fn_rets(Fn)),
            xa_be_wasm_airl_fx_loop(
                al_cdr(Fs),
                al_wrap((Ti + 1)),
                al_wrap((Fi + 1)),
                Mc,
                al_cons([Pv, Rv], Tys),
                al_cons(xa_be_wasm_airl_fx_fn(Fn, Ti, Mc), Fns),
                al_cons([Nm, 0, Fi], Exps),
                al_cons(Nm, Nms)
            )
    end.

%% CLI entry (`--call xa-be-wasm-airl-fixture-cli -- IN.air OUT.wasm`) lowering an AIR-L module to a runnable `.wasm`.
% !caps: (!io !fs)
xa_be_wasm_airl_fixture_cli() ->
    Av = xa_obj_cli_after_dd(sys_argv()),
    Pr = xa_air_parse_str(read_file(al_nth(0, Av))),
    M = case al_truthy(xa_air_err_p(Pr)) of
        true -> error(al_cdr(Pr));
        false -> al_cdr(Pr)
    end,
    Chk = xa_air_verify_mod_opts(M, true),
    Fs = case al_truthy(al_car(Chk)) of
        true -> xa_air_mod_funcs(M);
        false -> error(xa_air_drv_join_errs(al_nth(1, Chk), ""))
    end,
    Infos = al_put(al_put(#{}, "rt_wasm_oob_trap", [0]), "rt_div_zero", [1]),
    Mc = al_put(al_put(al_put(#{}, "nogc", #{}), "fns", Infos), "wo", #{}),
    R = xa_be_wasm_airl_fx_loop(
        Fs,
        1,
        2,
        Mc,
        [[nil, nil]],
        nil,
        [["memory", 2, 0]],
        ["host:div0", "host:trap"]
    ),
    Bytes = xa_obj_wasm_emit(
        [
            al_cons(types, al_nth(0, R)),
            [imports | [["host", "trap", 0], ["host", "div0", 0]]],
            al_cons(funcs, al_nth(1, R)),
            [memory | [2, 2]],
            al_cons(globals, xa_be_wasm_globals(126976, 0, 0, #{})),
            al_cons(exports, al_nth(2, R)),
            al_cons(names, al_nth(3, R))
        ]
    ),
    xa_obj_write_file(al_nth(1, Av), Bytes),
    0.

%% Return the shadow-stack slot index of SSA destination `name` when slot-resident, or nil.
xa_be_wasm_slot_of(Name, Fx) ->
    Srm = maps:get("slot-res", Fx, nil),
    case (Srm =:= nil orelse Srm =:= []) of
        true -> nil;
        false -> maps:get(Name, Srm, nil)
    end.

%% Pre-push `local.get $tsb` ahead of a single-value producer targeting slot-resident slot `sk` (omitted for `__wasm_w<k>`).
xa_be_wasm_slot_pre(Sk, Fx, Acc) ->
    case ((Sk =:= nil orelse Sk =:= []) orelse (not al_null(xa_be_wasm_wslot_id(Sk, Fx)))) of
        true -> Acc;
        false -> xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), Acc)
    end.

%% Store the top-of-stack value (valtype `from`) directly into slot `sk` (`__wasm_w<k>` or pre-pushed `$tsb`) or its local.
xa_be_wasm_set_pre(Name, Sk, From, Fx, Acc) ->
    case (not (Sk =:= nil orelse Sk =:= [])) of
        true ->
            Wf = xa_be_wasm_wslot_id(Sk, Fx),
            A1 = xa_be_wasm_conv(From, 126, Acc),
            case (not (Wf =:= nil orelse Wf =:= [])) of
                true -> xa_obj_wasm_call(Wf, A1);
                false -> xa_obj_wasm_mem(55, 3, al_wrap((8 * Sk)), A1)
            end;
        false ->
            xa_obj_wasm_local_set(
                xa_be_wasm_loc(Name, Fx),
                xa_be_wasm_conv(From, xa_be_wasm_lvt(Name, Fx), Acc)
            )
    end.

%% Store i64 value already held in Wasm local `src-loc` into destination `name` (direct slot store when slot-resident).
xa_be_wasm_set_from_local(Name, SrcLoc, Fx, Acc) ->
    Sk = xa_be_wasm_slot_of(Name, Fx),
    Wf = xa_be_wasm_wslot_id(Sk, Fx),
    case (not (Wf =:= nil orelse Wf =:= [])) of
        true -> xa_obj_wasm_call(Wf, xa_obj_wasm_local_get(SrcLoc, Acc));
        false -> case (not (Sk =:= nil orelse Sk =:= [])) of
            true -> xa_obj_wasm_mem(
                55,
                3,
                al_wrap((8 * Sk)),
                xa_obj_wasm_local_get(SrcLoc, xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), Acc))
            );
            false -> xa_obj_wasm_local_set(
                xa_be_wasm_loc(Name, Fx),
                xa_be_wasm_conv(126, xa_be_wasm_lvt(Name, Fx), xa_obj_wasm_local_get(SrcLoc, Acc))
            )
        end
    end.

%% Build set map `param-name -> t` of edge destination parameters.
% local
xa_be_wasm_edge_pset(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_be_wasm_edge_pset(al_cdr(Ps), al_put(M, al_car(Ps), true))
    end.

%% Tail-recursively check whether operand worklist `ops` (unfolding treed defs) references any variable name in `pset`.
% local
xa_be_wasm_edge_uses_any_p(Ops, Pset, Fx) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            Op = al_car(Ops),
            case (xa_air_v_op_tag(Op) =:= var) of
                true ->
                    Nm = xa_air_v_op_arg1(Op),
                    case (not al_null(maps:get(Nm, Pset, nil))) of
                        true -> true;
                        false ->
                            Tr = xa_be_wasm_tree_of(Nm, Fx),
                            xa_be_wasm_edge_uses_any_p(
                                case (Tr =:= nil orelse Tr =:= []) of
                                    true -> al_cdr(Ops);
                                    false -> xa_append_fast(xa_air_inst_args(Tr), al_cdr(Ops))
                                end,
                                Pset,
                                Fx
                            )
                    end;
                false -> xa_be_wasm_edge_uses_any_p(al_cdr(Ops), Pset, Fx)
            end
    end.

%% Emit a conflict-free multi-parameter edge sequentially, pre-pushing `$tsb` for every slot-resident target.
% local
xa_be_wasm_edge_seq(Eargs, Params, Fx, Mc, Acc) ->
    case ((Eargs =:= nil orelse Eargs =:= []) orelse (Params =:= nil orelse Params =:= [])) of
        true -> al_cons(Acc, Mc);
        false ->
            Nm = al_car(Params),
            Sk = xa_be_wasm_slot_of(Nm, Fx),
            Vt = case (Sk =:= nil orelse Sk =:= []) of
                true -> xa_be_wasm_lvt(Nm, Fx);
                false -> 126
            end,
            R = xa_be_wasm_op(al_car(Eargs), Vt, nil, Fx, Mc, xa_be_wasm_slot_pre(Sk, Fx, Acc)),
            xa_be_wasm_edge_seq(
                al_cdr(Eargs),
                al_cdr(Params),
                Fx,
                al_cdr(R),
                xa_be_wasm_set_pre(Nm, Sk, Vt, Fx, al_car(R))
            )
    end.

%% Emit edge copy for `(eargs, params)`: drops trivial self-moves, peels conflict-free sequential stores, stack-copies cycles.
xa_be_wasm_edge_copy_opt(Eargs, Params, Fx, Mc, Acc) ->
    case ((Params =:= nil orelse Params =:= []) andalso (Eargs =:= nil orelse Eargs =:= [])) of
        true -> al_cons(Acc, Mc);
        false -> case (not (xa_list_len(Eargs) =:= xa_list_len(Params))) of
            true -> R = xa_be_wasm_edge_push(Eargs, Params, Fx, Mc, Acc),
            al_cons(xa_be_wasm_edge_pop(lists:reverse(Params), Fx, al_car(R)), al_cdr(R));
            false -> xa_be_wasm_edge_copy_topo(Eargs, Params, Fx, Mc, Acc)
        end
    end.

%% Peek next non-`dbg` item in forward post-coloring stream `xs`, returning `(cons rest-from-item dbg-rev)` or nil.
% local
xa_be_wasm_pcp_next(Xs, Drev) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso (al_car(al_car(Xs)) =:= dbg)) of
            true -> xa_be_wasm_pcp_next(al_cdr(Xs), al_cons(al_car(Xs), Drev));
            false -> al_cons(Xs, Drev)
        end
    end.

%% Prepend reversed debug markers `drev` onto reversed output accumulator `acc`.
% local
xa_be_wasm_pcp_emit_dbg(Drev, Acc) ->
    case (Drev =:= nil orelse Drev =:= []) of
        true -> Acc;
        false -> xa_be_wasm_pcp_emit_dbg(al_cdr(Drev), al_cons(al_car(Drev), Acc))
    end.

%% Match post-coloring `if 64; end` -> `drop` or `if 64; br L; end` -> `br_if (L - 1)` / `drop`, preserving `(dbg src)`.
% local
xa_be_wasm_pcp_if(Rest, Acc) ->
    case (not ((is_list(Rest) andalso Rest =/= []) andalso
        (not al_pairp(al_car(Rest))) andalso
        (al_car(Rest) =:= 64))) of
        true -> nil;
        false ->
            Nx1 = xa_be_wasm_pcp_next(al_cdr(Rest), nil),
            case (Nx1 =:= nil orelse Nx1 =:= []) of
                true -> nil;
                false ->
                    Y = al_car(al_car(Nx1)),
                    Yr = al_cdr(al_car(Nx1)),
                    D1 = al_cdr(Nx1),
                    case ((not (is_list(Y) andalso Y =/= [])) andalso (Y =:= 11)) of
                        true -> al_cons(Yr, xa_be_wasm_pcp_emit_dbg(lists:reverse(D1), al_cons(26, Acc)));
                        false -> case ((not (is_list(Y) andalso Y =/= [])) andalso (Y =:= 12)) of
                            true -> Ul = xa_obj_wasm_pp_uleb(Yr, 0, 1),
                            Lvl = al_car(Ul),
                            Nx2 = xa_be_wasm_pcp_next(al_cdr(Ul), D1),
                            case ((not (Nx2 =:= nil orelse Nx2 =:= [])) andalso
                                (not al_pairp(al_car(al_car(Nx2)))) andalso
                                (al_car(al_car(Nx2)) =:= 11)) of
                                true ->
                                    A1 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx2)), Acc),
                                    al_cons(al_cdr(al_car(Nx2)), case (Lvl =:= 0) of
    true -> al_cons(26, A1);
    false -> xa_obj_wasm_br_if(al_wrap((Lvl - 1)), A1)
end);
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
            end
    end.

%% Instruction-aligned forward pass over post-coloring `(loc/call/dbg/byte)` stream eliding self-moves and dead `if`s.
% local
xa_be_wasm_pcp_pass(Xs, Acc, Changed) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Acc, Changed);
        false ->
            X = al_car(Xs),
            case (is_list(X) andalso X =/= []) of
                true -> case (al_car(X) =:= loc) of
                    true ->
                        Op = al_nth(1, X),
                        V = al_nth(2, X),
                        Nx = xa_be_wasm_pcp_next(al_cdr(Xs), nil),
                        Y = case (Nx =:= nil orelse Nx =:= []) of
                            true -> nil;
                            false -> al_car(al_car(Nx))
                        end,
                        Yr = case (Nx =:= nil orelse Nx =:= []) of
                            true -> nil;
                            false -> al_cdr(al_car(Nx))
                        end,
                        Dr = case (Nx =:= nil orelse Nx =:= []) of
                            true -> nil;
                            false -> al_cdr(Nx)
                        end,
                        case ((Op =:= 32) andalso
                            (is_list(Y) andalso Y =/= []) andalso
                            (al_car(Y) =:= loc) andalso
                            (al_nth(1, Y) =:= 33) andalso
                            (al_nth(2, Y) =:= V)) of
                            true -> xa_be_wasm_pcp_pass(Yr, xa_be_wasm_pcp_emit_dbg(lists:reverse(Dr), Acc), true);
                            false -> case ((Op =:= 32) andalso
                                (is_list(Y) andalso Y =/= []) andalso
                                (al_car(Y) =:= loc) andalso
                                (al_nth(1, Y) =:= 34) andalso
                                (al_nth(2, Y) =:= V)) of
                                true -> xa_be_wasm_pcp_pass(Yr, xa_be_wasm_pcp_emit_dbg(lists:reverse(Dr), al_cons(X, Acc)), true);
                                false -> case ((Op =:= 32) andalso
                                    (not (is_list(Y) andalso Y =/= [])) andalso
                                    is_number(Y) andalso
                                    (Y =:= 26)) of
                                    true -> xa_be_wasm_pcp_pass(Yr, xa_be_wasm_pcp_emit_dbg(lists:reverse(Dr), Acc), true);
                                    false -> case ((Op =:= 33) andalso
                                        (is_list(Y) andalso Y =/= []) andalso
                                        (al_car(Y) =:= loc) andalso
                                        (al_nth(1, Y) =:= 32) andalso
                                        (al_nth(2, Y) =:= V)) of
                                        true -> xa_be_wasm_pcp_pass(
                                            Yr,
                                            al_cons([loc, 34, V], xa_be_wasm_pcp_emit_dbg(lists:reverse(Dr), Acc)),
                                            true
                                        );
                                        false -> case ((Op =:= 34) andalso
                                            (not (is_list(Y) andalso Y =/= [])) andalso
                                            is_number(Y) andalso
                                            (Y =:= 26)) of
                                            true -> xa_be_wasm_pcp_pass(
                                                Yr,
                                                xa_be_wasm_pcp_emit_dbg(lists:reverse(Dr), al_cons([loc, 33, V], Acc)),
                                                true
                                            );
                                            false -> xa_be_wasm_pcp_pass(al_cdr(Xs), al_cons(X, Acc), Changed)
                                        end
                                    end
                                end
                            end
                        end;
                    false -> xa_be_wasm_pcp_pass(al_cdr(Xs), al_cons(X, Acc), Changed)
                end;
                false -> case (X =:= 4) of
                    true -> M = xa_be_wasm_pcp_if(al_cdr(Xs), Acc),
                    case (not (M =:= nil orelse M =:= [])) of
                        true -> xa_be_wasm_pcp_pass(al_car(M), al_cdr(M), true);
                        false ->
                            Cp = xa_obj_wasm_pp_copy_imm(X, al_cdr(Xs), al_cons(X, Acc)),
                            xa_be_wasm_pcp_pass(al_car(Cp), al_cdr(Cp), Changed)
                    end;
                    false -> Cp_1 = xa_obj_wasm_pp_copy_imm(X, al_cdr(Xs), al_cons(X, Acc)),
                    xa_be_wasm_pcp_pass(al_car(Cp_1), al_cdr(Cp_1), Changed)
                end
            end
    end.

%% Fixpoint driver for post-coloring local and `if` peepholes (bounded by `fuel` passes).
% local
xa_be_wasm_pcp_fix(Crev, Fuel) ->
    case (Fuel =< 0) of
        true -> Crev;
        false ->
            R = xa_be_wasm_pcp_pass(lists:reverse(Crev), nil, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> al_car(R);
                false -> xa_be_wasm_pcp_fix(al_car(R), al_wrap((Fuel - 1)))
            end
    end.

%% Run post-coloring local and `if` peepholes to fixpoint on reversed `pp-body-rw` stream `crev`, preserving `(dbg src)`.
xa_be_wasm_post_color_peep(Crev) ->
    xa_be_wasm_pcp_fix(Crev, 16).

%% Decode signed LEB128 integer from forward byte stream `xs`, returning `(val . rest)`.
xa_be_wasm_peep_sleb(Xs, V, Sh) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_pairp(al_car(Xs))) of
        true -> al_cons(0, Xs);
        false ->
            B = al_car(Xs),
            V1 = (V + ((B band 127) * Sh)),
            Sh1 = (Sh * 128),
            case ((B band 128) =:= 0) of
                true ->
                    al_cons(case (not ((B band 64) =:= 0)) of
    true -> (V1 - Sh1);
    false -> V1
end, al_cdr(Xs));
                false -> xa_be_wasm_peep_sleb(al_cdr(Xs), V1, Sh1)
            end
    end.

%% Match `i64.const C` (1 <= C <= 0xffffffff) + `i64.and` + `i64.const 0` + `i64.ne` + `(br_if|if)` -> 32-bit masked test.
xa_be_wasm_peep_i64and_ne0(Rest, Acc) ->
    Sr = xa_be_wasm_peep_sleb(Rest, 0, 1),
    C = al_car(Sr),
    case ((C < 1) orelse (C > 4294967295)) of
        true -> nil;
        false ->
            Sk1 = xa_obj_wasm_pp_skip_dbg(al_cdr(Sr), Acc),
            R1 = al_car(Sk1),
            case (not ((is_list(R1) andalso R1 =/= []) andalso
                (not al_pairp(al_car(R1))) andalso
                (al_car(R1) =:= 131))) of
                true -> nil;
                false ->
                    Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(R1), al_cdr(Sk1)),
                    R2 = al_car(Sk2),
                    case (not ((is_list(R2) andalso R2 =/= []) andalso
                        (not al_pairp(al_car(R2))) andalso
                        (al_car(R2) =:= 66) andalso
                        al_pairp(al_cdr(R2)) andalso
                        (not al_pairp(al_car(al_cdr(R2)))) andalso
                        (al_car(al_cdr(R2)) =:= 0))) of
                        true -> nil;
                        false ->
                            Sk3 = xa_obj_wasm_pp_skip_dbg(al_cdr(al_cdr(R2)), al_cdr(Sk2)),
                            R3 = al_car(Sk3),
                            case (not ((is_list(R3) andalso R3 =/= []) andalso (not al_pairp(al_car(R3))) andalso (al_car(R3) =:= 82))) of
                                true -> nil;
                                false ->
                                    Sk4 = xa_obj_wasm_pp_skip_dbg(al_cdr(R3), al_cdr(Sk3)),
                                    R4 = al_car(Sk4),
                                    case ((is_list(R4) andalso R4 =/= []) andalso
                                        (not al_pairp(al_car(R4))) andalso
                                        ((al_car(R4) =:= 13) orelse (al_car(R4) =:= 4))) of
                                        true -> [R4 | al_cons(113, xa_obj_wasm_i32_const(C, al_cons(167, al_cdr(Sk4))))];
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Match `i64.extend_i32_{s,u}` followed by `i64.eqz`, `i64.const 0; i64.eq`, or `i64.const 0; i64.ne; (br_if|if)`.
xa_be_wasm_peep_ext_z(Rest, Acc) ->
    Sk1 = xa_obj_wasm_pp_skip_dbg(Rest, Acc),
    R1 = al_car(Sk1),
    case (not ((is_list(R1) andalso R1 =/= []) andalso (not al_pairp(al_car(R1))))) of
        true -> nil;
        false -> case (al_car(R1) =:= 167) of
            true -> [al_cdr(R1) | al_cons(nil, al_cdr(Sk1))];
            false -> case (al_car(R1) =:= 80) of
                true -> [al_cdr(R1) | [eqz | al_cons(69, al_cdr(Sk1))]];
                false -> case ((al_car(R1) =:= 66) andalso
                    al_pairp(al_cdr(R1)) andalso
                    (not al_pairp(al_car(al_cdr(R1)))) andalso
                    (al_car(al_cdr(R1)) =:= 0)) of
                    true -> Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(al_cdr(R1)), al_cdr(Sk1)),
                    R2 = al_car(Sk2),
                    case (not ((is_list(R2) andalso R2 =/= []) andalso (not al_pairp(al_car(R2))))) of
                        true -> nil;
                        false -> case (al_car(R2) =:= 81) of
                            true -> [al_cdr(R2) | [eqz | al_cons(69, al_cdr(Sk2))]];
                            false -> case (al_car(R2) =:= 82) of
                                true -> Sk3 = xa_obj_wasm_pp_skip_dbg(al_cdr(R2), al_cdr(Sk2)),
                                R3 = al_car(Sk3),
                                case ((is_list(R3) andalso R3 =/= []) andalso
                                    (not al_pairp(al_car(R3))) andalso
                                    ((al_car(R3) =:= 13) orelse (al_car(R3) =:= 4))) of
                                    true -> [R3 | al_cons(nil, al_cdr(Sk3))];
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Match `if 64; br L; end` -> splice `br_if 0` back onto input when `L == 1` (enabling `brif0-br` fusion),
%% else `br_if (L - 1)` when `L >= 2` or `drop` when `L == 0`, preserving `(dbg src)` markers.
xa_be_wasm_peep_if_br(Rest, PrevOp, Acc) ->
    case (not ((is_list(Rest) andalso Rest =/= []) andalso
        (not al_pairp(al_car(Rest))) andalso
        (al_car(Rest) =:= 64))) of
        true -> nil;
        false ->
            Sk1 = xa_obj_wasm_pp_skip_dbg(al_cdr(Rest), Acc),
            R1 = al_car(Sk1),
            case (not ((is_list(R1) andalso R1 =/= []) andalso (not al_pairp(al_car(R1))) andalso (al_car(R1) =:= 12))) of
                true -> nil;
                false ->
                    Ul = xa_obj_wasm_pp_uleb(al_cdr(R1), 0, 1),
                    Lvl = al_car(Ul),
                    Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(Ul), al_cdr(Sk1)),
                    R2 = al_car(Sk2),
                    case ((is_list(R2) andalso R2 =/= []) andalso (not al_pairp(al_car(R2))) andalso (al_car(R2) =:= 11)) of
                        true ->
                            case (Lvl =:= 0) of
                                true -> [al_cdr(R2), nil, al_cons(26, al_cdr(Sk2))];
                                false -> case (Lvl =:= 1) of
                                    true -> [[13 | al_cons(0, al_cdr(R2))], PrevOp, al_cdr(Sk2)];
                                    false -> [al_cdr(R2), nil, xa_obj_wasm_br_if(al_wrap((Lvl - 1)), al_cdr(Sk2))]
                                end
                            end;
                        false -> nil
                    end
            end
    end.

%% Pop one known byte from reversed `acc` across any trailing `(dbg src)` markers, re-pushing `repl` (list of bytes) + dbgs.
% local
xa_be_wasm_peep_pop1_repl(Acc, N, Repl, Dbgs) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Acc)) andalso (al_car(al_car(Acc)) =:= dbg)) of
            true -> xa_be_wasm_peep_pop1_repl(al_cdr(Acc), N, Repl, al_cons(al_car(Acc), Dbgs));
            false -> case (N > 1) of
                true -> xa_be_wasm_peep_pop1_repl(al_cdr(Acc), al_wrap((N - 1)), Repl, Dbgs);
                false -> xa_be_wasm_pcp_emit_dbg(Dbgs, xa_be_wasm_pcp_emit_dbg(Repl, al_cdr(Acc)))
            end
        end
    end.

%% Invert preceding `i32.eqz`, comparison, or `i64.const 0; i64.ne` on `br_if 0; br L; end` inside `block 64`.
xa_be_wasm_peep_brif0_br(Rest, Cstk, PrevOp, Acc) ->
    case (not ((is_list(Cstk) andalso Cstk =/= []) andalso
        (al_car(Cstk) =:= 0) andalso
        (is_list(Rest) andalso Rest =/= []) andalso
        (not al_pairp(al_car(Rest))) andalso
        (al_car(Rest) =:= 0))) of
        true -> nil;
        false ->
            Sk1 = xa_obj_wasm_pp_skip_dbg(al_cdr(Rest), nil),
            R1 = al_car(Sk1),
            case (not ((is_list(R1) andalso R1 =/= []) andalso (not al_pairp(al_car(R1))) andalso (al_car(R1) =:= 12))) of
                true -> nil;
                false ->
                    Ul = xa_obj_wasm_pp_uleb(al_cdr(R1), 0, 1),
                    Lvl = al_car(Ul),
                    Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(Ul), al_cdr(Sk1)),
                    R2 = al_car(Sk2),
                    case (not ((is_list(R2) andalso R2 =/= []) andalso (not al_pairp(al_car(R2))) andalso (al_car(R2) =:= 11))) of
                        true -> nil;
                        false -> case (Lvl =:= 0) of
                            true -> al_cons(R2, xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Sk2)), al_cons(26, Acc)));
                            false -> case (PrevOp =:= eqz) of
                                true -> A1 = xa_be_wasm_peep_pop1_repl(Acc, 1, nil, nil),
                                al_cons(R2, xa_obj_wasm_br_if(Lvl, xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Sk2)), A1)));
                                false -> case ((is_list(PrevOp) andalso PrevOp =/= []) andalso (al_car(PrevOp) =:= inv)) of
                                    true -> Inv = xa_obj_wasm_pp_inv_cmp(al_cdr(PrevOp)),
                                    A1_1 = xa_be_wasm_peep_pop1_repl(Acc, 1, [Inv], nil),
                                    al_cons(R2, xa_obj_wasm_br_if(Lvl, xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Sk2)), A1_1)));
                                    false -> case (PrevOp =:= i64ne0) of
                                        true -> A1_2 = xa_be_wasm_peep_pop1_repl(Acc, 3, [80], nil),
                                        al_cons(R2, xa_obj_wasm_br_if(Lvl, xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Sk2)), A1_2)));
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Mark frame at depth `d` on open-frame stack `stk` (`(kind . id)`) as targeted in `used`.
% local
xa_be_wasm_dblk_mark(Stk, D, Used) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Used;
        false -> case (D =< 0) of
            true -> al_put(Used, al_cdr(al_car(Stk)), true);
            false -> xa_be_wasm_dblk_mark(al_cdr(Stk), al_wrap((D - 1)), Used)
        end
    end.

%% Mark all `rem` target depths of a `br_table` in `xs` onto `used`.
% local
xa_be_wasm_dblk_mark_brt(Xs, Rem, Stk, Used) ->
    case (Rem =< 0) of
        true -> al_cons(Xs, Used);
        false ->
            R = xa_obj_wasm_pp_uleb(Xs, 0, 1),
            xa_be_wasm_dblk_mark_brt(
                al_cdr(R),
                al_wrap((Rem - 1)),
                Stk,
                xa_be_wasm_dblk_mark(Stk, al_car(R), Used)
            )
    end.

%% Scan forward body `xs` recording every `block 64` id targeted by any branch; returns `(has-try . used-map)`.
% local
xa_be_wasm_dblk_scan(Xs, Stk, Nid, Used) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(nil, Used);
        false -> case al_pairp(al_car(Xs)) of
            true -> xa_be_wasm_dblk_scan(al_cdr(Xs), Stk, Nid, Used);
            false -> Op = al_car(Xs),
            case ((Op =:= 6) orelse (Op =:= 24)) of
                true -> al_cons(true, Used);
                false -> case (Op =:= 2) of
                    true -> Bt = al_car(al_cdr(Xs)),
                    Kind = case (Bt =:= 64) of
                        true -> 0;
                        false -> 1
                    end,
                    xa_be_wasm_dblk_scan(al_cdr(al_cdr(Xs)), al_cons(al_cons(Kind, Nid), Stk), al_wrap((Nid + 1)), Used);
                    false -> case ((Op =:= 3) orelse (Op =:= 4)) of
                        true -> xa_be_wasm_dblk_scan(al_cdr(al_cdr(Xs)), al_cons(al_cons(1, Nid), Stk), al_wrap((Nid + 1)), Used);
                        false -> case (Op =:= 11) of
                            true -> xa_be_wasm_dblk_scan(
                                al_cdr(Xs),
                                case (is_list(Stk) andalso Stk =/= []) of
                                    true -> al_cdr(Stk);
                                    false -> nil
                                end,
                                Nid,
                                Used
                            );
                            false -> case ((Op =:= 12) orelse (Op =:= 13)) of
                                true -> R = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                                xa_be_wasm_dblk_scan(al_cdr(R), Stk, Nid, xa_be_wasm_dblk_mark(Stk, al_car(R), Used));
                                false -> case (Op =:= 14) of
                                    true -> R0 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                                    R1 = xa_be_wasm_dblk_mark_brt(al_cdr(R0), al_wrap((al_car(R0) + 1)), Stk, Used),
                                    xa_be_wasm_dblk_scan(al_car(R1), Stk, Nid, al_cdr(R1));
                                    false -> Cp = xa_obj_wasm_pp_copy_imm(Op, al_cdr(Xs), nil),
                                    xa_be_wasm_dblk_scan(al_car(Cp), Stk, Nid, Used)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Count how many kept frames sit strictly above depth `d` on kept-flag stack `kstk`.
% local
xa_be_wasm_dblk_depth(Kstk, D, N) ->
    case (D =< 0) of
        true -> N;
        false -> case (Kstk =:= nil orelse Kstk =:= []) of
            true -> al_wrap((N + D));
            false -> xa_be_wasm_dblk_depth(
                al_cdr(Kstk),
                al_wrap((D - 1)),
                case al_truthy(al_car(Kstk)) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
        end
    end.

%% Remap `rem` target depths of a `br_table` through `kstk`.
% local
xa_be_wasm_dblk_rw_brt(Xs, Rem, Kstk, Acc) ->
    case (Rem =< 0) of
        true -> al_cons(Xs, Acc);
        false ->
            R = xa_obj_wasm_pp_uleb(Xs, 0, 1),
            xa_be_wasm_dblk_rw_brt(
                al_cdr(R),
                al_wrap((Rem - 1)),
                Kstk,
                xa_obj_wasm_uleb(xa_be_wasm_dblk_depth(Kstk, al_car(R), 0), Acc)
            )
    end.

%% Strip unreferenced `block 64 ... end` wrappers from `xs` and remap branch depths crossing them.
% local
xa_be_wasm_dblk_rw(Xs, Kstk, Nid, Used, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_pairp(al_car(Xs)) of
            true -> xa_be_wasm_dblk_rw(al_cdr(Xs), Kstk, Nid, Used, al_cons(al_car(Xs), Acc));
            false -> Op = al_car(Xs),
            case (Op =:= 2) of
                true -> Bt = al_car(al_cdr(Xs)),
                Keep = ((not (Bt =:= 64)) orelse (not al_null(maps:get(Nid, Used, nil)))),
                xa_be_wasm_dblk_rw(
                    al_cdr(al_cdr(Xs)),
                    al_cons(Keep, Kstk),
                    al_wrap((Nid + 1)),
                    Used,
                    case al_truthy(Keep) of
                        true -> [Bt | al_cons(2, Acc)];
                        false -> Acc
                    end
                );
                false -> case ((Op =:= 3) orelse (Op =:= 4)) of
                    true -> Bt_1 = al_car(al_cdr(Xs)),
                    xa_be_wasm_dblk_rw(
                        al_cdr(al_cdr(Xs)),
                        al_cons(true, Kstk),
                        al_wrap((Nid + 1)),
                        Used,
                        [Bt_1 | al_cons(Op, Acc)]
                    );
                    false -> case (Op =:= 11) of
                        true -> Keep_1 = case (is_list(Kstk) andalso Kstk =/= []) of
                            true -> al_car(Kstk);
                            false -> true
                        end,
                        xa_be_wasm_dblk_rw(
                            al_cdr(Xs),
                            case (is_list(Kstk) andalso Kstk =/= []) of
                                true -> al_cdr(Kstk);
                                false -> nil
                            end,
                            Nid,
                            Used,
                            case al_truthy(Keep_1) of
                                true -> al_cons(11, Acc);
                                false -> Acc
                            end
                        );
                        false -> case ((Op =:= 12) orelse (Op =:= 13)) of
                            true -> R = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                            Nd = xa_be_wasm_dblk_depth(Kstk, al_car(R), 0),
                            xa_be_wasm_dblk_rw(al_cdr(R), Kstk, Nid, Used, xa_obj_wasm_uleb(Nd, al_cons(Op, Acc)));
                            false -> case (Op =:= 14) of
                                true -> R0 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                                R1 = xa_be_wasm_dblk_rw_brt(
                                    al_cdr(R0),
                                    al_wrap((al_car(R0) + 1)),
                                    Kstk,
                                    xa_obj_wasm_uleb(al_car(R0), al_cons(14, Acc))
                                ),
                                xa_be_wasm_dblk_rw(al_car(R1), Kstk, Nid, Used, al_cdr(R1));
                                false -> Cp = xa_obj_wasm_pp_copy_imm(Op, al_cdr(Xs), al_cons(Op, Acc)),
                                xa_be_wasm_dblk_rw(al_car(Cp), Kstk, Nid, Used, al_cdr(Cp))
                            end
                        end
                    end
                end
            end
        end
    end.

%% Remove unreferenced `block 64 ... end` wrappers when no `try`/`delegate` is present, remapping branch depths cleanly.
xa_be_wasm_peep_dead_blocks(Xs) ->
    Sc = xa_be_wasm_dblk_scan(Xs, nil, 0, #{}),
    case al_truthy(al_car(Sc)) of
        true -> Xs;
        false -> xa_be_wasm_dblk_rw(Xs, nil, 0, al_cdr(Sc), nil)
    end.

%% Return Wasm local index of `op` if it is a plain, non-treed, non-kconst, non-slot-resident i64 SSA var, else nil.
% local
xa_be_wasm_plain_i64_loc(Op, Fx) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> nil;
        false ->
            Nm = xa_air_v_op_arg1(Op),
            case (al_null(xa_be_wasm_tree_of(Nm, Fx)) andalso
                al_null(xa_be_wasm_kconst_of(Nm, Fx)) andalso
                al_null(xa_be_wasm_slot_of(Nm, Fx)) andalso
                (xa_be_wasm_lvt(Nm, Fx) =:= 126)) of
                true -> xa_be_wasm_loc(Nm, Fx);
                false -> nil
            end
    end.

%% Bind i64 operand `op` to its existing plain Wasm local or spill into scratch local `tmp`, returning `(list loc acc mc)`.
% local
xa_be_wasm_bind_i64(Op, Tmp, Fx, Mc, Acc) ->
    Lp = xa_be_wasm_plain_i64_loc(Op, Fx),
    case (not (Lp =:= nil orelse Lp =:= [])) of
        true -> [Lp, Acc, Mc];
        false ->
            R = xa_be_wasm_op(Op, 126, nil, Fx, Mc, Acc),
            [Tmp, xa_obj_wasm_local_set(Tmp, al_car(R)), al_cdr(R)]
    end.

%% Emit `add.ovf`/`sub.ovf` with constant RHS `k` (exact 1-compare overflow test, 0 temp spill for plain local LHS).
% local
xa_be_wasm_ovf_const_rhs(AOp, K, AddP, Rn, Fn0, Fx, Mc, Acc) ->
    case (K == 0) of
        true ->
            Sk = xa_be_wasm_slot_of(Rn, Fx),
            R = xa_be_wasm_op(AOp, 126, nil, Fx, Mc, xa_be_wasm_slot_pre(Sk, Fx, Acc)),
            A1 = xa_be_wasm_set_pre(Rn, Sk, 126, Fx, al_car(R)),
            A2 = case (Fn0 =:= nil orelse Fn0 =:= []) of
                true -> A1;
                false -> xa_be_wasm_set(Fn0, 127, Fx, xa_obj_wasm_i32_const(0, A1))
            end,
            al_cons(A2, al_cdr(R));
        false ->
            Ba = xa_be_wasm_bind_i64(AOp, maps:get("ta", Fx, nil), Fx, Mc, Acc),
            La = al_nth(0, Ba),
            A0 = al_nth(1, Ba),
            Mc1 = al_nth(2, Ba),
            Sk_1 = xa_be_wasm_slot_of(Rn, Fx),
            Lr = case (Sk_1 =:= nil orelse Sk_1 =:= []) of
                true -> xa_be_wasm_loc(Rn, Fx);
                false -> maps:get("tc", Fx, nil)
            end,
            Cmp = case al_truthy(AddP) of
                true -> case (K > 0) of
                    true -> 83;
                    false -> 85
                end;
                false -> case (K > 0) of
                    true -> 85;
                    false -> 83
                end
            end,
            A1_1 = xa_be_wasm_asm(
                A0,
                lget(La),
                i64(K),
                op(
                    case al_truthy(AddP) of
                        true -> 124;
                        false -> 125
                    end
                ),
                ltee(Lr),
                lget(La),
                op(Cmp)
            ),
            A2_1 = case (Fn0 =:= nil orelse Fn0 =:= []) of
                true -> xa_obj_wasm_drop(A1_1);
                false -> xa_be_wasm_set(Fn0, 127, Fx, A1_1)
            end,
            A3 = case (Sk_1 =:= nil orelse Sk_1 =:= []) of
                true -> A2_1;
                false -> xa_be_wasm_set_from_local(Rn, Lr, Fx, A2_1)
            end,
            al_cons(A3, Mc1)
    end.

%% Emit `mul.ovf` with any signed i64 constant `k` (`k != 0, 1` and not handled by pow2), or `a * a` squaring.
% local
xa_be_wasm_mul_ovf_range(AOp, K, SqP, Rn, Fn0, Fx, Mc, Acc) ->
    Ba = xa_be_wasm_bind_i64(AOp, maps:get("ta", Fx, nil), Fx, Mc, Acc),
    La = al_nth(0, Ba),
    A0 = al_nth(1, Ba),
    Mc1 = al_nth(2, Ba),
    Sk = xa_be_wasm_slot_of(Rn, Fx),
    A1 = case al_truthy(SqP) of
        true ->
            xa_be_wasm_set_pre(
                Rn,
                Sk,
                126,
                Fx,
                al_cons(126, xa_obj_wasm_local_get(La, xa_obj_wasm_local_get(La, xa_be_wasm_slot_pre(Sk, Fx, A0))))
            );
        false ->
            xa_be_wasm_set_pre(
                Rn,
                Sk,
                126,
                Fx,
                al_cons(126, xa_obj_wasm_i64_const(K, xa_obj_wasm_local_get(La, xa_be_wasm_slot_pre(Sk, Fx, A0))))
            )
    end,
    Lo = case al_truthy(SqP) of
        true -> -3037000499;
        false -> case (K > 0) of
            true -> (0 - al_div(9223372036854775808, K));
            false -> (0 - al_div(9223372036854775807, (0 - K)))
        end
    end,
    Hi = case al_truthy(SqP) of
        true -> 3037000499;
        false -> case (K > 0) of
            true -> al_div(9223372036854775807, K);
            false -> al_div(9223372036854775808, (0 - K))
        end
    end,
    Span = (Hi - Lo),
    A2 = case (Fn0 =:= nil orelse Fn0 =:= []) of
        true -> A1;
        false -> xa_be_wasm_set(Fn0, 127, Fx, xa_be_wasm_asm(A1, lget(La), i64(Lo), op(125), i64(Span), op(86)))
    end,
    al_cons(A2, Mc1).

%% Emit `l.mul.ovf` with fast paths for constant multipliers (0, 1, -1, pow2, general constant range) and `a * a`.
xa_be_wasm_mul_ovf_fast(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    A = al_nth(0, Args),
    B = al_nth(1, Args),
    Dsts = xa_air_inst_dsts(Ins),
    Rn = xa_air_v_dst_name(al_nth(0, Dsts)),
    Fn0 = case (xa_list_len(Dsts) >= 2) of
        true -> xa_air_v_dst_name(al_nth(1, Dsts));
        false -> nil
    end,
    BImm = (xa_air_v_op_tag(B) =:= 'imm-i'),
    AImm = ((not al_truthy(BImm)) andalso (xa_air_v_op_tag(A) =:= 'imm-i')),
    Vop = case al_truthy(BImm) of
        true -> A;
        false -> case al_truthy(AImm) of
            true -> B;
            false -> nil
        end
    end,
    K = case al_truthy(BImm) of
        true -> xa_obj_wasm_norm_i64(xa_air_v_op_arg1(B));
        false -> case al_truthy(AImm) of
            true -> xa_obj_wasm_norm_i64(xa_air_v_op_arg1(A));
            false -> nil
        end
    end,
    case ((not (K =:= nil orelse K =:= [])) andalso (K == 0)) of
        true -> Sk = xa_be_wasm_slot_of(Rn, Fx),
        A1 = xa_be_wasm_set_pre(Rn, Sk, 126, Fx, xa_obj_wasm_i64_const(0, xa_be_wasm_slot_pre(Sk, Fx, Acc))),
        A2 = case (Fn0 =:= nil orelse Fn0 =:= []) of
            true -> A1;
            false -> xa_be_wasm_set(Fn0, 127, Fx, xa_obj_wasm_i32_const(0, A1))
        end,
        al_cons(A2, Mc);
        false -> case ((not (K =:= nil orelse K =:= [])) andalso (K == 1)) of
            true -> Sk_1 = xa_be_wasm_slot_of(Rn, Fx),
            R = xa_be_wasm_op(Vop, 126, nil, Fx, Mc, xa_be_wasm_slot_pre(Sk_1, Fx, Acc)),
            A1_1 = xa_be_wasm_set_pre(Rn, Sk_1, 126, Fx, al_car(R)),
            A2_1 = case (Fn0 =:= nil orelse Fn0 =:= []) of
                true -> A1_1;
                false -> xa_be_wasm_set(Fn0, 127, Fx, xa_obj_wasm_i32_const(0, A1_1))
            end,
            al_cons(A2_1, al_cdr(R));
            false -> case ((not (K =:= nil orelse K =:= [])) andalso (K == -1)) of
                true -> Ba = xa_be_wasm_bind_i64(Vop, maps:get("ta", Fx, nil), Fx, Mc, Acc),
                La = al_nth(0, Ba),
                Sk_2 = xa_be_wasm_slot_of(Rn, Fx),
                A1_2 = xa_be_wasm_set_pre(
                    Rn,
                    Sk_2,
                    126,
                    Fx,
                    al_cons(125, xa_obj_wasm_local_get(La, xa_obj_wasm_i64_const(0, xa_be_wasm_slot_pre(Sk_2, Fx, al_nth(1, Ba)))))
                ),
                A2_2 = case (Fn0 =:= nil orelse Fn0 =:= []) of
                    true -> A1_2;
                    false -> xa_be_wasm_set(Fn0, 127, Fx, xa_be_wasm_asm(A1_2, lget(La), i64(-9223372036854775808), op(81)))
                end,
                al_cons(A2_2, al_nth(2, Ba));
                false -> case ((not (K =:= nil orelse K =:= [])) andalso
                    (K > 0) andalso
                    al_truthy(begin
                        P = xa_air_opt_u64_pow2_exp(K),
                        ((P > 0) andalso (P < 63))
                    end)) of
                    true -> P_1 = xa_air_opt_u64_pow2_exp(K),
                    Ba_1 = xa_be_wasm_bind_i64(Vop, maps:get("ta", Fx, nil), Fx, Mc, Acc),
                    La_1 = al_nth(0, Ba_1),
                    Sk_3 = xa_be_wasm_slot_of(Rn, Fx),
                    Lr = case (Sk_3 =:= nil orelse Sk_3 =:= []) of
                        true -> xa_be_wasm_loc(Rn, Fx);
                        false -> maps:get("tc", Fx, nil)
                    end,
                    A1_3 = xa_be_wasm_asm(
                        al_nth(1, Ba_1),
                        lget(La_1),
                        i64(P_1),
                        op(134),
                        ltee(Lr),
                        i64(P_1),
                        op(135),
                        lget(La_1),
                        op(82)
                    ),
                    A2_3 = case (Fn0 =:= nil orelse Fn0 =:= []) of
                        true -> xa_obj_wasm_drop(A1_3);
                        false -> xa_be_wasm_set(Fn0, 127, Fx, A1_3)
                    end,
                    A3 = case (Sk_3 =:= nil orelse Sk_3 =:= []) of
                        true -> A2_3;
                        false -> xa_be_wasm_set_from_local(Rn, Lr, Fx, A2_3)
                    end,
                    al_cons(A3, al_nth(2, Ba_1));
                    false -> case (not (K =:= nil orelse K =:= [])) of
                        true -> xa_be_wasm_mul_ovf_range(Vop, K, nil, Rn, Fn0, Fx, Mc, Acc);
                        false -> case ((xa_air_v_op_tag(A) =:= var) andalso (A =:= B)) of
                            true -> xa_be_wasm_mul_ovf_range(A, 0, true, Rn, Fn0, Fx, Mc, Acc);
                            false -> xa_be_wasm_ovf_fast(Ins, "mul", Fx, Mc, Acc)
                        end
                    end
                end
            end
        end
    end.

%% Emit overflow-checked and carry ops with constant-RHS fast paths and direct plain-local reads (avoiding `ta`/`tb`/`tc`).
xa_be_wasm_ovf_fast(Ins, Kind, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    A = al_nth(0, Args),
    B = al_nth(1, Args),
    Dsts = xa_air_inst_dsts(Ins),
    Rn = xa_air_v_dst_name(al_nth(0, Dsts)),
    Fn0 = case (xa_list_len(Dsts) >= 2) of
        true -> xa_air_v_dst_name(al_nth(1, Dsts));
        false -> nil
    end,
    case ((Kind =:= "add") andalso (xa_air_v_op_tag(B) =:= 'imm-i')) of
        true -> xa_be_wasm_ovf_const_rhs(A, xa_obj_wasm_norm_i64(xa_air_v_op_arg1(B)), true, Rn, Fn0, Fx, Mc, Acc);
        false -> case ((Kind =:= "add") andalso (xa_air_v_op_tag(A) =:= 'imm-i')) of
            true -> xa_be_wasm_ovf_const_rhs(B, xa_obj_wasm_norm_i64(xa_air_v_op_arg1(A)), true, Rn, Fn0, Fx, Mc, Acc);
            false -> case ((Kind =:= "sub") andalso (xa_air_v_op_tag(B) =:= 'imm-i')) of
                true -> xa_be_wasm_ovf_const_rhs(A, xa_obj_wasm_norm_i64(xa_air_v_op_arg1(B)), nil, Rn, Fn0, Fx, Mc, Acc);
                false -> case ((Kind =:= "sub") andalso (xa_air_v_op_tag(A) =:= 'imm-i') andalso (xa_air_v_op_arg1(A) == 0)) of
                    true -> Bb = xa_be_wasm_bind_i64(B, maps:get("tb", Fx, nil), Fx, Mc, Acc),
                    Lb = al_nth(0, Bb),
                    Sk = xa_be_wasm_slot_of(Rn, Fx),
                    A1 = xa_be_wasm_set_pre(
                        Rn,
                        Sk,
                        126,
                        Fx,
                        al_cons(125, xa_obj_wasm_local_get(Lb, xa_obj_wasm_i64_const(0, xa_be_wasm_slot_pre(Sk, Fx, al_nth(1, Bb)))))
                    ),
                    A2 = case (Fn0 =:= nil orelse Fn0 =:= []) of
                        true -> A1;
                        false -> xa_be_wasm_set(Fn0, 127, Fx, xa_be_wasm_asm(A1, lget(Lb), i64(-9223372036854775808), op(81)))
                    end,
                    al_cons(A2, al_nth(2, Bb));
                    false -> Ba = xa_be_wasm_bind_i64(A, maps:get("ta", Fx, nil), Fx, Mc, Acc),
                    La = al_nth(0, Ba),
                    Bb_1 = xa_be_wasm_bind_i64(B, maps:get("tb", Fx, nil), Fx, al_nth(2, Ba), al_nth(1, Ba)),
                    Lb_1 = al_nth(0, Bb_1),
                    A1_1 = al_nth(1, Bb_1),
                    Mc2 = al_nth(2, Bb_1),
                    Sk_1 = xa_be_wasm_slot_of(Rn, Fx),
                    Lr = case (Sk_1 =:= nil orelse Sk_1 =:= []) of
                        true -> xa_be_wasm_loc(Rn, Fx);
                        false -> maps:get("tc", Fx, nil)
                    end,
                    A2_1 = xa_be_wasm_str_case(
                        Kind,
                        ("add")(xa_be_wasm_asm(
                            A1_1,
                            lget(La),
                            lget(Lb_1),
                            op(124),
                            ltee(Lr),
                            lget(La),
                            op(133),
                            lget(Lr),
                            lget(Lb_1),
                            op(133),
                            op(131),
                            i64(0),
                            op(83)
                        )),
                        ("sub")(xa_be_wasm_asm(
                            A1_1,
                            lget(La),
                            lget(Lb_1),
                            op(125),
                            lset(Lr),
                            lget(La),
                            lget(Lb_1),
                            op(133),
                            lget(La),
                            lget(Lr),
                            op(133),
                            op(131),
                            i64(0),
                            op(83)
                        )),
                        ("addc")(xa_be_wasm_asm(A1_1, lget(La), lget(Lb_1), op(124), ltee(Lr), lget(La), op(84))),
                        ("subc")(xa_be_wasm_asm(A1_1, lget(La), lget(Lb_1), op(125), lset(Lr), lget(La), lget(Lb_1), op(84))),
                        else_(
                            xa_be_wasm_asm(
                                A1_1,
                                lget(La),
                                lget(Lb_1),
                                op(126),
                                lset(Lr),
                                lget(La),
                                op(80),
                                nil,
                                i32(0),
                                else_(),
                                lget(La),
                                i64(-1),
                                op(81),
                                nil,
                                lget(Lb_1),
                                i64(-9223372036854775808),
                                op(81),
                                else_(),
                                lget(Lr),
                                lget(La),
                                op(127),
                                lget(Lb_1),
                                op(82),
                                end_(),
                                end_()
                            )
                        )
                    ),
                    A3 = case (Fn0 =:= nil orelse Fn0 =:= []) of
                        true -> xa_obj_wasm_drop(A2_1);
                        false -> xa_be_wasm_set(Fn0, 127, Fx, A2_1)
                    end,
                    A4 = case (Sk_1 =:= nil orelse Sk_1 =:= []) of
                        true -> A3;
                        false -> xa_be_wasm_set_from_local(Rn, Lr, Fx, A3)
                    end,
                    al_cons(A4, Mc2)
                end
            end
        end
    end.

%% True when `st` is a positive power-of-two SIMD induction step in `{1, 8, 16, 32, 64, 128, 256}`.
% local
xa_be_wasm_vlh_step_p(St) ->
    ((St == 1) orelse
        (St == 8) orelse
        (St == 16) orelse
        (St == 32) orelse
        (St == 64) orelse
        (St == 128) orelse
        (St == 256)).

%% True when AIR type `ty` is a 64-bit integer/word type (`i64`, `val`, or `ptr`).
xa_be_wasm_vlh_i64_ty_p(Ty) ->
    S = xa_be_wasm_tyname(Ty),
    ((S =:= "i64") orelse (S =:= "val") orelse (S =:= "ptr")).

%% Collect `(l.sar x (i sh))` (`sh in {1, 2, 3}`) and `(l.shl sar-v (i k))` (`k in {1, 2, 3}`) into `sarm` (`dn -> (root sh sc delta)`).
% local
xa_be_wasm_vlh_sar_inst(Ins, Aff, Sarm) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Ds = xa_air_inst_dsts(Ins),
    Args = xa_air_inst_args(Ins),
    case (not ((is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(al_car(Ds)))) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)))) of
        true -> Sarm;
        false ->
            A0 = al_nth(0, Args),
            A1 = al_nth(1, Args),
            Dn = al_str(xa_air_v_dst_name(al_car(Ds))),
            case ((Op =:= "l.sar") andalso
                (xa_air_v_op_tag(A0) =:= var) andalso
                (xa_air_v_op_tag(A1) =:= 'imm-i')) of
                true -> Sh = xa_air_v_op_arg1(A1),
                case ((Sh == 1) orelse (Sh == 2) orelse (Sh == 3)) of
                    true ->
                        Vn = al_str(xa_air_v_op_arg1(A0)),
                        P = maps:get(Vn, Aff, nil),
                        Pow = case (Sh == 1) of
                            true -> 2;
                            false -> case (Sh == 2) of
                                true -> 4;
                                false -> 8
                            end
                        end,
                        case (P =:= nil orelse P =:= []) of
                            true -> al_put(Sarm, Dn, [Vn, Sh, 1, 0]);
                            false -> case ((al_div(al_cdr(P), Pow) * Pow) == al_cdr(P)) of
                                true -> al_put(Sarm, Dn, [al_car(P), Sh, 1, al_div(al_cdr(P), Pow)]);
                                false -> Sarm
                            end
                        end;
                    false -> Sarm
                end;
                false -> case ((Op =:= "l.shl") andalso
                    (xa_air_v_op_tag(A0) =:= var) andalso
                    (xa_air_v_op_tag(A1) =:= 'imm-i')) of
                    true -> K = xa_air_v_op_arg1(A1),
                    case ((K == 1) orelse (K == 2) orelse (K == 3)) of
                        true ->
                            Vn_1 = al_str(xa_air_v_op_arg1(A0)),
                            Sp = maps:get(Vn_1, Sarm, nil),
                            Sc = case (K == 1) of
                                true -> 2;
                                false -> case (K == 2) of
                                    true -> 4;
                                    false -> 8
                                end
                            end,
                            case ((not (Sp =:= nil orelse Sp =:= [])) andalso (al_nth(2, Sp) == 1)) of
                                true -> al_put(Sarm, Dn, [al_nth(0, Sp), al_nth(1, Sp), Sc, (al_nth(3, Sp) * Sc)]);
                                false -> Sarm
                            end;
                        false -> Sarm
                    end;
                    false -> Sarm
                end
            end
    end.

%% Collect shift/scale index descriptors across instructions `ii..n-1` of one block.
% local
xa_be_wasm_vlh_sar_insts(Insts, Ii, N, Aff, Sarm) ->
    case (Ii >= N) of
        true -> Sarm;
        false ->
            xa_be_wasm_vlh_sar_insts(
                Insts,
                al_wrap((Ii + 1)),
                N,
                Aff,
                xa_be_wasm_vlh_sar_inst(xa_air_v_inst_at(Insts, Ii), Aff, Sarm)
            )
    end.

%% Collect shift/scale index descriptors across all blocks `bi..nb-1`.
% local
xa_be_wasm_vlh_sar_blks(Blks, Bi, Nb, Aff, Sarm) ->
    case (Bi >= Nb) of
        true -> Sarm;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            xa_be_wasm_vlh_sar_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                Aff,
                xa_be_wasm_vlh_sar_insts(Insts, 0, xa_air_v_ninsts(Insts), Aff, Sarm)
            )
    end.

%% Match SIMD byte-offset var `onm` against `((iv >> sh) * sc) + k`, returning `(list sh sc k)` or nil.
% local
xa_be_wasm_vlh_match_off(Onm, IvNm, Aff, Sarm) ->
    Ap = maps:get(Onm, Aff, nil),
    U = case (Ap =:= nil orelse Ap =:= []) of
        true -> Onm;
        false -> al_car(Ap)
    end,
    Du = case (Ap =:= nil orelse Ap =:= []) of
        true -> 0;
        false -> al_cdr(Ap)
    end,
    case (U =:= IvNm) of
        true -> [0, 1, Du];
        false ->
            Sp = maps:get(U, Sarm, nil),
            case ((not (Sp =:= nil orelse Sp =:= [])) andalso (al_nth(0, Sp) =:= IvNm)) of
                true -> [al_nth(1, Sp), al_nth(2, Sp), (al_nth(3, Sp) + Du)];
                false -> nil
            end
    end.

%% Scan body instructions `ii..n-1` collecting hoistable `v.load`/`v.store` spans `(base, sh, sc) -> (bsym sh sc lo hi keys)`.
% local
xa_be_wasm_vlh_collect(Insts, Ii, N, Bi, IvNm, Defs, Hpm, InvMap, Aff, Sarm, Cands) ->
    case (Ii >= N) of
        true -> Cands;
        false ->
            Ins = xa_air_v_inst_at(Insts, Ii),
            Op = al_str(xa_air_inst_op(Ins)),
            case (not ((Op =:= "v.load") orelse (Op =:= "v.store"))) of
                true -> xa_be_wasm_vlh_collect(Insts, al_wrap((Ii + 1)), N, Bi, IvNm, Defs, Hpm, InvMap, Aff, Sarm, Cands);
                false ->
                    Args = xa_air_inst_args(Ins),
                    Bop = al_nth(1, Args),
                    Oop = al_nth(2, Args),
                    case (not ((xa_air_v_op_tag(Bop) =:= var) andalso (xa_air_v_op_tag(Oop) =:= var))) of
                        true -> xa_be_wasm_vlh_collect(Insts, al_wrap((Ii + 1)), N, Bi, IvNm, Defs, Hpm, InvMap, Aff, Sarm, Cands);
                        false ->
                            Bsym = xa_air_v_op_arg1(Bop),
                            Bnm = al_str(Bsym),
                            InvOk = case (not al_null(maps:get(Bnm, Hpm, nil))) of
                                true -> (not al_null(maps:get(Bnm, InvMap, nil)));
                                false -> al_null(maps:get(Bnm, Defs, nil))
                            end,
                            Mt = case al_truthy(InvOk) of
                                true -> xa_be_wasm_vlh_match_off(al_str(xa_air_v_op_arg1(Oop)), IvNm, Aff, Sarm);
                                false -> nil
                            end,
                            case (Mt =:= nil orelse Mt =:= []) of
                                true -> xa_be_wasm_vlh_collect(Insts, al_wrap((Ii + 1)), N, Bi, IvNm, Defs, Hpm, InvMap, Aff, Sarm, Cands);
                                false ->
                                    Sh = al_nth(0, Mt),
                                    Sc = al_nth(1, Mt),
                                    K = al_nth(2, Mt),
                                    E = (K + 16),
                                    Ck = (Bnm ++ (bytes_byte(0) ++ (al_str(Sh) ++ (":" ++ al_str(Sc))))),
                                    Prev = maps:get(Ck, Cands, nil),
                                    Key = al_wrap((al_wrap((Bi * 4294967296)) + Ii)),
                                    Ent = case (Prev =:= nil orelse Prev =:= []) of
                                        true -> [Bsym, Sh, Sc, K, E, [Key]];
                                        false ->
                                            [
                                                Bsym,
                                                Sh,
                                                Sc,
                                                case (K < al_nth(3, Prev)) of
                                                    true -> K;
                                                    false -> al_nth(3, Prev)
                                                end,
                                                case (E > al_nth(4, Prev)) of
                                                    true -> E;
                                                    false -> al_nth(4, Prev)
                                                end,
                                                al_cons(Key, al_nth(5, Prev))
                                            ]
                                    end,
                                    xa_be_wasm_vlh_collect(
                                        Insts,
                                        al_wrap((Ii + 1)),
                                        N,
                                        Bi,
                                        IvNm,
                                        Defs,
                                        Hpm,
                                        InvMap,
                                        Aff,
                                        Sarm,
                                        al_put(Cands, Ck, Ent)
                                    )
                            end
                    end
            end
    end.

%% Verify a 2-block loop `(lh, body)` has no safepoints/growth and collect all defs in `lh..body`.
% local
xa_be_wasm_vlh_scan_pure(Insts, Ii, N, Ng, Defs) ->
    case (Ii >= N) of
        true -> al_cons(true, Defs);
        false ->
            Ins = xa_air_v_inst_at(Insts, Ii),
            case (al_truthy(xa_be_wasm_safepoint_p(Ins, Ng)) orelse al_truthy(xa_be_wasm_may_grow_p(Ins, Ng))) of
                true -> al_cons(nil, Defs);
                false ->
                    xa_be_wasm_vlh_scan_pure(
                        Insts,
                        al_wrap((Ii + 1)),
                        N,
                        Ng,
                        xa_be_wasm_lh_add_params(xa_air_inst_dsts(Ins), Defs)
                    )
            end
    end.

%% Validate single back-edge from `body` to `lh`, returning `(cons step inv-map)` or nil.
% local
xa_be_wasm_vlh_chk_back(Args, IvPi, IvNm, Hps, Aff, Hpm) ->
    case (IvPi >= xa_list_len(Args)) of
        true -> nil;
        false ->
            A = al_nth(IvPi, Args),
            case (not (xa_air_v_op_tag(A) =:= var)) of
                true -> nil;
                false ->
                    Ap = maps:get(al_str(xa_air_v_op_arg1(A)), Aff, nil),
                    case ((not (Ap =:= nil orelse Ap =:= [])) andalso
                        (al_car(Ap) =:= IvNm) andalso
                        al_truthy(xa_be_wasm_vlh_step_p(al_cdr(Ap)))) of
                        true -> al_cons(al_cdr(Ap), xa_be_wasm_vlh_keep_inv(Hps, Args, Hpm));
                        false -> nil
                    end
            end
    end.

%% Keep only header params in `inv` passed unchanged on the back-edge.
% local
xa_be_wasm_vlh_keep_inv(Hps, Args, Inv) ->
    case ((Hps =:= nil orelse Hps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Inv;
        false ->
            Pn = al_str(xa_air_v_dst_name(al_car(Hps))),
            A = al_car(Args),
            Same = ((xa_air_v_op_tag(A) =:= var) andalso (al_str(xa_air_v_op_arg1(A)) =:= Pn)),
            xa_be_wasm_vlh_keep_inv(
                al_cdr(Hps),
                al_cdr(Args),
                case al_truthy(Same) of
                    true -> Inv;
                    false -> al_put(Inv, Pn, nil)
                end
            )
    end.

%% Find instruction defining `nm` in `insts` (0..n-1), or nil.
% local
xa_be_wasm_vlh_find_def(Insts, Ii, N, Nm) ->
    case (Ii >= N) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, Ii),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso (al_str(xa_air_v_dst_name(al_car(Ds))) =:= Nm)) of
                true -> Ins;
                false -> xa_be_wasm_vlh_find_def(Insts, al_wrap((Ii + 1)), N, Nm)
            end
    end.

%% Find index of header parameter named `nm` in `ps`, or -1.
% local
xa_be_wasm_vlh_param_idx(Ps, Nm, I) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (al_str(xa_air_v_dst_name(al_car(Ps))) =:= Nm) of
            true -> I;
            false -> xa_be_wasm_vlh_param_idx(al_cdr(Ps), Nm, al_wrap((I + 1)))
        end
    end.

%% Build header parameter name map `pn -> t`.
% local
xa_be_wasm_vlh_hpm(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_be_wasm_vlh_hpm(al_cdr(Ps), al_put(M, al_str(xa_air_v_dst_name(al_car(Ps))), true))
    end.

%% Normalize `inm` through `aff` with scale 1, returning `(root . delta)`.
% local
xa_be_wasm_vlh_norm1(Inm, Aff) ->
    Ap = maps:get(Inm, Aff, nil),
    case (Ap =:= nil orelse Ap =:= []) of
        true -> al_cons(Inm, 0);
        false -> Ap
    end.

%% Commit valid SIMD candidate spans `cks` into `(cons skip-map check-specs)`.
% local
xa_be_wasm_vlh_commit(Cks, Cands, IvSym, LimOp, Step, InclP, Skip, Specs) ->
    case (Cks =:= nil orelse Cks =:= []) of
        true -> al_cons(Skip, Specs);
        false ->
            E = maps:get(al_car(Cks), Cands, nil),
            Lo = al_nth(3, E),
            Hi = al_nth(4, E),
            case ((Hi > Lo) andalso ((Hi - Lo) =< 4096) andalso (Lo >= -2147483648) andalso (Hi =< 2147483647)) of
                true ->
                    xa_be_wasm_vlh_commit(
                        al_cdr(Cks),
                        Cands,
                        IvSym,
                        LimOp,
                        Step,
                        InclP,
                        xa_be_wasm_vlh_add_keys(al_nth(5, E), Skip),
                        al_cons([al_nth(0, E), IvSym, LimOp, al_nth(1, E), al_nth(2, E), Step, Lo, Hi, InclP], Specs)
                    );
                false -> xa_be_wasm_vlh_commit(al_cdr(Cks), Cands, IvSym, LimOp, Step, InclP, Skip, Specs)
            end
    end.

%% Add instruction keys `ks` into skip map `m`.
% local
xa_be_wasm_vlh_add_keys(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xa_be_wasm_vlh_add_keys(al_cdr(Ks), al_put(M, al_car(Ks), true))
    end.

%% Analyze one clean 2-block SIMD loop `(lh, lh+1)` for 2-version hoisted bounds checks, returning `(cons skip specs)` or nil.
% local
xa_be_wasm_vlh_one_loop(Blks, Lh, Le, Stgts, Bidx, Ng, Valtbl, Aff, Sarm) ->
    case ((not (Le =:= al_wrap((Lh + 1)))) orelse (not al_null(maps:get(Lh, Stgts, nil)))) of
        true -> nil;
        false ->
            Hb = xa_air_v_blk_at(Blks, Lh),
            Bb = xa_air_v_blk_at(Blks, Le),
            Htm = xa_air_blk_term(Hb),
            Btm = xa_air_blk_term(Bb),
            case (not ((not (Htm =:= nil orelse Htm =:= [])) andalso
                (al_str(xa_air_term_op(Htm)) =:= "br") andalso
                (not (Btm =:= nil orelse Btm =:= [])) andalso
                (al_str(xa_air_term_op(Btm)) =:= "jump") andalso
                al_null(xa_air_blk_params(Bb)) andalso
                (al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Btm)))) =:= al_str(xa_air_blk_name(Hb))))) of
                true -> nil;
                false ->
                    Targs = xa_air_term_args(Htm),
                    Ti0 = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Targs))), Bidx, nil),
                    Ti1 = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Targs))), Bidx, nil),
                    BodyTrue = ((Ti0 =:= Le) andalso
                        (not (Ti1 =:= nil orelse Ti1 =:= [])) andalso
                        ((Ti1 < Lh) orelse (Ti1 > Le))),
                    ExitTrue = ((Ti1 =:= Le) andalso
                        (not (Ti0 =:= nil orelse Ti0 =:= [])) andalso
                        ((Ti0 < Lh) orelse (Ti0 > Le))),
                    case (not (al_truthy(BodyTrue) orelse al_truthy(ExitTrue))) of
                        true -> nil;
                        false ->
                            Hinsts = xa_air_blk_insts(Hb),
                            Binsts = xa_air_blk_insts(Bb),
                            Ca = al_nth(0, Targs),
                            Cins = case (xa_air_v_op_tag(Ca) =:= var) of
                                true -> xa_be_wasm_vlh_find_def(Hinsts, 0, xa_air_v_ninsts(Hinsts), al_str(xa_air_v_op_arg1(Ca)));
                                false -> nil
                            end,
                            Cop = case (Cins =:= nil orelse Cins =:= []) of
                                true -> "";
                                false -> al_str(xa_air_inst_op(Cins))
                            end,
                            InclP = case case al_truthy(BodyTrue) of true -> (Cop =:= "l.le"); false -> nil end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(ExitTrue) of true -> (Cop =:= "l.gt"); false -> nil end
                            end,
                            ExclP = case case al_truthy(BodyTrue) of true -> (Cop =:= "l.lt"); false -> nil end of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case al_truthy(ExitTrue) of true -> (Cop =:= "l.ge"); false -> nil end
                            end,
                            case (not (al_truthy(InclP) orelse al_truthy(ExclP))) of
                                true -> nil;
                                false ->
                                    Cargs = xa_air_inst_args(Cins),
                                    Lhs = al_nth(0, Cargs),
                                    LimOp = al_nth(1, Cargs),
                                    IvAp = case (xa_air_v_op_tag(Lhs) =:= var) of
                                        true -> xa_be_wasm_vlh_norm1(al_str(xa_air_v_op_arg1(Lhs)), Aff);
                                        false -> nil
                                    end,
                                    Hps = xa_air_blk_params(Hb),
                                    IvNm = case ((not (IvAp =:= nil orelse IvAp =:= [])) andalso (al_cdr(IvAp) == 0)) of
                                        true -> al_car(IvAp);
                                        false -> nil
                                    end,
                                    IvPi = case (IvNm =:= nil orelse IvNm =:= []) of
                                        true -> -1;
                                        false -> xa_be_wasm_vlh_param_idx(Hps, IvNm, 0)
                                    end,
                                    IvOk = case (IvPi >= 0) of
                                        true ->
                                            xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(al_nth(IvPi, Hps)));
                                        false -> nil
                                    end,
                                    P1 = case (not al_truthy(IvOk)) of
                                        true -> [nil];
                                        false -> xa_be_wasm_vlh_scan_pure(Hinsts, 0, xa_air_v_ninsts(Hinsts), Ng, #{})
                                    end,
                                    P2 = case (not al_truthy(al_car(P1))) of
                                        true -> [nil];
                                        false -> xa_be_wasm_vlh_scan_pure(Binsts, 0, xa_air_v_ninsts(Binsts), Ng, al_cdr(P1))
                                    end,
                                    case ((not al_truthy(IvOk)) orelse (not al_truthy(al_car(P2))) orelse (xa_air_v_ninsts(Binsts) > 64)) of
                                        true -> nil;
                                        false ->
                                            Defs = al_cdr(P2),
                                            Hpm = xa_be_wasm_vlh_hpm(Hps, #{}),
                                            Ber = xa_be_wasm_vlh_chk_back(xa_air_v_op_arg2(al_car(xa_air_term_args(Btm))), IvPi, IvNm, Hps, Aff, Hpm),
                                            case (Ber =:= nil orelse Ber =:= []) of
                                                true -> nil;
                                                false ->
                                                    Step = al_car(Ber),
                                                    Inv = al_cdr(Ber),
                                                    LimOk = case ((xa_air_v_op_tag(LimOp) =:= 'imm-i') andalso
                                                        (xa_air_v_op_arg1(LimOp) > -34359738368) andalso
                                                        (xa_air_v_op_arg1(LimOp) =< 34359738368)) of
                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                        _ ->
                                                            case (xa_air_v_op_tag(LimOp) =:= var) of
                                                                true ->
                                                                    case al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_op_type(LimOp, Valtbl))) of
                                                                        true ->
                                                                            begin
                                                                                Lnm = al_str(xa_air_v_op_arg1(LimOp)),
                                                                                case (not al_null(maps:get(Lnm, Hpm, nil))) of
                                                                                    true -> (not al_null(maps:get(Lnm, Inv, nil)));
                                                                                    false -> al_null(maps:get(Lnm, Defs, nil))
                                                                                end
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end
                                                    end,
                                                    case (not al_truthy(LimOk)) of
                                                        true -> nil;
                                                        false ->
                                                            Cands = xa_be_wasm_vlh_collect(Binsts, 0, xa_air_v_ninsts(Binsts), Le, IvNm, Defs, Hpm, Inv, Aff, Sarm, #{}),
                                                            Cm = case (al_len(Cands) =:= 0) of
                                                                true -> nil;
                                                                false ->
                                                                    xa_be_wasm_vlh_commit(
                                                                        maps:keys(Cands),
                                                                        Cands,
                                                                        xa_air_v_dst_name(al_nth(IvPi, Hps)),
                                                                        LimOp,
                                                                        Step,
                                                                        InclP,
                                                                        #{},
                                                                        nil
                                                                    )
                                                            end,
                                                            case ((Cm =:= nil orelse Cm =:= []) orelse al_null(al_cdr(Cm))) of
                                                                true -> nil;
                                                                false -> Cm
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Plan 2-version SIMD loop bounds-check hoisting across all loops `hs` in `scfg`; returns map `lh -> (skip . specs)`.
% local
xa_be_wasm_vlh_all(Hs, Blks, Lend, Stgts, Bidx, Ng, Valtbl, Aff, Sarm, Acc) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> Acc;
        false ->
            Lh = al_car(Hs),
            R = xa_be_wasm_vlh_one_loop(Blks, Lh, maps:get(Lh, Lend, nil), Stgts, Bidx, Ng, Valtbl, Aff, Sarm),
            xa_be_wasm_vlh_all(
                al_cdr(Hs),
                Blks,
                Lend,
                Stgts,
                Bidx,
                Ng,
                Valtbl,
                Aff,
                Sarm,
                case (R =:= nil orelse R =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Lh, R)
                end
            )
    end.

%% Map block name strings to block indices `0..nb-1` for SIMD loop hoisting.
% local
xa_be_wasm_vlh_bidx(Blks, Bi, Nb, M) ->
    case (Bi >= Nb) of
        true -> M;
        false ->
            xa_be_wasm_vlh_bidx(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                al_put(M, al_str(xa_air_blk_name(xa_air_v_blk_at(Blks, Bi))), Bi)
            )
    end.

%% Build map `lh -> (skip-map . check-specs)` of hoistable 2-block SIMD loops for structured CFG `scfg`.
xa_be_wasm_vlh_plan(Blks, Nb, Scfg, Ng, Valtbl, Aff) ->
    case (Scfg =:= nil orelse Scfg =:= []) of
        true -> #{};
        false ->
            Lend = al_nth(1, Scfg),
            case (al_len(Lend) =:= 0) of
                true -> #{};
                false ->
                    Sarm = xa_be_wasm_vlh_sar_blks(Blks, 0, Nb, Aff, #{}),
                    xa_be_wasm_vlh_all(
                        maps:keys(Lend),
                        Blks,
                        Lend,
                        al_nth(3, Scfg),
                        xa_be_wasm_vlh_bidx(Blks, 0, Nb, #{}),
                        Ng,
                        Valtbl,
                        Aff,
                        Sarm,
                        #{}
                    )
            end
    end.

%% Apply `(x >> sh) * sc` on i64 top-of-stack for SIMD hoisted bounds check.
% local
xa_be_wasm_vlh_scale(Sh, Sc, Acc) ->
    A0 = case (Sh > 0) of
        true -> xa_obj_wasm_op(135, xa_obj_wasm_i64_const(Sh, Acc));
        false -> Acc
    end,
    case (Sc == 1) of
        true -> A0;
        false -> case (Sc == 2) of
            true -> xa_obj_wasm_op(134, xa_obj_wasm_i64_const(1, A0));
            false -> case (Sc == 4) of
                true -> xa_obj_wasm_op(134, xa_obj_wasm_i64_const(2, A0));
                false -> xa_obj_wasm_op(134, xa_obj_wasm_i64_const(3, A0))
            end
        end
    end.

%% Push exact last loop-counter value `iv_max` (handles both inclusive `<= lim` and exclusive `< lim`).
% local
xa_be_wasm_vlh_push_ivmax(IvOp, LimOp, Step, InclP, Fx, Mc, Acc) ->
    R0 = xa_be_wasm_op(LimOp, 126, nil, Fx, Mc, Acc),
    A0 = case al_truthy(InclP) of
        true -> al_car(R0);
        false -> xa_obj_wasm_op(125, xa_obj_wasm_i64_const(1, al_car(R0)))
    end,
    case (Step == 1) of
        true -> al_cons(A0, al_cdr(R0));
        false ->
            Ta = maps:get("ta", Fx, nil),
            A1 = xa_obj_wasm_local_tee(Ta, A0),
            R1 = xa_be_wasm_op(IvOp, 126, nil, Fx, al_cdr(R0), xa_obj_wasm_local_get(Ta, A1)),
            A2 = begin
                _Th1 = al_car(R1),
                _Th2 = xa_obj_wasm_op(125, _Th1),
                _Th3 = xa_obj_wasm_i64_const((Step - 1), _Th2),
                _Th4 = xa_obj_wasm_op(131, _Th3),
                xa_obj_wasm_op(125, _Th4)
            end,
            al_cons(A2, al_cdr(R1))
    end.

%% Push i32 boolean (`1` = safe, `0` = fallback) checking `[base + off - 4096] <=u (memlim - span)`.
% local
xa_be_wasm_vlh_chk_le(Span, Fx, Acc) ->
    Lim = xa_be_wasm_g_lim(Span),
    case (Lim =:= nil orelse Lim =:= []) of
        true ->
            _Th1 = Acc,
            _Th2 = xa_obj_wasm_global_get(xa_be_wasm_g_memlim(), _Th1),
            _Th3 = xa_obj_wasm_i64_const(Span, _Th2),
            _Th4 = xa_obj_wasm_op(125, _Th3),
            xa_obj_wasm_op(88, _Th4);
        false -> xa_obj_wasm_op(88, xa_obj_wasm_global_get(Lim, Acc))
    end.

%% Push non-trapping i32 boolean (`1` if all SIMD accesses in `specs` stay in `[4096, memlim)`, else `0`).
xa_be_wasm_vlh_emit_guard(Specs, Fx, Mc, Acc) ->
    S0 = al_car(Specs),
    IvOp = [var, al_nth(1, S0)],
    LimOp = al_nth(2, S0),
    Step = al_nth(5, S0),
    InclP = al_nth(8, S0),
    R0 = xa_be_wasm_op(IvOp, 126, nil, Fx, Mc, Acc),
    R1 = xa_be_wasm_op(LimOp, 126, nil, Fx, al_cdr(R0), al_car(R0)),
    A1 = xa_obj_wasm_if(
        127,
        xa_obj_wasm_op(
            case al_truthy(InclP) of
                true -> 85;
                false -> 89
            end,
            al_car(R1)
        )
    ),
    A2 = xa_obj_wasm_else(xa_obj_wasm_i32_const(1, A1)),
    R2 = xa_be_wasm_op(IvOp, 126, nil, Fx, al_cdr(R1), A2),
    A3 = xa_obj_wasm_op(89, xa_obj_wasm_i64_const(-34359738368, al_car(R2))),
    R3 = xa_be_wasm_op(LimOp, 126, nil, Fx, al_cdr(R2), A3),
    A4 = xa_obj_wasm_op(113, xa_obj_wasm_op(87, xa_obj_wasm_i64_const(34359738368, al_car(R3)))),
    R4 = xa_be_wasm_vlh_push_ivmax(IvOp, LimOp, Step, InclP, Fx, al_cdr(R3), A4),
    A5 = xa_obj_wasm_local_set(maps:get("tb", Fx, nil), al_car(R4)),
    R4b = xa_be_wasm_op(IvOp, 126, nil, Fx, al_cdr(R4), xa_obj_wasm_local_get(maps:get("tb", Fx, nil), A5)),
    A5b = xa_obj_wasm_op(
        113,
        xa_obj_wasm_op(89, xa_obj_wasm_i64_const(al_wrap((Step * 8)), xa_obj_wasm_op(125, al_car(R4b))))
    ),
    R5 = xa_be_wasm_vlh_guard_specs(Specs, IvOp, Fx, al_cdr(R4b), A5b),
    al_cons(xa_obj_wasm_end(al_car(R5)), al_cdr(R5)).

%% AND per-spec endpoint checks `[iv_0, iv_max]` onto the i32 guard value on top of stack (`$tb` holds `iv_max`).
% local
xa_be_wasm_vlh_guard_specs(Specs, IvOp, Fx, Mc, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            S = al_car(Specs),
            BaseOp = [var, al_nth(0, S)],
            Sh = al_nth(3, S),
            Sc = al_nth(4, S),
            Lo = al_nth(6, S),
            Span = (al_nth(7, S) - Lo),
            R0 = xa_be_wasm_op(BaseOp, 126, nil, Fx, Mc, Acc),
            R1 = xa_be_wasm_op(IvOp, 126, nil, Fx, al_cdr(R0), al_car(R0)),
            A1 = begin
                _Th1 = xa_be_wasm_vlh_scale(Sh, Sc, al_car(R1)),
                _Th2 = xa_obj_wasm_op(124, _Th1),
                _Th3 = xa_obj_wasm_i64_const((Lo - 4096), _Th2),
                _Th4 = xa_obj_wasm_op(124, _Th3),
                _Th5 = xa_be_wasm_vlh_chk_le(Span, Fx, _Th4),
                xa_obj_wasm_op(113, _Th5)
            end,
            R2 = xa_be_wasm_op(BaseOp, 126, nil, Fx, al_cdr(R1), A1),
            A2 = begin
                _Th1_1 = xa_be_wasm_vlh_scale(Sh, Sc, xa_obj_wasm_local_get(maps:get("tb", Fx, nil), al_car(R2))),
                _Th2_1 = xa_obj_wasm_op(124, _Th1_1),
                _Th3_1 = xa_obj_wasm_i64_const((Lo - 4096), _Th2_1),
                _Th4_1 = xa_obj_wasm_op(124, _Th3_1),
                _Th5_1 = xa_be_wasm_vlh_chk_le(Span, Fx, _Th4_1),
                xa_obj_wasm_op(113, _Th5_1)
            end,
            xa_be_wasm_vlh_guard_specs(al_cdr(Specs), IvOp, Fx, al_cdr(R2), A2)
    end.

%% Emit unchecked i32 address `wrap(base + off)` for a loop-hoisted proven-in-bounds SIMD access; returns `(list acc mc mo)`.
%% Compute an already-proven-safe unchecked i32 address `(base + off)` for `v.load`/`v.store`, reusing hoisted
%% `b32-map` locals and `mchk-span["aff"]` constant displacements when available so SIMD loops emit `i32.add` + `off=k`.
xa_be_wasm_vmem_addr_unck(Base, Off, MaxMo, Fx, Mc, Acc) ->
    Bm = maps:get("b32-map", Fx, nil),
    Bl = case ((not (Bm =:= nil orelse Bm =:= [])) andalso (xa_air_v_op_tag(Base) =:= var)) of
        true -> maps:get(al_str(xa_air_v_op_arg1(Base)), Bm, nil);
        false -> nil
    end,
    Sp = maps:get("mchk-span", Fx, nil),
    Aff = case (Sp =:= nil orelse Sp =:= []) of
        true -> nil;
        false -> maps:get("aff", Sp, nil)
    end,
    Ap = case ((not (Aff =:= nil orelse Aff =:= [])) andalso (xa_air_v_op_tag(Off) =:= var)) of
        true -> maps:get(al_str(xa_air_v_op_arg1(Off)), Aff, nil);
        false -> nil
    end,
    Il = case ((not (Bm =:= nil orelse Bm =:= [])) andalso
        (not (Ap =:= nil orelse Ap =:= [])) andalso
        (al_cdr(Ap) >= 0) andalso
        (al_cdr(Ap) =< MaxMo)) of
        true -> maps:get(al_car(Ap), Bm, nil);
        false -> nil
    end,
    case (not (Il =:= nil orelse Il =:= [])) of
        true -> R0 = case (not (Bl =:= nil orelse Bl =:= [])) of
            true -> al_cons(xa_obj_wasm_local_get(Bl, Acc), Mc);
            false ->
                Rb = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
                al_cons(xa_obj_wasm_op(167, al_car(Rb)), al_cdr(Rb))
        end,
        [xa_obj_wasm_op(106, xa_obj_wasm_local_get(Il, al_car(R0))), al_cdr(R0), al_cdr(Ap)];
        false -> case (xa_air_v_op_tag(Off) =:= 'imm-i') of
            true -> K = xa_air_v_op_arg1(Off),
            R0_1 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
            case ((K >= 0) andalso (K =< MaxMo)) of
                true -> [xa_obj_wasm_op(167, al_car(R0_1)), al_cdr(R0_1), K];
                false -> [xa_obj_wasm_op(167, xa_obj_wasm_op(124, xa_obj_wasm_i64_const(K, al_car(R0_1)))), al_cdr(R0_1), 0]
            end;
            false -> R0_2 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
            R1 = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R0_2), al_car(R0_2)),
            [xa_obj_wasm_op(167, xa_obj_wasm_op(124, al_car(R1))), al_cdr(R1), 0]
        end
    end.

%% Merge extra skip keys `ks` from `extra` into `base-skip` map.
xa_be_wasm_vlh_merge_skip(Ks, Extra, BaseSkip) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> BaseSkip;
        false -> xa_be_wasm_vlh_merge_skip(al_cdr(Ks), Extra, al_put(BaseSkip, al_car(Ks), true))
    end.

%% Emit `v.load` or `v.store` (unchecked fast path when `mchk-skip` covers `(bi, ii)`, else `xa-be-wasm-vmem-addr`).
xa_be_wasm_emit_vmem(Ins, Bi, Ii, StoreP, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    _Vi = xa_be_wasm_vinfo(
        case al_truthy(StoreP) of
            true -> xa_be_wasm_vop_ty(al_nth(3, Args), Fx);
            false -> xa_air_v_dst_type(al_car(Dsts))
        end
    ),
    Skip = maps:get("mchk-skip", Fx, nil),
    Unck = ((not (Skip =:= nil orelse Skip =:= [])) andalso
        (not al_null(maps:get(al_wrap((al_wrap((Bi * 4294967296)) + Ii)), Skip, nil)))),
    R0 = case al_truthy(Unck) of
        true -> xa_be_wasm_vmem_addr_unck(al_nth(1, Args), al_nth(2, Args), 4096, Fx, Mc, Acc);
        false -> case al_truthy(xa_be_wasm_inline_mem_p(Bi, Fx, Mc)) of
            true -> Ri = xa_be_wasm_addr_inline(al_nth(1, Args), al_nth(2, Args), 16, Fx, Mc, Acc),
            [al_car(Ri), al_cdr(Ri), xa_be_wasm_moff(al_nth(2, Args))];
            false -> xa_be_wasm_vmem_addr(al_nth(1, Args), al_nth(2, Args), Fx, Mc, Acc)
        end
    end,
    case al_truthy(StoreP) of
        true ->
            R1 = xa_be_wasm_op(al_nth(3, Args), 123, nil, Fx, al_nth(1, R0), al_car(R0)),
            al_cons(xa_be_wasm_store_ty_o("vec", al_nth(2, R0), al_car(R1)), al_cdr(R1));
        false ->
            al_cons(xa_be_wasm_set(
    xa_air_v_dst_name(al_car(Dsts)),
    123,
    Fx,
    xa_be_wasm_load_ty_o("vec", al_nth(2, R0), al_car(R0))
), al_nth(1, R0))
    end.

%% Emit `h.const`, `l.fix.word`, `l.tag`, or `l.addr` with direct shadow-slot pre-push when `d0` is slot-resident.
xa_be_wasm_emit_slot_op(Ins, Op, D0, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Sk = xa_be_wasm_slot_of(D0, Fx),
    xa_be_wasm_str_case(
        Op,
        ("h.const")(case (not al_null(xa_be_wasm_kconst_of(D0, Fx))) of
            true -> al_cons(Acc, Mc);
            false ->
                Vt = xa_be_wasm_lvt(D0, Fx),
                R = xa_be_wasm_op(al_car(Args), Vt, true, Fx, Mc, xa_be_wasm_slot_pre(Sk, Fx, Acc)),
                al_cons(xa_be_wasm_set_pre(D0, Sk, Vt, Fx, al_car(R)), al_cdr(R))
        end),
        ("l.fix.word")(case al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(Ins), "tag0")) of
            true -> xa_be_wasm_move(Ins, Fx, Mc, Acc);
            false ->
                R_1 = xa_be_wasm_op(al_car(Args), 126, nil, Fx, Mc, xa_be_wasm_slot_pre(Sk, Fx, Acc)),
                al_cons(xa_be_wasm_set_pre(D0, Sk, 126, Fx, al_cons(131, xa_obj_wasm_i64_const(-8, al_car(R_1)))), al_cdr(R_1))
        end),
        ("l.tag")(begin
            R_2 = xa_be_wasm_op(al_car(Args), 126, nil, Fx, Mc, xa_be_wasm_slot_pre(Sk, Fx, Acc)),
            al_cons(xa_be_wasm_set_pre(
            D0,
            Sk,
            126,
            Fx,
            al_cons(124, xa_obj_wasm_i64_const(xa_air_v_op_arg1(al_nth(1, Args)), al_car(R_2)))
        ), al_cdr(R_2))
        end),
        else_(
            begin
                R_3 = xa_be_wasm_op(al_car(Args), 126, nil, Fx, Mc, xa_be_wasm_slot_pre(Sk, Fx, Acc)),
                al_cons(xa_be_wasm_set_pre(D0, Sk, 126, Fx, al_cons(131, xa_obj_wasm_i64_const(-8, al_car(R_3)))), al_cdr(R_3))
            end
        )
    ).

%% Fast exact f32 bit pattern for common float constants, avoiding `f64.const + f32.demote_f64` (returns u32 bits or nil).
xa_be_wasm_f32_exact_bits(F64Bits) ->
    case (F64Bits == 0) of
        true -> 0;
        false -> case (F64Bits == -9223372036854775808) of
            true -> 2147483648;
            false -> case (F64Bits == 4607182418800017408) of
                true -> 1065353216;
                false -> case (F64Bits == -4616189618054758400) of
                    true -> 3212836864;
                    false -> case (F64Bits == 4602678819172646912) of
                        true -> 1056964608;
                        false -> case (F64Bits == 4611686018427387904) of
                            true -> 1073741824;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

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

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

