% [Alien pure view (erlang) | 103 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_wasm_r5_media_leaf_rec/1, xa_be_wasm_fn_has_f64_loadx_p/3, xa_be_wasm_f64x2_match_dist/6, xa_be_wasm_emit_f64x2_dist_preloop/4, xa_be_wasm_fill64_rec/1, xa_be_wasm_bulk_rt_overrides/0, xa_be_wasm_r5_png_overrides/0, xa_be_wasm_relocal_freq/3, xa_be_wasm_hoist_blk_suf/1, xa_be_wasm_rslot2_body/2, xa_be_wasm_rslot3_body/3, xa_be_wasm_wslot2_body/2, xa_be_wasm_wslot3_body/3, xa_be_wasm_stub_peep_map_ext/2, xa_be_wasm_peep_rslot_pair/3, xa_be_wasm_peep_wslot_pair/3, xa_be_wasm_peep_wrap_ext/2, xa_be_wasm_pcp_eqz/3, xa_be_wasm_pcp_sink2/6, xa_be_wasm_br_prefer_inv_p/2, xa_be_wasm_emit_br_select/7, xa_be_wasm_scfg_inlif2_try/7, xa_be_wasm_scfg_emit_inlif2/6, xa_be_wasm_wave2_selftest/0]).

%% Emit a 0xFD-prefixed SIMD128 memory instruction with (align, offset) memarg.
% local
xa_r5w_vmem(Sub, Align, Off, Acc) ->
    xa_obj_wasm_uleb(Off, xa_obj_wasm_uleb(Align, xa_obj_wasm_simd(Sub, Acc))).

%% Emit v128.load align=0 offset=off.
% local
xa_r5w_vld(Off, Acc) ->
    xa_r5w_vmem(0, 0, Off, Acc).

%% Emit v128.store align=0 offset=off.
% local
xa_r5w_vst(Off, Acc) ->
    xa_r5w_vmem(11, 0, Off, Acc).

%% Emit v128.load32_zero align=0 offset=off (sub=92).
% local
xa_r5w_vld32z(Off, Acc) ->
    xa_r5w_vmem(92, 0, Off, Acc).

%% Emit v128.load64_zero align=0 offset=off (sub=93).
% local
xa_r5w_vld64z(Off, Acc) ->
    xa_r5w_vmem(93, 0, Off, Acc).

%% Emit v128.store16/32/64_lane (sub=89/90/91) align=0 offset=off lane=lane.
% local
xa_r5w_vst_lane(Sub, Off, Lane, Acc) ->
    al_cons(Lane, xa_r5w_vmem(Sub, 0, Off, Acc)).

%% Emit i8x16.shuffle (sub=13) with 16 lane bytes.
% local
xa_r5w_shuf(Lanes, Acc) ->
    xa_obj_wasm_simd_bytes(13, Lanes, Acc).

%% Emit v128.const with 16 raw immediate bytes.
% local
xa_r5w_vconst(Bs, Acc) ->
    xa_obj_wasm_simd_bytes(12, Bs, Acc).

%% Emit local.set dst (i32.wrap_i64 (local.get src)).
% local
xa_r5w_wrap(Src, Dst, Acc) ->
    xa_be_wasm_asm(Acc, lget(Src), op(167), lset(Dst)).

%% Emit local.set loc (i32.add (local.get loc) (i32.const imm)).
% local
xa_r5w_add32(Loc, Imm, Acc) ->
    xa_be_wasm_asm(Acc, lget(Loc), i32(Imm), op(106), lset(Loc)).

%% Emit a list of n repeated valtype bytes onto acc.
% local
xa_r5w_rep(N, Vt, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_r5w_rep(al_wrap((N - 1)), Vt, al_cons(Vt, Acc))
    end.

%% Emit exact 2-byte (bpp==2), 3-byte (bpp==3), or 4-byte (bpp==4) store of i32 local `vloc` to [dp=local 6].
%% Params/locals: 6=dp, 7=rp, 8=pp, 9=rb, 10=bpp, 11=done, vloc=pixel i32.
% local
xa_r5w_png_st_px(Vloc, Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(10),
        i32(4),
        op(70),
        nil,
        lget(6),
        lget(Vloc),
        op(54),
        xa_obj_wasm_uleb(0),
        xa_obj_wasm_uleb(0),
        else_(),
        lget(6),
        lget(Vloc),
        op(59),
        xa_obj_wasm_uleb(0),
        xa_obj_wasm_uleb(0),
        lget(10),
        i32(3),
        op(70),
        nil,
        lget(6),
        lget(Vloc),
        i32(16),
        op(118),
        op(58),
        xa_obj_wasm_uleb(0),
        xa_obj_wasm_uleb(2),
        end_(),
        end_(),
        lget(6),
        lget(10),
        op(106),
        lset(6),
        lget(7),
        lget(10),
        op(106),
        lset(7),
        lget(8),
        lget(10),
        op(106),
        lset(8),
        lget(11),
        lget(10),
        op(106),
        ltee(11),
        i32(4),
        op(106),
        lget(9),
        op(77),
        xa_obj_wasm_br_if(0)
    ).

%% Emit tight Wasm32 bpp=1 PNG unfilter loops for Sub/FirstPaeth (1/6), Avg (3), FirstRowAvg (5, no pp load), Paeth (4).
%% Uses i32 locals: 5=flt, 6=dp, 7=rp, 8=pp, 9=rb, 11=done, 12=cnt, 22=a, 23=c, 24=b, 25=pa/min, 26=pb, 27=pc, 28=pr.
% local
xa_r5w_png_bpp1(Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(9),
        i32(0),
        op(74),
        nil,
        lget(5),
        i32(1),
        op(70),
        lget(5),
        i32(6),
        op(70),
        op(114),
        nil,
        i32(0),
        lset(22),
        lget(9),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(6),
        lget(22),
        lget(7),
        mem(45, 0, 0),
        op(106),
        i32(255),
        op(113),
        ltee(22),
        mem(58, 0, 0),
        xa_r5w_add32(6, 1),
        xa_r5w_add32(7, 1),
        lget(12),
        i32(1),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        else_(),
        lget(5),
        i32(3),
        op(70),
        nil,
        i32(0),
        lset(22),
        lget(9),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(6),
        lget(22),
        lget(8),
        mem(45, 0, 0),
        op(106),
        i32(1),
        op(118),
        lget(7),
        mem(45, 0, 0),
        op(106),
        i32(255),
        op(113),
        ltee(22),
        mem(58, 0, 0),
        xa_r5w_add32(6, 1),
        xa_r5w_add32(7, 1),
        xa_r5w_add32(8, 1),
        lget(12),
        i32(1),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        else_(),
        lget(5),
        i32(5),
        op(70),
        nil,
        i32(0),
        lset(22),
        lget(9),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(6),
        lget(22),
        i32(1),
        op(118),
        lget(7),
        mem(45, 0, 0),
        op(106),
        i32(255),
        op(113),
        ltee(22),
        mem(58, 0, 0),
        xa_r5w_add32(6, 1),
        xa_r5w_add32(7, 1),
        lget(12),
        i32(1),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        else_(),
        lget(5),
        i32(4),
        op(70),
        nil,
        i32(0),
        lset(22),
        i32(0),
        lset(23),
        lget(9),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(8),
        mem(45, 0, 0),
        ltee(24),
        lget(23),
        op(107),
        ltee(25),
        lget(22),
        lget(23),
        op(107),
        ltee(26),
        op(106),
        lset(27),
        lget(25),
        i32(0),
        op(72),
        nil,
        i32(0),
        lget(25),
        op(107),
        lset(25),
        end_(),
        lget(26),
        i32(0),
        op(72),
        nil,
        i32(0),
        lget(26),
        op(107),
        lset(26),
        end_(),
        lget(27),
        i32(0),
        op(72),
        nil,
        i32(0),
        lget(27),
        op(107),
        lset(27),
        end_(),
        lget(22),
        lset(28),
        lget(26),
        lget(25),
        op(72),
        nil,
        lget(26),
        lset(25),
        lget(24),
        lset(28),
        end_(),
        lget(27),
        lget(25),
        op(72),
        nil,
        lget(23),
        lset(28),
        end_(),
        lget(6),
        lget(28),
        lget(7),
        mem(45, 0, 0),
        op(106),
        i32(255),
        op(113),
        ltee(22),
        mem(58, 0, 0),
        lget(24),
        lset(23),
        xa_r5w_add32(6, 1),
        xa_r5w_add32(7, 1),
        xa_r5w_add32(8, 1),
        lget(12),
        i32(1),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        end_(),
        end_(),
        end_(),
        end_(),
        end_()
    ).

%% Emit SIMD128 `rt_r5_png_unfilter_hw(fbm, dp, rp, pp, rb) -> done`.
%% Accelerates Up (16B/iter across all bpp), bpp=1 tight loops, and bpp in {2, 3, 4} SIMD loops.
% local
xa_r5w_png_unfilter_rec() ->
    Body = xa_be_wasm_asm(
        nil,
        xa_r5w_wrap(0, 5),
        xa_r5w_wrap(1, 6),
        xa_r5w_wrap(2, 7),
        xa_r5w_wrap(3, 8),
        xa_r5w_wrap(4, 9),
        lget(5),
        i32(4),
        op(118),
        i32(15),
        op(113),
        lset(10),
        lget(5),
        i32(15),
        op(113),
        lset(5),
        i32(0),
        lset(11),
        lget(5),
        i32(2),
        op(70),
        nil,
        lget(9),
        i32(16),
        op(79),
        nil,
        lget(9),
        i32(-16),
        op(113),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(6),
        lget(7),
        xa_r5w_vld(0),
        lget(8),
        xa_r5w_vld(0),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(6, 16),
        xa_r5w_add32(7, 16),
        xa_r5w_add32(8, 16),
        lget(12),
        i32(16),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        end_(),
        else_(),
        lget(10),
        i32(1),
        op(70),
        nil,
        xa_r5w_png_bpp1(),
        else_(),
        lget(9),
        i32(4),
        op(79),
        lget(10),
        i32(2),
        op(70),
        lget(10),
        i32(3),
        op(70),
        op(114),
        lget(10),
        i32(4),
        op(70),
        op(114),
        op(113),
        nil,
        lget(5),
        i32(4),
        op(70),
        nil,
        i32(0),
        xa_obj_wasm_simd(17),
        ltee(13),
        lset(14),
        i32(255),
        xa_obj_wasm_simd(16),
        lset(21),
        xa_obj_wasm_loop(64),
        lget(7),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(137),
        lset(15),
        lget(8),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(137),
        lset(16),
        lget(16),
        lget(14),
        xa_obj_wasm_simd(145),
        ltee(17),
        lget(13),
        lget(14),
        xa_obj_wasm_simd(145),
        ltee(18),
        xa_obj_wasm_simd(142),
        xa_obj_wasm_simd(128),
        lset(19),
        lget(17),
        xa_obj_wasm_simd(128),
        lset(17),
        lget(18),
        xa_obj_wasm_simd(128),
        lset(18),
        lget(17),
        lget(18),
        xa_obj_wasm_simd(150),
        lget(19),
        xa_obj_wasm_simd(150),
        lset(20),
        lget(13),
        lget(16),
        lget(14),
        lget(18),
        lget(20),
        xa_obj_wasm_simd(45),
        xa_obj_wasm_simd(82),
        lget(17),
        lget(20),
        xa_obj_wasm_simd(45),
        xa_obj_wasm_simd(82),
        lget(15),
        xa_obj_wasm_simd(142),
        lget(21),
        xa_obj_wasm_simd(78),
        ltee(13),
        lget(13),
        xa_obj_wasm_simd(102),
        xa_obj_wasm_simd_bytes(27, [0]),
        lset(12),
        lget(16),
        lset(14),
        xa_r5w_png_st_px(12),
        end_(),
        else_(),
        lget(5),
        i32(1),
        op(70),
        lget(5),
        i32(6),
        op(70),
        op(114),
        nil,
        i32(0),
        xa_obj_wasm_simd(17),
        lset(13),
        xa_obj_wasm_loop(64),
        lget(13),
        lget(7),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(13),
        xa_obj_wasm_simd_bytes(27, [0]),
        lset(12),
        xa_r5w_png_st_px(12),
        end_(),
        else_(),
        lget(5),
        i32(3),
        op(70),
        lget(5),
        i32(5),
        op(70),
        op(114),
        nil,
        i32(0),
        xa_obj_wasm_simd(17),
        ltee(13),
        lset(16),
        i32(1),
        xa_obj_wasm_simd(15),
        lset(21),
        xa_obj_wasm_loop(64),
        lget(5),
        i32(3),
        op(70),
        nil,
        lget(8),
        xa_r5w_vld32z(0),
        lset(16),
        end_(),
        lget(13),
        lget(16),
        xa_obj_wasm_simd(123),
        lget(13),
        lget(16),
        xa_obj_wasm_simd(81),
        lget(21),
        xa_obj_wasm_simd(78),
        xa_obj_wasm_simd(113),
        lget(7),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(13),
        xa_obj_wasm_simd_bytes(27, [0]),
        lset(12),
        xa_r5w_png_st_px(12),
        end_(),
        end_(),
        end_(),
        end_(),
        end_(),
        end_(),
        end_(),
        lget(11),
        op(173)
    ),
    [
        "rt_r5_png_unfilter_hw",
        xa_r5w_rep(5, 126, nil),
        [126],
        xa_r5w_rep(8, 127, xa_r5w_rep(9, 123, xa_r5w_rep(7, 127, nil))),
        Body
    ].

%% Emit SIMD128 VP8L serial modes 5, 6, 10 (exact floor ~avgr_u(~a,~b)) and 12, 13 (exact ClampAddSubtract Full/Half).
%% Locals: 4=op, 5=dp, 6=pp, 7=px, 8=done, 9=cnt, 10=v_ff/v_L, 11=v_L/v_TL, 12=v_T, 13=v_TR/v_df, 14=v_tmp.
% local
xa_r5w_vp8l_ext(Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(4),
        i32(5),
        op(70),
        nil,
        i32(-1),
        xa_obj_wasm_simd(15),
        lset(10),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(11),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(6),
        xa_r5w_vld32z(8),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        lget(6),
        xa_r5w_vld32z(4),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        else_(),
        lget(4),
        i32(6),
        op(70),
        nil,
        i32(-1),
        xa_obj_wasm_simd(15),
        lset(10),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(11),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(6),
        xa_r5w_vld32z(0),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        else_(),
        lget(4),
        i32(10),
        op(70),
        nil,
        i32(-1),
        xa_obj_wasm_simd(15),
        lset(10),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(11),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(6),
        xa_r5w_vld32z(0),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        lget(6),
        xa_r5w_vld32z(4),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(6),
        xa_r5w_vld32z(8),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        xa_obj_wasm_simd(123),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        else_(),
        lget(4),
        i32(12),
        op(70),
        nil,
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(11),
        xa_obj_wasm_simd(137),
        lget(6),
        xa_r5w_vld32z(4),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(142),
        lget(6),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(145),
        ltee(12),
        lget(12),
        xa_obj_wasm_simd(102),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        else_(),
        lget(4),
        i32(13),
        op(70),
        nil,
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(11),
        xa_obj_wasm_simd(137),
        lget(6),
        xa_r5w_vld32z(4),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(142),
        i32(1),
        xa_obj_wasm_simd(141),
        ltee(12),
        lget(6),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(145),
        ltee(13),
        lget(13),
        i32(15),
        xa_obj_wasm_simd(141),
        xa_obj_wasm_simd(142),
        i32(1),
        xa_obj_wasm_simd(140),
        lget(12),
        xa_obj_wasm_simd(142),
        lset(14),
        lget(5),
        lget(14),
        lget(14),
        xa_obj_wasm_simd(102),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        end_(),
        end_(),
        end_(),
        end_(),
        end_()
    ).

%% Emit SIMD128 `rt_r5_vp8l_xform_hw(opm, dp, pp, px) -> done`.
%% Accelerates op 0, parallel ops 2/3/4/8/9 (4px/iter), and serial ops 5/6/10/12/13.
% local
xa_r5w_vp8l_xform_rec() ->
    Body = xa_be_wasm_asm(
        nil,
        xa_r5w_wrap(0, 4),
        xa_r5w_wrap(1, 5),
        xa_r5w_wrap(2, 6),
        xa_r5w_wrap(3, 7),
        lget(4),
        i32(255),
        op(113),
        lset(4),
        i32(0),
        lset(8),
        lget(4),
        op(69),
        nil,
        lget(7),
        i32(4),
        op(79),
        nil,
        xa_r5w_vconst([1, 255, 1, 255, 5, 255, 5, 255, 9, 255, 9, 255, 13, 255, 13, 255]),
        lset(10),
        lget(7),
        i32(-4),
        op(113),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(5),
        xa_r5w_vld(0),
        ltee(11),
        lget(11),
        lget(10),
        xa_obj_wasm_simd(14),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(5, 16),
        lget(9),
        i32(4),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        end_(),
        else_(),
        lget(4),
        i32(14),
        op(70),
        nil,
        lget(7),
        i32(4),
        op(79),
        nil,
        lget(6),
        op(44),
        op(0),
        op(0),
        i32(65535),
        op(113),
        xa_obj_wasm_simd(17),
        lset(10),
        lget(6),
        op(44),
        op(0),
        op(1),
        i32(65535),
        op(113),
        xa_obj_wasm_simd(17),
        lset(11),
        lget(6),
        op(44),
        op(0),
        op(2),
        i32(65535),
        op(113),
        xa_obj_wasm_simd(17),
        lset(12),
        i32(16711680),
        xa_obj_wasm_simd(17),
        lset(13),
        i32(255),
        xa_obj_wasm_simd(17),
        lset(14),
        lget(7),
        i32(-4),
        op(113),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        xa_r5w_vld(0),
        ltee(15),
        i32(8),
        xa_obj_wasm_simd(140),
        ltee(16),
        lget(10),
        xa_obj_wasm_simd(149),
        i32(5),
        xa_obj_wasm_simd(140),
        i32(16),
        xa_obj_wasm_simd(171),
        lget(13),
        xa_obj_wasm_simd(78),
        lget(15),
        xa_obj_wasm_simd(110),
        lset(15),
        lget(5),
        lget(15),
        lget(16),
        lget(11),
        xa_obj_wasm_simd(149),
        i32(5),
        xa_obj_wasm_simd(140),
        lget(15),
        i32(8),
        xa_obj_wasm_simd(139),
        i32(8),
        xa_obj_wasm_simd(140),
        i32(16),
        xa_obj_wasm_simd(173),
        lget(12),
        xa_obj_wasm_simd(149),
        i32(5),
        xa_obj_wasm_simd(140),
        xa_obj_wasm_simd(142),
        lget(14),
        xa_obj_wasm_simd(78),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(5, 16),
        lget(9),
        i32(4),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        end_(),
        else_(),
        lget(4),
        i32(2),
        op(70),
        lget(4),
        i32(3),
        op(70),
        op(114),
        lget(4),
        i32(4),
        op(70),
        op(114),
        nil,
        lget(7),
        i32(4),
        op(79),
        nil,
        lget(4),
        i32(2),
        op(70),
        nil,
        xa_r5w_add32(6, 4),
        else_(),
        lget(4),
        i32(3),
        op(70),
        nil,
        xa_r5w_add32(6, 8),
        end_(),
        end_(),
        lget(7),
        i32(-4),
        op(113),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(5),
        xa_r5w_vld(0),
        lget(6),
        xa_r5w_vld(0),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(5, 16),
        xa_r5w_add32(6, 16),
        lget(9),
        i32(4),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        end_(),
        else_(),
        lget(4),
        i32(8),
        op(70),
        lget(4),
        i32(9),
        op(70),
        op(114),
        nil,
        lget(7),
        i32(4),
        op(79),
        nil,
        lget(4),
        i32(9),
        op(70),
        nil,
        xa_r5w_add32(6, 4),
        end_(),
        i32(1),
        xa_obj_wasm_simd(15),
        lset(10),
        lget(7),
        i32(-4),
        op(113),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(6),
        xa_r5w_vld(0),
        lset(11),
        lget(6),
        xa_r5w_vld(4),
        lset(12),
        lget(5),
        lget(5),
        xa_r5w_vld(0),
        lget(11),
        lget(12),
        xa_obj_wasm_simd(123),
        lget(11),
        lget(12),
        xa_obj_wasm_simd(81),
        lget(10),
        xa_obj_wasm_simd(78),
        xa_obj_wasm_simd(113),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(5, 16),
        xa_r5w_add32(6, 16),
        lget(9),
        i32(4),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end_(),
        end_(),
        else_(),
        xa_r5w_vp8l_ext(),
        end_(),
        end_(),
        end_(),
        end_(),
        lget(8),
        op(173)
    ),
    [
        "rt_r5_vp8l_xform_hw",
        xa_r5w_rep(4, 126, nil),
        [126],
        xa_r5w_rep(6, 127, xa_r5w_rep(7, 123, nil)),
        Body
    ].

%% Pack two signed 16-bit constants into one 32-bit word for i32x4.splat.
% local
xa_r5w_p16(A, B) ->
    (al_mod((A + 65536), 65536) + (al_mod((B + 65536), 65536) * 65536)).

%% Emit 8x8 i16 in-register transpose on v128 locals [base..base+7] using scratch [tmp..tmp+7].
% local
xa_r5w_tr8x8_i16(Base, Tmp, Acc) ->
    Lo16 = [0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23],
    Hi16 = [8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31],
    Lo32 = [0, 1, 2, 3, 16, 17, 18, 19, 4, 5, 6, 7, 20, 21, 22, 23],
    Hi32 = [8, 9, 10, 11, 24, 25, 26, 27, 12, 13, 14, 15, 28, 29, 30, 31],
    Lo64 = [0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23],
    Hi64 = [8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31],
    R0 = Base,
    R1 = (Base + 1),
    R2 = (Base + 2),
    R3 = (Base + 3),
    R4 = (Base + 4),
    R5 = (Base + 5),
    R6 = (Base + 6),
    R7 = (Base + 7),
    T0 = Tmp,
    T1 = (Tmp + 1),
    T2 = (Tmp + 2),
    T3 = (Tmp + 3),
    T4 = (Tmp + 4),
    T5 = (Tmp + 5),
    T6 = (Tmp + 6),
    T7 = (Tmp + 7),
    xa_be_wasm_asm(
        Acc,
        lget(R0),
        lget(R1),
        xa_r5w_shuf(Lo16),
        lset(T0),
        lget(R0),
        lget(R1),
        xa_r5w_shuf(Hi16),
        lset(T1),
        lget(R2),
        lget(R3),
        xa_r5w_shuf(Lo16),
        lset(T2),
        lget(R2),
        lget(R3),
        xa_r5w_shuf(Hi16),
        lset(T3),
        lget(R4),
        lget(R5),
        xa_r5w_shuf(Lo16),
        lset(T4),
        lget(R4),
        lget(R5),
        xa_r5w_shuf(Hi16),
        lset(T5),
        lget(R6),
        lget(R7),
        xa_r5w_shuf(Lo16),
        lset(T6),
        lget(R6),
        lget(R7),
        xa_r5w_shuf(Hi16),
        lset(T7),
        lget(T0),
        lget(T2),
        xa_r5w_shuf(Lo32),
        lset(R0),
        lget(T0),
        lget(T2),
        xa_r5w_shuf(Hi32),
        lset(R1),
        lget(T1),
        lget(T3),
        xa_r5w_shuf(Lo32),
        lset(R2),
        lget(T1),
        lget(T3),
        xa_r5w_shuf(Hi32),
        lset(R3),
        lget(T4),
        lget(T6),
        xa_r5w_shuf(Lo32),
        lset(R4),
        lget(T4),
        lget(T6),
        xa_r5w_shuf(Hi32),
        lset(R5),
        lget(T5),
        lget(T7),
        xa_r5w_shuf(Lo32),
        lset(R6),
        lget(T5),
        lget(T7),
        xa_r5w_shuf(Hi32),
        lset(R7),
        lget(R0),
        lget(R4),
        xa_r5w_shuf(Lo64),
        lset(T0),
        lget(R0),
        lget(R4),
        xa_r5w_shuf(Hi64),
        lset(T1),
        lget(R1),
        lget(R5),
        xa_r5w_shuf(Lo64),
        lset(T2),
        lget(R1),
        lget(R5),
        xa_r5w_shuf(Hi64),
        lset(T3),
        lget(R2),
        lget(R6),
        xa_r5w_shuf(Lo64),
        lset(T4),
        lget(R2),
        lget(R6),
        xa_r5w_shuf(Hi64),
        lset(T5),
        lget(R3),
        lget(R7),
        xa_r5w_shuf(Lo64),
        lset(T6),
        lget(R3),
        lget(R7),
        xa_r5w_shuf(Hi64),
        lset(T7),
        lget(T0),
        lset(R0),
        lget(T1),
        lset(R1),
        lget(T2),
        lset(R2),
        lget(T3),
        lset(R3),
        lget(T4),
        lset(R4),
        lget(T5),
        lset(R5),
        lget(T6),
        lset(R6),
        lget(T7),
        lset(R7)
    ).

%% Push i32x4.dot_i16x8_s(pA, splat(cA)) + i32x4.dot_i16x8_s(pB, splat(cB)) onto Wasm stack.
% local
xa_r5w_dot4(Pa, Ca, Pb, Cb, Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(Pa),
        i32(Ca),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lget(Pb),
        i32(Cb),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        xa_obj_wasm_simd(174)
    ).

%% Store one IDCT 4-col half output lane k: hi-p=nil stores to t_k (18+k), hi-p=t narrows (t_k, hi_k) to r_k (10+k).
% local
xa_r5w_idct_st(HiP, Shift, K, Tloc, OpSign, Sloc, A) ->
    case al_truthy(HiP) of
        true ->
            xa_be_wasm_asm(
                A,
                lget((18 + K)),
                lget(Tloc),
                lget(Sloc),
                xa_obj_wasm_simd(OpSign),
                i32(Shift),
                xa_obj_wasm_simd(172),
                xa_obj_wasm_simd(133),
                lset((10 + K))
            );
        false ->
            xa_be_wasm_asm(
                A,
                lget(Tloc),
                lget(Sloc),
                xa_obj_wasm_simd(OpSign),
                i32(Shift),
                xa_obj_wasm_simd(172),
                lset((18 + K))
            )
    end.

%% Emit one 4-col IDCT half (hi-p=nil stores 8 i32x4 into t0..t7; hi-p=t narrows (t_k, hi_k) into r0..r7).
%% Locals: r0..r7 at base (10..17), t0..t7 at tmp (18..25), e0..e7 at 26..33, p0..p3 at 34..37.
% local
xa_r5w_idct_half(HiP, Bias, Shift, Acc) ->
    Shf = case al_truthy(HiP) of
        true -> [8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31];
        false -> [0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23]
    end,
    A0 = xa_be_wasm_asm(
        Acc,
        lget(10),
        lget(14),
        xa_r5w_shuf(Shf),
        lset(34),
        lget(12),
        lget(16),
        xa_r5w_shuf(Shf),
        lset(35),
        lget(17),
        lget(15),
        xa_r5w_shuf(Shf),
        lset(36),
        lget(13),
        lget(11),
        xa_r5w_shuf(Shf),
        lset(37),
        lget(34),
        i32(xa_r5w_p16(8192, 8192)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lset(30),
        lget(34),
        i32(xa_r5w_p16(8192, -8192)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lset(31),
        lget(35),
        i32(xa_r5w_p16(4433, -10704)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lset(32),
        lget(35),
        i32(xa_r5w_p16(10703, 4433)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lset(33),
        lget(30),
        lget(33),
        xa_obj_wasm_simd(174),
        i32(Bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        lset(26),
        lget(30),
        lget(33),
        xa_obj_wasm_simd(177),
        i32(Bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        lset(27),
        lget(31),
        lget(32),
        xa_obj_wasm_simd(174),
        i32(Bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        lset(28),
        lget(31),
        lget(32),
        xa_obj_wasm_simd(177),
        i32(Bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        lset(29),
        xa_r5w_dot4(36, xa_r5w_p16(-11363, 9633), 37, xa_r5w_p16(-6436, 2260)),
        lset(30),
        xa_r5w_dot4(36, xa_r5w_p16(9633, 2261), 37, xa_r5w_p16(-11362, 6437)),
        lset(31),
        xa_r5w_dot4(36, xa_r5w_p16(-6436, -11362), 37, xa_r5w_p16(-2259, 9633)),
        lset(32),
        xa_r5w_dot4(36, xa_r5w_p16(2260, 6437), 37, xa_r5w_p16(9633, 11363)),
        lset(33)
    ),
    xa_r5w_idct_st(
        HiP,
        Shift,
        7,
        26,
        177,
        33,
        xa_r5w_idct_st(
            HiP,
            Shift,
            6,
            28,
            177,
            32,
            xa_r5w_idct_st(
                HiP,
                Shift,
                5,
                29,
                177,
                31,
                xa_r5w_idct_st(
                    HiP,
                    Shift,
                    4,
                    27,
                    177,
                    30,
                    xa_r5w_idct_st(
                        HiP,
                        Shift,
                        3,
                        27,
                        174,
                        30,
                        xa_r5w_idct_st(
                            HiP,
                            Shift,
                            2,
                            29,
                            174,
                            31,
                            xa_r5w_idct_st(HiP, Shift, 1, 28, 174, 32, xa_r5w_idct_st(HiP, Shift, 0, 26, 174, 33, A0))
                        )
                    )
                )
            )
        )
    ).

%% Load 8 i64 coefficients of row `r` from `[cp + r*64]`, OR (cv+1024) into local 8, pack 8 i16s into local (10+r).
% local
xa_r5w_idct_ld_row(R, C, Acc) ->
    case (C >= 8) of
        true -> Acc;
        false ->
            xa_r5w_idct_ld_row(
                R,
                al_wrap((C + 1)),
                xa_be_wasm_asm(
                    Acc,
                    lget(6),
                    mem(41, 3, al_wrap((al_wrap((al_wrap((R * 8)) + C)) * 8))),
                    ltee(9),
                    i64(1024),
                    op(124),
                    lget(8),
                    op(132),
                    lset(8),
                    lget(9),
                    op(167),
                    xa_obj_wasm_simd_bytes(26, [C])
                )
            )
    end.

%% Load all 8 rows of i64 coefficients into v128 locals 10..17 with single-pass [-1024, 1023] range accumulator.
% local
xa_r5w_idct_ld_all(R, Acc) ->
    case (R >= 8) of
        true -> Acc;
        false ->
            xa_r5w_idct_ld_all(
                al_wrap((R + 1)),
                xa_be_wasm_asm(
                    xa_r5w_idct_ld_row(R, 0, xa_be_wasm_asm(Acc, i32(0), xa_obj_wasm_simd(17))),
                    lset((10 + R))
                )
            )
    end.

%% Store 8 rows of 8 clamped u8 pixels from v128 locals 10..17 into [dp + r * stride_b].
% local
xa_r5w_idct_st_all(R, Acc) ->
    case (R >= 8) of
        true -> Acc;
        false ->
            xa_r5w_idct_st_all(
                al_wrap((R + 1)),
                xa_be_wasm_asm(
                    Acc,
                    lget(4),
                    lget((10 + R)),
                    i32(128),
                    xa_obj_wasm_simd(16),
                    xa_obj_wasm_simd(142),
                    ltee(18),
                    lget(18),
                    xa_obj_wasm_simd(102),
                    xa_r5w_vst_lane(91, 0, 0),
                    lget(4),
                    lget(5),
                    op(106),
                    lset(4)
                )
            )
    end.

%% Emit SIMD128 `rt_r5_idct8x8_hw(dp, stride4, cp, mode) -> 1` (returns 0 if any |c| > 1023).
% local
xa_r5w_idct8x8_rec() ->
    Body = xa_be_wasm_asm(
        nil,
        xa_r5w_wrap(0, 4),
        xa_r5w_wrap(1, 5),
        xa_r5w_wrap(2, 6),
        lget(5),
        i32(2),
        op(116),
        lset(5),
        i64(0),
        lset(8),
        xa_r5w_idct_ld_all(0),
        lget(8),
        i64(-2048),
        op(131),
        op(80),
        nil,
        xa_r5w_idct_half(nil, 1024, 11),
        xa_r5w_idct_half(true, 1024, 11),
        xa_r5w_tr8x8_i16(10, 18),
        xa_r5w_idct_half(nil, 131072, 18),
        xa_r5w_idct_half(true, 131072, 18),
        xa_r5w_tr8x8_i16(10, 18),
        xa_r5w_idct_st_all(0),
        i64(1),
        else_(),
        i64(0),
        end_()
    ),
    [
        "rt_r5_idct8x8_hw",
        xa_r5w_rep(4, 126, nil),
        [126],
        xa_r5w_rep(4, 127, xa_r5w_rep(2, 126, xa_r5w_rep(28, 123, nil))),
        Body
    ].

%% Store one FDCT 4-col half output lane k: hi-p=nil stores to t_k (26+k), hi-p=t narrows (t_k, hi_k) to r_k (18+k).
% local
xa_r5w_fdct_st(HiP, K, A) ->
    case al_truthy(HiP) of
        true -> xa_be_wasm_asm(A, lset(42), lget((26 + K)), lget(42), xa_obj_wasm_simd(133), lset((18 + K)));
        false -> xa_be_wasm_asm(A, lset((26 + K)))
    end.

%% Emit one 4-col FDCT half on v128 locals 18..25 (hi-p=nil -> t0..t7 at 26..33; hi-p=t -> narrow into 18..25).
%% Scratch: b0..b3 at 34..37 (t10,t13,t11,t12 / t4..t7), p0..p3 at 38..41.
% local
xa_r5w_fdct_half(HiP, P2, Acc) ->
    Shf = case al_truthy(HiP) of
        true -> [8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31];
        false -> [0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23]
    end,
    Bias = case al_truthy(P2) of
        true -> 16384;
        false -> 1024
    end,
    Sh = case al_truthy(P2) of
        true -> 15;
        false -> 11
    end,
    A0 = xa_be_wasm_asm(
        Acc,
        lget(18),
        lget(25),
        xa_obj_wasm_simd(142),
        lset(34),
        lget(19),
        lget(24),
        xa_obj_wasm_simd(142),
        lset(35),
        lget(20),
        lget(23),
        xa_obj_wasm_simd(142),
        lset(36),
        lget(21),
        lget(22),
        xa_obj_wasm_simd(142),
        lset(37),
        lget(18),
        lget(25),
        xa_obj_wasm_simd(145),
        lset(38),
        lget(19),
        lget(24),
        xa_obj_wasm_simd(145),
        lset(39),
        lget(20),
        lget(23),
        xa_obj_wasm_simd(145),
        lset(40),
        lget(21),
        lget(22),
        xa_obj_wasm_simd(145),
        lset(41),
        lget(41),
        lget(40),
        xa_r5w_shuf(Shf),
        lset(42),
        lget(39),
        lget(38),
        xa_r5w_shuf(Shf),
        lset(39),
        lget(42),
        lset(38),
        lget(34),
        lget(37),
        xa_obj_wasm_simd(142),
        lget(35),
        lget(36),
        xa_obj_wasm_simd(142),
        xa_r5w_shuf(Shf),
        lset(40),
        lget(35),
        lget(36),
        xa_obj_wasm_simd(145),
        lget(34),
        lget(37),
        xa_obj_wasm_simd(145),
        xa_r5w_shuf(Shf),
        lset(41)
    ),
    A1 = xa_r5w_fdct_st(
        HiP,
        0,
        case al_truthy(P2) of
            true ->
                xa_be_wasm_asm(
                    A0,
                    lget(40),
                    i32(xa_r5w_p16(1, 1)),
                    xa_obj_wasm_simd(17),
                    xa_obj_wasm_simd(186),
                    i32(2),
                    xa_obj_wasm_simd(17),
                    xa_obj_wasm_simd(174),
                    i32(2),
                    xa_obj_wasm_simd(172)
                );
            false ->
                xa_be_wasm_asm(
                    A0,
                    lget(40),
                    i32(xa_r5w_p16(1, 1)),
                    xa_obj_wasm_simd(17),
                    xa_obj_wasm_simd(186),
                    i32(2),
                    xa_obj_wasm_simd(171)
                )
        end
    ),
    A2 = xa_r5w_fdct_st(
        HiP,
        4,
        case al_truthy(P2) of
            true ->
                xa_be_wasm_asm(
                    A1,
                    lget(40),
                    i32(xa_r5w_p16(1, -1)),
                    xa_obj_wasm_simd(17),
                    xa_obj_wasm_simd(186),
                    i32(2),
                    xa_obj_wasm_simd(17),
                    xa_obj_wasm_simd(174),
                    i32(2),
                    xa_obj_wasm_simd(172)
                );
            false ->
                xa_be_wasm_asm(
                    A1,
                    lget(40),
                    i32(xa_r5w_p16(1, -1)),
                    xa_obj_wasm_simd(17),
                    xa_obj_wasm_simd(186),
                    i32(2),
                    xa_obj_wasm_simd(171)
                )
        end
    ),
    A3 = xa_r5w_fdct_st(
        HiP,
        2,
        xa_be_wasm_asm(
            A2,
            lget(41),
            i32(xa_r5w_p16(4433, 10703)),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(186),
            i32(Bias),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(174),
            i32(Sh),
            xa_obj_wasm_simd(172)
        )
    ),
    A4 = xa_r5w_fdct_st(
        HiP,
        6,
        xa_be_wasm_asm(
            A3,
            lget(41),
            i32(xa_r5w_p16(-10704, 4433)),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(186),
            i32(Bias),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(174),
            i32(Sh),
            xa_obj_wasm_simd(172)
        )
    ),
    A5 = xa_r5w_fdct_st(
        HiP,
        7,
        xa_be_wasm_asm(
            A4,
            xa_r5w_dot4(38, xa_r5w_p16(-11363, 9633), 39, xa_r5w_p16(-6436, 2260)),
            i32(Bias),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(174),
            i32(Sh),
            xa_obj_wasm_simd(172)
        )
    ),
    A6 = xa_r5w_fdct_st(
        HiP,
        5,
        xa_be_wasm_asm(
            A5,
            xa_r5w_dot4(38, xa_r5w_p16(9633, 2261), 39, xa_r5w_p16(-11362, 6437)),
            i32(Bias),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(174),
            i32(Sh),
            xa_obj_wasm_simd(172)
        )
    ),
    A7 = xa_r5w_fdct_st(
        HiP,
        3,
        xa_be_wasm_asm(
            A6,
            xa_r5w_dot4(38, xa_r5w_p16(-6436, -11362), 39, xa_r5w_p16(-2259, 9633)),
            i32(Bias),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(174),
            i32(Sh),
            xa_obj_wasm_simd(172)
        )
    ),
    xa_r5w_fdct_st(
        HiP,
        1,
        xa_be_wasm_asm(
            A7,
            xa_r5w_dot4(38, xa_r5w_p16(2260, 6437), 39, xa_r5w_p16(9633, 11363)),
            i32(Bias),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(174),
            i32(Sh),
            xa_obj_wasm_simd(172)
        )
    ).

%% Load 8 rows of 8 u8s - 128 from [sp + r*stride] into v128 locals 18..25.
% local
xa_r5w_fdct_ld_all(R, Acc) ->
    case (R >= 8) of
        true -> Acc;
        false ->
            xa_r5w_fdct_ld_all(
                al_wrap((R + 1)),
                xa_be_wasm_asm(
                    Acc,
                    lget(8),
                    xa_r5w_vld64z(0),
                    xa_obj_wasm_simd(137),
                    i32(128),
                    xa_obj_wasm_simd(16),
                    xa_obj_wasm_simd(145),
                    lset((18 + R)),
                    lget(8),
                    lget(9),
                    op(106),
                    lset(8)
                )
            )
    end.

%% Quantize + zigzag scatter 8 lanes (c=0..7) of current row `v42` at row index `local 12`.
%% Uses divide-free 24-bit reciprocal table at `local 11` (`rtab`); updates `local 13` (`lnz`).
% local
xa_r5w_fdct_quant_cols(C, Acc) ->
    case (C >= 8) of
        true -> Acc;
        false ->
            xa_r5w_fdct_quant_cols(
                al_wrap((C + 1)),
                xa_be_wasm_asm(
                    Acc,
                    lget(42),
                    xa_obj_wasm_simd_bytes(24, [C]),
                    ltee(14),
                    i32(31),
                    op(117),
                    ltee(16),
                    lget(14),
                    op(115),
                    lget(16),
                    op(107),
                    lset(14),
                    lget(10),
                    lget(12),
                    i32(3),
                    op(116),
                    i32(C),
                    op(106),
                    i32(3),
                    op(116),
                    op(106),
                    mem(40, 2, 0),
                    lset(15),
                    lget(14),
                    lget(15),
                    i32(2),
                    op(116),
                    op(106),
                    i32(3),
                    op(118),
                    op(173),
                    lget(11),
                    lget(15),
                    i32(2),
                    op(116),
                    op(106),
                    mem(53, 2, 0),
                    op(126),
                    i64(24),
                    op(136),
                    lset(17),
                    lget(16),
                    nil,
                    i64(0),
                    lget(17),
                    op(125),
                    lset(17),
                    end_(),
                    lget(12),
                    i32(C),
                    op(106),
                    ltee(15),
                    i32(7),
                    op(76),
                    nil,
                    lget(15),
                    lget(15),
                    i32(1),
                    op(106),
                    op(108),
                    i32(1),
                    op(118),
                    lget(15),
                    i32(1),
                    op(113),
                    nil,
                    lget(12),
                    else_(),
                    i32(C),
                    end_(),
                    op(106),
                    else_(),
                    i32(14),
                    lget(15),
                    op(107),
                    lset(14),
                    i32(64),
                    lget(14),
                    i32(1),
                    op(106),
                    lget(14),
                    i32(2),
                    op(106),
                    op(108),
                    i32(1),
                    op(118),
                    op(107),
                    lget(15),
                    i32(1),
                    op(113),
                    nil,
                    lget(12),
                    else_(),
                    i32(C),
                    end_(),
                    lget(15),
                    i32(7),
                    op(107),
                    op(107),
                    op(106),
                    end_(),
                    lset(14),
                    lget(7),
                    lget(14),
                    i32(3),
                    op(116),
                    op(106),
                    lget(17),
                    mem(55, 3, 0),
                    lget(17),
                    i64(0),
                    op(82),
                    lget(14),
                    lget(13),
                    op(74),
                    op(113),
                    nil,
                    lget(14),
                    lset(13),
                    end_()
                )
            )
    end.

%% Emit SIMD128 `rt_r5_fdct8x8_hw(wsp, coff, sp, stride, qp, rtab) -> 1`.
% local
xa_r5w_fdct8x8_rec() ->
    Body = xa_be_wasm_asm(
        nil,
        xa_r5w_wrap(0, 6),
        xa_r5w_wrap(1, 7),
        xa_r5w_wrap(2, 8),
        xa_r5w_wrap(3, 9),
        xa_r5w_wrap(4, 10),
        xa_r5w_wrap(5, 11),
        lget(6),
        lget(7),
        i32(3),
        op(116),
        op(106),
        lset(7),
        xa_r5w_fdct_ld_all(0),
        xa_r5w_tr8x8_i16(18, 26),
        xa_r5w_fdct_half(nil, nil),
        xa_r5w_fdct_half(true, nil),
        xa_r5w_tr8x8_i16(18, 26),
        xa_r5w_fdct_half(nil, true),
        xa_r5w_fdct_half(true, true),
        i32(0),
        lset(12),
        i32(0),
        lset(13),
        xa_obj_wasm_loop(64),
        lget(12),
        op(69),
        nil,
        lget(18),
        else_(),
        lget(12),
        i32(1),
        op(70),
        nil,
        lget(19),
        else_(),
        lget(12),
        i32(2),
        op(70),
        nil,
        lget(20),
        else_(),
        lget(12),
        i32(3),
        op(70),
        nil,
        lget(21),
        else_(),
        lget(12),
        i32(4),
        op(70),
        nil,
        lget(22),
        else_(),
        lget(12),
        i32(5),
        op(70),
        nil,
        lget(23),
        else_(),
        lget(12),
        i32(6),
        op(70),
        nil,
        lget(24),
        else_(),
        lget(25),
        end_(),
        end_(),
        end_(),
        end_(),
        end_(),
        end_(),
        end_(),
        lset(42),
        xa_r5w_fdct_quant_cols(0),
        lget(12),
        i32(1),
        op(106),
        ltee(12),
        i32(8),
        op(72),
        xa_obj_wasm_br_if(0),
        end_(),
        lget(6),
        lget(13),
        op(173),
        mem(55, 3, 0),
        i64(1)
    ),
    [
        "rt_r5_fdct8x8_hw",
        xa_r5w_rep(6, 126, nil),
        [126],
        xa_r5w_rep(11, 127, xa_r5w_rep(1, 126, xa_r5w_rep(25, 123, nil))),
        Body
    ].

%% Push unsigned byte |a - b| of two v128 locals onto Wasm stack.
% local
xa_r5w_lpf_adiff(A, B, Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(A),
        lget(B),
        xa_obj_wasm_simd(115),
        lget(B),
        lget(A),
        xa_obj_wasm_simd(115),
        xa_obj_wasm_simd(80)
    ).

%% Apply signed saturating delta dloc to u8 v128 local rloc via XOR 0x80 (local 29): add-p -> add_sat_s else sub_sat_s.
% local
xa_r5w_lpf_apply(Rloc, Dloc, AddP, Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(Rloc),
        lget(29),
        xa_obj_wasm_simd(81),
        lget(Dloc),
        xa_obj_wasm_simd(
            case al_truthy(AddP) of
                true -> 111;
                false -> 114
            end
        ),
        lget(29),
        xa_obj_wasm_simd(81),
        lset(Rloc)
    ).

%% Compute MB delta (a_nh_lo/hi in 30/31, 63 in 32) * fac + 63 >> 7 -> narrow_s into local 27.
% local
xa_r5w_lpf_mb_delta(Fac, Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(30),
        i32(Fac),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(149),
        lget(32),
        xa_obj_wasm_simd(142),
        i32(7),
        xa_obj_wasm_simd(140),
        lget(31),
        i32(Fac),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(149),
        lget(32),
        xa_obj_wasm_simd(142),
        i32(7),
        xa_obj_wasm_simd(140),
        xa_obj_wasm_simd(101),
        lset(27)
    ).

%% Emit 8x8 u8 in-register transpose on v128 locals 14..21 (p3..q3) using scratch 22..25.
% local
xa_r5w_lpf_tr8x8(Acc) ->
    Lo8 = [0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23],
    Lo16 = [0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23],
    Hi16 = [8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31],
    Lo32 = [0, 1, 2, 3, 16, 17, 18, 19, 4, 5, 6, 7, 20, 21, 22, 23],
    Hi32 = [8, 9, 10, 11, 24, 25, 26, 27, 12, 13, 14, 15, 28, 29, 30, 31],
    Hi64 = [8, 9, 10, 11, 12, 13, 14, 15, 8, 9, 10, 11, 12, 13, 14, 15],
    xa_be_wasm_asm(
        Acc,
        lget(14),
        lget(15),
        xa_r5w_shuf(Lo8),
        lset(22),
        lget(16),
        lget(17),
        xa_r5w_shuf(Lo8),
        lset(23),
        lget(18),
        lget(19),
        xa_r5w_shuf(Lo8),
        lset(24),
        lget(20),
        lget(21),
        xa_r5w_shuf(Lo8),
        lset(25),
        lget(22),
        lget(23),
        xa_r5w_shuf(Lo16),
        lset(14),
        lget(22),
        lget(23),
        xa_r5w_shuf(Hi16),
        lset(15),
        lget(24),
        lget(25),
        xa_r5w_shuf(Lo16),
        lset(16),
        lget(24),
        lget(25),
        xa_r5w_shuf(Hi16),
        lset(17),
        lget(14),
        lget(16),
        xa_r5w_shuf(Lo32),
        lset(22),
        lget(14),
        lget(16),
        xa_r5w_shuf(Hi32),
        lset(23),
        lget(15),
        lget(17),
        xa_r5w_shuf(Lo32),
        lset(24),
        lget(15),
        lget(17),
        xa_r5w_shuf(Hi32),
        lset(25),
        lget(22),
        lset(14),
        lget(22),
        lget(22),
        xa_r5w_shuf(Hi64),
        lset(15),
        lget(23),
        lset(16),
        lget(23),
        lget(23),
        xa_r5w_shuf(Hi64),
        lset(17),
        lget(24),
        lset(18),
        lget(24),
        lget(24),
        xa_r5w_shuf(Hi64),
        lset(19),
        lget(25),
        lset(20),
        lget(25),
        lget(25),
        xa_r5w_shuf(Hi64),
        lset(21)
    ).

%% Mask upper 8 bytes of v128 local 25 (fmask) when eight-only or when local 7 == 8.
% local
xa_r5w_lpf_mask8(EightOnly, Acc) ->
    case al_truthy(EightOnly) of
        true ->
            xa_be_wasm_asm(
                Acc,
                lget(25),
                xa_r5w_vconst([255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0, 0]),
                xa_obj_wasm_simd(78),
                lset(25)
            );
        false ->
            xa_be_wasm_asm(
                Acc,
                lget(7),
                i32(8),
                op(70),
                nil,
                lget(25),
                xa_r5w_vconst([255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0, 0]),
                xa_obj_wasm_simd(78),
                lset(25),
                end_()
            )
    end.

%% Emit v128.load64_zero when ld64-p else v128.load.
% local
xa_r5w_vld_sel(Ld64P, Acc) ->
    case al_truthy(Ld64P) of
        true -> xa_r5w_vld64z(0, Acc);
        false -> xa_r5w_vld(0, Acc)
    end.

%% Emit v128.store64_lane 0 when st64-p else v128.store.
% local
xa_r5w_vst_sel(St64P, Acc) ->
    case al_truthy(St64P) of
        true -> xa_r5w_vst_lane(91, 0, 0, Acc);
        false -> xa_r5w_vst(0, Acc)
    end.

%% Core SIMD128 VP8 normal filter on v128 locals 14..21 (p3..q3).
%% Inputs: i32 locals 7=cnt, 8=thresh2, 9=lim, 10=hev, 11=is_mb.
%% Sets i32 local 12 = any_filtered (0/1), local 13 = nonhev_any (0/1).
% local
xa_r5w_lpf_core(EightOnly, Acc) ->
    xa_be_wasm_asm(
        Acc,
        i32(0),
        xa_obj_wasm_simd(17),
        lset(28),
        i32(128),
        xa_obj_wasm_simd(15),
        lset(29),
        xa_r5w_lpf_adiff(16, 17),
        xa_r5w_lpf_adiff(18, 19),
        xa_obj_wasm_simd(121),
        ltee(22),
        lget(10),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(115),
        lget(28),
        xa_obj_wasm_simd(35),
        xa_obj_wasm_simd(77),
        lset(24),
        lget(22),
        xa_r5w_lpf_adiff(15, 16),
        xa_obj_wasm_simd(121),
        xa_r5w_lpf_adiff(19, 20),
        xa_obj_wasm_simd(121),
        xa_r5w_lpf_adiff(14, 15),
        xa_obj_wasm_simd(121),
        xa_r5w_lpf_adiff(20, 21),
        xa_obj_wasm_simd(121),
        lget(9),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(115),
        lget(28),
        xa_obj_wasm_simd(35),
        lset(25),
        xa_r5w_lpf_adiff(17, 18),
        lset(22),
        xa_r5w_lpf_adiff(16, 19),
        lset(23),
        lget(8),
        i32(1),
        op(106),
        xa_obj_wasm_simd(16),
        ltee(26),
        lget(22),
        xa_obj_wasm_simd(137),
        i32(2),
        xa_obj_wasm_simd(139),
        lget(23),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(142),
        xa_obj_wasm_simd(49),
        lget(26),
        lget(22),
        xa_obj_wasm_simd(138),
        i32(2),
        xa_obj_wasm_simd(139),
        lget(23),
        xa_obj_wasm_simd(138),
        xa_obj_wasm_simd(142),
        xa_obj_wasm_simd(49),
        xa_obj_wasm_simd(101),
        lget(25),
        xa_obj_wasm_simd(78),
        lset(25),
        xa_r5w_lpf_mask8(EightOnly),
        lget(25),
        xa_obj_wasm_simd(83),
        ltee(12),
        nil,
        lget(25),
        lget(24),
        xa_obj_wasm_simd(79),
        ltee(26),
        xa_obj_wasm_simd(83),
        lset(13),
        lget(18),
        xa_obj_wasm_simd(137),
        lget(17),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(145),
        i32(3),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(149),
        lset(30),
        lget(18),
        xa_obj_wasm_simd(138),
        lget(17),
        xa_obj_wasm_simd(138),
        xa_obj_wasm_simd(145),
        i32(3),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(149),
        lset(31),
        lget(16),
        lget(29),
        xa_obj_wasm_simd(81),
        lget(19),
        lget(29),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(114),
        lset(27),
        lget(30),
        lget(27),
        xa_obj_wasm_simd(135),
        xa_obj_wasm_simd(142),
        lget(31),
        lget(27),
        xa_obj_wasm_simd(136),
        xa_obj_wasm_simd(142),
        xa_obj_wasm_simd(101),
        lget(25),
        xa_obj_wasm_simd(78),
        ltee(27),
        i32(4),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(111),
        i32(3),
        xa_obj_wasm_simd(108),
        lset(22),
        lget(27),
        i32(3),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(111),
        i32(3),
        xa_obj_wasm_simd(108),
        lset(23),
        lget(11),
        nil,
        lget(27),
        lget(24),
        xa_obj_wasm_simd(79),
        ltee(27),
        xa_obj_wasm_simd(135),
        lset(30),
        lget(27),
        xa_obj_wasm_simd(136),
        lset(31),
        i32(63),
        xa_obj_wasm_simd(16),
        lset(32),
        xa_r5w_lpf_mb_delta(27),
        lget(23),
        lget(27),
        lget(24),
        xa_obj_wasm_simd(82),
        lset(33),
        xa_r5w_lpf_apply(17, 33, true),
        lget(22),
        lget(27),
        lget(24),
        xa_obj_wasm_simd(82),
        lset(33),
        xa_r5w_lpf_apply(18, 33, nil),
        lget(13),
        nil,
        xa_r5w_lpf_mb_delta(18),
        xa_r5w_lpf_apply(16, 27, true),
        xa_r5w_lpf_apply(19, 27, nil),
        xa_r5w_lpf_mb_delta(9),
        xa_r5w_lpf_apply(15, 27, true),
        xa_r5w_lpf_apply(20, 27, nil),
        end_(),
        else_(),
        lget(30),
        lget(31),
        xa_obj_wasm_simd(101),
        lget(26),
        xa_obj_wasm_simd(78),
        ltee(27),
        i32(4),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(111),
        i32(3),
        xa_obj_wasm_simd(108),
        lset(32),
        lget(27),
        i32(3),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(111),
        i32(3),
        xa_obj_wasm_simd(108),
        lset(33),
        lget(23),
        lget(33),
        lget(24),
        xa_obj_wasm_simd(82),
        lset(27),
        xa_r5w_lpf_apply(17, 27, true),
        lget(22),
        lget(32),
        lget(24),
        xa_obj_wasm_simd(82),
        lset(27),
        xa_r5w_lpf_apply(18, 27, nil),
        lget(13),
        nil,
        lget(32),
        xa_obj_wasm_simd(135),
        i32(1),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(142),
        i32(1),
        xa_obj_wasm_simd(140),
        lget(32),
        xa_obj_wasm_simd(136),
        i32(1),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(142),
        i32(1),
        xa_obj_wasm_simd(140),
        xa_obj_wasm_simd(101),
        lset(27),
        xa_r5w_lpf_apply(16, 27, true),
        xa_r5w_lpf_apply(19, 27, nil),
        end_(),
        end_(),
        end_()
    ).

%% Load 8 rows of 16B (or 8B when ld64-p) at [ptr=local 4] advancing by stride (local 6) into v128 locals 14..21.
% local
xa_r5w_lpf_ld8(R, Ld64P, Acc) ->
    case (R >= 8) of
        true -> Acc;
        false ->
            xa_r5w_lpf_ld8(
                al_wrap((R + 1)),
                Ld64P,
                xa_be_wasm_asm(
                    Acc,
                    lget(4),
                    xa_r5w_vld_sel(Ld64P),
                    lset((14 + R)),
                    lget(4),
                    lget(6),
                    op(106),
                    lset(4)
                )
            )
    end.

%% Store 8 transposed V-chunk rows from v128 locals 14..21 into [local 4 + r*stride]: kind 0=2B, 1=4B, 2=6B.
% local
xa_r5w_lpf_vst8(R, Kind, Acc) ->
    case (R >= 8) of
        true -> Acc;
        false ->
            xa_r5w_lpf_vst8(
                al_wrap((R + 1)),
                Kind,
                case (Kind == 0) of
                    true -> xa_be_wasm_asm(
                        Acc,
                        lget(4),
                        i32(1),
                        op(107),
                        lget((14 + R)),
                        xa_obj_wasm_simd_bytes(29, [0]),
                        i64(24),
                        op(136),
                        op(167),
                        mem(59, 0, 0),
                        lget(4),
                        lget(6),
                        op(106),
                        lset(4)
                    );
                    false -> case (Kind == 1) of
                        true -> xa_be_wasm_asm(
                            Acc,
                            lget(4),
                            i32(2),
                            op(107),
                            lget((14 + R)),
                            xa_obj_wasm_simd_bytes(29, [0]),
                            i64(16),
                            op(136),
                            op(167),
                            mem(54, 0, 0),
                            lget(4),
                            lget(6),
                            op(106),
                            lset(4)
                        );
                        false -> xa_be_wasm_asm(
                            Acc,
                            lget(4),
                            i32(3),
                            op(107),
                            lget((14 + R)),
                            xa_obj_wasm_simd_bytes(29, [0]),
                            i64(8),
                            op(136),
                            op(167),
                            mem(54, 0, 0),
                            lget(4),
                            i32(1),
                            op(106),
                            lget((14 + R)),
                            xa_obj_wasm_simd_bytes(29, [0]),
                            i64(40),
                            op(136),
                            op(167),
                            mem(59, 0, 0),
                            lget(4),
                            lget(6),
                            op(106),
                            lset(4)
                        )
                    end
                end
            )
    end.

%% Store one H-16 or H-8 LPF row v into [local 4].
% local
xa_r5w_lpf_hst1(St64P, V, Acc) ->
    xa_be_wasm_asm(Acc, lget(4), lget(V), xa_r5w_vst_sel(St64P)).

%% Emit H-16 or H-8 store (st64-p=nil -> v128.store; st64-p=t -> v128.store64_lane 0) for p2..q2 respecting HEV/inner.
% local
xa_r5w_lpf_hst(St64P, Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(5),
        lget(6),
        i32(3),
        op(108),
        op(107),
        lset(4),
        lget(13),
        nil,
        lget(11),
        nil,
        xa_r5w_lpf_hst1(St64P, 15),
        end_(),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(St64P, 16),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(St64P, 17),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(St64P, 18),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(St64P, 19),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        lget(11),
        nil,
        xa_r5w_lpf_hst1(St64P, 20),
        end_(),
        else_(),
        lget(4),
        lget(6),
        i32(2),
        op(108),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(St64P, 17),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(St64P, 18),
        end_()
    ).

%% Emit SIMD128 `rt_r5_vp8_lpf_hw(mcm, dp, stride, blh) -> cnt` (full H-16/H-8/V-16/V-8 MB & inner).
% local
xa_r5w_vp8_lpf_rec() ->
    Body = xa_be_wasm_asm(
        nil,
        xa_r5w_wrap(0, 4),
        xa_r5w_wrap(1, 5),
        xa_r5w_wrap(2, 6),
        xa_r5w_wrap(3, 8),
        lget(4),
        i32(4),
        op(118),
        i32(255),
        op(113),
        lset(7),
        lget(4),
        i32(15),
        op(113),
        ltee(4),
        i32(2),
        op(72),
        lset(11),
        lget(8),
        i32(255),
        op(113),
        lset(10),
        lget(8),
        i32(8),
        op(118),
        i32(255),
        op(113),
        lset(9),
        lget(8),
        i32(16),
        op(118),
        i32(255),
        op(113),
        i32(1),
        op(116),
        i32(1),
        op(106),
        lset(8),
        lget(4),
        i32(1),
        op(113),
        op(69),
        nil,
        lget(5),
        lget(6),
        i32(2),
        op(116),
        op(107),
        lset(4),
        lget(7),
        i32(16),
        op(70),
        nil,
        xa_r5w_lpf_ld8(0, nil),
        else_(),
        xa_r5w_lpf_ld8(0, true),
        end_(),
        xa_r5w_lpf_core(nil),
        lget(12),
        nil,
        lget(7),
        i32(16),
        op(70),
        nil,
        xa_r5w_lpf_hst(nil),
        else_(),
        xa_r5w_lpf_hst(true),
        end_(),
        end_(),
        else_(),
        lget(7),
        i32(3),
        op(118),
        op(173),
        lset(0),
        xa_obj_wasm_loop(64),
        lget(5),
        i32(4),
        op(107),
        lset(4),
        xa_r5w_lpf_ld8(0, true),
        xa_r5w_lpf_tr8x8(),
        xa_r5w_lpf_core(true),
        lget(12),
        nil,
        xa_r5w_lpf_tr8x8(),
        lget(5),
        lset(4),
        lget(13),
        nil,
        lget(11),
        nil,
        xa_r5w_lpf_vst8(0, 2),
        else_(),
        xa_r5w_lpf_vst8(0, 1),
        end_(),
        else_(),
        xa_r5w_lpf_vst8(0, 0),
        end_(),
        end_(),
        lget(5),
        lget(6),
        i32(3),
        op(116),
        op(106),
        lset(5),
        lget(0),
        i64(1),
        op(125),
        ltee(0),
        i64(0),
        op(82),
        xa_obj_wasm_br_if(0),
        end_(),
        end_(),
        lget(7),
        op(173)
    ),
    [
        "rt_r5_vp8_lpf_hw",
        xa_r5w_rep(4, 126, nil),
        [126],
        xa_r5w_rep(10, 127, xa_r5w_rep(20, 123, nil)),
        Body
    ].

%% Dispatch Wasm32 SIMD128 R5 media leaf routines by name (never called when --wasm-no-simd is active).
xa_be_wasm_r5_media_leaf_rec(Nm) ->
    case (Nm =:= "rt_r5_png_unfilter_hw") of
        true -> xa_r5w_png_unfilter_rec();
        false -> case (Nm =:= "rt_r5_vp8l_xform_hw") of
            true -> xa_r5w_vp8l_xform_rec();
            false -> case (Nm =:= "rt_r5_idct8x8_hw") of
                true -> xa_r5w_idct8x8_rec();
                false -> case (Nm =:= "rt_r5_fdct8x8_hw") of
                    true -> xa_r5w_fdct8x8_rec();
                    false -> case (Nm =:= "rt_r5_vp8_lpf_hw") of
                        true -> xa_r5w_vp8_lpf_rec();
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when any instruction in `insts[i..n)` is an `f64` `l.loadx` (candidates for SIMD128 f64x2 pre-loop).
% local
xa_be_wasm_blk_has_f64_loadx_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.loadx") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "f64")) of
                true -> true;
                false -> xa_be_wasm_blk_has_f64_loadx_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% True when any block in `blks[bi..nb)` contains an `f64` `l.loadx`.
xa_be_wasm_fn_has_f64_loadx_p(Blks, Bi, Nb) ->
    case (Bi >= Nb) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            case al_truthy(xa_be_wasm_blk_has_f64_loadx_p(Insts, 0, xa_air_v_ninsts(Insts))) of
                true -> true;
                false -> xa_be_wasm_fn_has_f64_loadx_p(Blks, al_wrap((Bi + 1)), Nb)
            end
    end.

%% True when block named `bnm` in `blks[0..nb)` is a 0-param, 0-inst block returning `(var iv-nm)` directly.
% local
xa_be_wasm_f64x2_ret_iv_blk_p(Blks, I, Nb, Bnm, IvNm) ->
    case (I >= Nb) of
        true -> nil;
        false ->
            B = xa_air_v_blk_at(Blks, I),
            case (al_str(xa_air_blk_name(B)) =:= Bnm) of
                true ->
                    Tm = xa_air_blk_term(B),
                    (al_null(xa_air_blk_params(B)) andalso
                        (xa_air_v_ninsts(xa_air_blk_insts(B)) =:= 0) andalso
                        (not (Tm =:= nil orelse Tm =:= [])) andalso
                        (al_str(xa_air_term_op(Tm)) =:= "ret") andalso
                        (xa_list_len(xa_air_term_args(Tm)) =:= 1) andalso
                        (xa_air_v_op_tag(al_car(xa_air_term_args(Tm))) =:= var) andalso
                        (al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Tm)))) =:= IvNm));
                false -> xa_be_wasm_f64x2_ret_iv_blk_p(Blks, al_wrap((I + 1)), Nb, Bnm, IvNm)
            end
    end.

%% True when `ins` matches `(= (d f64) (l.loadx (type f64) base iv (i 1) (i off)))` with `iv` matching `iv-nm` and `base` in `bm`.
% local
xa_be_wasm_f64x2_ld_p(Ins, IvNm, Bm, Tiv32) ->
    Op = al_str(xa_air_inst_op(Ins)),
    As = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    case ((Op =:= "l.loadx") andalso
        (is_list(Ds) andalso Ds =/= []) andalso
        (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "f64") andalso
        (xa_list_len(As) =:= 5) andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
        (al_str(xa_air_v_op_arg1(al_nth(2, As))) =:= IvNm) andalso
        (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
        (xa_air_v_op_arg1(al_nth(3, As)) =:= 1) andalso
        (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
        (xa_air_v_op_arg1(al_nth(4, As)) >= 0) andalso
        (xa_air_v_op_arg1(al_nth(4, As)) =< 4294967295)) of
        true ->
            Bnm = al_str(xa_air_v_op_arg1(al_nth(1, As))),
            Bloc = maps:get(Bnm, Bm, nil),
            case ((Bloc =:= nil orelse Bloc =:= []) orelse
                ((not (Tiv32 =:= nil orelse Tiv32 =:= [])) andalso (Bloc =:= Tiv32))) of
                true -> nil;
                false -> [al_str(xa_air_v_dst_name(al_car(Ds))), Bloc, xa_air_v_op_arg1(al_nth(4, As))]
            end;
        false -> nil
    end.

%% True when `ins` matches `(= (d f64) (l.fsub (var src-nm) (var rhs)))` returning `(dst-nm . rhs-op)`.
% local
xa_be_wasm_f64x2_sub_p(Ins, SrcNm) ->
    As = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    case ((al_str(xa_air_inst_op(Ins)) =:= "l.fsub") andalso
        (is_list(Ds) andalso Ds =/= []) andalso
        (xa_list_len(As) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= SrcNm) andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
        true -> al_cons(al_str(xa_air_v_dst_name(al_car(Ds))), al_nth(1, As));
        false -> nil
    end.

%% True when `ins` matches `(= (d f64) (l.fmul (var v) (var v)))` returning `dst-nm`.
% local
xa_be_wasm_f64x2_sq_p(Ins, Vnm) ->
    As = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    case ((al_str(xa_air_inst_op(Ins)) =:= "l.fmul") andalso
        (is_list(Ds) andalso Ds =/= []) andalso
        (xa_list_len(As) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= Vnm) andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
        (al_str(xa_air_v_op_arg1(al_nth(1, As))) =:= Vnm)) of
        true -> al_str(xa_air_v_dst_name(al_car(Ds)));
        false -> nil
    end.

%% Verify `b2`'s `jump b0` args: `iv-nm` receives `step-dst`, and every other `b0` param is passed unchanged to itself.
% local
xa_be_wasm_f64x2_b2_args_ok_p(Bps, Jargs, IvNm, StepDst) ->
    case ((Bps =:= nil orelse Bps =:= []) andalso (Jargs =:= nil orelse Jargs =:= [])) of
        true -> true;
        false -> case ((Bps =:= nil orelse Bps =:= []) orelse (Jargs =:= nil orelse Jargs =:= [])) of
            true -> nil;
            false -> Pnm = al_str(xa_air_v_param_name(al_car(Bps))),
            A = al_car(Jargs),
            Want = case (Pnm =:= IvNm) of
                true -> StepDst;
                false -> Pnm
            end,
            case ((xa_air_v_op_tag(A) =:= var) andalso (al_str(xa_air_v_op_arg1(A)) =:= Want)) of
                true -> xa_be_wasm_f64x2_b2_args_ok_p(al_cdr(Bps), al_cdr(Jargs), IvNm, StepDst);
                false -> nil
            end
        end
    end.

%% True when variable name `vnm` is not defined by any instruction in `insts[i..n)`.
% local
xa_be_wasm_f64x2_not_def_in_p(Vnm, Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ds = xa_air_inst_dsts(xa_air_v_inst_at(Insts, I)),
            case ((is_list(Ds) andalso Ds =/= []) andalso (al_str(xa_air_v_dst_name(al_car(Ds))) =:= Vnm)) of
                true -> nil;
                false -> xa_be_wasm_f64x2_not_def_in_p(Vnm, Insts, al_wrap((I + 1)), N)
            end
    end.

%% True when `op` is a loop-invariant variable (not `iv-nm` and not defined in `b0`, `b1`, or `b2`).
% local
xa_be_wasm_f64x2_inv_var_p(Op, IvNm, I0, N0, I1, N1, I2, N2) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> nil;
        false ->
            Nm = al_str(xa_air_v_op_arg1(Op)),
            case (not (Nm =:= IvNm)) of
                true ->
                    case al_truthy(xa_be_wasm_f64x2_not_def_in_p(Nm, I0, 0, N0)) of
                        true ->
                            case al_truthy(xa_be_wasm_f64x2_not_def_in_p(Nm, I1, 0, N1)) of
                                true ->
                                    xa_be_wasm_f64x2_not_def_in_p(Nm, I2, 0, N2);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Match canonical 3-block read-only early-exit 2D f64 distance search loop `bi..bi+2` safe for f64x2 SIMD128 pre-loop.
%% Returns `(list iv-loc end-op bx-loc by-loc off xi-op yi-op thr-op dir-ret)` or nil.
xa_be_wasm_f64x2_match_dist(Blks, Bi, Le, IvSym, Bm, Fx) ->
    case ((not (al_wrap((Le - Bi)) =:= 2)) orelse
        (IvSym =:= nil orelse IvSym =:= []) orelse
        (Bm =:= nil orelse Bm =:= [])) of
        true -> nil;
        false ->
            IvNm = al_str(IvSym),
            IvLoc = maps:get(IvNm, maps:get("loc", Fx, nil), nil),
            IvSlot = maps:get(IvNm, maps:get("slots", Fx, nil), nil),
            B0 = xa_air_v_blk_at(Blks, Bi),
            B1 = xa_air_v_blk_at(Blks, al_wrap((Bi + 1))),
            B2 = xa_air_v_blk_at(Blks, al_wrap((Bi + 2))),
            I0 = xa_air_blk_insts(B0),
            N0 = xa_air_v_ninsts(I0),
            I1 = xa_air_blk_insts(B1),
            N1 = xa_air_v_ninsts(I1),
            I2 = xa_air_blk_insts(B2),
            N2 = xa_air_v_ninsts(I2),
            T0 = xa_air_blk_term(B0),
            T1 = xa_air_blk_term(B1),
            T2 = xa_air_blk_term(B2),
            case ((IvLoc =:= nil orelse IvLoc =:= []) orelse
                (not (IvSlot =:= nil orelse IvSlot =:= [])) orelse
                (N0 < 2) orelse
                (N0 > 3) orelse
                (not (N1 =:= 8)) orelse
                (N2 < 1) orelse
                (N2 > 2) orelse
                (not al_null(xa_air_blk_params(B1))) orelse
                (not al_null(xa_air_blk_params(B2))) orelse
                (not (al_str(xa_air_term_op(T0)) =:= "br")) orelse
                (not (xa_list_len(xa_air_term_args(T0)) =:= 3)) orelse
                (not (al_str(xa_air_term_op(T1)) =:= "br")) orelse
                (not (xa_list_len(xa_air_term_args(T1)) =:= 3)) orelse
                (not (al_str(xa_air_term_op(T2)) =:= "jump")) orelse
                (not (xa_list_len(xa_air_term_args(T2)) =:= 1))) of
                true -> nil;
                false ->
                    In00 = xa_air_v_inst_at(I0, 0),
                    IvbOk = ((al_str(xa_air_inst_op(In00)) =:= "l.val.bits") andalso
                        (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(In00))) =:= var) andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(In00)))) =:= IvNm)),
                    IvbNm = case al_truthy(IvbOk) of
                        true -> al_str(xa_air_v_dst_name(al_car(xa_air_inst_dsts(In00))));
                        false -> ""
                    end,
                    In0c = xa_air_v_inst_at(I0, al_wrap((N0 - 1))),
                    EndR = case (N0 =:= 3) of
                        true -> In01 = xa_air_v_inst_at(I0, 1),
                        Eok = (al_str(xa_air_inst_op(In01)) =:= "l.val.bits"),
                        Enm = case al_truthy(Eok) of
                            true -> al_str(xa_air_v_dst_name(al_car(xa_air_inst_dsts(In01))));
                            false -> ""
                        end,
                        case (al_truthy(Eok) andalso
                            (al_str(xa_air_inst_op(In0c)) =:= "l.lt") andalso
                            (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(In0c))) =:= var) andalso
                            (al_str(xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(In0c)))) =:= IvbNm) andalso
                            (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(In0c))) =:= var) andalso
                            (al_str(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(In0c)))) =:= Enm)) of
                            true -> al_nth(0, xa_air_inst_args(In01));
                            false -> nil
                        end;
                        false -> case ((al_str(xa_air_inst_op(In0c)) =:= "l.lt") andalso
                            (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(In0c))) =:= var) andalso
                            (al_str(xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(In0c)))) =:= IvbNm) andalso
                            (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(In0c))) =:= 'imm-i')) of
                            true -> al_nth(1, xa_air_inst_args(In0c));
                            false -> nil
                        end
                    end,
                    C0Dst = case (al_truthy(IvbOk) andalso al_pairp(xa_air_inst_dsts(In0c))) of
                        true -> al_str(xa_air_v_dst_name(al_car(xa_air_inst_dsts(In0c))));
                        false -> ""
                    end,
                    T0Cond = al_nth(0, xa_air_term_args(T0)),
                    Cmp0Ok = case al_truthy(IvbOk) of
                        true ->
                            ((not (EndR =:= nil orelse EndR =:= [])) andalso
                                (xa_air_v_op_tag(T0Cond) =:= var) andalso
                                (al_str(xa_air_v_op_arg1(T0Cond)) =:= C0Dst) andalso
                                al_null(xa_air_v_op_arg2(al_nth(1, xa_air_term_args(T0)))));
                        false -> nil
                    end,
                    EndOp = EndR,
                    B0Thn = al_str(xa_air_v_op_arg1(al_nth(1, xa_air_term_args(T0)))),
                    B1Els = al_str(xa_air_v_op_arg1(al_nth(2, xa_air_term_args(T1)))),
                    B2Tgt = al_str(xa_air_v_op_arg1(al_nth(0, xa_air_term_args(T2)))),
                    Tiv32 = maps:get("tiv32", Fx, nil),
                    Ld0 = case al_truthy(Cmp0Ok) of
                        true -> xa_be_wasm_f64x2_ld_p(xa_air_v_inst_at(I1, 0), IvbNm, Bm, Tiv32);
                        false -> nil
                    end,
                    Sub0 = case (Ld0 =:= nil orelse Ld0 =:= []) of
                        true -> nil;
                        false -> xa_be_wasm_f64x2_sub_p(xa_air_v_inst_at(I1, 1), al_nth(0, Ld0))
                    end,
                    Ld1 = case (Sub0 =:= nil orelse Sub0 =:= []) of
                        true -> nil;
                        false -> xa_be_wasm_f64x2_ld_p(xa_air_v_inst_at(I1, 2), IvbNm, Bm, Tiv32)
                    end,
                    Sub1 = case (Ld1 =:= nil orelse Ld1 =:= []) of
                        true -> nil;
                        false -> xa_be_wasm_f64x2_sub_p(xa_air_v_inst_at(I1, 3), al_nth(0, Ld1))
                    end,
                    Sq0 = case (Sub1 =:= nil orelse Sub1 =:= []) of
                        true -> nil;
                        false -> xa_be_wasm_f64x2_sq_p(xa_air_v_inst_at(I1, 4), al_car(Sub0))
                    end,
                    Sq1 = case (Sq0 =:= nil orelse Sq0 =:= []) of
                        true -> nil;
                        false -> xa_be_wasm_f64x2_sq_p(xa_air_v_inst_at(I1, 5), al_car(Sub1))
                    end,
                    In16 = xa_air_v_inst_at(I1, 6),
                    In17 = xa_air_v_inst_at(I1, 7),
                    AddOk = ((not (Sq1 =:= nil orelse Sq1 =:= [])) andalso
                        (al_str(xa_air_inst_op(In16)) =:= "l.fadd") andalso
                        (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(In16))) =:= var) andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(In16)))) =:= Sq0) andalso
                        (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(In16))) =:= var) andalso
                        (al_str(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(In16)))) =:= Sq1)),
                    SumNm = case al_truthy(AddOk) of
                        true -> al_str(xa_air_v_dst_name(al_car(xa_air_inst_dsts(In16))));
                        false -> ""
                    end,
                    T1Cond = al_nth(0, xa_air_term_args(T1)),
                    FcmpOk = case al_truthy(AddOk) of
                        true ->
                            ((al_str(xa_air_inst_op(In17)) =:= "l.fcmp") andalso
                                al_pairp(xa_air_inst_dsts(In17)) andalso
                                (xa_list_len(xa_air_inst_args(In17)) =:= 3) andalso
                                (al_str(xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(In17)))) =:= "olt") andalso
                                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(In17))) =:= var) andalso
                                (al_str(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(In17)))) =:= SumNm) andalso
                                (xa_air_v_op_tag(al_nth(2, xa_air_inst_args(In17))) =:= var) andalso
                                (xa_air_v_op_tag(T1Cond) =:= var) andalso
                                (al_str(xa_air_v_op_arg1(T1Cond)) =:= al_str(xa_air_v_dst_name(al_car(xa_air_inst_dsts(In17))))) andalso
                                al_null(xa_air_v_op_arg2(al_nth(2, xa_air_term_args(T1)))));
                        false -> nil
                    end,
                    In20 = xa_air_v_inst_at(I2, 0),
                    StepOk = ((al_str(xa_air_inst_op(In20)) =:= "l.add") andalso
                        (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(In20))) =:= var) andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(In20)))) =:= IvbNm) andalso
                        (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(In20))) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(In20))) =:= 8)),
                    StepAddNm = case (al_truthy(StepOk) andalso al_pairp(xa_air_inst_dsts(In20))) of
                        true -> al_str(xa_air_v_dst_name(al_car(xa_air_inst_dsts(In20))));
                        false -> ""
                    end,
                    StepDst = case (not al_truthy(StepOk)) of
                        true -> nil;
                        false -> case (N2 =:= 1) of
                            true -> StepAddNm;
                            false -> In21 = xa_air_v_inst_at(I2, 1),
                            case ((al_str(xa_air_inst_op(In21)) =:= "l.fix.word") andalso
                                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(In21))) =:= var) andalso
                                (al_str(xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(In21)))) =:= StepAddNm) andalso
                                al_pairp(xa_air_inst_dsts(In21))) of
                                true -> al_str(xa_air_v_dst_name(al_car(xa_air_inst_dsts(In21))));
                                false -> nil
                            end
                        end
                    end,
                    B2Jargs = xa_air_v_op_arg2(al_nth(0, xa_air_term_args(T2))),
                    B2Ok = case (not (StepDst =:= nil orelse StepDst =:= [])) of
                        true ->
                            xa_be_wasm_f64x2_b2_args_ok_p(xa_air_blk_params(B0), B2Jargs, IvNm, StepDst);
                        false -> nil
                    end,
                    case (al_truthy(FcmpOk) andalso
                        al_truthy(B2Ok) andalso
                        (B0Thn =:= al_str(xa_air_blk_name(B1))) andalso
                        (B1Els =:= al_str(xa_air_blk_name(B2))) andalso
                        (B2Tgt =:= al_str(xa_air_blk_name(B0))) andalso
                        (al_nth(2, Ld0) =:= al_nth(2, Ld1)) andalso
                        al_truthy(xa_be_wasm_f64x2_inv_var_p(al_cdr(Sub0), IvNm, I0, N0, I1, N1, I2, N2)) andalso
                        al_truthy(xa_be_wasm_f64x2_inv_var_p(al_cdr(Sub1), IvNm, I0, N0, I1, N1, I2, N2)) andalso
                        al_truthy(xa_be_wasm_f64x2_inv_var_p(al_nth(2, xa_air_inst_args(In17)), IvNm, I0, N0, I1, N1, I2, N2)) andalso
                        ((xa_air_v_op_tag(EndOp) =:= 'imm-i') orelse
                            al_truthy(xa_be_wasm_f64x2_inv_var_p(EndOp, IvNm, I0, N0, I1, N1, I2, N2))) andalso
                        (not al_null(maps:get("tv3", Fx, nil)))) of
                        true ->
                            HitNm = al_str(xa_air_v_op_arg1(al_nth(1, xa_air_term_args(T1)))),
                            DirRet = case (not al_truthy(maps:get("framed", Fx, nil))) of
                                true ->
                                    case (not al_truthy(maps:get("cold-wrap", Fx, nil))) of
                                        true ->
                                            case (not al_truthy(maps:get("has-hnd", Fx, nil))) of
                                                true ->
                                                    case (case maps:get("nat", Fx, nil) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            0
                                                    end =:= 0) of
                                                        true ->
                                                            case (maps:get("res", Fx, nil) =:= [126]) of
                                                                true ->
                                                                    case al_null(xa_air_v_op_arg2(al_nth(1, xa_air_term_args(T1)))) of
                                                                        true ->
                                                                            xa_be_wasm_f64x2_ret_iv_blk_p(Blks, 0, maps:get("nb", Fx, nil), HitNm, IvNm);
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
                            [
                                IvLoc,
                                EndOp,
                                al_nth(1, Ld0),
                                al_nth(1, Ld1),
                                al_nth(2, Ld0),
                                al_cdr(Sub0),
                                al_cdr(Sub1),
                                al_nth(2, xa_air_inst_args(In17)),
                                DirRet
                            ];
                        false -> nil
                    end
            end
    end.

%% Emit `f64x2.lt(dx*dx + dy*dy, tv2)` for two contiguous f64 lanes at `bx+tiv+off` / `by+tiv+off` using `tmp`.
% local
xa_be_wasm_f64x2_pair_lt(Bx, By, Tiv, Off, Tv0, Tv1, Tv2, Tmp, Acc) ->
    _Th1 = Acc,
    _Th2 = xa_obj_wasm_local_get(Bx, _Th1),
    _Th3 = xa_obj_wasm_local_get(Tiv, _Th2),
    _Th4 = xa_obj_wasm_op(106, _Th3),
    _Th5 = xa_obj_wasm_simd(0, _Th4),
    _Th6 = xa_obj_wasm_uleb(3, _Th5),
    _Th7 = xa_obj_wasm_uleb(Off, _Th6),
    _Th8 = xa_obj_wasm_local_get(Tv0, _Th7),
    _Th9 = xa_obj_wasm_simd(241, _Th8),
    _Th10 = xa_obj_wasm_local_tee(Tmp, _Th9),
    _Th11 = xa_obj_wasm_local_get(Tmp, _Th10),
    _Th12 = xa_obj_wasm_simd(242, _Th11),
    _Th13 = xa_obj_wasm_local_get(By, _Th12),
    _Th14 = xa_obj_wasm_local_get(Tiv, _Th13),
    _Th15 = xa_obj_wasm_op(106, _Th14),
    _Th16 = xa_obj_wasm_simd(0, _Th15),
    _Th17 = xa_obj_wasm_uleb(3, _Th16),
    _Th18 = xa_obj_wasm_uleb(Off, _Th17),
    _Th19 = xa_obj_wasm_local_get(Tv1, _Th18),
    _Th20 = xa_obj_wasm_simd(241, _Th19),
    _Th21 = xa_obj_wasm_local_tee(Tmp, _Th20),
    _Th22 = xa_obj_wasm_local_get(Tmp, _Th21),
    _Th23 = xa_obj_wasm_simd(242, _Th22),
    _Th24 = xa_obj_wasm_simd(240, _Th23),
    _Th25 = xa_obj_wasm_local_get(Tv2, _Th24),
    xa_obj_wasm_simd(73, _Th25).

%% Emit exact hit-offset exit: `hit = tiv + (((tmsk & 1) == 0) << 3)` -> set `$mvn = 1` + `return`, or `br br-depth`.
% local
xa_be_wasm_f64x2_hit_exit(Tiv, Tmsk, DirRet, BrDepth, Acc) ->
    Ah = xa_obj_wasm_op(
        106,
        xa_obj_wasm_op(
            116,
            xa_obj_wasm_i32_const(
                3,
                xa_obj_wasm_op(
                    69,
                    xa_obj_wasm_op(
                        113,
                        xa_obj_wasm_i32_const(1, xa_obj_wasm_local_get(Tmsk, xa_obj_wasm_local_get(Tiv, Acc)))
                    )
                )
            )
        )
    ),
    case al_truthy(DirRet) of
        true ->
            xa_obj_wasm_op(
                15,
                xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), xa_obj_wasm_i32_const(1, xa_obj_wasm_op(173, Ah)))
            );
        false -> xa_obj_wasm_br(BrDepth, xa_obj_wasm_local_set(Tiv, Ah))
    end.

%% Emit hoisted v128-local f64x2 SIMD128 2-wide pre-loop with i64x2.bitmask exact hit index for early-exit 2D search.
xa_be_wasm_emit_f64x2_dist_preloop(M, Fx, Mc, Acc) ->
    IvLoc = al_nth(0, M),
    EndOp = al_nth(1, M),
    Bx = al_nth(2, M),
    By = al_nth(3, M),
    Off = al_nth(4, M),
    XiOp = al_nth(5, M),
    YiOp = al_nth(6, M),
    ThrOp = al_nth(7, M),
    DirRet = al_nth(8, M),
    Tiv = maps:get("tiv32", Fx, nil),
    Tend = maps:get("ti2", Fx, nil),
    Tmsk = maps:get("ti", Fx, nil),
    Tv0 = maps:get("tv0", Fx, nil),
    Tv1 = maps:get("tv1", Fx, nil),
    Tv2 = maps:get("tv2", Fx, nil),
    Tv3 = maps:get("tv3", Fx, nil),
    REnd = xa_be_wasm_op(EndOp, 126, nil, Fx, Mc, Acc),
    G0 = xa_obj_wasm_op(
        88,
        xa_obj_wasm_i64_const(2147483632, xa_obj_wasm_local_tee(maps:get("ta", Fx, nil), al_car(REnd)))
    ),
    G1 = xa_obj_wasm_op(
        113,
        xa_obj_wasm_op(88, xa_obj_wasm_i64_const(2147483632, xa_obj_wasm_local_get(IvLoc, G0)))
    ),
    A0 = xa_obj_wasm_if(64, G1),
    A1 = xa_obj_wasm_local_set(Tend, xa_obj_wasm_op(167, xa_obj_wasm_local_get(maps:get("ta", Fx, nil), A0))),
    A2 = xa_obj_wasm_local_set(Tiv, xa_obj_wasm_op(167, xa_obj_wasm_local_get(IvLoc, A1))),
    A2b = xa_obj_wasm_if(
        64,
        xa_obj_wasm_op(
            77,
            xa_obj_wasm_local_get(
                Tend,
                xa_obj_wasm_op(106, xa_obj_wasm_i32_const(16, xa_obj_wasm_local_get(Tiv, A2)))
            )
        )
    ),
    A2c = xa_obj_wasm_local_set(
        Tend,
        xa_obj_wasm_op(107, xa_obj_wasm_i32_const(16, xa_obj_wasm_local_get(Tend, A2b)))
    ),
    RXi = xa_be_wasm_op(XiOp, 124, nil, Fx, al_cdr(REnd), A2c),
    AXi = xa_obj_wasm_local_set(Tv0, xa_obj_wasm_simd(20, al_car(RXi))),
    RYi = xa_be_wasm_op(YiOp, 124, nil, Fx, al_cdr(RXi), AXi),
    AYi = xa_obj_wasm_local_set(Tv1, xa_obj_wasm_simd(20, al_car(RYi))),
    RTh = xa_be_wasm_op(ThrOp, 124, nil, Fx, al_cdr(RYi), AYi),
    ATh = xa_obj_wasm_local_set(Tv2, xa_obj_wasm_simd(20, al_car(RTh))),
    A3 = xa_obj_wasm_loop(64, xa_obj_wasm_block(64, ATh)),
    A4 = xa_obj_wasm_br_if(
        1,
        xa_obj_wasm_op(75, xa_obj_wasm_local_get(Tend, xa_obj_wasm_local_get(Tiv, A3)))
    ),
    A7 = xa_obj_wasm_if(
        64,
        xa_obj_wasm_local_tee(
            Tmsk,
            xa_obj_wasm_simd(196, xa_be_wasm_f64x2_pair_lt(Bx, By, Tiv, Off, Tv0, Tv1, Tv2, Tv3, A4))
        )
    ),
    A8 = xa_obj_wasm_end(xa_be_wasm_f64x2_hit_exit(Tiv, Tmsk, DirRet, 2, A7)),
    A10 = xa_obj_wasm_end(
        xa_obj_wasm_end(
            xa_obj_wasm_br(
                0,
                xa_obj_wasm_local_set(
                    Tiv,
                    xa_obj_wasm_op(106, xa_obj_wasm_i32_const(16, xa_obj_wasm_local_get(Tiv, A8)))
                )
            )
        )
    ),
    A11 = xa_obj_wasm_end(xa_obj_wasm_end(xa_obj_wasm_local_set(IvLoc, xa_obj_wasm_op(173, xa_obj_wasm_local_get(Tiv, A10))))),
    al_cons(A11, al_cdr(RTh)).

%% Emit SIMD128 (when `not ns`) or scalar 4x-unrolled unchecked 64-bit word fill loop for `rt_w1x_fill64`.
%% Params: 0=dp, 1=nw, 2=w64, 3=res; Locals: 6=p32 (i32), 7=cnt32 (i32), 8=v (v128 when `not ns`).
% local
xa_be_wasm_fill64_loop(Ns, Acc) ->
    case al_truthy(Ns) of
        true ->
            xa_be_wasm_asm(
                Acc,
                lget(7),
                i32(4),
                op(79),
                nil,
                xa_obj_wasm_loop(64),
                lget(6),
                lget(2),
                mem(55, 3, 0),
                lget(6),
                lget(2),
                mem(55, 3, 8),
                lget(6),
                lget(2),
                mem(55, 3, 16),
                lget(6),
                lget(2),
                mem(55, 3, 24),
                lget(6),
                i32(32),
                op(106),
                lset(6),
                lget(7),
                i32(4),
                op(107),
                ltee(7),
                i32(4),
                op(79),
                xa_obj_wasm_br_if(0),
                end_(),
                end_(),
                lget(7),
                nil,
                xa_obj_wasm_loop(64),
                lget(6),
                lget(2),
                mem(55, 3, 0),
                lget(6),
                i32(8),
                op(106),
                lset(6),
                lget(7),
                i32(1),
                op(107),
                ltee(7),
                xa_obj_wasm_br_if(0),
                end_(),
                end_()
            );
        false ->
            xa_be_wasm_asm(
                Acc,
                lget(2),
                xa_obj_wasm_simd(18),
                lset(8),
                lget(7),
                i32(4),
                op(79),
                nil,
                xa_obj_wasm_loop(64),
                lget(6),
                lget(8),
                xa_r5w_vmem(11, 3, 0),
                lget(6),
                lget(8),
                xa_r5w_vmem(11, 3, 16),
                lget(6),
                i32(32),
                op(106),
                lset(6),
                lget(7),
                i32(4),
                op(107),
                ltee(7),
                i32(4),
                op(79),
                xa_obj_wasm_br_if(0),
                end_(),
                end_(),
                lget(7),
                i32(2),
                op(79),
                nil,
                lget(6),
                lget(8),
                xa_r5w_vmem(11, 3, 0),
                lget(6),
                i32(16),
                op(106),
                lset(6),
                lget(7),
                i32(2),
                op(107),
                lset(7),
                end_(),
                lget(7),
                nil,
                lget(6),
                lget(2),
                mem(55, 3, 0),
                end_()
            )
    end.

%% Native Wasm32 bulk-memory leaf for `rt_w1x_fill64`: single bounds check, `memory.fill` for 0/-1, and unchecked
%% SIMD128 (or scalar under `--wasm-no-simd`) stores for arbitrary 64-bit words.
xa_be_wasm_fill64_rec(Ns) ->
    Body = xa_be_wasm_asm(
        nil,
        lget(1),
        i64(0),
        op(87),
        nil,
        i32(1),
        gset(xa_be_wasm_g_mvn()),
        lget(3),
        op(15),
        end_(),
        lget(1),
        i64(536870911),
        op(86),
        xa_be_wasm_oob_br(),
        lget(1),
        i64(3),
        op(134),
        ltee(4),
        gget(xa_be_wasm_g_memlim()),
        ltee(5),
        op(86),
        xa_be_wasm_oob_br(),
        lget(0),
        i64(4096),
        op(125),
        lget(5),
        lget(4),
        op(125),
        op(86),
        xa_be_wasm_oob_br(),
        lget(2),
        op(80),
        lget(2),
        i64(-1),
        op(81),
        op(114),
        nil,
        lget(0),
        op(167),
        lget(2),
        op(167),
        lget(4),
        op(167),
        mfill(),
        i32(1),
        gset(xa_be_wasm_g_mvn()),
        lget(3),
        op(15),
        end_(),
        lget(0),
        op(167),
        lset(6),
        lget(1),
        op(167),
        lset(7),
        xa_be_wasm_fill64_loop(Ns),
        i32(1),
        gset(xa_be_wasm_g_mvn()),
        lget(3)
    ),
    [
        "rt_w1x_fill64",
        [126, 126, 126, 126],
        [126],
        case al_truthy(Ns) of
            true -> [126, 126, 127, 127];
            false -> [126, 126, 127, 127, 123]
        end,
        Body
    ].

%% Bulk-memory Wasm32 overrides for strbuf/string/GC copy routines (replaces per-16B `__wasm_chk16` SIMD copy ladders
%% with single hardware `memory.copy` ops; compatible with default, `--wasm-compact`, and `--wasm-embedded`).
xa_be_wasm_bulk_rt_overrides() ->
    [
        [
            routine,
            "rt_w1d_strbuf_reserve",
            [[sb, val], [extra, i64], [unique, i64]],
            '->',
            [val, i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', sb]]],
                [
                    'if',
                    ['or', ['!=', ['and', w, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 208]],
                    [progn, [call, "rt_w1d_strbuf_err", sb], [ret, [nil], 0]]
                ]
            ],
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', ['val->i64', sb]]],
                    [n, i64, [load, i64, p, 3]],
                    [cap, i64, [load, i64, p, 11]],
                    [need, i64, ['+', n, extra]]
                ],
                ['if', ['u>', need, 268435456], [progn, ['call-void', "rt_prim_oob"], [ret, [nil], 0]]],
                ['if', ['==', extra, 0], [ret, sb, n]],
                [
                    'if',
                    ['and', ['!=', unique, 0], ['<=', need, cap], ['!=', [call, "rt_w1d_strbuf_writable", sb], 0]],
                    [ret, sb, n]
                ],
                [
                    'let',
                    [[next, i64, cap]],
                    [
                        while,
                        ['<', next, need],
                        ['set!', next, ['if', ['>', next, 134217728], 268435456, [shl, next, 1]]]
                    ],
                    [
                        'let',
                        [[out, val, [call, "rt_w1d_strbuf_alloc", next, n]]],
                        [
                            'if',
                            ['>', n, 0],
                            [memcpy, ['i64->ptr', ['+', ['val->i64', out], 19]], ['i64->ptr', ['+', ['val->i64', sb], 19]], n]
                        ],
                        [ret, out, n]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_strbuf_copy_long",
            [[sb, val], [src_i, i64], [dst_i, i64], [count, i64], [new_n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [memcpy, ['i64->ptr', dst_i], ['i64->ptr', src_i], count],
            [store, i64, ['i64->ptr', ['val->i64', sb]], 3, new_n],
            [ret, sb]
        ],
        [
            routine,
            "rt_w1d_strbuf_to_str_slow",
            [[sb, val], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', n, 0], [ret, [data, "rt_d_empty"]]],
            [
                'let',
                [[out, val, [call, "rt_str_alloc_any", n]]],
                [memcpy, ['i64->ptr', ['+', ['val->i64', out], 14]], ['i64->ptr', ['+', ['val->i64', sb], 19]], n],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_w1d_str_fill_long",
            [[dst, i64], [src_i, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [memcpy, ['i64->ptr', ['+', dst, 16]], ['i64->ptr', src_i], n],
            [ret, ['i64->val', ['or', dst, 2]]]
        ],
        [
            routine,
            "rt_w1s_gc_copy_2gen",
            [[v, i64], [ns, i64], [ne, i64], [os, i64], [oe, i64], [to_slot, i64], [is_maj, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', v, 7]]],
                ['if', ['u>=', ['-', tg, 1], 6], [ret, v]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', v, tg]],
                        [nsz, i64, ['if', ['and', ['!=', ns, 0], ['u>', ne, ns]], ['-', ne, ns], 0]],
                        [osz, i64, ['if', ['and', ['!=', is_maj, 0], ['!=', os, 0], ['u>', oe, os]], ['-', oe, os], 0]]
                    ],
                    [
                        'if',
                        ['not', ['or', ['u<', ['-', obj, os], osz], ['u<', ['-', obj, ns], nsz]]],
                        [
                            progn,
                            [
                                'if',
                                ['and', ['or', ['==', tg, 2], ['==', tg, 5]], ['or', ['!=', is_maj, 0], ['==', os, 0]]],
                                [
                                    'if',
                                    ['!=', [load, i64, ['i64->ptr', ['+', ['tc-load', base], 69648]], 0], 0],
                                    [
                                        'let',
                                        [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                                        [
                                            'if',
                                            ['or', ['!=', ['and', hdr, 4], 0], ['==', ['and', hdr, 248], 144]],
                                            ['call-void', "rt_w1s_sbin_mark", ['-', obj, 16]]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, v]
                        ]
                    ],
                    [
                        'let',
                        [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                        ['if', ['!=', ['and', hdr, 1], 0], [ret, ['or', ['-', hdr, 1], tg]]],
                        [
                            'let',
                            [[totb, i64, [shr, hdr, 8]]],
                            [
                                'if',
                                ['and', ['!=', is_maj, 0], ['u>=', totb, 262144]],
                                [
                                    'let',
                                    [[lv, i64, [call, "rt_w1s_los_try_promote", obj, hdr, tg, 1]]],
                                    ['if', ['!=', lv, 0], [ret, lv]]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [dst, i64, [load, i64, ['i64->ptr', to_slot], 0]],
                                    [op, ptr, ['i64->ptr', obj]],
                                    [dp, ptr, ['i64->ptr', dst]]
                                ],
                                [store, i64, ['i64->ptr', to_slot], 0, ['+', dst, totb]],
                                [store, i64, dp, 0, hdr],
                                [
                                    'if',
                                    ['==', totb, 24],
                                    [progn, [store, i64, dp, 8, [load, i64, op, 8]], [store, i64, dp, 16, [load, i64, op, 16]]],
                                    [
                                        'if',
                                        ['==', totb, 16],
                                        [store, i64, dp, 8, [load, i64, op, 8]],
                                        [
                                            'if',
                                            ['==', totb, 32],
                                            [
                                                progn,
                                                [store, i64, dp, 8, [load, i64, op, 8]],
                                                [store, i64, dp, 16, [load, i64, op, 16]],
                                                [store, i64, dp, 24, [load, i64, op, 24]]
                                            ],
                                            [memcpy, ['i64->ptr', ['+', dst, 8]], ['i64->ptr', ['+', obj, 8]], ['-', totb, 8]]
                                        ]
                                    ]
                                ],
                                [store, i64, op, 0, ['or', dst, 1]],
                                [ret, ['or', dst, tg]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Checked Wasm32 no-HW fallback for x86-64-only R5 filter modes 13..17 (inflate/jpeg_emit/jpeg_enc_row/jpeg_dec/vp8l_dec).
%% Preserves tag/bounds validation, sandbox fuel, copy-on-write aliasing, and status-zeroing without pulling x86-64 routines.
% local
xa_be_wasm_r5_noop_ext_routine() ->
    [
        routine,
        "rt_w1r5_wasm_noop_ext",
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
                        [rhdr, i64, ['if', ['==', rtg, 5], ['and', [load, i64, ['i64->ptr', rw], -5], 248], 0]],
                        [doff, i64, [sar, ['val->i64', doff_v], 3]],
                        [poff, i64, [sar, ['val->i64', poff_v], 3]],
                        [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                        [sb, i64, ['tc-load', sandbox]]
                    ],
                    [
                        'if',
                        ['==', flt, 15],
                        ['if', ['!=', rhdr, 248], [tailcall, "rt_w1d_err_not_u8v_val", rw]],
                        [
                            'if',
                            ['==', flt, 14],
                            ['if', ['and', ['!=', rhdr, 248], ['!=', rhdr, 184]], [tailcall, "rt_err_type_val"]],
                            [
                                'if',
                                ['==', flt, 17],
                                ['if', ['!=', rtg, 2], [tailcall, "rt_err_type_val"]],
                                ['if', ['and', ['!=', rtg, 2], ['!=', rhdr, 248]], [tailcall, "rt_err_type_val"]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', flt, 13],
                        ['if', ['or', ['u>', doff, dlen], ['u<', ['-', dlen, doff], 40]], [tailcall, "rt_prim_oob_val"]],
                        [
                            'if',
                            ['or', ['==', flt, 14], ['==', flt, 15]],
                            ['if', ['<', dlen, 64], [tailcall, "rt_prim_oob_val"]],
                            [
                                'if',
                                ['==', flt, 16],
                                ['if', ['or', ['u>', poff, dlen], ['u<', ['-', dlen, poff], 64]], [tailcall, "rt_prim_oob_val"]],
                                ['if', ['or', ['u>', doff, dlen], ['u<', ['-', dlen, doff], 80]], [tailcall, "rt_prim_oob_val"]]
                            ]
                        ]
                    ],
                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", 1]],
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
                            [dp, i64, ['+', ['val->i64', out], 11]]
                        ],
                        [
                            'if',
                            ['==', flt, 13],
                            [store, i64, ['i64->ptr', dp], ['+', doff, 32], 0],
                            [
                                'if',
                                ['==', flt, 14],
                                [store, i32, ['i64->ptr', dp], 56, [trunc, i32, 0]],
                                [
                                    'if',
                                    ['==', flt, 15],
                                    [
                                        progn,
                                        [store, i32, ['i64->ptr', dp], 56, [trunc, i32, 0]],
                                        [store, i32, ['i64->ptr', dp], 60, [trunc, i32, 0]]
                                    ],
                                    [
                                        'if',
                                        ['==', flt, 16],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', dp], ['+', poff, 48], 0],
                                            [store, i64, ['i64->ptr', dp], ['+', poff, 56], 0]
                                        ],
                                        [store, i64, ['i64->ptr', dp], ['+', doff, 72], 0]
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

%% Wasm32 override for `rt_w1r5_png_unfilter` routing x86-64-only modes 13..17 to `rt_w1r5_wasm_noop_ext` so decode-only
%% Wasm32 builds never retain `rt_w1r5_jpeg_enc_row_ext` or other dead x86-64-only AVX2/SWAR helpers.
xa_be_wasm_r5_png_overrides() ->
    [
        xa_be_wasm_r5_noop_ext_routine(),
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
            [
                'if',
                ['and', ['==', ['and', ['val->i64', flt_v], 7], 0], ['u>', [sar, ['val->i64', flt_v], 3], 6]],
                [
                    'let',
                    [[f0, i64, [sar, ['val->i64', flt_v], 3]]],
                    [
                        'if',
                        ['and', ['>=', f0, 13], ['<=', f0, 17]],
                        [
                            tailcall,
                            "rt_w1r5_wasm_noop_ext",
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
                                        'if',
                                        ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0],
                                        [
                                            'let',
                                            [[hd, i64, [call, "rt_r5_png_unfilter_hw", ['or', fb, 256], dp, rp, pp, rb]]],
                                            ['if', ['>', hd, 0], ['set!', done, hd]]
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
        ]
    ].

%% Map Wasm valtype byte to canonical declaration group rank (`i64` first so hottest 64-bit locals take `np+0..`).
% local
xa_be_wasm_rf_vt_rank(Vt) ->
    case (Vt =:= 126) of
        true -> 0;
        false -> case (Vt =:= 127) of
            true -> 1;
            false -> case (Vt =:= 124) of
                true -> 2;
                false -> case (Vt =:= 125) of
                    true -> 3;
                    false -> 4
                end
            end
        end
    end.

%% Scan forward `(loc/call/dbg/byte)` stream counting loop-weighted (`8x` inside `loop`) accesses per local.
% local
xa_be_wasm_rf_count(Xs, Cstk, Ldepth, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            X = al_car(Xs),
            case (is_list(X) andalso X =/= []) of
                true -> case (al_car(X) =:= loc) of
                    true ->
                        V = al_nth(2, X),
                        W = case (Ldepth > 0) of
                            true -> 8;
                            false -> 1
                        end,
                        Cur = maps:get(V, M, nil),
                        Nv = al_wrap((case (Cur =:= nil orelse Cur =:= []) of
    true -> 0;
    false -> Cur
end + W)),
                        xa_be_wasm_rf_count(
                            al_cdr(Xs),
                            Cstk,
                            Ldepth,
                            al_put(M, V, case (Nv > 500000) of
                                true -> 500000;
                                false -> Nv
                            end)
                        );
                    false -> xa_be_wasm_rf_count(al_cdr(Xs), Cstk, Ldepth, M)
                end;
                false -> Cp = xa_obj_wasm_pp_copy_imm(X, al_cdr(Xs), nil),
                Cstk2 = case (X =:= 3) of
                    true -> al_cons(true, Cstk);
                    false -> case ((X =:= 2) orelse (X =:= 4) orelse (X =:= 6)) of
                        true -> al_cons(nil, Cstk);
                        false -> case ((X =:= 11) orelse (X =:= 24)) of
                            true -> case (is_list(Cstk) andalso Cstk =/= []) of
                                true -> al_cdr(Cstk);
                                false -> nil
                            end;
                            false -> Cstk
                        end
                    end
                end,
                Ld2 = case (X =:= 3) of
                    true -> al_wrap((Ldepth + 1));
                    false -> case (((X =:= 11) orelse (X =:= 24)) andalso
                        (is_list(Cstk) andalso Cstk =/= []) andalso
                        al_truthy(al_car(Cstk))) of
                        true -> al_wrap((Ldepth - 1));
                        false -> Ldepth
                    end
                end,
                xa_be_wasm_rf_count(al_car(Cp), Cstk2, Ld2, M)
            end
    end.

%% Build `(sort-key . (neg-w idx vt))` entries for used locals sorted by descending loop-weighted frequency.
% local
xa_be_wasm_rf_ents(Ls, I, Cnt, Acc) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            W = maps:get(I, Cnt, nil),
            xa_be_wasm_rf_ents(
                al_cdr(Ls),
                al_wrap((I + 1)),
                Cnt,
                case (W =:= nil orelse W =:= []) of
                    true -> Acc;
                    false -> al_cons([al_wrap((0 - W)), I, al_car(Ls)], Acc)
                end
            )
    end.

%% Re-key `(neg-w idx vt)` entries by `(vt-rank * 1000000 - w) * 65536 + idx` for grouped descending-frequency ordering.
% local
xa_be_wasm_rf_bytype(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Es),
            Nw = al_nth(0, E),
            Idx = al_nth(1, E),
            Vt = al_nth(2, E),
            K = al_wrap((al_wrap((al_wrap((al_wrap((xa_be_wasm_rf_vt_rank(Vt) * 1000000)) + Nw)) * 65536)) + Idx)),
            xa_be_wasm_rf_bytype(al_cdr(Es), al_cons(al_cons(K, E), Acc))
    end.

%% Loop-weighted frequency-sorted local relocalizer: top `128 - np` locals in 1-byte ULEB128 indices, `i64` first,
%% descending frequency within each valtype run for both raw LEB128 savings and cross-function gzip LZ77 uniformity.
xa_be_wasm_relocal_freq(Rev, Np, Locals) ->
    Cnt = xa_be_wasm_rf_count(lists:reverse(Rev), nil, 0, #{}),
    Es = xa_air_ra_sort_car(xa_be_wasm_rf_ents(Locals, Np, Cnt, nil)),
    Sp = xa_obj_wasm_pp_split(Es, al_wrap((128 - Np)), nil),
    Hot = xa_air_ra_sort_car(xa_be_wasm_rf_bytype(al_car(Sp), nil)),
    Cold = xa_air_ra_sort_car(xa_be_wasm_rf_bytype(al_cdr(Sp), nil)),
    A1 = xa_obj_wasm_pp_lassign(Hot, Np, nil, #{}),
    A2 = xa_obj_wasm_pp_lassign(Cold, al_wrap((Np + xa_obj_wasm_len(Hot))), al_car(A1), al_cdr(A1)),
    al_cons(lists:reverse(al_car(A2)), al_cdr(A2)).

%% Tokenize resolved forward Wasm byte stream `xs` into a list of single-instruction token lists (or nil if EH ops exist).
% local
xa_be_wasm_hs_tok(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_pairp(al_car(Xs)) of
            true -> xa_be_wasm_hs_tok(al_cdr(Xs), al_cons([al_car(Xs)], Acc));
            false -> Op = al_car(Xs),
            case ((Op =:= 6) orelse
                (Op =:= 7) orelse
                (Op =:= 8) orelse
                (Op =:= 9) orelse
                (Op =:= 24) orelse
                (Op =:= 25)) of
                true -> nil;
                false ->
                    Cp = xa_obj_wasm_pp_copy_imm(Op, al_cdr(Xs), [Op]),
                    xa_be_wasm_hs_tok(al_car(Cp), al_cons(lists:reverse(al_cdr(Cp)), Acc))
            end
        end
    end.

%% True when instruction `ins` is a pure 0-arity push (`local.get`, `global.get`, or scalar `*.const`).
% local
xa_be_wasm_hs_push_p(Ins) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case (not al_pairp(al_car(Ins))) of
                true ->
                    begin
                        Op = al_car(Ins),
                        ((Op =:= 32) orelse (Op =:= 35) orelse ((Op >= 65) andalso (Op =< 68)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when instruction `ins` is `local.set D` (`33 ...`).
% local
xa_be_wasm_hs_set_p(Ins) ->
    ((is_list(Ins) andalso Ins =/= []) andalso
        (not al_pairp(al_car(Ins))) andalso
        (al_car(Ins) =:= 33)).

%% True when instruction `ins` is an unconditional control transfer (`unreachable`/`br`/`br_table`/`return`/`return_call*`).
% local
xa_be_wasm_hs_uncond_p(Ins) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case (not al_pairp(al_car(Ins))) of
                true ->
                    begin
                        Op = al_car(Ins),
                        ((Op =:= 0) orelse
                            (Op =:= 12) orelse
                            (Op =:= 14) orelse
                            (Op =:= 15) orelse
                            (Op =:= 18) orelse
                            (Op =:= 19))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when every index in `ends` has a matching `(push; local.set D)` pair at offset `-2*k` equal to `p-ref`/`s-ref`.
% local
xa_be_wasm_hs_all_eq_p(Iv, Ends, Start, K, PRef, SRef, Touched) ->
    case (Ends =:= nil orelse Ends =:= []) of
        true -> true;
        false ->
            E = al_wrap((al_car(Ends) - al_wrap((2 * K)))),
            P = al_wrap((E - 1)),
            case ((P > Start) andalso
                al_null(maps:get(E, Touched, nil)) andalso
                al_null(maps:get(P, Touched, nil)) andalso
                (al_at(Iv, E) =:= SRef) andalso
                (al_at(Iv, P) =:= PRef)) of
                true -> xa_be_wasm_hs_all_eq_p(Iv, al_cdr(Ends), Start, K, PRef, SRef, Touched);
                false -> nil
            end
    end.

%% Count maximal number of matching trailing `(push; local.set D)` copy units across `ends`, returning `(cnt . rev-units)`.
% local
xa_be_wasm_hs_match_suf(Iv, Ends, Start, K, Touched, Acc) ->
    E0 = al_wrap((al_car(Ends) - al_wrap((2 * K)))),
    P0 = al_wrap((E0 - 1)),
    case (not ((P0 > Start) andalso
        al_null(maps:get(E0, Touched, nil)) andalso
        al_null(maps:get(P0, Touched, nil)))) of
        true -> al_cons(K, Acc);
        false ->
            SRef = al_at(Iv, E0),
            PRef = al_at(Iv, P0),
            case (al_truthy(xa_be_wasm_hs_set_p(SRef)) andalso
                al_truthy(xa_be_wasm_hs_push_p(PRef)) andalso
                al_truthy(xa_be_wasm_hs_all_eq_p(Iv, al_cdr(Ends), Start, K, PRef, SRef, Touched))) of
                true -> xa_be_wasm_hs_match_suf(Iv, Ends, Start, al_wrap((K + 1)), Touched, [PRef | al_cons(SRef, Acc)]);
                false -> al_cons(K, Acc)
            end
    end.

%% Mark deleted indices `[e - 2*m + 1 .. e]` for every `e` in `ends` into `del-m` and `touched`.
% local
xa_be_wasm_hs_mark_one(E, Rem, DelM, Touched) ->
    case (Rem =< 0) of
        true -> al_cons(DelM, Touched);
        false ->
            xa_be_wasm_hs_mark_one(
                al_wrap((E - 1)),
                al_wrap((Rem - 1)),
                al_put(DelM, E, true),
                al_put(Touched, E, true)
            )
    end.

%% Mark all `m` hoisted copy units across every exit index in `ends`.
% local
xa_be_wasm_hs_mark_ends(Ends, Nins, DelM, Touched) ->
    case (Ends =:= nil orelse Ends =:= []) of
        true -> al_cons(DelM, Touched);
        false ->
            R = xa_be_wasm_hs_mark_one(al_car(Ends), Nins, DelM, Touched),
            xa_be_wasm_hs_mark_ends(al_cdr(Ends), Nins, al_car(R), al_cdr(R))
    end.

%% Update stack frame at depth `d`: when `is-br` add `pos` to `br-list`, else mark `has-brif = t`.
% local
xa_be_wasm_hs_stk_mark(Stk, D, Pos, IsBr, Prev) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> xa_rev_prepend(Prev, Stk);
        false -> case (D =:= 0) of
            true -> F = al_car(Stk),
            F2 = case al_truthy(IsBr) of
                true -> [al_nth(0, F), al_nth(1, F), al_nth(2, F), al_cons(Pos, al_nth(3, F)), al_nth(4, F), al_nth(5, F)];
                false -> [al_nth(0, F), al_nth(1, F), al_nth(2, F), al_nth(3, F), true, al_nth(5, F)]
            end,
            xa_rev_prepend(Prev, al_cons(F2, al_cdr(Stk)));
            false -> xa_be_wasm_hs_stk_mark(al_cdr(Stk), al_wrap((D - 1)), Pos, IsBr, al_cons(al_car(Stk), Prev))
        end
    end.

%% Mark all `rem` target depths of a `br_table` instruction on `stk` as `has-brif = t`.
% local
xa_be_wasm_hs_mark_brt(Bs, Rem, Stk) ->
    case (Rem =< 0) of
        true -> Stk;
        false ->
            R = xa_obj_wasm_pp_uleb(Bs, 0, 1),
            xa_be_wasm_hs_mark_brt(
                al_cdr(R),
                al_wrap((Rem - 1)),
                xa_be_wasm_hs_stk_mark(Stk, al_car(R), 0, nil, nil)
            )
    end.

%% Map branch positions `bs` to their immediately preceding instruction indices `(b - 1)`.
% local
xa_be_wasm_hs_br_prevs(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false -> xa_be_wasm_hs_br_prevs(al_cdr(Bs), al_cons(al_wrap((al_car(Bs) - 1)), Acc))
    end.

%% Try hoisting common trailing `(push; local.set D)` units out of closed frame `fr` at `end-idx`.
% local
xa_be_wasm_hs_try_end(Iv, Fr, EndIdx, DelM, InsM, Touched) ->
    Kind = al_nth(0, Fr),
    Bt = al_nth(1, Fr),
    St = al_nth(2, Fr),
    Brs = al_nth(3, Fr),
    Bad = al_nth(4, Fr),
    El = al_nth(5, Fr),
    Ends = case (al_truthy(Bad) orelse (not al_null(maps:get(EndIdx, Touched, nil))) orelse (not (Bt =:= 64))) of
        true -> nil;
        false -> case ((Kind =:= 2) andalso (is_list(Brs) andalso Brs =/= [])) of
            true -> FtOk = ((al_wrap((EndIdx - 1)) > St) andalso
                (not al_truthy(xa_be_wasm_hs_uncond_p(al_at(Iv, al_wrap((EndIdx - 1))))))),
            xa_be_wasm_hs_br_prevs(
                Brs,
                case al_truthy(FtOk) of
                    true -> [al_wrap((EndIdx - 1))];
                    false -> nil
                end
            );
            false -> case ((Kind =:= 4) andalso
                (Brs =:= nil orelse Brs =:= []) andalso
                (El > St) andalso
                (al_wrap((El - 1)) > St) andalso
                (al_wrap((EndIdx - 1)) > El) andalso
                (not al_truthy(xa_be_wasm_hs_uncond_p(al_at(Iv, al_wrap((El - 1)))))) andalso
                (not al_truthy(xa_be_wasm_hs_uncond_p(al_at(Iv, al_wrap((EndIdx - 1))))))) of
                true -> [al_wrap((El - 1)), al_wrap((EndIdx - 1))];
                false -> nil
            end
        end
    end,
    case ((Ends =:= nil orelse Ends =:= []) orelse al_null(al_cdr(Ends))) of
        true -> [DelM, InsM, Touched, nil];
        false ->
            M = xa_be_wasm_hs_match_suf(Iv, Ends, St, 0, Touched, nil),
            Cnt = al_car(M),
            case (Cnt =< 0) of
                true -> [DelM, InsM, Touched, nil];
                false ->
                    Mk = xa_be_wasm_hs_mark_ends(Ends, al_wrap((2 * Cnt)), DelM, al_put(Touched, EndIdx, true)),
                    [al_car(Mk), al_put(InsM, EndIdx, al_cdr(M)), al_cdr(Mk), true]
            end
    end.

%% Forward structured scan over instruction vector `iv[i..n)` collecting common-suffix hoists.
% local
xa_be_wasm_hs_scan(Iv, I, N, Stk, DelM, InsM, Touched, Chg) ->
    case (I >= N) of
        true -> [DelM, InsM, Chg];
        false ->
            Ins = al_at(Iv, I),
            Op = case al_pairp(al_car(Ins)) of
                true -> -1;
                false -> al_car(Ins)
            end,
            case ((Op =:= 2) orelse (Op =:= 3) orelse (Op =:= 4)) of
                true -> Bt = case al_pairp(al_cdr(Ins)) of
                    true -> al_car(al_cdr(Ins));
                    false -> 0
                end,
                xa_be_wasm_hs_scan(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    al_cons([Op, Bt, I, nil, nil, -1], Stk),
                    DelM,
                    InsM,
                    Touched,
                    Chg
                );
                false -> case ((Op =:= 5) andalso (is_list(Stk) andalso Stk =/= [])) of
                    true -> F = al_car(Stk),
                    F2 = [al_nth(0, F), al_nth(1, F), al_nth(2, F), al_nth(3, F), al_nth(4, F), I],
                    xa_be_wasm_hs_scan(Iv, al_wrap((I + 1)), N, al_cons(F2, al_cdr(Stk)), DelM, InsM, Touched, Chg);
                    false -> case (Op =:= 12) of
                        true -> D = al_car(xa_obj_wasm_pp_uleb(al_cdr(Ins), 0, 1)),
                        xa_be_wasm_hs_scan(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            xa_be_wasm_hs_stk_mark(Stk, D, I, true, nil),
                            DelM,
                            InsM,
                            Touched,
                            Chg
                        );
                        false -> case (Op =:= 13) of
                            true -> D_1 = al_car(xa_obj_wasm_pp_uleb(al_cdr(Ins), 0, 1)),
                            xa_be_wasm_hs_scan(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                xa_be_wasm_hs_stk_mark(Stk, D_1, I, nil, nil),
                                DelM,
                                InsM,
                                Touched,
                                Chg
                            );
                            false -> case (Op =:= 14) of
                                true -> Rn = xa_obj_wasm_pp_uleb(al_cdr(Ins), 0, 1),
                                Stk2 = xa_be_wasm_hs_mark_brt(al_cdr(Rn), al_wrap((al_car(Rn) + 1)), Stk),
                                xa_be_wasm_hs_scan(Iv, al_wrap((I + 1)), N, Stk2, DelM, InsM, Touched, Chg);
                                false -> case ((Op =:= 11) andalso (is_list(Stk) andalso Stk =/= [])) of
                                    true -> R = xa_be_wasm_hs_try_end(Iv, al_car(Stk), I, DelM, InsM, Touched),
                                    xa_be_wasm_hs_scan(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        al_cdr(Stk),
                                        al_nth(0, R),
                                        al_nth(1, R),
                                        al_nth(2, R),
                                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(3, R) end
                                    );
                                    false -> xa_be_wasm_hs_scan(Iv, al_wrap((I + 1)), N, Stk, DelM, InsM, Touched, Chg)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Flatten a list of single-instruction token lists onto reversed accumulator `acc`.
% local
xa_be_wasm_hs_emit_list(Insns, Acc) ->
    case (Insns =:= nil orelse Insns =:= []) of
        true -> Acc;
        false -> xa_be_wasm_hs_emit_list(al_cdr(Insns), xa_rev_prepend(al_car(Insns), Acc))
    end.

%% Rebuild flat forward byte stream from `iv[i..n)` applying `del-m` deletions and `ins-m` post-`end` insertions.
% local
xa_be_wasm_hs_rebuild(Iv, I, N, DelM, InsM, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            A1 = case (not al_null(maps:get(I, DelM, nil))) of
                true -> Acc;
                false -> xa_rev_prepend(al_at(Iv, I), Acc)
            end,
            Ex = maps:get(I, InsM, nil),
            A2 = case (Ex =:= nil orelse Ex =:= []) of
                true -> A1;
                false -> xa_be_wasm_hs_emit_list(Ex, A1)
            end,
            xa_be_wasm_hs_rebuild(Iv, al_wrap((I + 1)), N, DelM, InsM, A2)
    end.

%% Run up to `fuel` passes of `block 64` & `if 64 .. else .. end` common-suffix `(push; local.set)` hoisting.
% local
xa_be_wasm_hoist_blk_suf_fix(Xs, Fuel) ->
    case (Fuel =< 0) of
        true -> Xs;
        false ->
            Toks = xa_be_wasm_hs_tok(Xs, nil),
            case (Toks =:= nil orelse Toks =:= []) of
                true -> Xs;
                false ->
                    Iv = xa_air_list_to_vec(Toks),
                    N = al_len(Iv),
                    Sc = xa_be_wasm_hs_scan(Iv, 0, N, nil, #{}, #{}, #{}, nil),
                    case (not al_truthy(al_nth(2, Sc))) of
                        true -> Xs;
                        false ->
                            xa_be_wasm_hoist_blk_suf_fix(
                                xa_be_wasm_hs_rebuild(Iv, 0, N, al_nth(0, Sc), al_nth(1, Sc), nil),
                                al_wrap((Fuel - 1))
                            )
                    end
            end
    end.

%% Hoist identical trailing `(push; local.set D)` edge copies out of `block 64` and `if 64 .. else .. end` frames.
xa_be_wasm_hoist_blk_suf(Xs) ->
    xa_be_wasm_hoist_blk_suf_fix(Xs, 2).

%% Body of multi-value 2-slot shadow-stack reload `__wasm_r{a}{b}` `() -> (i64, i64)`.
xa_be_wasm_rslot2_body(A, B) ->
    [
        nil,
        xa_be_wasm_asm(
            nil,
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * A))),
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * B)))
        )
    ].

%% Body of multi-value 3-slot shadow-stack reload `__wasm_r012` `() -> (i64, i64, i64)`.
xa_be_wasm_rslot3_body(A, B, C) ->
    [
        nil,
        xa_be_wasm_asm(
            nil,
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * A))),
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * B))),
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * C)))
        )
    ].

%% Body of 2-slot shadow-stack spill `__wasm_w{a}{b}` `(i64, i64) -> ()`.
xa_be_wasm_wslot2_body(A, B) ->
    [
        nil,
        xa_be_wasm_asm(
            nil,
            gget(xa_be_wasm_g_tsb()),
            lget(0),
            mem(55, 3, al_wrap((8 * A))),
            gget(xa_be_wasm_g_tsb()),
            lget(1),
            mem(55, 3, al_wrap((8 * B)))
        )
    ].

%% Body of 3-slot shadow-stack spill `__wasm_w012` `(i64, i64, i64) -> ()`.
xa_be_wasm_wslot3_body(A, B, C) ->
    [
        nil,
        xa_be_wasm_asm(
            nil,
            gget(xa_be_wasm_g_tsb()),
            lget(0),
            mem(55, 3, al_wrap((8 * A))),
            gget(xa_be_wasm_g_tsb()),
            lget(1),
            mem(55, 3, al_wrap((8 * B))),
            gget(xa_be_wasm_g_tsb()),
            lget(2),
            mem(55, 3, al_wrap((8 * C)))
        )
    ].

%% Register paired reload/spill stub targets into `stub-m` when `--wasm-compact` is active.
xa_be_wasm_stub_peep_map_ext(Mc, M) ->
    case (not al_truthy(xa_be_wasm_o(Mc, "compact"))) of
        true -> M;
        false ->
            R0 = xa_be_wasm_fn_info("__wasm_r0", Mc),
            R1 = xa_be_wasm_fn_info("__wasm_r1", Mc),
            R2 = xa_be_wasm_fn_info("__wasm_r2", Mc),
            R3 = xa_be_wasm_fn_info("__wasm_r3", Mc),
            W0 = xa_be_wasm_fn_info("__wasm_w0", Mc),
            W1 = xa_be_wasm_fn_info("__wasm_w1", Mc),
            W2 = xa_be_wasm_fn_info("__wasm_w2", Mc),
            W3 = xa_be_wasm_fn_info("__wasm_w3", Mc),
            R01 = xa_be_wasm_fn_info("__wasm_r01", Mc),
            R012 = xa_be_wasm_fn_info("__wasm_r012", Mc),
            R23 = xa_be_wasm_fn_info("__wasm_r23", Mc),
            W01 = xa_be_wasm_fn_info("__wasm_w01", Mc),
            W012 = xa_be_wasm_fn_info("__wasm_w012", Mc),
            W23 = xa_be_wasm_fn_info("__wasm_w23", Mc),
            M1 = case (al_truthy(R0) andalso al_truthy(R1) andalso al_truthy(R01)) of
                true ->
                    al_put(M, al_nth(0, R0), [
    rpair,
    al_nth(0, R1),
    al_nth(0, R01),
    case al_truthy(R2) of
        true -> al_nth(0, R2);
        false -> -1
    end,
    case al_truthy(R012) of
        true -> al_nth(0, R012);
        false -> -1
    end
]);
                false -> M
            end,
            M2 = case (al_truthy(R2) andalso al_truthy(R3) andalso al_truthy(R23)) of
                true -> al_put(M1, al_nth(0, R2), [rpair, al_nth(0, R3), al_nth(0, R23), -1, -1]);
                false -> M1
            end,
            M3 = case (al_truthy(W0) andalso al_truthy(W1) andalso al_truthy(W01)) of
                true ->
                    al_put(M2, al_nth(0, W0), [
    wpair,
    al_nth(0, W1),
    al_nth(0, W01),
    case al_truthy(W2) of
        true -> al_nth(0, W2);
        false -> -1
    end,
    case al_truthy(W012) of
        true -> al_nth(0, W012);
        false -> -1
    end
]);
                false -> M2
            end,
            M4 = case (al_truthy(W2) andalso al_truthy(W3) andalso al_truthy(W23)) of
                true -> al_put(M3, al_nth(0, W2), [wpair, al_nth(0, W3), al_nth(0, W23), -1, -1]);
                false -> M3
            end,
            M5 = case al_truthy(R01) of
                true -> al_put(M4, r01, al_nth(0, R01));
                false -> M4
            end,
            M6 = case al_truthy(R012) of
                true -> al_put(M5, r012, al_nth(0, R012));
                false -> M5
            end,
            M7 = case al_truthy(R23) of
                true -> al_put(M6, r23, al_nth(0, R23));
                false -> M6
            end,
            M8 = case al_truthy(W01) of
                true -> al_put(M7, w01, al_nth(0, W01));
                false -> M7
            end,
            M9 = case al_truthy(W012) of
                true -> al_put(M8, w012, al_nth(0, W012));
                false -> M8
            end,
            case al_truthy(W23) of
                true -> al_put(M9, w23, al_nth(0, W23));
                false -> M9
            end
    end.

%% Match `local.set L` at head of forward byte stream `xs`, returning `(list L rest dbg-rev)` or nil.
% local
xa_be_wasm_match_lset(Xs, D0) ->
    Sk = xa_obj_wasm_pp_skip_dbg(Xs, D0),
    R = al_car(Sk),
    case ((is_list(R) andalso R =/= []) andalso (not al_pairp(al_car(R))) andalso (al_car(R) =:= 33)) of
        true ->
            U = xa_obj_wasm_pp_uleb(al_cdr(R), 0, 1),
            [al_car(U), al_cdr(U), al_cdr(Sk)];
        false -> nil
    end.

%% Match `call target` at head of forward byte stream `xs`, returning `(rest . dbg-rev)` or nil.
% local
xa_be_wasm_match_call_fi(Xs, Target, D0) ->
    Sk = xa_obj_wasm_pp_skip_dbg(Xs, D0),
    R = al_car(Sk),
    case ((is_list(R) andalso R =/= []) andalso (not al_pairp(al_car(R))) andalso (al_car(R) =:= 16)) of
        true ->
            U = xa_obj_wasm_pp_uleb(al_cdr(R), 0, 1),
            case (al_car(U) =:= Target) of
                true -> al_cons(al_cdr(U), al_cdr(Sk));
                false -> nil
            end;
        false -> nil
    end.

%% Fold `call __wasm_r0; lset A; call __wasm_r1; lset B [; call __wasm_r2; lset C]` -> multi-value `r01`/`r012` (distinct locals).
xa_be_wasm_peep_rslot_pair(Ent, Rest, Acc) ->
    Ma = xa_be_wasm_match_lset(Rest, nil),
    case (Ma =:= nil orelse Ma =:= []) of
        true -> nil;
        false ->
            La = al_nth(0, Ma),
            Mc1 = xa_be_wasm_match_call_fi(al_nth(1, Ma), al_nth(1, Ent), al_nth(2, Ma)),
            case (Mc1 =:= nil orelse Mc1 =:= []) of
                true -> nil;
                false ->
                    Mb = xa_be_wasm_match_lset(al_car(Mc1), al_cdr(Mc1)),
                    case ((Mb =:= nil orelse Mb =:= []) orelse (al_nth(0, Mb) =:= La)) of
                        true -> nil;
                        false ->
                            Lb = al_nth(0, Mb),
                            F2 = al_nth(3, Ent),
                            F012 = al_nth(4, Ent),
                            Mc2 = case ((F2 >= 0) andalso (F012 >= 0)) of
                                true -> xa_be_wasm_match_call_fi(al_nth(1, Mb), F2, al_nth(2, Mb));
                                false -> nil
                            end,
                            Mc3 = case (Mc2 =:= nil orelse Mc2 =:= []) of
                                true -> nil;
                                false -> xa_be_wasm_match_lset(al_car(Mc2), al_cdr(Mc2))
                            end,
                            case ((not (Mc3 =:= nil orelse Mc3 =:= [])) andalso
                                (not (al_nth(0, Mc3) =:= La)) andalso
                                (not (al_nth(0, Mc3) =:= Lb))) of
                                true ->
                                    Lc = al_nth(0, Mc3),
                                    A1 = begin
                                        _Th1 = Acc,
                                        _Th2 = xa_obj_wasm_call(F012, _Th1),
                                        _Th3 = xa_obj_wasm_pp_revcat(lists:reverse(al_nth(2, Mc3)), _Th2),
                                        _Th4 = xa_obj_wasm_local_set(Lc, _Th3),
                                        _Th5 = xa_obj_wasm_local_set(Lb, _Th4),
                                        xa_obj_wasm_local_set(La, _Th5)
                                    end,
                                    al_cons(al_nth(1, Mc3), A1);
                                false ->
                                    A1_1 = begin
                                        _Th1_1 = Acc,
                                        _Th2_1 = xa_obj_wasm_call(al_nth(2, Ent), _Th1_1),
                                        _Th3_1 = xa_obj_wasm_pp_revcat(lists:reverse(al_nth(2, Mb)), _Th2_1),
                                        _Th4_1 = xa_obj_wasm_local_set(Lb, _Th3_1),
                                        xa_obj_wasm_local_set(La, _Th4_1)
                                    end,
                                    al_cons(al_nth(1, Mb), A1_1)
                            end
                    end
            end
    end.

%% Fold `call __wasm_w0; <push1>; call __wasm_w1 [; <push2>; call __wasm_w2]` -> `<push1> [<push2>]; call __wasm_w01/w012`.
xa_be_wasm_peep_wslot_pair(Ent, Rest, Acc) ->
    Sk = xa_obj_wasm_pp_skip_dbg(Rest, nil),
    R = al_car(Sk),
    case (not ((is_list(R) andalso R =/= []) andalso
        (not al_pairp(al_car(R))) andalso
        ((al_car(R) =:= 32) orelse (al_car(R) =:= 66) orelse (al_car(R) =:= 35)))) of
        true -> nil;
        false ->
            Op = al_car(R),
            Cp = xa_obj_wasm_pp_copy_imm(Op, al_cdr(R), [Op]),
            Mc1 = xa_be_wasm_match_call_fi(al_car(Cp), al_nth(1, Ent), al_cdr(Sk)),
            case (Mc1 =:= nil orelse Mc1 =:= []) of
                true -> nil;
                false ->
                    F2 = al_nth(3, Ent),
                    F012 = al_nth(4, Ent),
                    Sk2 = case ((F2 >= 0) andalso (F012 >= 0)) of
                        true -> xa_obj_wasm_pp_skip_dbg(al_car(Mc1), al_cdr(Mc1));
                        false -> nil
                    end,
                    R2 = case (Sk2 =:= nil orelse Sk2 =:= []) of
                        true -> nil;
                        false -> al_car(Sk2)
                    end,
                    Cp2 = case ((is_list(R2) andalso R2 =/= []) andalso
                        (not al_pairp(al_car(R2))) andalso
                        ((al_car(R2) =:= 32) orelse (al_car(R2) =:= 66) orelse (al_car(R2) =:= 35))) of
                        true -> xa_obj_wasm_pp_copy_imm(al_car(R2), al_cdr(R2), [al_car(R2)]);
                        false -> nil
                    end,
                    Mc2 = case (Cp2 =:= nil orelse Cp2 =:= []) of
                        true -> nil;
                        false -> xa_be_wasm_match_call_fi(al_car(Cp2), F2, al_cdr(Sk2))
                    end,
                    case (not (Mc2 =:= nil orelse Mc2 =:= [])) of
                        true ->
                            A1 = xa_obj_wasm_pp_revcat(lists:reverse(al_cdr(Mc2)), Acc),
                            A2 = xa_obj_wasm_pp_revcat(lists:reverse(al_cdr(Cp)), A1),
                            A3 = xa_obj_wasm_pp_revcat(lists:reverse(al_cdr(Cp2)), A2),
                            al_cons(al_car(Mc2), xa_obj_wasm_call(F012, A3));
                        false ->
                            A1_1 = xa_obj_wasm_pp_revcat(lists:reverse(al_cdr(Mc1)), Acc),
                            A2_1 = xa_obj_wasm_pp_revcat(lists:reverse(al_cdr(Cp)), A1_1),
                            al_cons(al_car(Mc1), xa_obj_wasm_call(al_nth(2, Ent), A2_1))
                    end
            end
    end.

%% Fold `i32.wrap_i64 (167); i64.extend_i32_s (172)` -> 1-byte `i64.extend32_s (196)`, preserving `(dbg src)`.
%% Defers when followed by `167`, `80`, or `66 0` so downstream `peep-ext-dup`/`peep-ext-z` folds still fire.
xa_be_wasm_peep_wrap_ext(Rest, Acc) ->
    Sk = xa_obj_wasm_pp_skip_dbg(Rest, Acc),
    R = al_car(Sk),
    case ((is_list(R) andalso R =/= []) andalso (not al_pairp(al_car(R))) andalso (al_car(R) =:= 172)) of
        true ->
            R2 = al_cdr(R),
            Nx = case ((is_list(R2) andalso R2 =/= []) andalso (not al_pairp(al_car(R2)))) of
                true -> al_car(R2);
                false -> -1
            end,
            Defer = ((Nx =:= 167) orelse
                (Nx =:= 80) orelse
                ((Nx =:= 66) andalso
                    al_pairp(al_cdr(R2)) andalso
                    (not al_pairp(al_car(al_cdr(R2)))) andalso
                    (al_car(al_cdr(R2)) =:= 0))),
            case al_truthy(Defer) of
                true -> nil;
                false -> [R2, nil, al_cons(196, al_cdr(Sk))]
            end;
        false -> nil
    end.

%% True when frame at depth `d` on `cstk` is a void `block` (0) or void `loop` (1).
% local
xa_be_wasm_cstk_void_p(Cstk, D) ->
    case (Cstk =:= nil orelse Cstk =:= []) of
        true -> nil;
        false -> case (D =:= 0) of
            true -> ((al_car(Cstk) =:= 0) orelse (al_car(Cstk) =:= 1));
            false -> xa_be_wasm_cstk_void_p(al_cdr(Cstk), al_wrap((D - 1)))
        end
    end.

%% Post-coloring `i32.eqz` folds: `i32.eqz; if A else B end` -> `if B else A end`, `i32.eqz; br_if L1; br L2` -> `br_if L2; br L1`,
%% and `i32.eqz; i32.eqz; (br_if|if)` -> `(br_if|if)`. Returns `(rest . acc)` or nil.
xa_be_wasm_pcp_eqz(Rest, Cstk, Acc) ->
    Nx1 = xa_be_wasm_pcp_next(Rest, nil),
    case ((Nx1 =:= nil orelse Nx1 =:= []) orelse al_pairp(al_car(al_car(Nx1)))) of
        true -> nil;
        false ->
            Op1 = al_car(al_car(Nx1)),
            R1 = al_cdr(al_car(Nx1)),
            D1 = al_cdr(Nx1),
            case ((Op1 =:= 4) andalso (is_list(R1) andalso R1 =/= []) andalso (not al_pairp(al_car(R1)))) of
                true -> Sp = xa_be_wasm_peep_split_if(al_cdr(R1), 0, nil, nil, nil),
                case (Sp =:= nil orelse Sp =:= []) of
                    true -> nil;
                    false ->
                        Reord = xa_append_fast(al_nth(1, Sp), al_cons(5, xa_append_fast(al_nth(0, Sp), al_cons(11, al_nth(2, Sp))))),
                        al_cons([4 | al_cons(al_car(R1), Reord)], xa_be_wasm_pcp_emit_dbg(lists:reverse(D1), Acc))
                end;
                false -> case (Op1 =:= 13) of
                    true -> U1 = xa_obj_wasm_pp_uleb(R1, 0, 1),
                    L1 = al_car(U1),
                    Nx2 = xa_be_wasm_pcp_next(al_cdr(U1), D1),
                    case ((not (Nx2 =:= nil orelse Nx2 =:= [])) andalso
                        (not al_pairp(al_car(al_car(Nx2)))) andalso
                        (al_car(al_car(Nx2)) =:= 12)) of
                        true ->
                            U2 = xa_obj_wasm_pp_uleb(al_cdr(al_car(Nx2)), 0, 1),
                            L2 = al_car(U2),
                            case (al_truthy(xa_be_wasm_cstk_void_p(Cstk, L1)) andalso
                                al_truthy(xa_be_wasm_cstk_void_p(Cstk, L2))) of
                                true ->
                                    A1 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx2)), Acc),
                                    al_cons(al_cdr(U2), xa_obj_wasm_br(L1, xa_obj_wasm_br_if(L2, A1)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (Op1 =:= 69) of
                        true -> Nx2_1 = xa_be_wasm_pcp_next(R1, D1),
                        case ((not (Nx2_1 =:= nil orelse Nx2_1 =:= [])) andalso
                            (not al_pairp(al_car(al_car(Nx2_1)))) andalso
                            ((al_car(al_car(Nx2_1)) =:= 13) orelse (al_car(al_car(Nx2_1)) =:= 4))) of
                            true -> al_cons(al_car(Nx2_1), xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx2_1)), Acc));
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Post-coloring 2-push sinking: `p-rev; (loc 33 X); <push Y>; <push Z>; (loc 32 X)` (`X >= np`, 1-use) -> `<push Y>; <push Z>; p-rev`.
xa_be_wasm_pcp_sink2(PRev, After, Np, Gcnt, StubM, Acc) ->
    Nx1 = xa_be_wasm_pcp_next(After, nil),
    case (not ((not (Nx1 =:= nil orelse Nx1 =:= [])) andalso
        al_pairp(al_car(al_car(Nx1))) andalso
        (al_car(al_car(al_car(Nx1))) =:= loc) andalso
        (al_nth(1, al_car(al_car(Nx1))) =:= 33))) of
        true -> nil;
        false ->
            X = al_nth(2, al_car(al_car(Nx1))),
            case (not ((X >= Np) andalso (maps:get(X, Gcnt, nil) =:= 1))) of
                true -> nil;
                false ->
                    Nx2 = xa_be_wasm_pcp_next(al_cdr(al_car(Nx1)), nil),
                    case (Nx2 =:= nil orelse Nx2 =:= []) of
                        true -> nil;
                        false ->
                            Py = xa_be_wasm_pcp_push(al_car(Nx2), X, StubM),
                            case (Py =:= nil orelse Py =:= []) of
                                true -> nil;
                                false ->
                                    Nx3 = xa_be_wasm_pcp_next(al_car(Py), nil),
                                    case (Nx3 =:= nil orelse Nx3 =:= []) of
                                        true -> nil;
                                        false ->
                                            Pz = xa_be_wasm_pcp_push(al_car(Nx3), X, StubM),
                                            case (Pz =:= nil orelse Pz =:= []) of
                                                true -> nil;
                                                false ->
                                                    Nx4 = xa_be_wasm_pcp_next(al_car(Pz), nil),
                                                    case ((not (Nx4 =:= nil orelse Nx4 =:= [])) andalso
                                                        al_pairp(al_car(al_car(Nx4))) andalso
                                                        (al_car(al_car(al_car(Nx4))) =:= loc) andalso
                                                        (al_nth(1, al_car(al_car(Nx4))) =:= 32) andalso
                                                        (al_nth(2, al_car(al_car(Nx4))) =:= X)) of
                                                        true ->
                                                            A1 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx1)), Acc),
                                                            A2 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx2)), A1),
                                                            A3 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Py)), A2),
                                                            A4 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx3)), A3),
                                                            A5 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Pz)), A4),
                                                            A6 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx4)), A5),
                                                            al_cons(al_cdr(al_car(Nx4)), xa_be_wasm_pcp_emit_dbg(lists:reverse(PRev), A6));
                                                        false -> nil
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% True when `cond-op` is a treed `(l.not b1)` or `(l.ne x 0)` whose inverted form emits fewer bytes (`i64.eqz` vs `i64.eqz; i32.eqz`).
xa_be_wasm_br_prefer_inv_p(CondOp, Fx) ->
    case (not (xa_air_v_op_tag(CondOp) =:= var)) of
        true -> nil;
        false ->
            Tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(CondOp), Fx),
            case (Tr =:= nil orelse Tr =:= []) of
                true -> nil;
                false ->
                    Op = al_str(xa_air_inst_op(Tr)),
                    As = xa_air_inst_args(Tr),
                    ((Op =:= "l.not") orelse
                        ((Op =:= "l.ne") andalso
                            (is_list(As) andalso As =/= []) andalso
                            al_pairp(al_cdr(As)) andalso
                            (((xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso (xa_air_v_op_arg1(al_nth(1, As)) == 0)) orelse
                                ((xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso (xa_air_v_op_arg1(al_nth(0, As)) == 0)))))
            end
    end.

%% Emit branchless `select` when `br c bt bf` targets the same block `j` with 1 non-`v128` block param, or return nil.
xa_be_wasm_emit_br_select(C0, Bt, Bf, Bi, Fx, Mc, Acc) ->
    Ti = xa_be_wasm_edge_idx(Bt, Fx),
    Fi = xa_be_wasm_edge_idx(Bf, Fx),
    case (not (Ti =:= Fi)) of
        true -> nil;
        false ->
            Ps = maps:get(Ti, maps:get("bparams", Fx, nil), nil),
            Ta = xa_air_v_op_arg2(Bt),
            Fa = xa_air_v_op_arg2(Bf),
            case (not ((is_list(Ps) andalso Ps =/= []) andalso
                al_null(al_cdr(Ps)) andalso
                (is_list(Ta) andalso Ta =/= []) andalso
                al_null(al_cdr(Ta)) andalso
                (is_list(Fa) andalso Fa =/= []) andalso
                al_null(al_cdr(Fa)))) of
                true -> nil;
                false ->
                    P = al_car(Ps),
                    Sk = xa_be_wasm_slot_of(P, Fx),
                    Vt = case (Sk =:= nil orelse Sk =:= []) of
                        true -> xa_be_wasm_lvt(P, Fx);
                        false -> 126
                    end,
                    case (Vt =:= 123) of
                        true -> nil;
                        false ->
                            Inv = xa_be_wasm_br_prefer_inv_p(C0, Fx),
                            V1 = case al_truthy(Inv) of
                                true -> al_car(Fa);
                                false -> al_car(Ta)
                            end,
                            V2 = case al_truthy(Inv) of
                                true -> al_car(Ta);
                                false -> al_car(Fa)
                            end,
                            A0 = xa_be_wasm_slot_pre(Sk, Fx, Acc),
                            R1 = xa_be_wasm_op(V1, Vt, nil, Fx, Mc, A0),
                            R2 = xa_be_wasm_op(V2, Vt, nil, Fx, al_cdr(R1), al_car(R1)),
                            R3 = xa_be_wasm_push_br_cond(C0, Inv, Fx, al_cdr(R2), al_car(R2)),
                            A1 = xa_be_wasm_set_pre(P, Sk, Vt, Fx, al_cons(27, al_car(R3))),
                            al_cons(case (Ti =:= al_wrap((Bi + 1))) of
    true -> A1;
    false -> case (Ti > Bi) of
        true -> xa_obj_wasm_br(xa_be_wasm_fwd_depth(Bi, Ti, 0, Fx), A1);
        false -> xa_be_wasm_back_edge(Bi, Ti, 0, Fx, A1)
    end
end, al_cdr(R3))
                    end
            end
    end.

%% True when block `b` is a single-pred param-free non-loop block ending in `(jump (join ...))`.
% local
xa_be_wasm_inlif2_arm_p(Blks1, Bidx1, Preds1, Lend, Ends, Bi, Arm, Join) ->
    B = xa_air_v_blk_at(Blks1, Arm),
    Tm = xa_air_blk_term(B),
    ((maps:get(Arm, Preds1, nil) =:= [Bi]) andalso
        al_null(xa_air_blk_params(B)) andalso
        al_null(maps:get(Arm, Lend, nil)) andalso
        al_null(maps:get(Arm, Ends, nil)) andalso
        (not (Tm =:= nil orelse Tm =:= [])) andalso
        (al_str(xa_air_term_op(Tm)) =:= "jump") andalso
        (maps:get(xa_air_v_op_arg1(al_car(xa_air_term_args(Tm))), Bidx1, nil) =:= Join)).

%% Detect 2-arm acyclic `if-else` diamond `(bi -> (bi+1, bi+2) -> bi+3)`, returning `(list t-blk join f-blk inv-p 'sel2)` or nil.
xa_be_wasm_scfg_inlif2_try(Blks1, Bidx1, Preds1, Lend, Ends, Bi, Nr) ->
    case (al_wrap((Bi + 3)) >= Nr) of
        true -> nil;
        false ->
            B1 = al_wrap((Bi + 1)),
            B2 = al_wrap((Bi + 2)),
            Join = al_wrap((Bi + 3)),
            Tm = xa_air_blk_term(xa_air_v_blk_at(Blks1, Bi)),
            case (not ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "br") andalso
                al_null(maps:get(Bi, Ends, nil)) andalso
                al_null(maps:get(Join, Lend, nil)) andalso
                al_truthy(xa_be_wasm_inlif2_arm_p(Blks1, Bidx1, Preds1, Lend, Ends, Bi, B1, Join)) andalso
                al_truthy(xa_be_wasm_inlif2_arm_p(Blks1, Bidx1, Preds1, Lend, Ends, Bi, B2, Join)))) of
                true -> nil;
                false ->
                    Args = xa_air_term_args(Tm),
                    Bt = al_nth(1, Args),
                    Bf = al_nth(2, Args),
                    Ti = maps:get(xa_air_v_op_arg1(Bt), Bidx1, nil),
                    Fi = maps:get(xa_air_v_op_arg1(Bf), Bidx1, nil),
                    case ((Ti =:= B1) andalso
                        (Fi =:= B2) andalso
                        al_null(xa_air_v_op_arg2(Bt)) andalso
                        al_null(xa_air_v_op_arg2(Bf))) of
                        true -> [B1, Join, B2, nil, sel2];
                        false -> case ((Ti =:= B2) andalso
                            (Fi =:= B1) andalso
                            al_null(xa_air_v_op_arg2(Bt)) andalso
                            al_null(xa_air_v_op_arg2(Bf))) of
                            true -> [B1, Join, B2, true, sel2];
                            false -> nil
                        end
                    end
            end
    end.

%% Emit 2-arm diamond `(bi -> (b1, b2) -> join)` as branchless `select` when pure 1-param, else `if 64 ... else ... end`.
xa_be_wasm_scfg_emit_inlif2(Blks, Bi, Il, Fx, Mc, Acc) ->
    B1 = al_nth(0, Il),
    Join = al_nth(1, Il),
    B2 = al_nth(2, Il),
    InvP = al_nth(3, Il),
    B0 = xa_air_v_blk_at(Blks, Bi),
    I0 = xa_air_blk_insts(B0),
    R0 = xa_be_wasm_emit_insts(I0, 0, xa_air_v_ninsts(I0), Bi, Fx, Mc, Acc),
    C0 = al_nth(0, xa_air_term_args(xa_air_blk_term(B0))),
    Ba = xa_air_v_blk_at(Blks, B1),
    Bb = xa_air_v_blk_at(Blks, B2),
    Ia = xa_air_blk_insts(Ba),
    Ib = xa_air_blk_insts(Bb),
    Jp = maps:get(Join, maps:get("bparams", Fx, nil), nil),
    Ea = xa_air_v_op_arg2(al_car(xa_air_term_args(xa_air_blk_term(Ba)))),
    Eb = xa_air_v_op_arg2(al_car(xa_air_term_args(xa_air_blk_term(Bb)))),
    case ((is_list(Jp) andalso Jp =/= []) andalso
        al_null(al_cdr(Jp)) andalso
        (is_list(Ea) andalso Ea =/= []) andalso
        al_null(al_cdr(Ea)) andalso
        (is_list(Eb) andalso Eb =/= []) andalso
        al_null(al_cdr(Eb)) andalso
        al_truthy(xa_be_wasm_inlif_all_skipped_p(Ia, 0, xa_air_v_ninsts(Ia), Fx)) andalso
        al_truthy(xa_be_wasm_inlif_all_skipped_p(Ib, 0, xa_air_v_ninsts(Ib), Fx)) andalso
        (not (begin
            Sk = xa_be_wasm_slot_of(al_car(Jp), Fx),
            case (Sk =:= nil orelse Sk =:= []) of
                true -> xa_be_wasm_lvt(al_car(Jp), Fx);
                false -> 126
            end
        end =:= 123))) of
        true ->
            P = al_car(Jp),
            Sk_1 = xa_be_wasm_slot_of(P, Fx),
            Vt = case (Sk_1 =:= nil orelse Sk_1 =:= []) of
                true -> xa_be_wasm_lvt(P, Fx);
                false -> 126
            end,
            A0 = xa_be_wasm_slot_pre(Sk_1, Fx, al_car(R0)),
            R1 = xa_be_wasm_op(al_car(Ea), Vt, nil, Fx, al_cdr(R0), A0),
            R2 = xa_be_wasm_op(al_car(Eb), Vt, nil, Fx, al_cdr(R1), al_car(R1)),
            R3 = xa_be_wasm_push_br_cond(C0, InvP, Fx, al_cdr(R2), al_car(R2)),
            al_cons(xa_be_wasm_set_pre(P, Sk_1, Vt, Fx, al_cons(27, al_car(R3))), al_cdr(R3));
        false ->
            R1_1 = xa_be_wasm_push_br_cond(C0, InvP, Fx, al_cdr(R0), al_car(R0)),
            Ra0 = xa_be_wasm_emit_insts(
                Ia,
                0,
                xa_air_v_ninsts(Ia),
                B1,
                al_put(Fx, "cur-bi", B1),
                al_cdr(R1_1),
                xa_obj_wasm_if(64, al_car(R1_1))
            ),
            Ra1 = xa_be_wasm_edge_copy(
                al_car(xa_air_term_args(xa_air_blk_term(Ba))),
                Join,
                al_put(Fx, "cur-bi", B1),
                al_cdr(Ra0),
                al_car(Ra0)
            ),
            Rb0 = xa_be_wasm_emit_insts(
                Ib,
                0,
                xa_air_v_ninsts(Ib),
                B2,
                al_put(Fx, "cur-bi", B2),
                al_cdr(Ra1),
                xa_obj_wasm_else(al_car(Ra1))
            ),
            Rb1 = xa_be_wasm_edge_copy(
                al_car(xa_air_term_args(xa_air_blk_term(Bb))),
                Join,
                al_put(Fx, "cur-bi", B2),
                al_cdr(Rb0),
                al_car(Rb0)
            ),
            al_cons(xa_obj_wasm_end(al_car(Rb1)), al_cdr(Rb1))
    end.

%% Unit self-test for Wave-2 Wasm32 passes (positive + hostile-negative: relocal, hoist, wrap-ext, eqz, pairs, sink2).
xa_be_wasm_wave2_selftest() ->
    RfFwd = [3, 64, [loc, 32, 2], [loc, 33, 2], 11, [loc, 32, 1], [loc, 33, 1], 11],
    Rf = xa_be_wasm_relocal_freq(lists:reverse(RfFwd), 1, [126, 126]),
    HsOk = xa_be_wasm_hoist_blk_suf([2, 64, 32, 0, 4, 64, 32, 1, 33, 5, 12, 1, 11, 32, 1, 33, 5, 11, 11]),
    HsNeg = xa_be_wasm_hoist_blk_suf([2, 64, 32, 0, 13, 0, 32, 1, 33, 5, 11, 11]),
    WeOk = xa_be_wasm_peep_wrap_ext([172, 11], nil),
    WeDef = xa_be_wasm_peep_wrap_ext([172, 167, 11], nil),
    EqOk = xa_be_wasm_pcp_eqz([13, 0, 12, 1, 11], [0, 0], nil),
    EqNv = xa_be_wasm_pcp_eqz([13, 0, 12, 1, 11], [2, 0], nil),
    Sm = al_put(al_put(al_put(al_put(al_put(al_put(#{}, 100, [rpair, 101, 105, -1, -1]), 101, al_cons(rslot, 1)), 102, [wpair, 103, 106, -1, -1]), 103, al_cons(wslot, 1)), r01, 105), w01, 106),
    RpOk = xa_be_wasm_peep_rslot_pair([rpair, 101, 105, -1, -1], [33, 5, 16, 101, 33, 6, 11], nil),
    RpAl = xa_be_wasm_peep_rslot_pair([rpair, 101, 105, -1, -1], [33, 5, 16, 101, 33, 5, 11], nil),
    WpOk = xa_be_wasm_peep_wslot_pair([wpair, 103, 106, -1, -1], [32, 6, 16, 103, 11], nil),
    Gc = al_put(#{}, 5, 1),
    S2Ok = xa_be_wasm_pcp_sink2(
        [[loc, 32, 1]],
        [[loc, 33, 5], [loc, 32, 2], [loc, 32, 3], [loc, 32, 5], 11],
        1,
        Gc,
        Sm,
        nil
    ),
    S2Al = xa_be_wasm_pcp_sink2(
        [[loc, 32, 1]],
        [[loc, 33, 5], [loc, 32, 5], [loc, 32, 3], [loc, 32, 5], 11],
        1,
        Gc,
        Sm,
        nil
    ),
    ((maps:get(2, al_cdr(Rf), nil) =:= 1) andalso
        (maps:get(1, al_cdr(Rf), nil) =:= 2) andalso
        (HsOk =:= [2, 64, 32, 0, 4, 64, 12, 1, 11, 11, 32, 1, 33, 5, 11]) andalso
        (HsNeg =:= [2, 64, 32, 0, 13, 0, 32, 1, 33, 5, 11, 11]) andalso
        (not (WeOk =:= nil orelse WeOk =:= [])) andalso
        (al_nth(2, WeOk) =:= [196]) andalso
        (WeDef =:= nil orelse WeDef =:= []) andalso
        (not (EqOk =:= nil orelse EqOk =:= [])) andalso
        (lists:reverse(al_cdr(EqOk)) =:= [13, 1, 12, 0]) andalso
        (EqNv =:= nil orelse EqNv =:= []) andalso
        (not (RpOk =:= nil orelse RpOk =:= [])) andalso
        (lists:reverse(al_cdr(RpOk)) =:= [16, 105, 33, 6, 33, 5]) andalso
        (RpAl =:= nil orelse RpAl =:= []) andalso
        (not (WpOk =:= nil orelse WpOk =:= [])) andalso
        (lists:reverse(al_cdr(WpOk)) =:= [32, 6, 16, 106]) andalso
        (not (S2Ok =:= nil orelse S2Ok =:= [])) andalso
        (lists:reverse(al_cdr(S2Ok)) =:= [[loc, 32, 2], [loc, 32, 3], [loc, 32, 1]]) andalso
        (S2Al =:= nil orelse S2Al =:= [])).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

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

