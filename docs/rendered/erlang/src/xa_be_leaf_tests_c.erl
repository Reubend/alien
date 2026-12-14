% [Alien pure view (erlang) | 80 fns, 0 structs | 6 effectful]
-module(alien_mod).
-export([xa_be_leaf_fx_f64wide/0, xa_be_leaf_stc_w64_mir/2, xa_be_leaf_stc_ffff/0, xa_be_leaf_stc_max_xmm/1, xa_be_leaf_stc_max/2, xa_be_leaf_stc_w64_tier/2, xa_be_leaf_stc_xmm_cases/0, xa_be_leaf_stc_recs/0, xa_be_leaf_stc_poke/3, xa_be_leaf_stc_meta_cases/0, xa_be_leaf_stc_a64_words/1, xa_be_leaf_stc_words_rev/2, xa_be_leaf_stc_bundle/1, xa_be_leaf_stc_macho_shape/1, xa_be_leaf_stc_macho_payload/0, xa_be_leaf_st_replay_file/4, xa_be_leaf_fx_f64addraw/0, xa_be_leaf_stc_addraw/0, xa_be_leaf_stc_replay_cases/0, xa_be_leaf_stc_hb/4, xa_be_leaf_stc_ir/3, xa_be_leaf_stc_hb_kind/1, xa_be_leaf_st_write_bundle/2, xa_be_leaf_fx_sdivu/1, xa_be_leaf_stc_t9_cases/0, xa_be_leaf_stc_drv_tier/5, xa_be_leaf_st_write_t9/2, xa_be_leaf_stc_t9_fast/3, xa_be_leaf_fx_u64inc/1, xa_be_leaf_stc_t15b_cases/0, xa_be_leaf_st_obj_cli_short_catch/0, xa_be_leaf_stc_mod_unify/4, xa_be_leaf_stc_fm/2, xa_be_leaf_stc_mod_splice/2, xa_be_leaf_fx_r2z/2, xa_be_leaf_fx_gm/1, xa_be_leaf_fx_gmb/2, xa_be_leaf_fx_gmc/2, xa_be_leaf_fx_gmc_t/3, xa_be_leaf_fx_vsh/1, xa_be_leaf_fx_r7b_join/0, xa_be_leaf_fx_r7b_eq/0, xa_be_leaf_fx_r11bj/0, xa_be_leaf_fx_r3w/4, xa_be_leaf_fx_r3w_u64be/0, xa_be_leaf_stc_w4a2_b0_cases/0, xa_be_leaf_fx_diamond_dag/2, xa_be_leaf_stc_w4a2_sp_cases/0, xa_be_leaf_fx_fixw/3, xa_be_leaf_fx_fixw_var/2, xa_be_leaf_stc_ret_imm/1, xa_be_leaf_stc_ret_imm_b/4, xa_be_leaf_fx_dead_calls/1, xa_be_leaf_fx_dead_calls_loop/3, xa_be_leaf_stc_w4a2_r2_cases/0, xa_be_leaf_st_write_fixw/2, xa_be_leaf_stc_fixw_fast/3, xa_be_leaf_st_write_fill/2, xa_be_leaf_stc_csh_cases/0, xa_be_leaf_stc_w4a3_cls_cases/0, xa_be_leaf_stc_stk_ok/7, xa_be_leaf_stc_w4a3_mir_cases/0, xa_be_leaf_stc_w4a3_r2_cases/0, xa_be_leaf_stc_w4a3_r3_asm_cases/0, xa_be_leaf_stc_w4a3_r3_mir_cases/0, xa_be_leaf_stc_w4a3_r4_asm_cases/0, xa_be_leaf_stc_w4c_air_cases/0, xa_be_leaf_stc_w4c_mir_cases/0, xa_be_leaf_stc_w4d_air_cases/0, xa_be_leaf_stc_w4d_iv_cases/0, xa_be_leaf_stc_w4d_r2_iv_cases/0, xa_be_leaf_stc_w4d_gm_mod/3, xa_be_leaf_stc_w4d_gm_1e9/2, xa_be_leaf_stc_w4d_gm_neg/1, xa_be_leaf_stc_w4d_r2_rw_cases/0, xa_be_leaf_stc_w4d_sel_rp_cases/0, xa_be_leaf_stc_w4e_iv_cases/0, xa_be_leaf_stc_w4e_rw_cases/0, xa_be_leaf_stc_w4e_mir_cases/0, xa_be_leaf_partc_selftest/0]).

%% `-O2` AIR-L of the spilling four-argument `f64` kernel `f64-wide` (bench/leaf_cabi/frames.aln).
xa_be_leaf_fx_f64wide() ->
    xa_be_leaf_fx_mod(
        [
            "  (func f64-wide ((a val) (b val) (c val) (d val)) -> (val)",
            "    (attrs (effects read write alloc move hp trap noreturn) loop-opt)",
            "    (block entry ((a val) (b val) (c val) (d val))",
            "      (= (l_0 i64) (l.val.bits a))",
            "      (= (l_1 i64) (l.and l_0 (i 7)))",
            "      (= (l_2 b1) (l.eq l_1 (i 5)))",
            "      (br l_2 lb_0 lb_3))",
            "    (block lb_0 ()",
            "      (= (l_3 val) (h.refine a (fact (tag 5))))",
            "      (= (l_4 i64) (l.load (type i64) l_3 (i -5)))",
            "      (= (l_5 i64) (l.and l_4 (i 248)))",
            "      (= (l_6 b1) (l.eq l_5 (i 216)))",
            "      (br l_6 lb_2 lb_3))",
            "    (block lb_2 ()",
            "      (= (l_8 i64) (l.val.bits b))",
            "      (= (l_9 i64) (l.and l_8 (i 7)))",
            "      (= (l_10 b1) (l.eq l_9 (i 5)))",
            "      (br l_10 lb_4 lb_3))",
            "    (block lb_4 ()",
            "      (= (l_11 val) (h.refine b (fact (tag 5))))",
            "      (= (l_12 i64) (l.load (type i64) l_11 (i -5)))",
            "      (= (l_13 i64) (l.and l_12 (i 248)))",
            "      (= (l_14 b1) (l.eq l_13 (i 216)))",
            "      (br l_14 lb_6 lb_3))",
            "    (block lb_6 ()",
            "      (= (l_16 i64) (l.val.bits c))",
            "      (= (l_17 i64) (l.and l_16 (i 7)))",
            "      (= (l_18 b1) (l.eq l_17 (i 5)))",
            "      (br l_18 lb_7 lb_3))",
            "    (block lb_7 ()",
            "      (= (l_19 val) (h.refine c (fact (tag 5))))",
            "      (= (l_20 i64) (l.load (type i64) l_19 (i -5)))",
            "      (= (l_21 i64) (l.and l_20 (i 248)))",
            "      (= (l_22 b1) (l.eq l_21 (i 216)))",
            "      (br l_22 lb_9 lb_3))",
            "    (block lb_9 ()",
            "      (= (l_24 i64) (l.val.bits d))",
            "      (= (l_25 i64) (l.and l_24 (i 7)))",
            "      (= (l_26 b1) (l.eq l_25 (i 5)))",
            "      (br l_26 lb_10 lb_3))",
            "    (block lb_10 ()",
            "      (= (l_27 val) (h.refine d (fact (tag 5))))",
            "      (= (l_28 i64) (l.load (type i64) l_27 (i -5)))",
            "      (= (l_29 i64) (l.and l_28 (i 248)))",
            "      (= (l_30 b1) (l.eq l_29 (i 216)))",
            "      (br l_30 body_0 lb_3))",
            "    (block body_0 ()",
            "      (= (l_32 f64) (l.load (type f64) a (i 3)))",
            "      (= (l_33 f64) (l.load (type f64) b (i 3)))",
            "      (= (l_34 f64) (l.fmul l_32 l_33))",
            "      (= (l_35 f64) (l.load (type f64) c (i 3)))",
            "      (= (l_36 f64) (l.load (type f64) d (i 3)))",
            "      (= (l_37 f64) (l.fmul l_35 l_36))",
            "      (= (l_40 f64) (l.fadd l_32 l_35))",
            "      (= (l_43 f64) (l.fadd l_33 l_36))",
            "      (= (l_44 f64) (l.fsub l_34 l_37))",
            "      (= (l_45 f64) (l.fsub l_40 l_43))",
            "      (= (l_46 f64) (l.fmul l_44 l_45))",
            "      (= (l_47 f64) (l.fadd l_34 l_40))",
            "      (= (l_48 f64) (l.fmul l_46 l_47))",
            "      (= (l_49 f64) (l.fmul l_34 l_43))",
            "      (= (l_50 f64) (l.fadd l_48 l_49))",
            "      (= (l_51 f64) (l.fmul l_37 l_40))",
            "      (= (l_52 f64) (l.fmul l_45 l_47))",
            "      (= (l_53 f64) (l.fsub l_44 l_52))",
            "      (= (l_54 f64) (l.fadd l_51 l_53))",
            "      (= (l_55 f64) (l.fadd l_50 l_54))",
            "      (= (l_56 ptr) (l.alloc (i 16) (i 4312)))",
            "      (l.store (type f64) l_56 (i 8) l_55)",
            "      (= (r23 val) (l.tag l_56 (i 5)) (facts (kind f64)))",
            "      (ret r23))",
            "    (block lb_3 ()",
            "      (attrs cold)",
            "      (trap (sym type))))"
        ]
    ).

%% Unified clone MIR of f64-wide compiled under the explicit clone context: with the Win64 target descriptor its frame
%% draws XMM temporaries from `(5 4 3 2 1 0)` (w64-p), without it from the shared `(15 14 0 1 2 3)` (the forced-old
%% picker negative of Test #11). cs-p selects the framed callee-saved target.
xa_be_leaf_stc_w64_mir(W64P, CsP) ->
    U = xa_be_leaf_unify(
        xa_be_leaf_st_fn(xa_be_leaf_fx_f64wide(), "f64-wide"),
        xa_be_leaf_stc_ffff(),
        "f64"
    ),
    case (U =:= nil orelse U =:= []) of
        true -> nil;
        false ->
            xa_be_x64_leaf_u_compile(
                al_nth(0, U),
                "f",
                "t",
                case al_truthy(CsP) of
                    true -> xa_be_x64_leaf_ra_tgt_cs(true);
                    false -> xa_be_x64_leaf_ra_tgt_win64()
                end,
                case al_truthy(W64P) of
                    true -> xa_tgt_lookup("x86-64-pc-windows-msvc");
                    false -> nil
                end
            )
    end.

xa_be_leaf_stc_ffff() ->
    [["a" | "f64"], ["b" | "f64"], ["c" | "f64"], ["d" | "f64"]].

%% Highest XMM register a MIR names (-1 without XMM operands).
xa_be_leaf_stc_max_xmm(Mir) ->
    Us = xa_be_x64_leaf_xmm_used(Mir, nil),
    case (Us =:= unknown) of
        true -> 99;
        false -> xa_be_leaf_stc_max(Us, -1)
    end.

xa_be_leaf_stc_max(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            xa_be_leaf_stc_max(
                al_cdr(Xs),
                case (al_car(Xs) > M) of
                    true -> al_car(Xs);
                    false -> M
                end
            )
    end.

%% Clone check of a Win64 MIR (cs-p framed target, private spill slots), tier or 0.
xa_be_leaf_stc_w64_tier(Mir, CsP) ->
    case (Mir =:= nil orelse Mir =:= []) of
        true -> -1;
        false ->
            R = xa_be_x64_leaf_u_clone_checked(Mir, "f", "t", nil, true, CsP, nil, true, nil),
            case (R =:= nil orelse R =:= []) of
                true -> 0;
                false -> al_at(R, 1)
            end
    end.

%% Test #11 / Neon R1 MEDIUM-1 / Sol R1 B4: the Win64 leaf frame's candidate list is the frame-local `(5 4 3 2 1 0)` at
%% selection time (no post-pass rename): every other frame keeps `(15 14 0 1 2 3)`, the Win64 clone never names
%% xmm6..xmm15 and is selected, and the forced-old picker names xmm15 / xmm14 and declines.
xa_be_leaf_stc_xmm_cases() ->
    F29 = xa_air_list_to_vec(xa_be_leaf_st_rep(nil, 29, nil)),
    Fw = xa_be_x64_fr_with_xmm_cands(F29, [5, 4, 3, 2, 1, 0]),
    Nw = xa_be_leaf_stc_w64_mir(true, true),
    No = xa_be_leaf_stc_w64_mir(nil, true),
    [
        ["w64-frame-default-candidates", xa_be_x64_fr_xmm_cands(F29), [15, 14, 0, 1, 2, 3]],
        ["w64-frame-leaf-candidates", xa_be_x64_fr_xmm_cands(Fw), [5, 4, 3, 2, 1, 0]],
        ["w64-frame-nil-candidates-unchanged", (xa_be_x64_fr_with_xmm_cands(F29, nil) =:= F29), true],
        ["w64-picker-first-volatile", xa_be_x64_pick_xmm_temp(Fw, nil), 5],
        ["w64-picker-forbid-skips", xa_be_x64_pick_xmm_temp(Fw, [5, 4]), 3],
        ["default-picker-unchanged", xa_be_x64_pick_xmm_temp(F29, [15]), 14],
        ["w64-direct-temps-no-xmm-above-5", (xa_be_leaf_stc_max_xmm(Nw) =< 5), true],
        ["w64-direct-temps-clone-tier1", xa_be_leaf_stc_w64_tier(Nw, true), 1],
        ["w64-forced-old-picker-names-xmm14-15", (xa_be_leaf_stc_max_xmm(No) >= 14), true],
        ["w64-forced-old-picker-clone-rejected", xa_be_leaf_stc_w64_tier(No, true), 0]
    ].

%% A two-record payload: a Tier-2 export and a declined one.
xa_be_leaf_stc_recs() ->
    [al_vec(["fa", 2, 16, 8, 32, 12, 48, 40]), al_vec(["nb", 0, 96, 20, 0, 0, 0, 0])].

%% Payload s with byte i replaced by v.
xa_be_leaf_stc_poke(S, I, V) ->
    bytes_concat([al_sub(S, 0, I), xa_dwc_bytes([V]), al_sub(S, al_wrap((I + 1)), al_len(S))]).

xa_be_leaf_stc_meta_cases() ->
    P = xa_be_leaf_gm_encode(xa_be_leaf_stc_recs()),
    D = xa_be_leaf_gm_decode(P),
    [
        ["gm-size-exact", al_len(P), al_wrap((al_wrap((16 + 80)) + 6))],
        ["gm-magic", al_sub(P, 0, 8), "ALNLEAF1"],
        ["gm-roundtrip-names", [al_at(al_nth(0, D), 0), al_at(al_nth(1, D), 0)], ["fa", "nb"]],
        [
            "gm-roundtrip-extents",
            [
                al_at(al_nth(0, D), 3),
                al_at(al_nth(0, D), 4),
                al_at(al_nth(0, D), 5),
                al_at(al_nth(0, D), 6),
                al_at(al_nth(0, D), 7),
                al_at(al_nth(0, D), 8)
            ],
            [16, 8, 32, 12, 48, 40]
        ],
        [
            "gm-tier0-zero-fields",
            [al_at(al_nth(1, D), 1), al_at(al_nth(1, D), 5), al_at(al_nth(1, D), 7)],
            [0, 0, 0]
        ],
        ["gm-rejects-bad-magic", xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(P, 0, 66)), nil],
        ["gm-rejects-version-2", xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(P, 8, 2)), nil],
        ["gm-rejects-trailing-byte", xa_be_leaf_gm_decode((P ++ "x")), nil],
        ["gm-rejects-truncated", xa_be_leaf_gm_decode(al_sub(P, 0, al_wrap((al_len(P) - 1)))), nil],
        ["gm-rejects-text-sec-2", xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(P, 24, 2)), nil],
        ["gm-rejects-reserved", xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(P, 28, 1)), nil],
        [
            "gm-rejects-tier0-with-fast",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode([al_vec(["nb", 0, 96, 20, 120, 4, 0, 0])])),
            nil
        ],
        [
            "gm-rejects-tier1-zero-slow",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode([al_vec(["fa", 1, 16, 8, 32, 12, 48, 0])])),
            nil
        ],
        [
            "gm-rejects-overlap",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode([al_vec(["fa", 1, 16, 8, 32, 12, 48, 40]), al_vec(["nb", 0, 60, 4, 0, 0, 0, 0])])),
            nil
        ],
        [
            "gm-rejects-dup-names",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode([al_vec(["fa", 0, 16, 8, 0, 0, 0, 0]), al_vec(["fa", 0, 32, 8, 0, 0, 0, 0])])),
            nil
        ],
        [
            "gm-rejects-tier3",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode([al_vec(["fa", 3, 16, 8, 32, 12, 48, 40])])),
            nil
        ],
        ["gm-empty-payload-ok", xa_be_leaf_gm_decode(xa_be_leaf_gm_encode(nil)), nil],
        [
            "gm-nops-10",
            xa_dwc_bytes(lists:reverse([102, 46, 15, 31, 132, 0, 0, 0, 0, 0])),
            xa_be_leaf_gm_nops(10)
        ],
        ["gm-nops-12", al_len(xa_be_leaf_gm_nops(12)), 12],
        [
            "gm-x64-fill-nops",
            xa_be_leaf_gm_x64_fill_p((xa_dwc_bytes([195]) ++ xa_be_leaf_gm_nops(15)), 1, 16),
            true
        ],
        [
            "gm-x64-fill-rejects-int3",
            xa_be_leaf_gm_x64_fill_p(
                (xa_dwc_bytes([195]) ++ xa_be_leaf_gm_nops(14) ++ xa_dwc_bytes([204])),
                1,
                16
            ),
            nil
        ],
        [
            "gm-x64-end-before-fill",
            xa_be_leaf_gm_end((xa_dwc_bytes([195]) ++ xa_be_leaf_gm_nops(15)), "x86-64", 0, 16),
            1
        ],
        [
            "gm-a64-end-before-nops",
            xa_be_leaf_gm_end(
                xa_be_leaf_stc_a64_words([3596551104, 3573751839, 3573751839, 3573751839, 3573751839, 3573751839, 3573751839, 3573751839]),
                "aarch64",
                0,
                32
            ),
            4
        ],
        [
            "gm-a64-end-no-fill",
            xa_be_leaf_gm_end(xa_be_leaf_stc_a64_words([3596551104, 3596551104]), "aarch64", 0, 8),
            8
        ],
        ["macho-leaf-header", xa_be_leaf_stc_macho_shape(true), [4, 520, 4, "__leaf", 33554432]],
        ["macho-no-leaf-header", xa_be_leaf_stc_macho_shape(nil), [4, 440, 3, "", 0]],
        [
            "macho-leaf-g-layout-ok",
            xa_dwo_m_layout_ok_p(xa_obj_macho_emit(xa_be_leaf_stc_bundle(true))),
            true
        ],
        ["macho-leaf-shift", xa_dwo_m_leaf_d(xa_obj_macho_emit(xa_be_leaf_stc_bundle(true))), 80],
        ["macho-leaf-payload-verbatim", xa_be_leaf_stc_macho_payload(), P],
        ["elf-note-padded", (al_len(xa_obj_leaf_elf_note(P)) band 3), 0],
        ["elf-note-desc-roundtrip", xa_be_leaf_note_desc(xa_obj_leaf_elf_note(P)), P],
        [
            "coff-alienlf-flags",
            al_nth(4, al_car(xa_obj_leaf_coff_dsecs(xa_be_leaf_stc_bundle(true), nil))),
            1110444096
        ]
    ].

%% Little-endian words as a byte string.
xa_be_leaf_stc_a64_words(Ws) ->
    xa_dwc_bytes(xa_be_leaf_stc_words_rev(Ws, nil)).

xa_be_leaf_stc_words_rev(Ws, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false -> xa_be_leaf_stc_words_rev(al_cdr(Ws), xa_be_leaf_md_u(al_car(Ws), 4, Acc))
    end.

%% A one-function AArch64 Apple bundle, with the Section 6.3 payload of `xa-be-leaf-stc-recs` in field 16 when leaf-p.
xa_be_leaf_stc_bundle(LeafP) ->
    B = xa_obj_mk_bundle(
        "aarch64",
        "darwin",
        "macho64",
        true,
        "",
        0,
        0,
        xa_be_leaf_stc_a64_words([3596551104, 3596551104]),
        nil,
        0,
        nil,
        nil,
        nil,
        [xa_obj_mk_sym("f", text, 0, 0, func)],
        nil
    ),
    case al_truthy(LeafP) of
        true -> xa_be_leaf_gm_set(B, xa_be_leaf_gm_encode(xa_be_leaf_stc_recs()), nil);
        false -> B
    end.

%% `(ncmds sizeofcmds nsects sect4-name sect4-flags)` of the Mach-O object of the bundle.
xa_be_leaf_stc_macho_shape(LeafP) ->
    O = xa_obj_macho_emit(xa_be_leaf_stc_bundle(LeafP)),
    [
        xa_dwo_rd(O, 16, 4),
        xa_dwo_rd(O, 20, 4),
        xa_dwo_rd(O, 96, 4),
        case al_truthy(LeafP) of
            true -> xa_be_leaf_gm_cstr(al_sub(O, 344, 360), 0, 16);
            false -> ""
        end,
        case al_truthy(LeafP) of
            true -> xa_dwo_rd(O, 408, 4);
            false -> 0
        end
    ].

%% The `__ALIEN,__leaf` bytes of the leaf bundle's Mach-O object (section offset 392, size 384).
xa_be_leaf_stc_macho_payload() ->
    O = xa_obj_macho_emit(xa_be_leaf_stc_bundle(true)),
    al_sub(O, xa_dwo_rd(O, 392, 4), al_wrap((xa_dwo_rd(O, 392, 4) + xa_dwo_rd(O, 384, 8)))).

%% Full validator replay of function fname of the AIR-L module text in file path for C parameters cps and C return
%% cret: `(unified replay-exact unpriv-verified one-return attrs-delta tier-tags)`; every flag nil when the unified
%% pipeline declines.
% !caps: (!fs-ro)
xa_be_leaf_st_replay_file(Path, Fname, Cps, Cret) ->
    F = xa_be_leaf_st_fn(read_file(Path), Fname),
    U = xa_be_leaf_unify(F, Cps, Cret),
    case (U =:= nil orelse U =:= []) of
        true -> [nil, nil, nil, nil, nil, nil];
        false ->
            [
                true,
                xa_be_leaf_ub_verify_fn(F, al_nth(1, U), Cps, Cret, al_nth(2, U)),
                xa_be_leaf_ub_verify_air_p(al_nth(1, U), true),
                (xa_list_len(xa_air_fn_rets(al_nth(1, U))) =:= 1),
                xa_be_leaf_ub_attrs_delta_p(al_nth(0, U), al_nth(1, U)),
                xa_be_leaf_ub_tag_list(xa_air_fn_params(F), al_nth(3, U))
            ]
    end.

%% `-O2` AIR-L of the untyped `(def f64-add-raw (a b) (f64+ a b))` (Test #15a, Opus R7-1c): header loads straight on the
%% parameters, the payload read of a between the two checks, and one shared cold `rt_b_f64_add` arm feeding the join.
xa_be_leaf_fx_f64addraw() ->
    xa_be_leaf_fx_mod(
        [
            "  (func f64-add-raw ((a val) (b val)) -> (val)",
            "    (attrs (effects read write alloc move hp trap div) loop-opt)",
            "    (block entry ((a val) (b val))",
            "      (= (l_0 i64) (l.val.bits a))",
            "      (= (l_1 i64) (l.and l_0 (i 7)))",
            "      (= (l_2 b1) (l.eq l_1 (i 5)))",
            "      (br l_2 lb_2 lb_0))",
            "    (block lb_2 ()",
            "      (= (l_3 i64) (l.load (type i64) a (i -5)))",
            "      (= (l_4 i64) (l.and l_3 (i 248)))",
            "      (= (l_5 b1) (l.eq l_4 (i 216)))",
            "      (br l_5 lb_3 lb_0))",
            "    (block lb_3 ()",
            "      (= (l_6 f64) (l.load (type f64) a (i 3)))",
            "      (= (l_7 i64) (l.val.bits b))",
            "      (= (l_8 i64) (l.and l_7 (i 7)))",
            "      (= (l_9 b1) (l.eq l_8 (i 5)))",
            "      (br l_9 lb_4 lb_0))",
            "    (block lb_4 ()",
            "      (= (l_10 i64) (l.load (type i64) b (i -5)))",
            "      (= (l_11 i64) (l.and l_10 (i 248)))",
            "      (= (l_12 b1) (l.eq l_11 (i 216)))",
            "      (br l_12 lb_5 lb_0))",
            "    (block lb_5 ()",
            "      (= (l_13 f64) (l.load (type f64) b (i 3)))",
            "      (= (l_14 f64) (l.fadd l_6 l_13))",
            "      (= (l_15 ptr) (l.alloc (i 16) (i 4312)))",
            "      (l.store (type f64) l_15 (i 8) l_14)",
            "      (= (l_16 val) (l.tag l_15 (i 5)))",
            "      (jump lb_1 l_16))",
            "    (block lb_0 ()",
            "      (attrs cold)",
            "      (= (l_17 val) (call.rt (sym rt_b_f64_add) a b))",
            "      (jump lb_1 l_17))",
            "    (block lb_1 ((r0 val))",
            "      (ret r0)))"
        ]
    ).

%% Unified result of the untyped f64 add for C `((a f64) (b f64)) -> f64`.
xa_be_leaf_stc_addraw() ->
    xa_be_leaf_unify(
        xa_be_leaf_st_fn(xa_be_leaf_fx_f64addraw(), "f64-add-raw"),
        [["a" | "f64"], ["b" | "f64"]],
        "f64"
    ).

xa_be_leaf_stc_replay_cases() ->
    U = xa_be_leaf_stc_addraw(),
    [
        ["f64-add-raw-untyped-unified", (not (U =:= nil orelse U =:= [])), true],
        [
            "f64-add-raw-untyped-raw-carriers",
            case (U =:= nil orelse U =:= []) of
                true -> nil;
                false ->
                    xa_be_leaf_ub_tag_list(
                        xa_air_fn_params(xa_be_leaf_st_fn(xa_be_leaf_fx_f64addraw(), "f64-add-raw")),
                        al_nth(3, U)
                    )
            end,
            ["raw-f64", "raw-f64"]
        ],
        [
            "f64-add-raw-untyped-script",
            case (U =:= nil orelse U =:= []) of
                true -> nil;
                false -> xa_be_leaf_st_rules(al_nth(2, U))
            end,
            ["r0", "r11f", "r6", "r6final"]
        ],
        [
            "f64-add-raw-untyped-no-cold-call",
            case (U =:= nil orelse U =:= []) of
                true -> true;
                false -> xa_be_leaf_st_has_op_p(al_nth(1, U), "call.rt", nil)
            end,
            nil
        ],
        [
            "f64-add-raw-untyped-box-gone",
            case (U =:= nil orelse U =:= []) of
                true -> true;
                false -> xa_be_leaf_st_has_op_p(al_nth(1, U), "l.alloc", nil)
            end,
            nil
        ],
        [
            "f64-add-raw-untyped-one-ret",
            case (U =:= nil orelse U =:= []) of
                true -> 0;
                false -> xa_list_len(xa_air_fn_rets(al_nth(1, U)))
            end,
            1
        ]
    ].

%% A raw-word AArch64 Apple bundle carrying an empty Section 6.3 payload (zero records), so the gate's Mach-O checks run.
xa_be_leaf_stc_hb(Words, Data, Locals, Globals) ->
    xa_be_leaf_gm_set(
        xa_obj_mk_bundle(
            "aarch64",
            "darwin",
            "macho64",
            true,
            "",
            0,
            0,
            xa_be_leaf_stc_a64_words(Words),
            xa_dwc_bytes(Data),
            0,
            nil,
            nil,
            Locals,
            Globals,
            nil
        ),
        xa_be_leaf_gm_encode(nil),
        nil
    ).

%% An IR-built AArch64 Apple bundle (the compiler's own object collector) carrying an empty Section 6.3 payload.
xa_be_leaf_stc_ir(Code, Data, Globals) ->
    xa_be_leaf_gm_set(
        xa_be_a64_emit_obj_bundle(Code, Data, 0, Globals, nil, xa_tgt_lookup("aarch64-apple-darwin"), nil),
        xa_be_leaf_gm_encode(nil),
        nil
    ).

%% The hand-built bundle of kind: "ws4" (the tests/multi_target/ws4_macho_test.aln subsections shape: roots 0, 16, 20,
%% one BRANCH26 at 4 against _fn_helper, N_ALT_ENTRY on L_intra and d_off8), "backspan" (a backward b.eq from 12 to 0
%% merges the candidate at 8), "globalonly" (a global _g at 16 merged by a fallthrough span and reached by a bl from
%% another atom: the BRANCH26 names _g), "pageoff1" (an 8-byte load at addend 16 and an ldrb at addend 1 against one data
%% label), "xid-a" / "xid-b" (one load of data + 8 through the label at 8, or through the label at 0 with addend 8),
%% "xpart-a" / "xpart-b" (a local T reached by a bl; the second build adds an unreferenced local behind a ret, a new
%% root that moves T to another atom).
xa_be_leaf_stc_hb_kind(Kind) ->
    Nop = 3573751839,
    Ret = 3596551104,
    D8 = [0, 0, 0, 0, 0, 0, 0, 0],
    case (Kind =:= "ws4") of
        true -> xa_be_leaf_stc_hb(
            [1409286208, 2483027971, Ret, 0, Ret, Ret],
            [0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0],
            [xa_obj_mk_sym("L_intra", text, 8, 0, func), xa_obj_mk_sym("d_off8", data, 8, 8, obj)],
            [
                xa_obj_mk_sym("fn_live", text, 0, 16, func),
                xa_obj_mk_sym("fn_helper", text, 16, 4, func),
                xa_obj_mk_sym("fn_dead", text, 20, 4, func)
            ]
        );
        false -> case (Kind =:= "backspan") of
            true -> xa_be_leaf_stc_hb(
                [Nop, Ret, Nop, 1426063264, Ret, Ret],
                D8,
                [xa_obj_mk_sym("L_mid", text, 8, 0, func)],
                [xa_obj_mk_sym("fn_a", text, 0, 16, func), xa_obj_mk_sym("fn_b", text, 20, 4, func)]
            );
            false -> case (Kind =:= "globalonly") of
                true -> xa_be_leaf_stc_hb(
                    [2483027972, Ret, Nop, Nop, Nop, Ret],
                    D8,
                    nil,
                    [
                        xa_obj_mk_sym("fn_main", text, 0, 8, func),
                        xa_obj_mk_sym("fn_c", text, 8, 8, func),
                        xa_obj_mk_sym("g", text, 16, 8, func)
                    ]
                );
                false -> case (Kind =:= "pageoff1") of
                    true -> xa_be_leaf_stc_ir(
                        [
                            [lbl, "pf_main"],
                            ['adrp-ldr-lbl', 8, "pf_tbl", 64, 16],
                            ['adrp-ldr-lbl', 9, "pf_tbl", 8, 1],
                            [ret]
                        ],
                        [[lbl, "pf_tbl"], [u64, 1], [u64, 2], [u64, 3]],
                        ["pf_main"]
                    );
                    false -> case ((Kind =:= "xid-a") orelse (Kind =:= "xid-b")) of
                        true -> xa_be_leaf_stc_ir(
                            [
                                [lbl, "xi_f"],
                                case (Kind =:= "xid-a") of
                                    true -> ['adrp-ldr-lbl', 8, "xi_b", 64, 0];
                                    false -> ['adrp-ldr-lbl', 8, "xi_a", 64, 8]
                                end,
                                [ret]
                            ],
                            [[lbl, "xi_a"], [u64, 1], [lbl, "xi_b"], [u64, 2]],
                            ["xi_f"]
                        );
                        false -> case ((Kind =:= "xpart-a") orelse (Kind =:= "xpart-b")) of
                            true -> xa_be_leaf_stc_hb(
                                [2483027973, Ret, Nop, Ret, Nop, Nop, Ret],
                                D8,
                                case (Kind =:= "xpart-a") of
                                    true -> [xa_obj_mk_sym("xp_t", text, 20, 0, func)];
                                    false -> [xa_obj_mk_sym("xp_u", text, 16, 0, func), xa_obj_mk_sym("xp_t", text, 20, 0, func)]
                                end,
                                [xa_obj_mk_sym("xp_main", text, 0, 8, func), xa_obj_mk_sym("xp_r", text, 8, 8, func)]
                            );
                            false -> error(("xa-be-leaf-stc-hb-kind: unknown kind " ++ Kind))
                        end
                    end
                end
            end
        end
    end.

%% Gate self-test entry: write the bundle of kind as the Mach-O object path, its ELF twin `<path>.twin.o` and its bundle
%% symbol manifest `<path>.manifest` (the three gate inputs of an Apple build). Returns t.
% !caps: (!fs)
xa_be_leaf_st_write_bundle(Kind, Path) ->
    B = xa_be_leaf_stc_hb_kind(Kind),
    write_file(Path, xa_obj_macho_emit(B)),
    write_file((Path ++ ".twin.o"), xa_obj_elf_emit(B)),
    write_file((Path ++ ".manifest"), xa_obj_leaf_manifest(B)),
    true.

%% The synthetic `fn-pre` of op (`"l.sdiv"` or `"l.srem"`): the `xa-word-u64-unbox-op` diamond on each parameter, then
%% `(br (l.ne wb 0) ok z)` with a cold pre-effect `(trap (sym div0))`, the division, and the C `-> u64` box.
xa_be_leaf_fx_sdivu(Op) ->
    xa_be_leaf_fx_mod(
        [
            "  (func sdiv-u ((a val) (b val)) -> (val)",
            "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)",
            "    (block entry ((a val) (b val)) (= (l_0 i64) (l.val.bits a)) (= (l_1 i64) (l.and l_0 (i 7))) (= (mgk1 b1) (l.eq l_1 (i 0)))",
            "      (br mgk1 orok_3 orn_1))",
            "    (block orn_1 () (= (mgk3 b1) (l.eq l_1 (i 6))) (br mgk3 orok_3 ortr_4))",
            "    (block ortr_4 () (attrs cold) (trap (sym type)))",
            "    (block orok_3 () (= (l_4 i64) (l.val.bits b)) (= (l_5 i64) (l.and l_4 (i 7))) (= (mgk6 b1) (l.eq l_5 (i 0))) (br mgk6 orok_8 orn_6))",
            "    (block orn_6 () (= (mgk8 b1) (l.eq l_5 (i 6))) (br mgk8 orok_8 ortr_9))",
            "    (block ortr_9 () (attrs cold) (trap (sym type)))",
            "    (block orok_8 () (= (l_11 b1) (l.eq l_1 (i 0))) (br l_11 lb_0 lb_1))",
            "    (block lb_0 () (= (l_12 i64) (l.sar l_0 (i 3))) (jump lb_2 l_12))",
            "    (block lb_1 () (attrs cold) (= (l_13 i64) (call.rt (sym rt_w1d_val_to_low_u64) a)) (jump lb_2 l_13))",
            "    (block lb_2 ((l_8 i64)) (= (l_15 i64) (l.val.bits b)) (= (l_16 i64) (l.and l_15 (i 7))) (= (l_17 b1) (l.eq l_16 (i 0)))",
            "      (br l_17 lb_3 lb_4))",
            "    (block lb_3 () (= (l_18 i64) (l.sar l_15 (i 3))) (jump lb_5 l_18))",
            "    (block lb_4 () (attrs cold) (= (l_19 i64) (call.rt (sym rt_w1d_val_to_low_u64) b)) (jump lb_5 l_19))",
            "    (block lb_5 ((l_14 i64)) (= (nz1 b1) (l.ne l_14 (i 0))) (br nz1 ok_6 z_7))",
            "    (block z_7 () (attrs cold) (trap (sym div0)))",
            ("    (block ok_6 () (= (q_8 i64) (" ++ Op ++ " l_8 l_14)) (= (r16 val) (call.rt (sym rt_w1d_u64_to_val) q_8)) (ret r16)))")
        ]
    ).

%% Test #9 full-replay cases: both ops unify through the whole replay (two R11 transactions, the witnessed division,
%% R5 / R6), keep the division with `(attr nz t)` and one `(trap "leaf_bail")`, and select Tier 2 on x86-64 SysV,
%% AArch64 and, through the full leaf driver, Win64 with the `--win64-leaf-tier2` opt-in (declining without it).
xa_be_leaf_stc_t9_cases() ->
    Uu = [["a" | "u64"], ["b" | "u64"]],
    D = xa_be_leaf_fx_sdivu("l.sdiv"),
    R = xa_be_leaf_fx_sdivu("l.srem"),
    Ud = xa_be_leaf_st_unify(D, Uu, "u64"),
    Ur = xa_be_leaf_st_unify(R, Uu, "u64"),
    [
        ["t9-sdiv-full-replay", xa_be_leaf_st_sum(Ud), [["raw-u64-mod", "raw-u64-mod"], ["i64"], 1]],
        ["t9-srem-full-replay", xa_be_leaf_st_sum(Ur), [["raw-u64-mod", "raw-u64-mod"], ["i64"], 1]],
        [
            "t9-sdiv-script",
            case (Ud =:= nil orelse Ud =:= []) of
                true -> nil;
                false -> xa_be_leaf_st_rules(al_nth(2, Ud))
            end,
            ["r11u", "r11u", "r5", "r8", "r6", "r6final", "r9"]
        ],
        [
            "t9-sdiv-witnessed-nz",
            case al_truthy(Ud) of
                true ->
                    xa_be_leaf_st_has_op_p(al_nth(1, Ud), "l.sdiv", "nz");
                false -> nil
            end,
            true
        ],
        [
            "t9-srem-witnessed-nz",
            case al_truthy(Ur) of
                true ->
                    xa_be_leaf_st_has_op_p(al_nth(1, Ur), "l.srem", "nz");
                false -> nil
            end,
            true
        ],
        [
            "t9-sdiv-w2-witness-no-sar",
            case (Ud =:= nil orelse Ud =:= []) of
                true -> nil;
                false -> al_nth(4, Ud)
            end,
            [["q_8", w2]]
        ],
        [
            "t9-sdiv-box-collapsed",
            case al_truthy(Ud) of
                true ->
                    xa_be_leaf_st_has_op_p(al_nth(1, Ud), "call.rt", nil);
                false -> nil
            end,
            nil
        ],
        ["t9-sdiv-x64-sysv-tier2", xa_be_leaf_st_x64_tier(D, Uu, "u64", nil), 2],
        ["t9-srem-x64-sysv-tier2", xa_be_leaf_st_x64_tier(R, Uu, "u64", nil), 2],
        ["t9-sdiv-a64-tier2", xa_be_leaf_st_a64_tier(D, Uu, "u64"), 2],
        ["t9-srem-a64-tier2", xa_be_leaf_st_a64_tier(R, Uu, "u64"), 2],
        ["t9-sdiv-x64-win64-driver-tier2", xa_be_leaf_stc_drv_tier(D, "sdivu", Uu, "u64", "win64-t2"), 2],
        ["t9-srem-x64-win64-driver-tier2", xa_be_leaf_stc_drv_tier(R, "sremu", Uu, "u64", "win64-t2"), 2],
        ["t9-sdiv-x64-sysv-driver-tier2", xa_be_leaf_stc_drv_tier(D, "sdivu", Uu, "u64", "x86-64-linux"), 2],
        [
            "win64-driver-add1-tier2",
            xa_be_leaf_stc_drv_tier(xa_be_leaf_fx_add1(), "add1", [["x" | "i64"]], "i64", "win64-t2"),
            2
        ],
        [
            "win64-driver-write-i32-tier2",
            xa_be_leaf_stc_drv_tier(
                xa_be_leaf_fx_writei32(),
                "wri32",
                [["p" | "c-ptr"], ["v" | "i64"]],
                "i64",
                "win64-t2"
            ),
            2
        ],
        [
            "t9-sdiv-x64-win64-default-declines",
            xa_be_leaf_stc_drv_tier(D, "sdivu", Uu, "u64", "x86-64-pc-windows-msvc"),
            0
        ],
        [
            "win64-default-add1-declines",
            xa_be_leaf_stc_drv_tier(
                xa_be_leaf_fx_add1(),
                "add1",
                [["x" | "i64"]],
                "i64",
                "x86-64-pc-windows-msvc"
            ),
            0
        ],
        [
            "win64-driver-read-u8-tier1",
            xa_be_leaf_stc_drv_tier(
                xa_be_leaf_fx_readu8(),
                "rdu8",
                [["p" | "c-ptr"]],
                "i64",
                "x86-64-pc-windows-msvc"
            ),
            1
        ],
        [
            "win64-t2-read-u8-tier1",
            xa_be_leaf_stc_drv_tier(xa_be_leaf_fx_readu8(), "rdu8", [["p" | "c-ptr"]], "i64", "win64-t2"),
            1
        ],
        [
            "win64-arg-regs-int-f64-int-f64",
            xa_be_x64_leaf_arg_regs(
                [["x" | "i64"], ["a" | "f64"], ["y" | "i64"], ["b" | "f64"]],
                true,
                0,
                0,
                0,
                nil
            ),
            [[g | 1], [f | 1], [g | 8], [f | 3]]
        ],
        [
            "win64-arg-regs-f64-f64-f64-int",
            xa_be_x64_leaf_arg_regs(
                [["a" | "f64"], ["b" | "f64"], ["c" | "f64"], ["x" | "i64"]],
                true,
                0,
                0,
                0,
                nil
            ),
            [[f | 0], [f | 1], [f | 2], [g | 9]]
        ],
        [
            "sysv-arg-regs-int-f64-int-f64",
            xa_be_x64_leaf_arg_regs(
                [["x" | "i64"], ["a" | "f64"], ["y" | "i64"], ["b" | "f64"]],
                nil,
                0,
                0,
                0,
                nil
            ),
            [[g | 7], [f | 0], [g | 6], [f | 1]]
        ]
    ].

%% Tier the full x86-64 leaf driver `xa-be-x64-leaf-u-try` selects for fixture src exported as c-sym with C params cps
%% and return cret on target tgt (`"win64-t2"`: Win64 with the opt-in marker): 1 or 2, or 0 for the general trampoline.
xa_be_leaf_stc_drv_tier(Src, CSym, Cps, Cret, Tgt) ->
    F = xa_be_leaf_st_fn(Src, ""),
    D = xa_ffi_mk_export(CSym, al_str(xa_air_fn_name(F)), Cps, Cret),
    Td0 = xa_tgt_lookup(
        case (Tgt =:= "win64-t2") of
            true -> "x86-64-pc-windows-msvc";
            false -> Tgt
        end
    ),
    Cl = xa_be_x64_leaf_u_try(
        D,
        "f",
        al_put(#{}, "f", [F]),
        case (Tgt =:= "win64-t2") of
            true -> xa_tgt_with_win64_leaf_tier2(Td0);
            false -> Td0
        end
    ),
    case (Cl =:= nil orelse Cl =:= []) of
        true -> 0;
        false -> al_at(Cl, 3)
    end.

%% Live Test #9 object for leaf_cabi_c.aln: the x86-64 SysV (isa "x86-64") or AArch64 (isa "aarch64") fast bodies
%% `xa_lf_fast_sdivu` / `xa_lf_fast_sremu` of the full-replay fixtures, as selected and checked by the real leaf drivers,
%% each followed by a stand-in `xa_lf_slow_*` returning 0xdeadbeef (the bailout target), written as an ELF object at
%% path. Returns t, or nil when either export declines.
% !caps: (!fs)
xa_be_leaf_st_write_t9(Isa, Path) ->
    Cd = xa_be_leaf_stc_t9_fast(Isa, "sdivu", "l.sdiv"),
    Cr = xa_be_leaf_stc_t9_fast(Isa, "sremu", "l.srem"),
    case ((Cd =:= nil orelse Cd =:= []) orelse (Cr =:= nil orelse Cr =:= [])) of
        true -> nil;
        false ->
            B = case (Isa =:= "x86-64") of
                true ->
                    xa_emit_x64_obj_bundle(
                        xa_append_fast(Cd, Cr),
                        nil,
                        0,
                        ["xa_lf_fast_sdivu", "xa_lf_fast_sremu"],
                        nil,
                        nil
                    );
                false ->
                    xa_be_a64_emit_obj_bundle(
                        xa_append_fast(Cd, Cr),
                        nil,
                        0,
                        ["xa_lf_fast_sdivu", "xa_lf_fast_sremu"],
                        nil,
                        xa_tgt_lookup("aarch64-linux"),
                        nil
                    )
            end,
            write_file(Path, xa_obj_elf_emit(B)),
            true
    end.

xa_be_leaf_stc_t9_fast(Isa, CSym, Op) ->
    F = xa_be_leaf_st_fn(xa_be_leaf_fx_sdivu(Op), ""),
    D = xa_ffi_mk_export(CSym, "sdiv-u", [["a" | "u64"], ["b" | "u64"]], "u64"),
    Idx = al_put(#{}, "f", [F]),
    Cl = case (Isa =:= "x86-64") of
        true -> xa_be_x64_leaf_u_try(D, "f", Idx, xa_tgt_lookup("x86-64-linux"));
        false -> xa_be_a64_leaf_u_try(D, "f", Idx)
    end,
    case ((Cl =:= nil orelse Cl =:= []) orelse (not (al_at(Cl, 3) =:= 2))) of
        true -> nil;
        false -> case (Isa =:= "x86-64") of
            true -> xa_append_fast(al_at(Cl, 1), [[0, xa_be_leaf_slow_lbl(CSym)], [4, 0, 3735928559], [21]]);
            false -> xa_append_fast(
                al_at(Cl, 1),
                [[lbl, xa_be_leaf_slow_lbl(CSym)], [movz, 0, 48879, 0], [movk, 0, 57005, 1], [ret]]
            )
        end
    end.

%% `u64-inc` from the `-O2` dump of its kernel source; sym replaces the R4 cold arm's runtime routine.
xa_be_leaf_fx_u64inc(Sym) ->
    xa_be_leaf_fx_mod(
        [
            "  (func u64-inc ((p val)) -> (val)",
            "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
            "    (block entry ((p val))",
            "      (= (l_0 i64) (l.val.bits p))",
            "      (= (l_1 i64) (l.and l_0 (i 7)))",
            "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
            "      (br mgk1 body_0 orn_1))",
            "    (block orn_1 ()",
            "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
            "      (br mgk3 body_0 ortr_4))",
            "    (block ortr_4 ()",
            "      (attrs cold)",
            "      (trap (sym type)))",
            "    (block body_0 ()",
            "      (= (v6 val) (h.const (i 0)) (facts fix))",
            "      (= (sbm7 i64) (l.tc.load (type i64) (sym sandbox)))",
            "      (= (sbc8 b1) (l.eq sbm7 (i 2)))",
            "      (br sbc8 ffcl_5 sbo_7))",
            "    (block sbo_7 ()",
            "      (= (fpf11 b1) (l.eq l_1 (i 0)))",
            "      (br fpf11 ffp_8 ffcl_5))",
            "    (block ffp_8 ()",
            "      (= (fpp12 b1) (l.gt l_0 (i 0)))",
            "      (br fpp12 ffo_9 ffcl_5))",
            "    (block ffo_9 ()",
            "      (= (ffb18 i64) (l.shr l_0 (i 3)))",
            "      (= (ffp19 ptr) (l.i64.to.ptr ffb18) (cap ffi))",
            "      (= (ffv21 i64) (l.load (type i64) ffp19 (i 0)))",
            "      (= (ffh22 i64) (l.shl ffv21 (i 3)))",
            "      (= (ffk23 i64) (l.sar ffh22 (i 3)))",
            "      (= (ffq24 b1) (l.eq ffk23 ffv21))",
            "      (br ffq24 ffok_12 ffcl_5))",
            "    (block ffok_12 ()",
            "      (= (ffx25 val) (l.fix.word ffh22) (attr tag0 t))",
            "      (jump ffjn_6 ffx25))",
            "    (block ffcl_5 ()",
            "      (attrs cold)",
            "      (= (ffc26 val) (call.rt (sym rt_ffi_read_i64) p v6) (cap ffi))",
            "      (jump ffjn_6 ffc26))",
            "    (block ffjn_6 ((ffr_27 val))",
            "      (= (l_5 i64) (l.val.bits ffr_27))",
            "      (= (l_6 i64) (l.and l_5 (i 7)))",
            "      (= (l_7 b1) (l.eq l_6 (i 0)))",
            "      (br l_7 lb_0 lb_1))",
            "    (block lb_0 ()",
            "      (= (l_8 i64) (l.sar l_5 (i 3)))",
            "      (jump lb_2 l_8))",
            "    (block lb_1 ()",
            "      (attrs cold)",
            ("      (= (l_9 i64) (call.rt (sym " ++ Sym ++ ") ffr_27))"),
            "      (jump lb_2 l_9))",
            "    (block lb_2 ((l_4 i64))",
            "      (= (l_10 i64) (l.add l_4 (i 1)))",
            "      (= (r29 val) (call.rt (sym rt_w1d_u64_to_val) l_10))",
            "      (ret r29)))"
        ]
    ).

xa_be_leaf_stc_t15b_cases() ->
    Cp = [["p" | "c-ptr"]],
    Src = xa_be_leaf_fx_u64inc("rt_w1d_val_to_low_u64"),
    U = xa_be_leaf_st_unify(Src, Cp, "u64"),
    [
        ["t15b-u64inc-full-replay", xa_be_leaf_st_sum(U), [["tagged-56-ptr"], ["i64"], 1]],
        [
            "t15b-u64inc-r3-consumes-r4",
            case (U =:= nil orelse U =:= []) of
                true -> nil;
                false -> xa_be_leaf_st_rules(al_nth(2, U))
            end,
            ["r0", "r2", "r1", "r1", "r5", "r10", "r10", "r10", "r8", "r3", "r10", "r6", "r6final"]
        ],
        [
            "t15b-u64inc-no-val-reads",
            case al_truthy(U) of
                true ->
                    ((not al_truthy(xa_be_leaf_st_has_op_p(al_nth(1, U), "call.rt", nil))) andalso
                        (not al_truthy(xa_be_leaf_st_has_op_p(al_nth(1, U), "l.val.bits", nil))));
                false -> nil
            end,
            nil
        ],
        ["t15b-u64inc-x64-tier2", xa_be_leaf_st_x64_tier(Src, Cp, "u64", nil), 2],
        ["t15b-u64inc-a64-tier2", xa_be_leaf_st_a64_tier(Src, Cp, "u64"), 2],
        [
            "t15b-u64inc-other-cold-routine-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_u64inc("rt_w1d_val_to_u64"), Cp, "u64"),
            nil
        ],
        [
            "t15b-u64inc-u64-box-under-c-i64-return-declines",
            xa_be_leaf_st_sum(xa_be_leaf_st_unify(Src, Cp, "i64")),
            decline
        ]
    ].

%% Harness-only object CLI of the Test #12 two-export Apple negative control (Sol R9-1, Sol R2-M4): exactly the hosted object
%% CLI (`--call xa-be-leaf-st-obj-cli-short-catch -- <object CLI flags>`, twin and manifest modes included) with the
%% AArch64 `--lib` general trampoline's catch-depth check left as the short `(bcond "cs" "rt_err_catch_depth")`, so the
%% Mach-O object, its ELF twin, its manifest and its metadata are all re-emitted from that branch. No CLI flag sets it.
% !caps: (!io !fs !exec !try !jit)
xa_be_leaf_st_obj_cli_short_catch() ->
    xa_compile_air_obj_cli_opts(al_put(xa_obj_cli_parse(xa_obj_cli_after_dd(sys_argv()), xa_obj_cli_hosted_defaults()), "leaf-test-short-catch", true)).

%% Build fn-map from parsed AIR module text src and run `xa-be-leaf-unify-mod` on function rname.
xa_be_leaf_stc_mod_unify(Src, Rname, Cps, Cret) ->
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> error(("xa-be-leaf-stc-mod-unify: parse failed: " ++ al_str(al_cdr(Pr))));
        false ->
            Fm = xa_be_leaf_stc_fm(xa_air_mod_funcs(al_cdr(Pr)), #{}),
            xa_be_leaf_unify_mod(maps:get(Rname, Fm, nil), Fm, Cps, Cret)
    end.

xa_be_leaf_stc_fm(Fs, M) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> M;
        false -> xa_be_leaf_stc_fm(al_cdr(Fs), al_put(M, al_str(xa_air_fn_name(al_car(Fs))), al_car(Fs)))
    end.

%% Run `xa-be-leaf-splice-helpers` on function rname of AIR module text src.
xa_be_leaf_stc_mod_splice(Src, Rname) ->
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> error(("xa-be-leaf-stc-mod-splice: parse failed: " ++ al_str(al_cdr(Pr))));
        false ->
            Fm = xa_be_leaf_stc_fm(xa_air_mod_funcs(al_cdr(Pr)), #{}),
            xa_be_leaf_splice_helpers(maps:get(Rname, Fm, nil), Fm)
    end.

%% Fixture for R2z: `(l.zext i64 (cmp (l.tc.load i64 sandbox) k))`.
xa_be_leaf_fx_r2z(Cmp, K) ->
    ("(air-module m (func f ((x val)) -> (val) (attrs (effects read))" ++ " (block entry ((x val)) (= (sb i64) (l.tc.load (type i64) (sym sandbox)))" ++ " (= (c b1) (" ++ Cmp ++ " sb (i " ++ al_str(K) ++ "))) (= (z i64) (l.zext (type i64) c))" ++ " (= (w i64) (l.val.bits x)) (= (sh i64) (l.shl z (i 3))) (= (s i64) (l.add w sh))" ++ " (= (r val) (l.fix.word s)) (ret r))))").

%% Fixture for R5u + Granlund-Montgomery constant-divisor `u64-rem` (m = 5165088340638674453 for d = 100).
xa_be_leaf_fx_gm(M) ->
    ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))" ++ " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))" ++ " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" ++ " (block lb2 ((u i64)) (= (t1 i64) (l.umulh u (i " ++ al_str(M) ++ "))) (= (t2 i64) (l.sub u t1))" ++ " (= (t3 i64) (l.shr t2 (i 1))) (= (t4 i64) (l.add t1 t3)) (= (q i64) (l.shr t4 (i 6)))" ++ " (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub u qd))" ++ " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))").

%% Fixture for R5u bounded-dividend GM remainder `x - umulh(x, m) * 100` with `x = u & mask` (mask nil: unmasked `u`),
%% the fixup-free shape `xa-air-opt-kd-div-rw` emits when the dividend bound admits magic m.
xa_be_leaf_fx_gmb(Mask, M) ->
    ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))" ++ " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))" ++ " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" ++ " (block lb2 ((u i64)) (= (um i64) " ++ case (Mask =:= nil orelse Mask =:= []) of
    true -> "(l.add u (i 0))";
    false -> ("(l.and u (i " ++ al_str(Mask) ++ "))")
end ++ ")" ++ " (= (q i64) (l.umulh um (i " ++ al_str(M) ++ "))) (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub um qd))" ++ " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))").

%% Fixture for R5u chained bounded GM remainders `(x & 65535) % d1 % 100` where the inner `q * d1` is the
%% strength-reduced `p1` form over `s1 = q1 << 8` with inner magic `m1` (d1 = 257: `(l.add s1 q1)`; d1 = 255:
%% `(l.sub s1 q1)`), as `xa-air-opt-kd-div-rw` + SR emit.
xa_be_leaf_fx_gmc(P1, M1) ->
    xa_be_leaf_fx_gmc_t(P1, M1, "i64").

%% `xa-be-leaf-fx-gmc` with destination type `sty` for `s1 = q1 << 8` (a narrow type wraps the product).
xa_be_leaf_fx_gmc_t(P1, M1, Sty) ->
    ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))" ++ " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))" ++ " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" ++ " (block lb2 ((u i64)) (= (um i64) (l.and u (i 65535))) (= (q1 i64) (l.umulh um (i " ++ al_str(M1) ++ ")))" ++ " (= (s1 " ++ Sty ++ ") (l.shl q1 (i 8))) (= (p1 i64) " ++ P1 ++ ") (= (r1 i64) (l.sub um p1))" ++ " (= (q i64) (l.umulh r1 (i 184467440737095517))) (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub r1 qd))" ++ " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))").

%% Fixture for R5u with variable-count `l.shl (i 1) k` bounded by `k <= lim`.
xa_be_leaf_fx_vsh(Lim) ->
    ("(air-module m (func f ((k val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ " (block entry ((k val)) (= (w i64) (l.val.bits k)) (= (u i64) (l.sar w (i 3)))" ++ " (= (ok b1) (l.ule u (i " ++ al_str(Lim) ++ "))) (br ok go bad))" ++ " (block bad () (= (z val) (h.const (i 0))) (ret z))" ++ " (block go () (= (s i64) (l.shl (i 1) u)) (= (rv val) (call.rt (sym rt_w1d_u64_to_val) s)) (ret rv))))").

%% Fixture for R7b (`-> bool` join of `l.select` of `h.const t`/`nil`) and `R11bj` (two `bool` params compared via `eq`).
xa_be_leaf_fx_r7b_join() ->
    ("(air-module m (func f ((a val) (b val)) -> (val)" ++ " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" ++ " (= (c b1) (l.eq wa wb)) (= (ct val) (h.const t)) (= (cn val) (h.const nil))" ++ " (= (sel val) (l.select c ct cn)) (jump j sel)) (block j ((r val)) (ret r))))").

xa_be_leaf_fx_r7b_eq() ->
    ("(air-module m (func f ((a val) (b val)) -> (val)" ++ " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" ++ " (= (c1 b1) (l.eq wa (i 0))) (= (c2 b1) (l.eq wb (i 0))) (= (ct val) (h.const t)) (= (cn val) (h.const nil))" ++ " (= (s1 val) (l.select c1 cn ct)) (= (s2 val) (l.select c2 cn ct)) (jump j s1 s2))" ++ " (block j ((b1 val) (b2 val)) (= (w1 i64) (l.val.bits b1)) (= (w2 i64) (l.val.bits b2))" ++ " (= (eqb b1) (l.eq w1 w2)) (= (k1 val) (h.const (i 1))) (= (k0 val) (h.const (i 0)))" ++ " (= (rv val) (l.select eqb k1 k0)) (ret rv))))").

xa_be_leaf_fx_r11bj() ->
    ("(air-module m (func f ((a val) (b val)) -> (val)" ++ " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" ++ " (= (c b1) (l.eq wa wb)) (= (k1 val) (h.const (i 1))) (= (k0 val) (h.const (i 0)))" ++ " (= (rv val) (l.select c k1 k0)) (ret rv))))").

%% Fixture for R3w (`rt_ffi_write_i64` of `box-rt` on masked or unmasked u64 word, with/without base guard & disp).
xa_be_leaf_fx_r3w(BoxRt, Mask, GuardP, Disp) ->
    ("(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))" ++ " (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p))" ++ case al_truthy(GuardP) of
    true -> " (= (gp b1) (l.gt wp (i 0))) (br gp go bad))";
    false -> " (jump go))"
end ++ " (block bad () (= (neg val) (h.const (i -1))) (ret neg))" ++ " (block go () (= (wx i64) (l.val.bits x)) (= (tx i64) (l.and wx (i 7))) (= (cx b1) (l.eq tx (i 0))) (br cx lb0 lb1))" ++ " (block lb0 () (= (u0 i64) (l.sar wx (i 3))) (jump lb2 u0))" ++ " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" ++ " (block lb2 ((u i64))" ++ case al_truthy(Mask) of
    true -> (" (= (um i64) (l.and u (i " ++ al_str(Mask) ++ "))) (= (bx val) (call.rt (sym " ++ BoxRt ++ ") um))");
    false -> (" (= (um i64) (l.xor u (i 1))) (= (bx val) (call.rt (sym " ++ BoxRt ++ ") um))")
end ++ " (= (fvw i64) (l.val.bits bx)) (= (fvt i64) (l.and fvw (i 7))) (= (fvf b1) (l.eq fvt (i 0))) (br fvf ffv ffcl))" ++ " (block ffv () (= (ffb i64) (l.shr wp (i 3))) (= (ffp ptr) (l.i64.to.ptr ffb) (cap ffi))" ++ " (= (ffi i64) (l.sar fvw (i 3))) (l.store (type i64) ffp (i " ++ al_str(Disp) ++ ") ffi) (= (vn val) (h.const nil)) (jump ffjn vn))" ++ " (block ffcl () (attrs cold) (= (vo val) (h.const (i 0))) (= (fc val) (call.rt (sym rt_ffi_write_i64) p vo bx) (cap ffi)) (jump ffjn fc))" ++ " (block ffjn ((fr val)) (= (ok val) (h.const (i 0))) (ret ok))))").

%% Fixture for R3w on `rt_ffi_write_u64_be` (unconstrained u64 box).
xa_be_leaf_fx_r3w_u64be() ->
    ("(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))" ++ " (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p)) (= (gp b1) (l.gt wp (i 0))) (br gp go bad))" ++ " (block bad () (= (neg val) (h.const (i -1))) (ret neg))" ++ " (block go () (= (wx i64) (l.val.bits x)) (= (tx i64) (l.and wx (i 7))) (= (cx b1) (l.eq tx (i 0))) (br cx lb0 lb1))" ++ " (block lb0 () (= (u0 i64) (l.sar wx (i 3))) (jump lb2 u0))" ++ " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" ++ " (block lb2 ((u i64)) (= (um i64) (l.xor u (i 1))) (= (bx val) (call.rt (sym rt_w1d_u64_to_val) um))" ++ " (= (fvw i64) (l.val.bits bx)) (= (fvt i64) (l.and fvw (i 7))) (= (fvf b1) (l.eq fvt (i 0))) (br fvf ffv ffcl))" ++ " (block ffv () (= (ffq b1) (l.ge fvw (i 0))) (br ffq ffok ffcl))" ++ " (block ffok () (= (ffb i64) (l.shr wp (i 3))) (= (ffp ptr) (l.i64.to.ptr ffb) (cap ffi))" ++ " (= (ffi i64) (l.shr fvw (i 3))) (= (bs i64) (l.bswap ffi)) (l.store (type i64) ffp (i 0) bs)" ++ " (= (vn val) (h.const nil)) (jump ffjn vn))" ++ " (block ffcl () (attrs cold) (= (vo val) (h.const (i 0))) (= (fc val) (call.rt (sym rt_ffi_write_u64_be) p vo bx) (cap ffi)) (jump ffjn fc))" ++ " (block ffjn ((fr val)) (= (ok val) (h.const (i 0))) (ret ok))))").

%% B0 / interval / rewrite positive and negative cases.
xa_be_leaf_stc_w4a2_b0_cases() ->
    Cp1 = [["x" | "i64"]],
    Cu1 = [["x" | "u64"]],
    Cp2 = [["a" | "i64"], ["b" | "i64"]],
    Cpu = [["p" | "c-ptr"], ["x" | "u64"]],
    UR2zNe = xa_be_leaf_st_unify(xa_be_leaf_fx_r2z("l.ne", 2), Cp1, "i64"),
    UR2zEq = xa_be_leaf_st_unify(xa_be_leaf_fx_r2z("l.eq", 2), Cp1, "i64"),
    UGm = xa_be_leaf_st_unify(xa_be_leaf_fx_gm(5165088340638674453), Cu1, "i64"),
    UVsh = xa_be_leaf_st_unify(xa_be_leaf_fx_vsh(32), [["k" | "i32"]], "i64"),
    UR7j = xa_be_leaf_st_unify(xa_be_leaf_fx_r7b_join(), Cp2, "bool"),
    UR7e = xa_be_leaf_st_unify(xa_be_leaf_fx_r7b_eq(), Cp2, "i64"),
    U11bj = xa_be_leaf_st_unify(xa_be_leaf_fx_r11bj(), [["a" | "bool"], ["b" | "bool"]], "i64"),
    UR3w62 = xa_be_leaf_st_unify(
        xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", 4611686018427387903, true, 0),
        Cpu,
        "i64"
    ),
    UR3wi64 = xa_be_leaf_st_unify(xa_be_leaf_fx_r3w("rt_w1d_i64_to_val", nil, true, 0), Cpu, "i64"),
    UR3wbe = xa_be_leaf_st_unify(xa_be_leaf_fx_r3w_u64be(), Cpu, "i64"),
    Uiv2An = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" ++ " (block entry ((n val)) (jump hd (i 0)))" ++ " (block hd ((i i64)) (= (c b1) (l.ge i (i 100))) (br c done body))" ++ " (block body () (= (s i64) (l.shl i (i 3))) (= (a i64) (l.add s (i 8))) (= (i2 i64) (l.sar a (i 3))) (jump hd i2))" ++ " (block done () (ret n))))"),
        [["n" | "tagged-61-signed"]]
    ),
    LsubAn = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" ++ " (block entry ((n val)) (= (z val) (h.const (i 50))) (jump hd z))" ++ " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.le w (i 0))) (br c done body))" ++ " (block body () (= (w2 i64) (l.sub w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2))" ++ " (block done () (ret x))))"),
        [["n" | "tagged-61-signed"]]
    ),
    SymAn = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" ++ " (block entry ((n val)) (jump hd (i 0)))" ++ " (block hd ((i i64)) (= (c b1) (l.le (i 100) i)) (br c done body))" ++ " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))" ++ " (block done () (ret n))))"),
        [["n" | "tagged-61-signed"]]
    ),
    [
        [
            "w4a2-r2z-ne-tier1",
            ((is_list(UR2zNe) andalso UR2zNe =/= []) andalso
                (not al_truthy(xa_be_leaf_st_has_op_p(al_nth(1, UR2zNe), "l.tc.load", nil)))),
            true
        ],
        [
            "w4a2-r2z-eq-tier1",
            ((is_list(UR2zEq) andalso UR2zEq =/= []) andalso
                (not al_truthy(xa_be_leaf_st_has_op_p(al_nth(1, UR2zEq), "l.tc.load", nil)))),
            true
        ],
        ["w4a2-r2z-eq-3-declines", xa_be_leaf_st_unify(xa_be_leaf_fx_r2z("l.eq", 3), Cp1, "i64"), nil],
        ["w4a2-r5u-gm-rem-100-tier1", xa_be_leaf_st_sum(UGm), [["raw-u64-mod"], ["i64"], 0]],
        [
            "w4a2-r5u-gm-bad-magic-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gm(5165088340638674452), Cu1, "i64"),
            nil
        ],
        [
            "w4a2-r5u-gm-bounded-1023-tier1",
            xa_be_leaf_st_sum(xa_be_leaf_st_unify(xa_be_leaf_fx_gmb(1023, 184467440737095517), Cu1, "i64")),
            [["raw-u64-mod"], ["i64"], 0]
        ],
        [
            "w4a2-r5u-gm-bounded-unmasked-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gmb(nil, 184467440737095517), Cu1, "i64"),
            nil
        ],
        [
            "w4a2-r5u-gm-chained-shl-add-tier1",
            xa_be_leaf_st_sum(xa_be_leaf_st_unify(xa_be_leaf_fx_gmc("(l.add s1 q1)", 71777214294589696), Cu1, "i64")),
            [["raw-u64-mod"], ["i64"], 0]
        ],
        [
            "w4a2-r5u-gm-chained-shl-add-commuted-tier1",
            xa_be_leaf_st_sum(xa_be_leaf_st_unify(xa_be_leaf_fx_gmc("(l.add q1 s1)", 71777214294589696), Cu1, "i64")),
            [["raw-u64-mod"], ["i64"], 0]
        ],
        [
            "w4a2-r5u-gm-chained-wrong-addend-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gmc("(l.add s1 um)", 71777214294589696), Cu1, "i64"),
            nil
        ],
        [
            "w4a2-r5u-gm-chained-sub-form-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gmc("(l.sub s1 q1)", 71777214294589696), Cu1, "i64"),
            nil
        ],
        [
            "w4a2-r5u-gm-chained-shl-sub-255-tier1",
            xa_be_leaf_st_sum(xa_be_leaf_st_unify(xa_be_leaf_fx_gmc("(l.sub s1 q1)", 72340172838076674), Cu1, "i64")),
            [["raw-u64-mod"], ["i64"], 0]
        ],
        [
            "w4a2-r5u-gm-narrow-quotient-shr-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(
                    xa_be_leaf_fx_gm(5165088340638674453),
                    "(= (q i64) (l.shr t4",
                    "(= (q i8) (l.shr t4"
                ),
                Cu1,
                "i64"
            ),
            nil
        ],
        [
            "w4a2-r5u-gm-narrow-umulh-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(
                    xa_be_leaf_fx_gm(5165088340638674453),
                    "(= (t1 i64) (l.umulh",
                    "(= (t1 i8) (l.umulh"
                ),
                Cu1,
                "i64"
            ),
            nil
        ],
        [
            "w4a2-r5u-gm-narrow-t2-sub-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(xa_be_leaf_fx_gm(5165088340638674453), "(= (t2 i64) (l.sub", "(= (t2 i32) (l.sub"),
                Cu1,
                "i64"
            ),
            nil
        ],
        [
            "w4a2-r5u-gm-narrow-t3-shr-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(xa_be_leaf_fx_gm(5165088340638674453), "(= (t3 i64) (l.shr", "(= (t3 i32) (l.shr"),
                Cu1,
                "i64"
            ),
            nil
        ],
        [
            "w4a2-r5u-gm-narrow-t4-add-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(xa_be_leaf_fx_gm(5165088340638674453), "(= (t4 i64) (l.add", "(= (t4 i32) (l.add"),
                Cu1,
                "i64"
            ),
            nil
        ],
        [
            "w4a2-r5u-gm-narrow-qd-mul-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(xa_be_leaf_fx_gm(5165088340638674453), "(= (qd i64) (l.mul", "(= (qd i32) (l.mul"),
                Cu1,
                "i64"
            ),
            nil
        ],
        [
            "w4a2-r5u-gm-chained-narrow-shl-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gmc_t("(l.add s1 q1)", 71777214294589696, "i8"), Cu1, "i64"),
            nil
        ],
        [
            "w4a2-r5u-gm-chained-sub-commuted-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gmc("(l.sub q1 s1)", 72340172838076674), Cu1, "i64"),
            nil
        ],
        [
            "w4a2-r5u-gm-bounded-too-wide-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gmb(4611686018427387903, 184467440737095517), Cu1, "i64"),
            nil
        ],
        ["w4a2-r5u-vsh-32-tier1", xa_be_leaf_st_sum(UVsh), [["raw-i32"], ["i64"], 0]],
        [
            "w4a2-r5u-vsh-64-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_vsh(64), [["k" | "i32"]], "i64"),
            nil
        ],
        [
            "w4a2-r7b-bool-join-ret-tier1",
            ((is_list(UR7j) andalso UR7j =/= []) andalso
                (not al_truthy(xa_be_leaf_st_has_op_p(al_nth(1, UR7j), "h.const", nil)))),
            true
        ],
        [
            "w4a2-r7b-bool-eq-tier1",
            xa_be_leaf_st_sum(UR7e),
            [["tagged-61-signed", "tagged-61-signed"], ["i64"], 0]
        ],
        [
            "w4a2-r11bj-two-bool-params-tier1",
            xa_be_leaf_st_sum(U11bj),
            [["raw-bool", "raw-bool"], ["i64"], 0]
        ],
        [
            "w4a2-r3w-write-i64-62bit-tier1",
            xa_be_leaf_st_sum(UR3w62),
            [["tagged-56-ptr", "raw-u64-mod"], ["i64"], 0]
        ],
        [
            "w4a2-r3w-write-i64-unbounded-u64-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", nil, true, 0), Cpu, "i64"),
            nil
        ],
        [
            "w4a2-r3w-write-i64-signed-box-tier1",
            xa_be_leaf_st_sum(UR3wi64),
            [["tagged-56-ptr", "raw-u64-mod"], ["i64"], 0]
        ],
        [
            "w4a2-r3w-write-u64be-tier1",
            xa_be_leaf_st_sum(UR3wbe),
            [["tagged-56-ptr", "raw-u64-mod"], ["i64"], 0]
        ],
        [
            "w4a2-r3w-missing-base-guard-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", 4611686018427387903, nil, 0), Cpu, "i64"),
            nil
        ],
        [
            "w4a2-r3w-wrong-disp-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", 4611686018427387903, true, 8),
                Cpu,
                "i64"
            ),
            nil
        ],
        ["w4a2-iv-uiv2-step-bounds", xa_be_leaf_st_av(Uiv2An, "body", "i"), [0, 99, nil]],
        ["w4a2-iv-lsub-countdown-bounds", xa_be_leaf_st_av(LsubAn, "body", "x"), [8, 400, true]],
        ["w4a2-iv-symmetric-bound", xa_be_leaf_st_av(SymAn, "body", "i"), [0, 99, nil]]
    ].

%% Build an 8-level doubling diamond DAG (`w -> a0 (2x) -> a1 (2x) -> ... -> a7 (2x)` = 256 transitive copies) to
%% verify O(V+E) upfront size-DP rejection with zero exponential cloning.
xa_be_leaf_fx_diamond_dag(K, Acc) ->
    case (K > 7) of
        true -> ("(air-module m (func leaf ((x val)) -> (val) (block e ((x val)) (ret x)))" ++ Acc ++ " (func w ((x val)) -> (val) (block e ((x val)) (= (r val) (call (sym a7) x)) (ret r))))");
        false ->
            Nm = ("a" ++ al_str(K)),
            Nxt = case (K =:= 0) of
                true -> "leaf";
                false -> ("a" ++ al_str(al_wrap((K - 1))))
            end,
            xa_be_leaf_fx_diamond_dag(
                al_wrap((K + 1)),
                (Acc ++ " (func " ++ Nm ++ " ((x val)) -> (val) (block e ((x val))" ++ " (= (r1 val) (call (sym " ++ Nxt ++ ") x)) (= (r2 val) (call (sym " ++ Nxt ++ ") r1)) (ret r2)))")
            )
    end.

%% Wave 4A-2 helper-splicer positive and negative cases (Section 3.7 + Test #10).
xa_be_leaf_stc_w4a2_sp_cases() ->
    Cp1 = [["x" | "i64"]],
    SCt = ("(air-module m" ++ " (func b ((x val)) -> (val) (block e ((x val)) (= (w i64) (l.val.bits x)) (= (w2 i64) (l.add w (i 8))) (= (r val) (l.fix.word w2)) (ret r)))" ++ " (func a ((x val)) -> (val) (block e ((x val)) (tailcall (sym b) x)))" ++ " (func w ((x val)) -> (val) (block e ((x val)) (= (y val) (call (sym a) x))" ++ "  (= (wy i64) (l.val.bits y)) (= (wy2 i64) (l.add wy (i 16))) (= (r val) (l.fix.word wy2)) (ret r))))"),
    S2c = ("(air-module m" ++ " (func h ((x val)) -> (val) (block e ((x val)) (jump join x)) (block join ((v val)) (ret v)))" ++ " (func w ((x val)) -> (val) (block e ((x val)) (= (a val) (call (sym h) x)) (= (b val) (call (sym h) a)) (ret b))))"),
    SCu = ("(air-module m" ++ " (func hf ((x f64)) -> (f64) (block e ((x f64)) (= (y f64) (l.fadd x x)) (ret y)))" ++ " (func w ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ "  (block e ((x val)) (= (p f64) (l.load (type f64) x (i 3)))" ++ "  (= (r f64) (call.u (sym hf) p)) (= (b val) (call.rt (sym rt_f64_box) r)) (ret b))))"),
    SLp = ("(air-module m" ++ " (func lp ((i val) (n val)) -> (val) (attrs (effects div))" ++ "  (block entry ((i val) (n val)) (= (wi i64) (l.val.bits i)) (= (wn i64) (l.val.bits n))" ++ "   (= (c b1) (l.ge wi wn)) (br c done step))" ++ "  (block step () (= (wi2 i64) (l.add wi (i 8))) (= (i2 val) (l.fix.word wi2)) (jump entry i2 n))" ++ "  (block done () (ret i)))" ++ " (func w ((n val)) -> (val) (attrs (effects div))" ++ "  (block entry ((n val)) (= (wn i64) (l.val.bits n)) (= (ok b1) (l.ule wn (i 800))) (br ok go bad))" ++ "  (block bad () (= (z val) (h.const (i 0))) (ret z))" ++ "  (block go () (= (z0 val) (h.const (i 0))) (tailcall (sym lp) z0 n))))"),
    SZr = ("(air-module m" ++ " (func tr ((x val)) -> (val) (attrs (effects trap noreturn)) (block e ((x val)) (trap (sym type))))" ++ " (func w ((x val)) -> (val) (attrs (effects trap noreturn))" ++ "  (block e ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0))) (br c ok bad))" ++ "  (block ok () (ret x))" ++ "  (block bad () (attrs cold) (= (y val) (call (sym tr) x)) (ret y))))"),
    SRec = "(air-module m (func r ((x val)) -> (val) (block e ((x val)) (tailcall (sym r) x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym r) x))))",
    SMut = "(air-module m (func a ((x val)) -> (val) (block e ((x val)) (tailcall (sym b) x))) (func b ((x val)) -> (val) (block e ((x val)) (tailcall (sym a) x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym a) x))))",
    SUnk = "(air-module m (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym missing) x))))",
    SMv = "(air-module m (func h ((x val)) -> (val val) (block e ((x val)) (ret x x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))",
    SRg = "(air-module m (func h ((x val)) -> (val) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x (attr ret-guard \"i64\")))))",
    SCap = "(air-module m (func h ((x val)) -> (val) (attrs (caps ffi)) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))",
    SEff = "(air-module m (func h ((x val)) -> (val) (attrs (effects write)) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))",
    SPrv = "(air-module m (func h ((x val)) -> (val) (attrs no-tc) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))",
    STy = "(air-module m (func h ((x i64)) -> (val) (block e ((x i64)) (= (z val) (h.const (i 0))) (ret z))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))",
    SAlc = "(air-module m (func h ((x val)) -> (val) (attrs (effects alloc)) (block e ((x val)) (= (p ptr) (l.alloc (i 24) (i 6152))) (= (v val) (l.tag p (i 1))) (ret v))) (func w ((x val)) -> (val) (attrs (effects alloc)) (block e ((x val)) (tailcall (sym h) x))))",
    STc = "(air-module m (func h ((x val)) -> (val) (attrs (effects read)) (block e ((x val)) (= (hp i64) (l.tc.load (type i64) (sym hp))) (= (v val) (l.fix.word hp)) (ret v))) (func w ((x val)) -> (val) (attrs (effects read)) (block e ((x val)) (tailcall (sym h) x))))",
    UCt = xa_be_leaf_stc_mod_unify(SCt, "w", Cp1, "i64"),
    U2c = xa_be_leaf_stc_mod_unify(S2c, "w", Cp1, "i64"),
    UCu = xa_be_leaf_stc_mod_unify(SCu, "w", [["x" | "f64"]], "f64"),
    ULp = xa_be_leaf_stc_mod_unify(SLp, "w", [["n" | "i32"]], "i64"),
    UZr = xa_be_leaf_stc_mod_unify(SZr, "w", Cp1, "i64"),
    SpCt = xa_be_leaf_stc_mod_splice(SCt, "w"),
    SpLp = xa_be_leaf_stc_mod_splice(SLp, "w"),
    LpOrig = xa_be_leaf_st_fn(SLp, "lp"),
    WLp = xa_be_leaf_st_fn(SLp, "w"),
    WCt = xa_be_leaf_st_fn(SCt, "w"),
    [
        ["w4a2-sp-call-to-tailcall-tier1", xa_be_leaf_st_sum(UCt), [["tagged-61-signed"], ["i64"], 0]],
        [
            "w4a2-sp-call-to-tailcall-post-code-kept",
            case (is_list(UCt) andalso UCt =/= []) of
                true ->
                    xa_be_leaf_st_has_op_p(al_nth(1, UCt), "l.add", nil);
                false -> nil
            end,
            true
        ],
        [
            "w4a2-sp-two-calls-and-join-name-tier1",
            xa_be_leaf_st_sum(U2c),
            [["tagged-61-signed"], ["i64"], 0]
        ],
        ["w4a2-sp-call-u-f64-tier1", xa_be_leaf_st_sum(UCu), [["raw-f64"], ["f64"], 0]],
        ["w4a2-sp-self-loop-entry-tier1", xa_be_leaf_st_sum(ULp), [["raw-i32"], ["i64"], 0]],
        ["w4a2-sp-zero-ret-pruned-tier2", xa_be_leaf_st_sum(UZr), [["tagged-61-signed"], ["i64"], 1]],
        ["w4a2-sp-direct-rec-declines", xa_be_leaf_stc_mod_splice(SRec, "w"), nil],
        ["w4a2-sp-mutual-rec-declines", xa_be_leaf_stc_mod_splice(SMut, "w"), nil],
        ["w4a2-sp-unknown-callee-declines", xa_be_leaf_stc_mod_splice(SUnk, "w"), nil],
        ["w4a2-sp-multi-value-declines", xa_be_leaf_stc_mod_splice(SMv, "w"), nil],
        ["w4a2-sp-ret-guard-declines", xa_be_leaf_stc_mod_splice(SRg, "w"), nil],
        ["w4a2-sp-cap-widening-declines", xa_be_leaf_stc_mod_splice(SCap, "w"), nil],
        ["w4a2-sp-eff-widening-declines", xa_be_leaf_stc_mod_splice(SEff, "w"), nil],
        ["w4a2-sp-priv-callee-declines", xa_be_leaf_stc_mod_splice(SPrv, "w"), nil],
        ["w4a2-sp-type-mismatch-declines", xa_be_leaf_stc_mod_splice(STy, "w"), nil],
        ["w4a2-sp-alloc-helper-declines", xa_be_leaf_stc_mod_unify(SAlc, "w", Cp1, "i64"), nil],
        ["w4a2-sp-tc-helper-declines", xa_be_leaf_stc_mod_unify(STc, "w", Cp1, "i64"), nil],
        [
            "w4a2-sp-oversize-diamond-declines",
            xa_be_leaf_stc_mod_splice(xa_be_leaf_fx_diamond_dag(0, ""), "w"),
            nil
        ],
        [
            "w4a2-sp-verify-rejects-corrupt-edge-arg",
            ((not (SpLp =:= nil orelse SpLp =:= [])) andalso
                (not al_truthy(xa_be_leaf_sp_verify(WLp, SpLp, [["_li0_", LpOrig, "go", [[var, "n"], [var, "z0"]], nil]])))),
            true
        ],
        [
            "w4a2-sp-verify-rejects-wrong-cont",
            ((not (SpCt =:= nil orelse SpCt =:= [])) andalso
                (not al_truthy(xa_be_leaf_sp_verify(WCt, SpCt, [["_li1_", xa_be_leaf_st_fn(SCt, "a"), "e", [[var, "x"]], nil]])))),
            true
        ]
    ].

%% Fixture for Sol-H1: `v = l.fix.word(k)`, `w = l.val.bits(v)`, `(br (l.eq w cmp-val) bt bf)` returning 1 or 0.
xa_be_leaf_fx_fixw(K, CmpVal, AttrS) ->
    ("(air-module m (func f ((x val)) -> (val)" ++ " (block entry ((x val)) (= (v val) (l.fix.word (i " ++ al_str(K) ++ "))" ++ AttrS ++ ")" ++ "  (= (w i64) (l.val.bits v)) (= (c b1) (l.eq w (i " ++ al_str(CmpVal) ++ "))) (br c bt bf))" ++ " (block bt () (= (r1 val) (h.const (i 1))) (ret r1))" ++ " (block bf () (= (r0 val) (h.const (i 0))) (ret r0))))").

%% Variable `l.fix.word` counterpart of Sol-H1: `k = l.add 0 val`, `v = l.fix.word(k)`, branch on `w == cmp-val`.
xa_be_leaf_fx_fixw_var(K, CmpVal) ->
    ("(air-module m (func f ((x val)) -> (val)" ++ " (block entry ((x val)) (= (k i64) (l.add (i 0) (i " ++ al_str(K) ++ "))) (= (v val) (l.fix.word k))" ++ "  (= (w i64) (l.val.bits v)) (= (c b1) (l.eq w (i " ++ al_str(CmpVal) ++ "))) (br c bt bf))" ++ " (block bt () (= (r1 val) (h.const (i 1))) (ret r1))" ++ " (block bf () (= (r0 val) (h.const (i 0))) (ret r0))))").

%% Extract the single returned `(imm-i n)` integer of a constant-returning unified clone, or 'bad.
xa_be_leaf_stc_ret_imm(U) ->
    case (U =:= nil orelse U =:= []) of
        true -> bad;
        false ->
            F = al_nth(1, U),
            Blks = xa_air_fn_blocks(F),
            xa_be_leaf_stc_ret_imm_b(Blks, 0, xa_air_v_nblks(Blks), nil)
    end.

xa_be_leaf_stc_ret_imm_b(Blks, B, Nb, Found) ->
    case (B >= Nb) of
        true ->
            case (Found =:= nil orelse Found =:= []) of
                true -> bad;
                false -> al_car(Found)
            end;
        false ->
            Tm = xa_air_blk_term(xa_air_v_blk_at(Blks, B)),
            Op = al_str(xa_air_term_op(Tm)),
            As = xa_air_term_args(Tm),
            case (Op =:= "ret") of
                true ->
                    case ((Found =:= nil orelse Found =:= []) andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_pairp(al_car(As)) andalso
                        (al_car(al_car(As)) =:= 'imm-i')) of
                        true -> xa_be_leaf_stc_ret_imm_b(Blks, al_wrap((B + 1)), Nb, [al_nth(1, al_car(As))]);
                        false -> bad
                    end;
                false -> xa_be_leaf_stc_ret_imm_b(Blks, al_wrap((B + 1)), Nb, Found)
            end
    end.

%% Build a caller calling non-returning `tr` followed by `n` unreachable calls to identity helper `id` (Sol-M1).
xa_be_leaf_fx_dead_calls(N) ->
    ("(air-module m" ++ " (func tr ((x val)) -> (val) (attrs (effects trap noreturn)) (block e ((x val)) (trap (sym type))))" ++ " (func id ((x val)) -> (val) (block e ((x val)) (ret x)))" ++ " (func w ((x val)) -> (val) (attrs (effects trap noreturn))" ++ "  (block e ((x val)) (= (y0 val) (call (sym tr) x))" ++ xa_be_leaf_fx_dead_calls_loop(1, N, "") ++ " (ret y" ++ al_str(N) ++ "))))").

xa_be_leaf_fx_dead_calls_loop(I, N, Acc) ->
    case (I > N) of
        true -> Acc;
        false ->
            xa_be_leaf_fx_dead_calls_loop(
                al_wrap((I + 1)),
                N,
                (Acc ++ " (= (y" ++ al_str(I) ++ " val) (call (sym id) y" ++ al_str(al_wrap((I - 1))) ++ "))")
            )
    end.

%% Round-2 regression cases: Sol-H1 (immediate & variable `l.fix.word` + unaligned `val` IVs), Sol-H2 (deleted
%% reachable call path & clone-body mutations rejected by `xa-be-leaf-sp-verify`), and Sol-M1 (unreachable `ret`
%% in trap-only callee and 50 unreachable calls after non-returning call).
xa_be_leaf_stc_w4a2_r2_cases() ->
    Cp1 = [["x" | "i64"]],
    IvUnaligned = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" ++ " (block entry ((n val)) (= (z val) (h.const (i 2))) (jump hd z))" ++ " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.gt w (i 5))) (br c body done))" ++ " (block body () (= (w2 i64) (l.sub w (i 1))) (= (x2 val) (l.fix.word w2)) (jump hd x2))" ++ " (block done () (ret x))))"),
        [["n" | "tagged-61-signed"]]
    ),
    IvNonz = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" ++ " (block entry ((n val)) (= (z val) (h.const nil)) (jump hd z))" ++ " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 80))) (br c body done))" ++ " (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2))" ++ " (block done () (ret x))))"),
        [["n" | "tagged-61-signed"]]
    ),
    AnForged = xa_be_leaf_st_an(xa_be_leaf_fx_fixw(7, 7, " (attr tag0 t)"), [["x" | "tagged-61-signed"]]),
    FForgedRet = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v val) (l.fix.word (i 7)) (attr tag0 t)) (ret v))))",
    SLp = ("(air-module m" ++ " (func lp ((i val) (n val)) -> (val) (attrs (effects div))" ++ "  (block entry ((i val) (n val)) (= (wi i64) (l.val.bits i)) (= (wn i64) (l.val.bits n))" ++ "   (= (c b1) (l.ge wi wn)) (br c done step))" ++ "  (block step () (= (wi2 i64) (l.add wi (i 8))) (= (i2 val) (l.fix.word wi2)) (jump entry i2 n))" ++ "  (block done () (ret i)))" ++ " (func w ((n val)) -> (val) (attrs (effects div))" ++ "  (block entry ((n val)) (= (wn i64) (l.val.bits n)) (= (ok b1) (l.ule wn (i 800))) (br ok go bad))" ++ "  (block bad () (= (z val) (h.const (i 0))) (ret z))" ++ "  (block go () (= (z0 val) (h.const (i 0))) (tailcall (sym lp) z0 n))))"),
    WLp = xa_be_leaf_st_fn(SLp, "w"),
    LpOrig = xa_be_leaf_st_fn(SLp, "lp"),
    SpLp = xa_be_leaf_stc_mod_splice(SLp, "w"),
    RecLp = [["_li0_", LpOrig, "go", [[var, "z0"], [var, "n"]], nil]],
    WDel = xa_be_leaf_st_fn(
        "(air-module m (func w ((n val)) -> (val) (attrs (effects div)) (block entry ((n val)) (ret n))))",
        "w"
    ),
    SpLpBadInst = xa_be_leaf_stc_mod_splice(xa_be_leaf_st_mut(SLp, "(l.add wi (i 8))", "(l.add wi (i 16))"), "w"),
    SDeadret = ("(air-module m" ++ " (func tr ((x val)) -> (val) (attrs (effects trap noreturn))" ++ "  (block e ((x val)) (trap (sym type))) (block dead () (ret x)))" ++ " (func w ((x val)) -> (val) (attrs (effects trap noreturn))" ++ "  (block e ((x val)) (= (y val) (call (sym tr) x)) (ret y))))"),
    SpDr = xa_be_leaf_stc_mod_splice(SDeadret, "w"),
    Sp50 = xa_be_leaf_stc_mod_splice(xa_be_leaf_fx_dead_calls(50), "w"),
    SUnreach = ("(air-module m" ++ " (func rec ((x val)) -> (val) (block e ((x val)) (tailcall (sym rec) x)))" ++ " (func w ((x val)) -> (val)" ++ "  (block e ((x val)) (jump ok x)) (block ok ((v val)) (ret v))" ++ "  (block dead () (= (y val) (call (sym rec) x)) (ret y))))"),
    SpUr = xa_be_leaf_stc_mod_splice(SUnreach, "w"),
    [
        [
            "r2-sol-h1-fixw-imm-7-eq-7-returns-0",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(7, 7, ""), Cp1, "i64")),
            0
        ],
        [
            "r2-sol-h1-fixw-imm-7-eq-0-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(7, 0, ""), Cp1, "i64")),
            1
        ],
        [
            "r2-sol-h1-fixw-imm-13-eq-8-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(13, 8, ""), Cp1, "i64")),
            1
        ],
        [
            "r2-sol-h1-fixw-imm-neg1-eq-neg1-returns-0",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(-1, -1, ""), Cp1, "i64")),
            0
        ],
        [
            "r2-sol-h1-fixw-imm-neg1-eq-neg8-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(-1, -8, ""), Cp1, "i64")),
            1
        ],
        [
            "r2-sol-h1-fixw-imm-16-aligned-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(16, 16, ""), Cp1, "i64")),
            1
        ],
        [
            "r2-sol-h1-fixw-imm-neg16-aligned-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(-16, -16, ""), Cp1, "i64")),
            1
        ],
        [
            "r2-sol-h1-fixw-var-7-eq-7-returns-0",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw_var(7, 7), Cp1, "i64")),
            0
        ],
        [
            "r2-sol-h1-fixw-var-7-eq-0-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw_var(7, 0), Cp1, "i64")),
            1
        ],
        [
            "r2-sol-h1-fixw-forged-tag0-no-fold",
            xa_be_leaf_iv_decision(AnForged, xa_be_leaf_iv_bidx(AnForged, "entry")),
            nil
        ],
        ["r2-sol-h1-fixw-forged-tag0-declines", xa_be_leaf_st_unify(FForgedRet, Cp1, "i64"), nil],
        [
            "r2-sol-h1-val-iv-unaligned-lsub-widens",
            al_nth(0, xa_be_leaf_st_av(IvUnaligned, "done", "x")),
            xa_be_leaf_iv_smin()
        ],
        [
            "r2-sol-h1-val-iv-nonz-entry-widens",
            al_nth(0, xa_be_leaf_st_av(IvNonz, "hd", "x")),
            xa_be_leaf_iv_smin()
        ],
        [
            "r2-sol-h2-sp-verify-good-accepts",
            case (not (SpLp =:= nil orelse SpLp =:= [])) of
                true ->
                    xa_be_leaf_sp_verify(WLp, SpLp, RecLp);
                false -> nil
            end,
            true
        ],
        [
            "r2-sol-h2-sp-verify-rejects-deleted-call-path",
            case al_truthy(xa_be_leaf_ub_verify_air_p(WDel, nil)) of
                true ->
                    (not al_truthy(xa_be_leaf_sp_verify(WLp, WDel, RecLp)));
                false -> nil
            end,
            true
        ],
        [
            "r2-sol-h2-sp-verify-rejects-mutated-clone-inst",
            (not al_truthy(xa_be_leaf_sp_verify(WLp, SpLpBadInst, RecLp))),
            true
        ],
        [
            "r2-sol-m1-dead-ret-callee-2blks",
            case (not (SpDr =:= nil orelse SpDr =:= [])) of
                true ->
                    case (xa_air_v_nblks(xa_air_fn_blocks(SpDr)) =:= 2) of
                        true ->
                            xa_be_leaf_ub_verify_air_p(SpDr, nil);
                        false -> nil
                    end;
                false -> nil
            end,
            true
        ],
        [
            "r2-sol-m1-50-dead-calls-after-noret-2blks",
            case (not (Sp50 =:= nil orelse Sp50 =:= [])) of
                true ->
                    case (xa_air_v_nblks(xa_air_fn_blocks(Sp50)) =:= 2) of
                        true ->
                            xa_be_leaf_ub_verify_air_p(Sp50, nil);
                        false -> nil
                    end;
                false -> nil
            end,
            true
        ],
        [
            "r2-sol-m1-unreach-caller-blk-pruned",
            ((not (SpUr =:= nil orelse SpUr =:= [])) andalso
                (xa_air_v_nblks(xa_air_fn_blocks(SpUr)) =:= 2) andalso
                (not al_truthy(xa_be_leaf_fn_has_calls_p(SpUr)))),
            true
        ]
    ].

%% Live multi-target Sol-H1 parity object writer (x86-64 / AArch64): compiles Sol-H1's exact AIR-L fixtures through
%% the real leaf drivers into ELF object `path` exposing `xa_lf_fast_fw_{pos7,neg1,al16,var7}`. Returns t or nil.
% !caps: (!fs)
xa_be_leaf_st_write_fixw(Isa, Path) ->
    C1 = xa_be_leaf_stc_fixw_fast(Isa, "fw_pos7", xa_be_leaf_fx_fixw(7, 7, "")),
    C2 = xa_be_leaf_stc_fixw_fast(Isa, "fw_neg1", xa_be_leaf_fx_fixw(-1, -8, "")),
    C3 = xa_be_leaf_stc_fixw_fast(Isa, "fw_al16", xa_be_leaf_fx_fixw(16, 16, "")),
    C4 = xa_be_leaf_stc_fixw_fast(Isa, "fw_var7", xa_be_leaf_fx_fixw_var(7, 7)),
    case ((C1 =:= nil orelse C1 =:= []) orelse
        (C2 =:= nil orelse C2 =:= []) orelse
        (C3 =:= nil orelse C3 =:= []) orelse
        (C4 =:= nil orelse C4 =:= [])) of
        true -> nil;
        false ->
            Code = xa_append_fast(C1, xa_append_fast(C2, xa_append_fast(C3, C4))),
            Globs = ["xa_lf_fast_fw_pos7", "xa_lf_fast_fw_neg1", "xa_lf_fast_fw_al16", "xa_lf_fast_fw_var7"],
            B = case (Isa =:= "x86-64") of
                true -> xa_emit_x64_obj_bundle(Code, nil, 0, Globs, nil, nil);
                false -> xa_be_a64_emit_obj_bundle(Code, nil, 0, Globs, nil, xa_tgt_lookup("aarch64-linux"), nil)
            end,
            write_file(Path, xa_obj_elf_emit(B)),
            true
    end.

xa_be_leaf_stc_fixw_fast(Isa, CSym, Src) ->
    F = xa_be_leaf_st_fn(Src, "f"),
    D = xa_ffi_mk_export(CSym, "f", [["x" | "i64"]], "i64"),
    Idx = al_put(#{}, "f", [F]),
    Cl = case (Isa =:= "x86-64") of
        true -> xa_be_x64_leaf_u_try(D, "f", Idx, xa_tgt_lookup("x86-64-linux"));
        false -> xa_be_a64_leaf_u_try(D, "f", Idx)
    end,
    case ((not (Cl =:= nil orelse Cl =:= [])) andalso (al_at(Cl, 3) =:= 1)) of
        true -> al_at(Cl, 1);
        false -> nil
    end.

%% Qualify interior-fill ELF fixture emitter (Sol-M2 + Opus-L1): builds a minimal valid Tier-1 ELF object with an
%% explicit interior alignment fill (aligned, misaligned, or trailing unreachable run) on AArch64 or x86-64.
% !caps: (!fs)
xa_be_leaf_st_write_fill(Kind, Path) ->
    Nop = 3573751839,
    Ret = 3596551104,
    B4 = 335544321,
    Mov1 = 3531604000,
    Spec = case (Kind =:= "a64-ok") of
        true -> [
            "aarch64",
            xa_be_leaf_stc_a64_words([B4, 3019899104, Ret, Nop, Nop, Nop, Nop, Nop, Mov1, Ret, Ret]),
            4,
            36,
            40,
            4
        ];
        false -> case (Kind =:= "a64-mis") of
            true -> [
                "aarch64",
                xa_be_leaf_stc_a64_words([B4, 3019899072, Ret, Nop, Nop, Nop, Nop, Mov1, Ret, Ret]),
                4,
                32,
                36,
                4
            ];
            false -> case (Kind =:= "a64-trail") of
                true -> ["aarch64", xa_be_leaf_stc_a64_words([B4, Mov1, Ret, Nop, Ret, Ret]), 4, 16, 20, 4];
                false -> case (Kind =:= "x64-ok") of
                    true -> [
                        "x86-64",
                        xa_dwc_bytes(lists:reverse([235, 0, 72, 133, 255, 116, 9, 195, 15, 31, 132, 0, 0, 0, 0, 0, 144, 195, 195])),
                        2,
                        16,
                        18,
                        1
                    ];
                    false -> case (Kind =:= "x64-mis") of
                        true -> [
                            "x86-64",
                            xa_dwc_bytes(lists:reverse([235, 0, 72, 133, 255, 116, 7, 195, 102, 15, 31, 68, 0, 0, 144, 195, 195])),
                            2,
                            14,
                            16,
                            1
                        ];
                        false -> case (Kind =:= "x64-trail") of
                            true -> ["x86-64", xa_dwc_bytes(lists:reverse([235, 0, 195, 144, 195, 195])), 2, 3, 5, 1];
                            false -> error(("xa-be-leaf-st-write-fill: unknown kind " ++ Kind))
                        end
                    end
                end
            end
        end
    end,
    Arch = al_nth(0, Spec),
    Tb = al_nth(1, Spec),
    Clen = al_nth(2, Spec),
    Flen = al_nth(3, Spec),
    Soff = al_nth(4, Spec),
    Slen = al_nth(5, Spec),
    Locs = [
        xa_obj_mk_sym("xa_lf_fast_f", text, Clen, Flen, func),
        xa_obj_mk_sym("xa_lf_slow_f", text, Soff, Slen, func)
    ],
    Globs = [xa_obj_mk_sym("f", text, 0, Clen, func)],
    B0 = xa_obj_mk_bundle(Arch, "linux", "elf64", true, "", 0, 0, Tb, nil, 0, nil, nil, Locs, Globs, nil),
    B1 = xa_be_leaf_gm_set(
        B0,
        xa_be_leaf_gm_encode([al_vec(["f", 1, 0, Clen, Clen, Flen, Soff, Slen])]),
        nil
    ),
    write_file(Path, xa_obj_elf_emit(B1)),
    true.

%% `csh` (`(l.shl phi 3)` header compare) positive + wrap-attack negative regressions (rule (f) / (g) after R733).
xa_be_leaf_stc_csh_cases() ->
    Sd = [["n" | "tagged-61-signed"]],
    AnInc = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" ++ " (block entry ((n val)) (jump hd (i 0) (i 0)))" ++ " (block hd ((i i64) (q i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i 56))) (br c done body))" ++ " (block body () (= (a i64) (l.add s (i 8))) (= (i2 i64) (l.sar a (i 3))) (= (q2 i64) (l.add q (i 32))) (jump hd i2 q2))" ++ " (block done () (ret n))))"),
        Sd
    ),
    AnDec = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" ++ " (block entry ((n val)) (jump hd (i 10)))" ++ " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.le s (i 1))) (br c done body))" ++ " (block body () (= (i2 i64) (l.sub i (i 1))) (jump hd i2))" ++ " (block done () (ret n))))"),
        Sd
    ),
    AnSym = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" ++ " (block entry ((n val)) (jump hd (i 56) (i 0)))" ++ " (block hd ((b i64) (i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.le b s)) (br c done body))" ++ " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd b i2))" ++ " (block done () (ret n))))"),
        Sd
    ),
    AnZt = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" ++ " (block entry ((n val)) (jump hd (i 10)))" ++ " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i 56))) (br c done body))" ++ " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))" ++ " (block done () (ret n))))"),
        Sd
    ),
    AnW1 = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" ++ " (block entry ((n val)) (jump hd (i 1152921504606846976)))" ++ " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.lt s (i 0))) (br c body done))" ++ " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))" ++ " (block done () (ret n))))"),
        Sd
    ),
    AnW2 = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" ++ " (block entry ((n val)) (jump hd (i 0)))" ++ " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.lt s (i 9223372036854775807))) (br c body done))" ++ " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))" ++ " (block done () (ret n))))"),
        Sd
    ),
    AnW3 = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" ++ " (block entry ((n val)) (jump hd (i 0)))" ++ " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i -9223372036854775808))) (br c body done))" ++ " (block body () (= (i2 i64) (l.sub i (i 1))) (jump hd i2))" ++ " (block done () (ret n))))"),
        Sd
    ),
    [
        ["w4a2-csh-inc-uiv2-body-i-0-6", xa_be_leaf_st_av(AnInc, "body", "i"), [0, 6, nil]],
        ["w4a2-csh-inc-lockstep-q-0-192", xa_be_leaf_st_av(AnInc, "body", "q"), [0, 192, true]],
        ["w4a2-csh-dec-nonmult8-body-i-1-10", xa_be_leaf_st_av(AnDec, "body", "i"), [1, 10, nil]],
        ["w4a2-csh-sym-passthrough-body-i-0-6", xa_be_leaf_st_av(AnSym, "body", "i"), [0, 6, nil]],
        [
            "w4a2-csh-zero-trip-safe-folds",
            xa_be_leaf_iv_decision(AnZt, xa_be_leaf_iv_bidx(AnZt, "hd")),
            '$alien:sym:true'
        ],
        [
            "w4a2-csh-zero-trip-wrap-2p60-no-fold",
            xa_be_leaf_iv_decision(AnW1, xa_be_leaf_iv_bidx(AnW1, "hd")),
            nil
        ],
        [
            "w4a2-csh-inc-wrap-smax-widens",
            al_nth(1, xa_be_leaf_st_av(AnW2, "hd", "i")),
            xa_be_leaf_iv_smax()
        ],
        [
            "w4a2-csh-dec-wrap-smin-widens",
            al_nth(0, xa_be_leaf_st_av(AnW3, "hd", "i")),
            xa_be_leaf_iv_smin()
        ]
    ].

%% Wave 4A-3 classifier, signature-gate, and `xa-be-x64-load-tier2-params` emitted `r11`-pair self-tests (Section 3.5, 3.8, Test #10).
xa_be_leaf_stc_w4a3_cls_cases() ->
    TdLin = xa_tgt_lookup("x86-64-linux"),
    TdW64 = xa_tgt_lookup("x86-64-pc-windows-msvc"),
    TdA64 = xa_tgt_lookup("aarch64-linux"),
    TdMac = xa_tgt_lookup("aarch64-apple-darwin"),
    P8f = [
        ["a" | "f64"],
        ["b" | "f64"],
        ["c" | "f64"],
        ["d" | "f64"],
        ["e" | "f64"],
        ["f" | "f64"],
        ["g" | "f64"],
        ["h" | "f64"]
    ],
    P10i = [
        ["a" | "i64"],
        ["b" | "i64"],
        ["c" | "i64"],
        ["d" | "i64"],
        ["e" | "i64"],
        ["f" | "i64"],
        ["g" | "i64"],
        ["h" | "i64"],
        ["i" | "bool"],
        ["j" | "i32"]
    ],
    P16i = xa_append_fast(
        P10i,
        [["k" | "i64"], ["l" | "i64"], ["m" | "i64"], ["n" | "i64"], ["o" | "i64"], ["p" | "i64"]]
    ),
    P17i = al_cons(["q" | "i64"], P16i),
    Cw64 = xa_ffi_classify_args(P8f, TdW64, 0),
    Ca64 = xa_be_a64_classify_args(P10i, TdA64, 0),
    Cmac = xa_be_a64_classify_args(P10i, TdMac, 0),
    FrT2 = begin
        F = xa_air_list_to_vec(xa_be_leaf_st_rep(nil, 29, nil)),
        al_put(F, 9, al_put(#{}, 0, -24))
    end,
    T2St = xa_be_x64_load_tier2_params([[4 | ['raw-slot', 0]]], FrT2, [nil, nil, nil]),
    T2Ins = lists:reverse(al_car(T2St)),
    T2Body = xa_air_list_to_vec(xa_append_fast([[0, ".L0"]], xa_append_fast(T2Ins, [[28, 7, 7], [5, "e", ".Lb"], [21]]))),
    T2Desc = [[48, "raw-f64", 8, al_cons(mem, -24)]],
    [
        ["w4a3-sig-10-sysv-ok", xa_be_x64_leaf_u_sig_p(P10i, "i64", nil), true],
        ["w4a3-sig-10-win64-ok", xa_be_x64_leaf_u_sig_p(P10i, "i64", true), true],
        ["w4a3-sig-10-a64-ok", xa_be_a64_leaf_u_sig_p(P10i, "i64"), true],
        ["w4a3-sig-16-sysv-ok", xa_be_x64_leaf_u_sig_p(P16i, "i64", nil), true],
        ["w4a3-sig-16-win64-ok", xa_be_x64_leaf_u_sig_p(P16i, "i64", true), true],
        ["w4a3-sig-16-a64-ok", xa_be_a64_leaf_u_sig_p(P16i, "i64"), true],
        ["w4a3-sig-17-sysv-reject", xa_be_x64_leaf_u_sig_p(P17i, "i64", nil), nil],
        ["w4a3-sig-17-win64-reject", xa_be_x64_leaf_u_sig_p(P17i, "i64", true), nil],
        ["w4a3-sig-17-a64-reject", xa_be_a64_leaf_u_sig_p(P17i, "i64"), nil],
        [
            "w4a3-win64-sum8-slots",
            [
                al_nth(2, al_nth(4, Cw64)),
                al_nth(2, al_nth(5, Cw64)),
                al_nth(2, al_nth(6, Cw64)),
                al_nth(2, al_nth(7, Cw64))
            ],
            [32, 40, 48, 56]
        ],
        [
            "w4a3-win64-sum8-arg-regs-only4",
            xa_be_x64_leaf_arg_regs_cls(Cw64, true, nil),
            [[f | 0], [f | 1], [f | 2], [f | 3]]
        ],
        ["w4a3-linux-a64-stack-slots", [al_nth(2, al_nth(8, Ca64)), al_nth(2, al_nth(9, Ca64))], [0, 8]],
        [
            "w4a3-apple-a64-packed-slots",
            [
                al_nth(2, al_nth(8, Cmac)),
                al_nth(3, al_nth(8, Cmac)),
                al_nth(2, al_nth(9, Cmac)),
                al_nth(3, al_nth(9, Cmac))
            ],
            [0, 1, 4, 4]
        ],
        ["w4a3-load-tier2-params-emits-r11-pair", T2Ins, [[2, 11, 5, 48], [3, 5, -24, 11]]],
        [
            "w4a3-load-tier2-params-pair-passes-mir-prefix",
            xa_be_leaf_prefix_ok_ex_p(T2Body, "x86-64", ".Lb", T2Desc, -32, -16, nil),
            true
        ],
        [
            "w4a3-frameless-desc-with-stack-rejected",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", nil, true, nil, 0, nil), 2),
            nil
        ]
    ].

%% Helper: run `xa-be-leaf-prefix-ok-ex-p` on instruction list xs with explicit caller-stack descriptor and bounds.
xa_be_leaf_stc_stk_ok(Xs, Isa, Bail, Desc, Flo, Fhi, W64) ->
    xa_be_leaf_prefix_ok_ex_p(xa_air_list_to_vec(Xs), Isa, Bail, Desc, Flo, Fhi, W64).

%% Wave 4A-3 Section 3.5 caller-stack MIR prefix exception positives & adversarial negatives (Test #10).
xa_be_leaf_stc_w4a3_mir_cases() ->
    DAll = [
        [16, "tagged-61-signed", 8, al_cons(gpr, 0)],
        [24, "tagged-60-unsigned", 8, al_cons(gpr, 10)],
        [32, "raw-i32", 4, al_cons(gpr, 8)],
        [40, "raw-u32", 4, al_cons(gpr, 9)],
        [48, "raw-bool", 1, al_cons(gpr, 7)],
        [56, "raw-f64", 8, al_cons(fpr, 4)]
    ],
    DK2 = [[64, "raw-f64", 8, al_cons(mem, -104)], [72, "raw-f64", 8, al_cons(mem, -112)]],
    DI32 = [[16, "raw-i32", 4, al_cons(gpr, 0)]],
    DA64 = [
        [16, "raw-bool", 1, al_cons(gpr, 8)],
        [17, "raw-bool", 1, al_cons(gpr, 9)],
        [20, "raw-i32", 4, al_cons(gpr, 10)],
        [24, "tagged-60-unsigned", 8, al_cons(gpr, 11)],
        [32, "raw-f64", 8, al_cons(fpr, 4)],
        [40, "raw-f64", 8, al_cons(mem, -48)]
    ],
    [
        [
            "w4a3-x64-all-tags-t2-prefix-ok",
            xa_be_leaf_stc_stk_ok(
                [
                    [0, ".L0"],
                    [2, 0, 5, 16],
                    [34, 0, 3],
                    [2, 10, 5, 24],
                    [34, 10, 3],
                    [135, 11, 5, 32],
                    [145, 32, 8, 11],
                    [34, 8, 3],
                    [135, 9, 5, 40],
                    [34, 9, 3],
                    [38, 7, 5, 48],
                    [95, 4, 5, 56],
                    [28, 7, 7],
                    [5, "e", ".Lb"],
                    [86, 0, 4],
                    [21]
                ],
                "x86-64",
                ".Lb",
                DAll,
                -64,
                0,
                nil
            ),
            true
        ],
        [
            "w4a3-x64-k2-n96-two-spilled-f64-r11-pairs-ok",
            xa_be_leaf_stc_stk_ok(
                [
                    [0, ".L0"],
                    [2, 11, 5, 64],
                    [3, 5, -104, 11],
                    [2, 11, 5, 72],
                    [3, 5, -112, 11],
                    [28, 7, 7],
                    [5, "e", ".Lb"],
                    [95, 0, 5, -112],
                    [21]
                ],
                "x86-64",
                ".Lb",
                DK2,
                -112,
                -16,
                nil
            ),
            true
        ],
        [
            "w4a3-a64-apple-packed-t2-prefix-ok",
            xa_be_leaf_stc_stk_ok(
                [
                    [lbl, ".L0"],
                    ['ldr-b', 8, 29, 16],
                    ['ldr-b', 9, 29, 17],
                    ['ldrsw-x', 10, 29, 20],
                    ['ldr-x', 11, 29, 24],
                    ['ldr-d', 4, 29, 32],
                    ['ldr-x', 16, 29, 40],
                    ['stur-x', 16, 29, -48],
                    [cbz, 0, ".Lb"],
                    ['fadd-d', 0, 0, 4],
                    [ret]
                ],
                "aarch64",
                ".Lb",
                DA64,
                -64,
                -16,
                nil
            ),
            true
        ],
        [
            "w4a3-neg-x64-write-caller-stack-gpr",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [3, 5, 16, 0], [21]], "x86-64", nil, DAll, -64, 0, nil),
            nil
        ],
        [
            "w4a3-neg-x64-write-caller-stack-xmm",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [96, 5, 56, 4], [21]], "x86-64", nil, DAll, -64, 0, nil),
            nil
        ],
        [
            "w4a3-neg-a64-write-caller-stack",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['str-x', 0, 29, 24], [ret]],
                "aarch64",
                nil,
                DA64,
                -64,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-x64-load-retaddr-rbp8",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [2, 0, 5, 8], [21]], "x86-64", nil, DAll, -64, 0, nil),
            nil
        ],
        [
            "w4a3-neg-x64-load-saved-rbp0",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [2, 0, 5, 0], [21]], "x86-64", nil, DAll, -64, 0, nil),
            nil
        ],
        [
            "w4a3-neg-x64-load-undeclared-rbp80",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [2, 0, 5, 80], [21]], "x86-64", nil, DAll, -64, 0, nil),
            nil
        ],
        [
            "w4a3-neg-a64-load-saved-lr-x29-8",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldr-x', 0, 29, 8], [ret]],
                "aarch64",
                nil,
                DA64,
                -64,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-a64-unaligned-desc-4b",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldrsw-x', 10, 29, 18], [ret]],
                "aarch64",
                nil,
                [[18, "raw-i32", 4, al_cons(gpr, 10)]],
                -64,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-x64-wrong-width-8b-on-u32",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [2, 9, 5, 40], [21]], "x86-64", nil, DAll, -64, 0, nil),
            nil
        ],
        [
            "w4a3-neg-x64-wrong-width-8b-on-bool",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [2, 7, 5, 48], [21]], "x86-64", nil, DAll, -64, 0, nil),
            nil
        ],
        [
            "w4a3-neg-x64-wrong-width-4b-on-i64",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [135, 0, 5, 16], [21]], "x86-64", nil, DAll, -64, 0, nil),
            nil
        ],
        [
            "w4a3-neg-a64-wrong-width-ldrx-on-bool",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldr-x', 8, 29, 16], [ret]],
                "aarch64",
                nil,
                DA64,
                -64,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-x64-load-after-store",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [3, 7, 0, 6], [2, 0, 5, 16], [21]],
                "x86-64",
                ".Lb",
                DAll,
                -64,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-x64-load-after-fp",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [86, 0, 1], [2, 0, 5, 16], [21]],
                "x86-64",
                nil,
                DAll,
                -64,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-x64-load-after-branch-label",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [28, 7, 7], [5, "e", ".L1"], [0, ".L1"], [2, 0, 5, 16], [21]],
                "x86-64",
                nil,
                DAll,
                -64,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-a64-load-after-store",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['str-x', 0, 1, 0], ['ldr-x', 11, 29, 24], [ret]],
                "aarch64",
                ".Lb",
                DA64,
                -64,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-i32-lone-mov-rm32",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 0, 5, 16], [34, 0, 3], [21]],
                "x86-64",
                nil,
                DI32,
                -64,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-i32-movsx-wrong-src",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 11, 5, 16], [145, 32, 0, 6], [21]],
                "x86-64",
                nil,
                DI32,
                -64,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-i32-movsx-width-16",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 11, 5, 16], [145, 16, 0, 11], [21]],
                "x86-64",
                nil,
                DI32,
                -64,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-i32-separated-pair",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 11, 5, 16], [1, 10, 6], [145, 32, 0, 11], [21]],
                "x86-64",
                nil,
                DI32,
                -64,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-i32-label-between-pair",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 11, 5, 16], [0, ".Lm"], [145, 32, 0, 11], [21]],
                "x86-64",
                nil,
                DI32,
                -64,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-i32-indexed-120",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [120, 0, 5, 11, 16], [21]], "x86-64", nil, DI32, -64, 0, nil),
            nil
        ],
        [
            "w4a3-neg-i32-scratch-read-after-pair",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 11, 5, 16], [145, 32, 0, 11], [23, 0, 11], [21]],
                "x86-64",
                nil,
                DI32,
                -64,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-f64-store-wrong-arg-slot",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 11, 5, 64], [3, 5, -112, 11], [21]],
                "x86-64",
                ".Lb",
                DK2,
                -112,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-f64-store-temp-slot",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 11, 5, 64], [3, 5, -24, 11], [21]],
                "x86-64",
                ".Lb",
                DK2,
                -112,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-f64-store-cs-slot-8",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 11, 5, 64], [3, 5, -8, 11], [21]],
                "x86-64",
                ".Lb",
                [[64, "raw-f64", 8, al_cons(mem, -8)]],
                -112,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-f64-store-cs-slot-16",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 11, 5, 64], [3, 5, -16, 11], [21]],
                "x86-64",
                ".Lb",
                [[64, "raw-f64", 8, al_cons(mem, -16)]],
                -112,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-f64-store-below-alloc-120",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 11, 5, 72], [3, 5, -120, 11], [21]],
                "x86-64",
                ".Lb",
                [[72, "raw-f64", 8, al_cons(mem, -120)]],
                -112,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-f64-store-wrong-width-mr32",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 11, 5, 64], [136, 5, -104, 11], [21]],
                "x86-64",
                ".Lb",
                DK2,
                -112,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-f64-wrong-scratch-r10",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 10, 5, 64], [3, 5, -104, 10], [21]],
                "x86-64",
                ".Lb",
                DK2,
                -112,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-f64-separated-pair",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 11, 5, 64], [1, 10, 7], [3, 5, -104, 11], [21]],
                "x86-64",
                ".Lb",
                DK2,
                -112,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-f64-jump-lands-on-store",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 11, 5, 64], [0, ".Ls"], [3, 5, -104, 11], [21]],
                "x86-64",
                ".Lb",
                DK2,
                -112,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-f64-r11-read-after-store",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 11, 5, 64], [3, 5, -104, 11], [1, 0, 11], [21]],
                "x86-64",
                ".Lb",
                DK2,
                -112,
                -16,
                nil
            ),
            nil
        ],
        [
            "w4a3-neg-win64-xmm6-stack-load",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [95, 6, 5, 48], [21]],
                "x86-64",
                nil,
                [[48, "raw-f64", 8, al_cons(fpr, 6)]],
                -64,
                0,
                true
            ),
            nil
        ]
    ].

%% Round-2 Wave 4A-3 adversarial MIR & descriptor regressions (Sol-H1, Opus-L1, Sol-M1, Opus-L2, Opus-L4).
xa_be_leaf_stc_w4a3_r2_cases() ->
    DI320 = [[16, "raw-i32", 4, al_cons(gpr, 0)]],
    DI321 = [[16, "raw-i32", 4, al_cons(gpr, 1)]],
    DI640 = [[16, "tagged-61-signed", 8, al_cons(gpr, 0)]],
    DTwo = [[16, "tagged-61-signed", 8, al_cons(gpr, 0)], [24, "tagged-61-signed", 8, al_cons(gpr, 10)]],
    DF644 = [[48, "raw-f64", 8, al_cons(fpr, 4)]],
    DI32M = [[24, "raw-i32", 4, al_cons(mem, -16)]],
    DaI64 = [[16, "tagged-61-signed", 8, al_cons(gpr, 8)]],
    DaF64 = [[32, "raw-f64", 8, al_cons(fpr, 4)]],
    DaF64m = [[16, "raw-f64", 8, al_cons(mem, -16)]],
    P7 = [[a | "i32"], [b | "i32"], [c | "i32"], [d | "i32"], [e | "i32"], [f | "i32"], [g | "i32"]],
    S7 = ("(air-module m (func f7 ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val)" ++ " (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))" ++ "  (= (wa i64) (l.val.bits a)) (= (wg i64) (l.val.bits g)) (= (s i64) (l.add wa wg))" ++ "  (= (r val) (l.fix.word s)) (ret r))))"),
    U7 = xa_be_leaf_st_unify(
        S7,
        [
            ["a" | "i32"],
            ["b" | "i32"],
            ["c" | "i32"],
            ["d" | "i32"],
            ["e" | "i32"],
            ["f" | "i32"],
            ["g" | "i32"]
        ],
        "i64"
    ),
    Tdx = xa_tgt_lookup("x86-64-linux"),
    Cls7 = xa_ffi_classify_args(P7, Tdx, 0),
    Tags7 = case (U7 =:= nil orelse U7 =:= []) of
        true -> nil;
        false -> xa_be_leaf_ub_tag_list(xa_air_fn_params(al_nth(0, U7)), al_nth(3, U7))
    end,
    Plan7 = case (U7 =:= nil orelse U7 =:= []) of
        true -> nil;
        false -> al_vec(['leaf-c-abi', Cls7, Tags7, Tdx])
    end,
    C7 = case (U7 =:= nil orelse U7 =:= []) of
        true -> nil;
        false -> xa_be_x64_leaf_u_compile_plan(al_nth(0, U7), "f7", "f7", xa_be_x64_leaf_ra_tgt_sysv(), Tdx, Plan7)
    end,
    H7 = case (is_list(C7) andalso C7 =/= []) of
        true -> al_cdr(C7);
        false -> nil
    end,
    G7Home = case (is_list(H7) andalso H7 =/= []) of
        true -> al_nth(3, al_car(H7));
        false -> nil
    end,
    G7Wrong = case ((is_list(G7Home) andalso G7Home =/= []) andalso
        (al_car(G7Home) =:= gpr) andalso
        (al_cdr(G7Home) =:= 0)) of
        true -> 10;
        false -> 0
    end,
    P9 = [
        [a | "i32"],
        [b | "i32"],
        [c | "i32"],
        [d | "i32"],
        [e | "i32"],
        [f | "i32"],
        [g | "i32"],
        [h | "i32"],
        [i | "i32"]
    ],
    S9 = ("(air-module m (func f9 ((a val) (b val) (c val) (d val) (e val) (f val) (g val) (h val) (i val)) -> (val)" ++ " (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val) (h val) (i val))" ++ "  (= (wa i64) (l.val.bits a)) (= (wi i64) (l.val.bits i)) (= (s i64) (l.add wa wi))" ++ "  (= (r val) (l.fix.word s)) (ret r))))"),
    U9 = xa_be_leaf_st_unify(
        S9,
        [
            ["a" | "i32"],
            ["b" | "i32"],
            ["c" | "i32"],
            ["d" | "i32"],
            ["e" | "i32"],
            ["f" | "i32"],
            ["g" | "i32"],
            ["h" | "i32"],
            ["i" | "i32"]
        ],
        "i64"
    ),
    Tda = xa_tgt_lookup("aarch64-linux"),
    Cls9 = xa_be_a64_classify_args(P9, Tda, 0),
    Tags9 = case (U9 =:= nil orelse U9 =:= []) of
        true -> nil;
        false -> xa_be_leaf_ub_tag_list(xa_air_fn_params(al_nth(0, U9)), al_nth(3, U9))
    end,
    Plan9 = case (U9 =:= nil orelse U9 =:= []) of
        true -> nil;
        false -> al_vec(['leaf-c-abi', Cls9, Tags9, Tda])
    end,
    C9 = case (U9 =:= nil orelse U9 =:= []) of
        true -> nil;
        false -> xa_be_a64_leaf_u_compile_plan(al_nth(0, U9), "f9", "f9", xa_be_a64_leaf_ra_tgt(), Plan9)
    end,
    H9 = case (is_list(C9) andalso C9 =/= []) of
        true -> al_cdr(C9);
        false -> nil
    end,
    I9Home = case (is_list(H9) andalso H9 =/= []) of
        true -> al_nth(3, al_car(H9));
        false -> nil
    end,
    I9Wrong = case ((is_list(I9Home) andalso I9Home =/= []) andalso (al_car(I9Home) =:= gpr)) of
        true ->
            case (al_cdr(I9Home) =:= 8) of
                true -> 9;
                false -> 8
            end;
        false -> 9
    end,
    DaN0 = xa_be_a64_leaf_mk_desc_ex(nil, nil, nil, 0, true),
    PaN0 = xa_be_a64_leaf_prologue(DaN0),
    MdaN0 = xa_be_leaf_md_desc(
        xa_append_fast(PaN0, [['ldr-x', 0, 29, 16], ['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], [ret]]),
        "k",
        "aarch64",
        "aapcs64"
    ),
    [
        [
            "w4a3-r2-neg-reg-wildcard-rejected",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 11, 5, 16], [145, 32, 0, 11], [21]],
                "x86-64",
                nil,
                [[16, "raw-i32", 4, reg]],
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-x64-i32-wrong-dst-reg",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 11, 5, 16], [145, 32, 1, 11], [21]],
                "x86-64",
                nil,
                DI320,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-x64-f64-wrong-dst-xmm",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [95, 3, 5, 48], [21]], "x86-64", nil, DF644, -16, 0, nil),
            nil
        ],
        [
            "w4a3-r2-neg-x64-i64-wrong-dst-reg",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [2, 10, 5, 16], [21]], "x86-64", nil, DI640, -16, 0, nil),
            nil
        ],
        [
            "w4a3-r2-neg-x64-missing-load",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [4, 0, 0], [21]], "x86-64", nil, DI320, -16, 0, nil),
            nil
        ],
        [
            "w4a3-r2-neg-x64-missing-one-of-two",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [2, 0, 5, 16], [21]], "x86-64", nil, DTwo, -16, 0, nil),
            nil
        ],
        [
            "w4a3-r2-neg-x64-duplicate-load",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 0, 5, 16], [2, 0, 5, 16], [21]],
                "x86-64",
                nil,
                DI640,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-x64-disp-exceeds-i32",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 0, 5, 4294967312], [21]],
                "x86-64",
                nil,
                [[4294967312, "tagged-61-signed", 8, al_cons(gpr, 0)]],
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-x64-loop-to-entry-lbl0",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [2, 0, 5, 16], [7, ".L0"]], "x86-64", nil, DI640, -16, 0, nil),
            nil
        ],
        [
            "w4a3-r2-neg-x64-spilled-int-wrong-slot",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 11, 5, 24], [145, 32, 11, 11], [34, 11, 3], [3, 5, -24, 11], [21]],
                "x86-64",
                nil,
                DI32M,
                -32,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-pos-x64-spilled-int-exact-slot",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 11, 5, 24], [145, 32, 11, 11], [34, 11, 3], [3, 5, -16, 11], [21]],
                "x86-64",
                nil,
                DI32M,
                -32,
                0,
                nil
            ),
            true
        ],
        [
            "w4a3-r2-neg-a64-wrong-dst-gpr",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldr-x', 9, 29, 16], [ret]],
                "aarch64",
                nil,
                DaI64,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-a64-wrong-dst-fpr",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldr-d', 5, 29, 32], [ret]],
                "aarch64",
                nil,
                DaF64,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-a64-missing-load",
            xa_be_leaf_stc_stk_ok([[lbl, ".L0"], [movz, 0, 0, 0], [ret]], "aarch64", nil, DaI64, -16, 0, nil),
            nil
        ],
        [
            "w4a3-r2-neg-a64-duplicate-load",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldr-x', 8, 29, 16], ['ldr-x', 8, 29, 16], [ret]],
                "aarch64",
                nil,
                DaI64,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-a64-overlapping-desc",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldr-x', 8, 29, 16], ['ldrsw-x', 9, 29, 20], [ret]],
                "aarch64",
                nil,
                [[16, "tagged-61-signed", 8, al_cons(gpr, 8)], [20, "raw-i32", 4, al_cons(gpr, 9)]],
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-prod-x64-home-exact-gpr",
            ((is_list(G7Home) andalso G7Home =/= []) andalso (al_car(G7Home) =:= gpr)),
            true
        ],
        [
            "w4a3-r2-prod-x64-mut-wrong-reg-rejected",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 11, 5, 16], [145, 32, G7Wrong, 11], [21]],
                "x86-64",
                nil,
                H7,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-prod-x64-mut-missing-rejected",
            xa_be_leaf_stc_stk_ok([[0, ".L0"], [4, 0, 0], [21]], "x86-64", nil, H7, -16, 0, nil),
            nil
        ],
        [
            "w4a3-r2-prod-x64-mut-dup-rejected",
            xa_be_leaf_stc_stk_ok(
                [
                    [0, ".L0"],
                    [135, 11, 5, 16],
                    [145, 32, al_cdr(G7Home), 11],
                    [135, 11, 5, 16],
                    [145, 32, al_cdr(G7Home), 11],
                    [21]
                ],
                "x86-64",
                nil,
                H7,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-prod-a64-home-exact-gpr",
            ((is_list(I9Home) andalso I9Home =/= []) andalso (al_car(I9Home) =:= gpr)),
            true
        ],
        [
            "w4a3-r2-prod-a64-mut-wrong-reg-rejected",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldrsw-x', I9Wrong, 29, 16], [ret]],
                "aarch64",
                nil,
                H9,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-x64-i32-scratch-rax-escapes-ret",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 0, 5, 16], [145, 32, 1, 0], [21]],
                "x86-64",
                nil,
                DI321,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-pos-x64-i32-scratch-rax-killed-before-ret",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 0, 5, 16], [145, 32, 1, 0], [4, 0, 7], [21]],
                "x86-64",
                nil,
                DI321,
                -16,
                0,
                nil
            ),
            true
        ],
        [
            "w4a3-r2-neg-x64-i32-scratch-rdx-escapes-ret",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [135, 2, 5, 16], [145, 32, 1, 2], [21]],
                "x86-64",
                nil,
                DI321,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-a64-f64-x16-read-mov",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldr-x', 16, 29, 16], ['stur-x', 16, 29, -16], ['mov-rr', 0, 16], [ret]],
                "aarch64",
                nil,
                DaF64m,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-a64-f64-x16-read-cbz",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldr-x', 16, 29, 16], ['stur-x', 16, 29, -16], [cbz, 16, ".Lb"], [ret]],
                "aarch64",
                ".Lb",
                DaF64m,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-a64-f64-x16-read-tbz",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldr-x', 16, 29, 16], ['stur-x', 16, 29, -16], [tbz, 16, 0, ".Lb"], [ret]],
                "aarch64",
                ".Lb",
                DaF64m,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-a64-f64-x16-read-after-branch",
            xa_be_leaf_stc_stk_ok(
                [
                    [lbl, ".L0"],
                    ['ldr-x', 16, 29, 16],
                    ['stur-x', 16, 29, -16],
                    [b, ".L1"],
                    [lbl, ".L1"],
                    ['add-r', 0, 0, 16],
                    [ret]
                ],
                "aarch64",
                nil,
                DaF64m,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-pos-a64-f64-x16-killed-before-read",
            xa_be_leaf_stc_stk_ok(
                [
                    [lbl, ".L0"],
                    ['ldr-x', 16, 29, 16],
                    ['stur-x', 16, 29, -16],
                    [movz, 16, 0, 0],
                    ['mov-rr', 0, 16],
                    [ret]
                ],
                "aarch64",
                nil,
                DaF64m,
                -16,
                0,
                nil
            ),
            true
        ],
        [
            "w4a3-r2-neg-x64-lock-xadd-rbp",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 0, 5, 16], [72, 5, 16, 0], [21]],
                "x86-64",
                nil,
                DI640,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-x64-movdqu-store-rbp",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 0, 5, 16], [151, 5, 16, 0], [21]],
                "x86-64",
                nil,
                DI640,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-x64-vsib-rbp",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [2, 0, 5, 16], [210, 0, 5, 1, 0, 16], [21]],
                "x86-64",
                nil,
                DI640,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-x64-add-rbp",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [11, 5, 8], [2, 0, 5, 16], [21]],
                "x86-64",
                nil,
                DI640,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-x64-mov-rbp",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [1, 5, 0], [2, 0, 5, 16], [21]],
                "x86-64",
                nil,
                DI640,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-x64-sub-rsp",
            xa_be_leaf_stc_stk_ok(
                [[0, ".L0"], [12, 4, 16], [2, 0, 5, 16], [21]],
                "x86-64",
                nil,
                DI640,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-a64-add-x29",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['add-i', 29, 29, 8], ['ldr-x', 8, 29, 16], [ret]],
                "aarch64",
                nil,
                DaI64,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-a64-stp-pre-x29",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldr-x', 8, 29, 16], ['stp-pre', 0, 1, 29, 2], [ret]],
                "aarch64",
                nil,
                DaI64,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-a64-str-pre-x29",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['ldr-x', 8, 29, 16], ['str-pre', 0, 29, 16], [ret]],
                "aarch64",
                nil,
                DaI64,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r2-neg-a64-sub-sp",
            xa_be_leaf_stc_stk_ok(
                [[lbl, ".L0"], ['sub-i', 31, 31, 16], ['ldr-x', 8, 29, 16], [ret]],
                "aarch64",
                nil,
                DaI64,
                -16,
                0,
                nil
            ),
            nil
        ],
        ["w4a3-r2-a64-n0-prologue-no-sub-sp0", PaN0, [['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31]]],
        [
            "w4a3-r2-a64-n0-md-desc-roundtrip",
            case (not (MdaN0 =:= nil orelse MdaN0 =:= [])) of
                true ->
                    case (xa_be_leaf_desc_n(al_at(MdaN0, 0)) =:= 0) of
                        true ->
                            case al_truthy(xa_be_leaf_desc_framed_p(al_at(MdaN0, 0))) of
                                true ->
                                    (xa_be_leaf_md_npro(al_at(MdaN0, 0)) =:= 2);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            true
        ]
    ].

%% Round-3 Wave 4A-3 Sol-R2-H1 assembler regressions (misdirected/copy-misdirected/omitted/double-promoted non-f64 spills).
xa_be_leaf_stc_w4a3_r3_asm_cases() ->
    Tdx = xa_tgt_lookup("x86-64-linux"),
    Tda = xa_tgt_lookup("aarch64-linux"),
    P7u = [
        ["a" | "u64"],
        ["b" | "u64"],
        ["c" | "u64"],
        ["d" | "u64"],
        ["e" | "u64"],
        ["f" | "u64"],
        ["g" | "u64"]
    ],
    P8u = xa_append_fast(P7u, [["h" | "u64"]]),
    T7u = [
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod"
    ],
    T8u = al_cons("raw-u64-mod", T7u),
    C7x = xa_ffi_classify_args(P7u, Tdx, 0),
    C8x = xa_ffi_classify_args(P8u, Tdx, 0),
    Hx1 = [[16, "raw-u64-mod", 8, al_cons(mem, -24)]],
    Hx2 = [[16, "raw-u64-mod", 8, al_cons(mem, -24)], [24, "raw-u64-mod", 8, al_cons(mem, -32)]],
    P9u = xa_append_fast(P8u, [["i" | "u64"]]),
    P10u = xa_append_fast(P9u, [["j" | "u64"]]),
    T9u = al_cons("raw-u64-mod", T8u),
    T10u = al_cons("raw-u64-mod", T9u),
    C9a = xa_be_a64_classify_args(P9u, Tda, 0),
    C10a = xa_be_a64_classify_args(P10u, Tda, 0),
    XOk = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [
                [0, ".Lleaf_f"],
                [3, 5, -16, 7],
                [2, 11, 5, 16],
                [3, 5, -24, 11],
                [2, 0, 5, -16],
                [2, 11, 5, -24],
                [23, 0, 11],
                [21]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XFwd = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [[0, ".Lleaf_f"], [3, 5, -16, 7], [2, 11, 5, 16], [2, 0, 5, -16], [23, 0, 11], [21]],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XMis = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [
                [0, ".Lleaf_f"],
                [3, 5, -16, 7],
                [2, 11, 5, 16],
                [3, 5, -16, 11],
                [2, 0, 5, -16],
                [23, 0, 11],
                [21]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XCmis = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [
                [0, ".Lleaf_f"],
                [3, 5, -16, 7],
                [2, 11, 5, 16],
                [1, 10, 11],
                [3, 5, -16, 10],
                [2, 0, 5, -16],
                [23, 0, 11],
                [21]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XOmit = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [[0, ".Lleaf_f"], [3, 5, -16, 7], [2, 11, 5, 16], [2, 0, 5, -16], [21]],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XDbl = xa_be_x64_leaf_u_assemble(
        "f",
        P8u,
        al_vec([[[0, ".Lleaf_f"], [2, 11, 5, 16], [2, 11, 5, 24], [1, 0, 11], [21]], 1, nil, 24, 8, Hx2]),
        Tdx,
        T8u,
        C8x
    ),
    AOk = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['stur-x', 16, 29, -24],
                ['ldur-x', 0, 29, -16],
                ['ldur-x', 16, 29, -24],
                ['add-r', 0, 0, 16],
                [ret]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    AFwd = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['ldur-x', 0, 29, -16],
                ['add-r', 0, 0, 16],
                [ret]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    AMis = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['stur-x', 16, 29, -16],
                ['ldur-x', 0, 29, -16],
                ['add-r', 0, 0, 16],
                [ret]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    ACmis = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['mov-rr', 9, 16],
                ['stur-x', 9, 29, -16],
                ['ldur-x', 0, 29, -16],
                ['add-r', 0, 0, 16],
                [ret]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    AOmit = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [[lbl, ".Lleaf_f"], ['stur-x', 0, 29, -16], ['ldr-x', 16, 29, 16], ['ldur-x', 0, 29, -16], [ret]],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    ADbl = xa_be_a64_leaf_u_assemble(
        "f",
        P10u,
        al_vec([
            [[lbl, ".Lleaf_f"], ['ldr-x', 16, 29, 16], ['ldr-x', 16, 29, 24], ['mov-rr', 0, 16], [ret]],
            1,
            nil,
            24,
            8,
            Hx2
        ]),
        T10u,
        C10a
    ),
    [
        [
            "w4a3-r3-pos-x64-asm-exact-spill",
            ((not (XOk =:= nil orelse XOk =:= [])) andalso (al_at(XOk, 0) =:= 'leaf-clone')),
            true
        ],
        [
            "w4a3-r3-pos-x64-asm-genuine-forwarded-r11",
            ((not (XFwd =:= nil orelse XFwd =:= [])) andalso (al_at(XFwd, 0) =:= 'leaf-clone')),
            true
        ],
        ["w4a3-r3-neg-x64-asm-sol-r2-h1-misdirected-store", XMis, nil],
        ["w4a3-r3-neg-x64-asm-copy-misdirected-store", XCmis, nil],
        ["w4a3-r3-neg-x64-asm-omitted-dead-store", XOmit, nil],
        ["w4a3-r3-neg-x64-asm-double-promoted-r11", XDbl, nil],
        [
            "w4a3-r3-pos-a64-asm-exact-spill",
            ((not (AOk =:= nil orelse AOk =:= [])) andalso (al_at(AOk, 0) =:= 'leaf-clone')),
            true
        ],
        [
            "w4a3-r3-pos-a64-asm-genuine-forwarded-x16",
            ((not (AFwd =:= nil orelse AFwd =:= [])) andalso (al_at(AFwd, 0) =:= 'leaf-clone')),
            true
        ],
        ["w4a3-r3-neg-a64-asm-sol-r2-h1-misdirected-store", AMis, nil],
        ["w4a3-r3-neg-a64-asm-copy-misdirected-store", ACmis, nil],
        ["w4a3-r3-neg-a64-asm-omitted-dead-store", AOmit, nil],
        ["w4a3-r3-neg-a64-asm-double-promoted-x16", ADbl, nil]
    ].

%% Round-3 Wave 4A-3 Opus-R2-M1 & Sol/Opus-R2-L1 MIR verifier regressions (XP1..XP4, AP1..AP3, XN6G, AN1F, AE1..AE4,
%% duplicate GPR/FPR homes, and standalone implicit SP/LR writers push/pop/push-i/call/call-r/bl/blr).
xa_be_leaf_stc_w4a3_r3_mir_cases() ->
    DxPm = [[16, "tagged-61-signed", 8, al_cons(gpr, 11)], [24, "tagged-61-signed", 8, al_cons(mem, -16)]],
    DxMp = [[16, "tagged-61-signed", 8, al_cons(mem, -16)], [24, "tagged-61-signed", 8, al_cons(gpr, 11)]],
    DxPp = [[16, "tagged-61-signed", 8, al_cons(gpr, 11)], [24, "tagged-61-signed", 8, al_cons(gpr, 11)]],
    DxPf = [[16, "tagged-61-signed", 8, al_cons(gpr, 11)], [24, "raw-f64", 8, al_cons(mem, -16)]],
    DxPi = [[16, "tagged-61-signed", 8, al_cons(gpr, 11)], [24, "raw-i32", 4, al_cons(gpr, 1)]],
    DxTm = [[16, "tagged-61-signed", 8, al_cons(mem, -16)]],
    DxIm = [[24, "raw-i32", 4, al_cons(mem, -16)]],
    DxI64 = [[16, "tagged-61-signed", 8, al_cons(gpr, 0)]],
    DaPm = [[16, "tagged-61-signed", 8, al_cons(gpr, 16)], [24, "tagged-61-signed", 8, al_cons(mem, -16)]],
    DaMp = [[16, "tagged-61-signed", 8, al_cons(mem, -16)], [24, "tagged-61-signed", 8, al_cons(gpr, 16)]],
    DaPp = [[16, "tagged-61-signed", 8, al_cons(gpr, 16)], [24, "tagged-61-signed", 8, al_cons(gpr, 16)]],
    DaPf = [[16, "tagged-61-signed", 8, al_cons(gpr, 16)], [24, "raw-f64", 8, al_cons(mem, -16)]],
    DaTm = [[16, "tagged-61-signed", 8, al_cons(mem, -16)]],
    DaBm = [[16, "raw-bool", 1, al_cons(mem, -16)]],
    DaI64 = [[16, "tagged-61-signed", 8, al_cons(gpr, 8)]],
    [
        [
            "w4a3-r3-neg-xp1-promoted-r11-clobbered-by-mem-pair",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [2, 11, 5, 16], [2, 11, 5, 24], [3, 5, -16, 11], [1, 0, 11], [21]],
                "x86-64",
                nil,
                DxPm,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-xp1b-promoted-r11-clobbered-no-postread",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [2, 11, 5, 16], [2, 11, 5, 24], [3, 5, -16, 11], [21]],
                "x86-64",
                nil,
                DxPm,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-xp2-double-promoted-r11",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [2, 11, 5, 16], [2, 11, 5, 24], [1, 0, 11], [21]],
                "x86-64",
                nil,
                DxPp,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-xp3-promoted-r11-clobbered-by-f64-pair",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [2, 11, 5, 16], [2, 11, 5, 24], [3, 5, -16, 11], [1, 0, 11], [21]],
                "x86-64",
                nil,
                DxPf,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-xp4-promoted-r11-clobbered-by-i32-pair",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [2, 11, 5, 16], [135, 11, 5, 24], [145, 32, 1, 11], [1, 0, 11], [21]],
                "x86-64",
                nil,
                DxPi,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-ap1-promoted-x16-clobbered-by-mem-pair",
            xa_be_leaf_stc_stk_ok(
                [
                    [lbl, "f"],
                    ['ldr-x', 16, 29, 16],
                    ['ldr-x', 16, 29, 24],
                    ['stur-x', 16, 29, -16],
                    ['mov-rr', 0, 16],
                    [ret]
                ],
                "aarch64",
                nil,
                DaPm,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-ap1b-promoted-x16-clobbered-no-postread",
            xa_be_leaf_stc_stk_ok(
                [[lbl, "f"], ['ldr-x', 16, 29, 16], ['ldr-x', 16, 29, 24], ['stur-x', 16, 29, -16], [ret]],
                "aarch64",
                nil,
                DaPm,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-ap2-double-promoted-x16",
            xa_be_leaf_stc_stk_ok(
                [[lbl, "f"], ['ldr-x', 16, 29, 16], ['ldr-x', 16, 29, 24], ['mov-rr', 0, 16], [ret]],
                "aarch64",
                nil,
                DaPp,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-ap3-promoted-x16-clobbered-by-f64-pair",
            xa_be_leaf_stc_stk_ok(
                [
                    [lbl, "f"],
                    ['ldr-x', 16, 29, 16],
                    ['ldr-x', 16, 29, 24],
                    ['stur-x', 16, 29, -16],
                    ['mov-rr', 0, 16],
                    [ret]
                ],
                "aarch64",
                nil,
                DaPf,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-xn6g-tag-mem-clobber-r11",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [1, 11, 7], [2, 11, 5, 16], [3, 5, -16, 11], [1, 0, 11], [21]],
                "x86-64",
                nil,
                DxTm,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-an1f-tag-mem-clobber-x16",
            xa_be_leaf_stc_stk_ok(
                [
                    [lbl, "f"],
                    ['mov-rr', 16, 0],
                    ['ldr-x', 16, 29, 16],
                    ['stur-x', 16, 29, -16],
                    ['mov-rr', 0, 16],
                    [ret]
                ],
                "aarch64",
                nil,
                DaTm,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-ae1-a64-tag-mem-postread",
            xa_be_leaf_stc_stk_ok(
                [[lbl, "f"], ['ldr-x', 16, 29, 16], ['stur-x', 16, 29, -16], ['mov-rr', 0, 16], [ret]],
                "aarch64",
                nil,
                DaTm,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-ae2-x64-tag-mem-postread",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [2, 11, 5, 16], [3, 5, -16, 11], [1, 0, 11], [21]],
                "x86-64",
                nil,
                DxTm,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-ae3-x64-i32-mem-postread",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [135, 11, 5, 24], [145, 32, 11, 11], [3, 5, -16, 11], [1, 0, 11], [21]],
                "x86-64",
                nil,
                DxIm,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-ae4-a64-bool-mem-postread",
            xa_be_leaf_stc_stk_ok(
                [[lbl, "f"], ['ldr-b', 16, 29, 16], ['stur-x', 16, 29, -16], ['add-r', 0, 0, 16], [ret]],
                "aarch64",
                nil,
                DaBm,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-x64-dup-gpr-home",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [2, 0, 5, 16], [2, 0, 5, 24], [21]],
                "x86-64",
                nil,
                [[16, "tagged-61-signed", 8, al_cons(gpr, 0)], [24, "tagged-61-signed", 8, al_cons(gpr, 0)]],
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-x64-dup-fpr-home",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [95, 0, 5, 16], [95, 0, 5, 24], [21]],
                "x86-64",
                nil,
                [[16, "raw-f64", 8, al_cons(fpr, 0)], [24, "raw-f64", 8, al_cons(fpr, 0)]],
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-a64-dup-gpr-home",
            xa_be_leaf_stc_stk_ok(
                [[lbl, "f"], ['ldr-x', 0, 29, 16], ['ldr-x', 0, 29, 24], [ret]],
                "aarch64",
                nil,
                [[16, "tagged-61-signed", 8, al_cons(gpr, 0)], [24, "tagged-61-signed", 8, al_cons(gpr, 0)]],
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-a64-dup-fpr-home",
            xa_be_leaf_stc_stk_ok(
                [[lbl, "f"], ['ldr-d', 0, 29, 16], ['ldr-d', 0, 29, 24], [ret]],
                "aarch64",
                nil,
                [[16, "raw-f64", 8, al_cons(fpr, 0)], [24, "raw-f64", 8, al_cons(fpr, 0)]],
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-pos-x64-mem-pair-then-promoted-r11",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [2, 11, 5, 16], [3, 5, -16, 11], [2, 11, 5, 24], [1, 0, 11], [21]],
                "x86-64",
                nil,
                DxMp,
                -16,
                0,
                nil
            ),
            true
        ],
        [
            "w4a3-r3-pos-a64-mem-pair-then-promoted-x16",
            xa_be_leaf_stc_stk_ok(
                [
                    [lbl, "f"],
                    ['ldr-x', 16, 29, 16],
                    ['stur-x', 16, 29, -16],
                    ['ldr-x', 16, 29, 24],
                    ['mov-rr', 0, 16],
                    [ret]
                ],
                "aarch64",
                nil,
                DaMp,
                -16,
                0,
                nil
            ),
            true
        ],
        [
            "w4a3-r3-neg-x64-implicit-push-rax",
            xa_be_leaf_stc_stk_ok([[0, "f"], [2, 0, 5, 16], [18, 0], [21]], "x86-64", nil, DxI64, -16, 0, nil),
            nil
        ],
        [
            "w4a3-r3-neg-x64-implicit-push-pop-rcx",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [2, 0, 5, 16], [18, 1], [19, 1], [21]],
                "x86-64",
                nil,
                DxI64,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-x64-implicit-pop-rcx",
            xa_be_leaf_stc_stk_ok([[0, "f"], [2, 0, 5, 16], [19, 1], [21]], "x86-64", nil, DxI64, -16, 0, nil),
            nil
        ],
        [
            "w4a3-r3-neg-x64-implicit-push-imm",
            xa_be_leaf_stc_stk_ok([[0, "f"], [2, 0, 5, 16], [20, 7], [21]], "x86-64", nil, DxI64, -16, 0, nil),
            nil
        ],
        [
            "w4a3-r3-neg-x64-implicit-call",
            xa_be_leaf_stc_stk_ok([[0, "f"], [2, 0, 5, 16], [9, "g"], [21]], "x86-64", nil, DxI64, -16, 0, nil),
            nil
        ],
        [
            "w4a3-r3-neg-x64-implicit-call-r",
            xa_be_leaf_stc_stk_ok([[0, "f"], [2, 0, 5, 16], [59, 0], [21]], "x86-64", nil, DxI64, -16, 0, nil),
            nil
        ],
        [
            "w4a3-r3-neg-x64-implicit-win64-probe",
            xa_be_leaf_stc_stk_ok(
                [[0, "f"], [2, 0, 5, 16], [182, 4096], [21]],
                "x86-64",
                nil,
                DxI64,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-a64-implicit-bl",
            xa_be_leaf_stc_stk_ok(
                [[lbl, "f"], ['ldr-x', 8, 29, 16], [bl, "g"], [ret]],
                "aarch64",
                nil,
                DaI64,
                -16,
                0,
                nil
            ),
            nil
        ],
        [
            "w4a3-r3-neg-a64-implicit-blr",
            xa_be_leaf_stc_stk_ok(
                [[lbl, "f"], ['ldr-x', 8, 29, 16], [blr, 9], [ret]],
                "aarch64",
                nil,
                DaI64,
                -16,
                0,
                nil
            ),
            nil
        ]
    ].

%% Round-4 Wave 4A-3 Sol-R3-H1 / Opus-R3-L1 sound scratch-promotion assembler regressions: non-`mov` copies (`lea`,
%% `add #0`, `orr xzr`, `cmov`/`csel`, 32-bit `mov`), in-place identities (`lea r11,[r11]`, `add x16,x16,#0`),
%% GPR-to-FPR copies + `movsd`/`stur d`, private stores after scratch kill, and `rsp`/`sp` stores MUST all be rejected
%% through BOTH real `xa-be-x64-leaf-u-assemble` and `xa-be-a64-leaf-u-assemble` entry points, while genuine
%% Tier-2 forwarded positives (zero reachable private stores after promoted load) still promote cleanly.
xa_be_leaf_stc_w4a3_r4_asm_cases() ->
    Tdx = xa_tgt_lookup("x86-64-linux"),
    Tda = xa_tgt_lookup("aarch64-linux"),
    P7u = [
        ["a" | "u64"],
        ["b" | "u64"],
        ["c" | "u64"],
        ["d" | "u64"],
        ["e" | "u64"],
        ["f" | "u64"],
        ["g" | "u64"]
    ],
    T7u = [
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod"
    ],
    C7x = xa_ffi_classify_args(P7u, Tdx, 0),
    Hx1 = [[16, "raw-u64-mod", 8, al_cons(mem, -24)]],
    P9u = xa_append_fast(P7u, [["h" | "u64"], ["i" | "u64"]]),
    T9u = ["raw-u64-mod" | al_cons("raw-u64-mod", T7u)],
    C9a = xa_be_a64_classify_args(P9u, Tda, 0),
    XLea = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [
                [0, ".Lleaf_f"],
                [3, 5, -16, 7],
                [2, 11, 5, 16],
                [14, 10, 11, 0],
                [3, 5, -16, 10],
                [2, 0, 5, -16],
                [23, 0, 11],
                [21]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XId = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [
                [0, ".Lleaf_f"],
                [3, 5, -16, 7],
                [2, 11, 5, 16],
                [14, 11, 11, 0],
                [3, 5, -16, 11],
                [2, 0, 5, -16],
                [23, 0, 11],
                [21]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XFpr = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [
                [0, ".Lleaf_f"],
                [3, 5, -16, 7],
                [2, 11, 5, 16],
                [79, 0, 11],
                [96, 5, -16, 0],
                [2, 0, 5, -16],
                [23, 0, 11],
                [21]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XCmov = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [
                [0, ".Lleaf_f"],
                [3, 5, -16, 7],
                [2, 11, 5, 16],
                [28, 0, 0],
                [76, "ne", 10, 11],
                [3, 5, -16, 10],
                [2, 0, 5, -16],
                [23, 0, 11],
                [21]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XM32 = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [
                [0, ".Lleaf_f"],
                [3, 5, -16, 7],
                [2, 11, 5, 16],
                [56, 10, 11],
                [3, 5, -16, 10],
                [2, 0, 5, -16],
                [23, 0, 11],
                [21]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XKill = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [
                [0, ".Lleaf_f"],
                [3, 5, -16, 7],
                [2, 11, 5, 16],
                [2, 0, 5, -16],
                [23, 0, 11],
                [4, 11, 0],
                [3, 5, -16, 0],
                [21]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XRsp = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [[0, ".Lleaf_f"], [3, 5, -16, 7], [2, 11, 5, 16], [3, 4, 0, 11], [2, 0, 5, -16], [23, 0, 11], [21]],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XT2Ok = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [
                [0, ".Lleaf_f"],
                [3, 5, -16, 7],
                [2, 11, 5, 16],
                [2, 0, 5, -16],
                [28, 0, 0],
                [5, "e", ".Lleaf_bail_f"],
                [23, 0, 11],
                [21]
            ],
            2,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    XT2Bad = xa_be_x64_leaf_u_assemble(
        "f",
        P7u,
        al_vec([
            [
                [0, ".Lleaf_f"],
                [3, 5, -16, 7],
                [2, 11, 5, 16],
                [2, 0, 5, -16],
                [28, 0, 0],
                [5, "e", ".Lleaf_bail_f"],
                [79, 0, 11],
                [96, 5, -16, 0],
                [23, 0, 11],
                [21]
            ],
            2,
            nil,
            16,
            8,
            Hx1
        ]),
        Tdx,
        T7u,
        C7x
    ),
    AAdd0 = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['add-i', 9, 16, 0],
                ['stur-x', 9, 29, -16],
                ['ldur-x', 0, 29, -16],
                ['add-r', 0, 0, 16],
                [ret]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    AId = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['add-i', 16, 16, 0],
                ['stur-x', 16, 29, -16],
                ['ldur-x', 0, 29, -16],
                ['add-r', 0, 0, 16],
                [ret]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    AFpr = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['fmov-dx', 0, 16],
                ['stur-d', 0, 29, -16],
                ['ldur-x', 0, 29, -16],
                ['add-r', 0, 0, 16],
                [ret]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    AOrr = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['orr-r', 9, 31, 16],
                ['stur-x', 9, 29, -16],
                ['ldur-x', 0, 29, -16],
                ['add-r', 0, 0, 16],
                [ret]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    ACsel = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['cmp-i', 0, 0],
                [csel, 9, 16, 16, "eq"],
                ['stur-x', 9, 29, -16],
                ['ldur-x', 0, 29, -16],
                ['add-r', 0, 0, 16],
                [ret]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    AKill = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['ldur-x', 0, 29, -16],
                ['add-r', 0, 0, 16],
                [movz, 16, 0, 0],
                ['stur-x', 0, 29, -16],
                [ret]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    ASp = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['str-x', 16, 31, 0],
                ['ldur-x', 0, 29, -16],
                ['add-r', 0, 0, 16],
                [ret]
            ],
            1,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    AT2Ok = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['ldur-x', 0, 29, -16],
                [cbz, 0, ".Lleaf_bail_f"],
                ['add-r', 0, 0, 16],
                [ret]
            ],
            2,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    AT2Bad = xa_be_a64_leaf_u_assemble(
        "f",
        P9u,
        al_vec([
            [
                [lbl, ".Lleaf_f"],
                ['stur-x', 0, 29, -16],
                ['ldr-x', 16, 29, 16],
                ['ldur-x', 0, 29, -16],
                [cbz, 0, ".Lleaf_bail_f"],
                ['fmov-dx', 0, 16],
                ['stur-d', 0, 29, -16],
                ['add-r', 0, 0, 16],
                [ret]
            ],
            2,
            nil,
            16,
            8,
            Hx1
        ]),
        T9u,
        C9a
    ),
    [
        ["w4a3-r4-neg-x64-asm-lea-copy-priv-store", XLea, nil],
        ["w4a3-r4-neg-x64-asm-inplace-lea-id-priv-store", XId, nil],
        ["w4a3-r4-neg-x64-asm-gpr-fpr-movsd-priv-store", XFpr, nil],
        ["w4a3-r4-neg-x64-asm-cmov-copy-priv-store", XCmov, nil],
        ["w4a3-r4-neg-x64-asm-mov32-copy-priv-store", XM32, nil],
        ["w4a3-r4-neg-x64-asm-kill-then-priv-store", XKill, nil],
        ["w4a3-r4-neg-x64-asm-rsp-priv-store", XRsp, nil],
        [
            "w4a3-r4-pos-x64-asm-t2-genuine-forwarded-r11",
            ((not (XT2Ok =:= nil orelse XT2Ok =:= [])) andalso (al_at(XT2Ok, 0) =:= 'leaf-clone')),
            true
        ],
        ["w4a3-r4-neg-x64-asm-t2-priv-store-after-bail", XT2Bad, nil],
        ["w4a3-r4-neg-a64-asm-add0-copy-priv-store", AAdd0, nil],
        ["w4a3-r4-neg-a64-asm-inplace-add0-id-priv-store", AId, nil],
        ["w4a3-r4-neg-a64-asm-gpr-fpr-sturd-priv-store", AFpr, nil],
        ["w4a3-r4-neg-a64-asm-orr-xzr-copy-priv-store", AOrr, nil],
        ["w4a3-r4-neg-a64-asm-csel-copy-priv-store", ACsel, nil],
        ["w4a3-r4-neg-a64-asm-kill-then-priv-store", AKill, nil],
        ["w4a3-r4-neg-a64-asm-sp-priv-store", ASp, nil],
        [
            "w4a3-r4-pos-a64-asm-t2-genuine-forwarded-x16",
            ((not (AT2Ok =:= nil orelse AT2Ok =:= [])) andalso (al_at(AT2Ok, 0) =:= 'leaf-clone')),
            true
        ],
        ["w4a3-r4-neg-a64-asm-t2-priv-store-after-bail", AT2Bad, nil]
    ].

%% Wave 4C Part A/B unit regressions: loop-header constant offset `(l.le (l.add X k) B)` (wrap/zero-trip/non-8-aligned
%% negatives), R10m jump-chain merge & chronological effect accounting, R1b constant-BigInt comparison collapse,
%% ordered W2 division witnesses + `cmov`/`csel` zwalk + AArch64 `ccmp-i` chain + verified non-trapping div in PRE.
xa_be_leaf_stc_w4c_air_cases() ->
    OffOk = xa_be_leaf_st_an(
        "(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 1))) (jump hd z)) (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (w1 i64) (l.add w (i 32))) (= (c b1) (l.le w1 (i 2048))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 32))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))",
        [["n" | "tagged-61-signed"]]
    ),
    OffN8 = xa_be_leaf_st_an(
        "(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 0))) (jump hd z)) (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (w1 i64) (l.add w (i 4))) (= (c b1) (l.lt w1 (i 8))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))",
        [["n" | "tagged-61-signed"]]
    ),
    OffWrap = xa_be_leaf_st_an(
        "(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (jump hd (i 9223372036854775800))) (block hd ((x i64)) (= (w1 i64) (l.add x (i 32))) (= (c b1) (l.lt w1 (i 100))) (br c body done)) (block body () (= (x2 i64) (l.add x (i 8))) (jump hd x2)) (block done () (ret n))))",
        [["n" | "tagged-61-signed"]]
    ),
    R1bSrc = ("(air-module m (data bi_lo bigint -9223372036854775808) (data bi_hi bigint 9223372036854775807)" ++ " (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ "  (block entry ((x val)) (= (k val) (h.const (data bi_lo))) (= (wx i64) (l.val.bits x)) (= (wk i64) (l.val.bits k))" ++ "   (= (o i64) (l.or wx wk)) (= (t1 i64) (l.and o (i 7))) (= (c b1) (l.eq t1 (i 0))) (br c f1 c1))" ++ "  (block f1 () (= (cf b1) (l.ge wx wk)) (br cf ok bad))" ++ "  (block c1 () (attrs cold) (= (rv val) (call.rt (sym rt_b_ge) x k)) (= (rw i64) (l.val.bits rv)) (= (rc b1) (l.ne rw (i 7))) (br rc ok bad))" ++ "  (block ok () (= (k2 val) (h.const (data bi_hi))) (= (wk2 i64) (l.val.bits k2)) (= (o2 i64) (l.or wx wk2))" ++ "   (= (t2 i64) (l.and o2 (i 7))) (= (c2 b1) (l.eq t2 (i 0))) (br c2 f2 c2b))" ++ "  (block f2 () (= (cf2 b1) (l.gt wx wk2)) (br cf2 bad retok))" ++ "  (block c2b () (attrs cold) (= (rv2 val) (call.rt (sym rt_b_gt) x k2)) (= (rw2 i64) (l.val.bits rv2)) (= (rc2 b1) (l.ne rw2 (i 7))) (br rc2 bad retok))" ++ "  (block retok () (ret x))" ++ "  (block bad () (= (m val) (h.const (i -1))) (ret m))))"),
    R1bMod = al_cdr(xa_air_parse_str(R1bSrc)),
    R1bFn = al_car(xa_air_mod_funcs(R1bMod)),
    R1bMd = xa_be_leaf_mod_data_pack(xa_air_mod_data(R1bMod)),
    R1bOk = xa_be_leaf_unify_data(R1bFn, [["x" | "i64"]], "i64", R1bMd),
    R1bNomd = xa_be_leaf_unify_data(R1bFn, [["x" | "i64"]], "i64", nil),
    R1bInrng = xa_be_leaf_mod_data_pack([["bi_fx", "bigint", 42]]),
    MCold = xa_be_leaf_rw_of_fn(
        xa_be_leaf_st_fn(
            "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump c)) (block c () (attrs cold) (ret x))))",
            ""
        ),
        [["x" | "i64"]],
        "i64"
    ),
    MConv = al_put(xa_be_leaf_rw_of_fn(
    xa_be_leaf_st_fn(
        "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b)) (block b () (ret x))))",
        ""
    ),
    [["x" | "i64"]],
    "i64"
), "conv", al_put(#{}, "b", true)),
    [
        ["w4c-iv-hdr-off-body", xa_be_leaf_st_av(OffOk, "body", "x"), [8, 2016, true]],
        ["w4c-iv-hdr-off-hdr", xa_be_leaf_st_av(OffOk, "hd", "x"), [8, 2048, true]],
        [
            "w4c-iv-hdr-off-non8-not-zerotrip",
            xa_be_leaf_iv_reached_p(OffN8, xa_be_leaf_iv_bidx(OffN8, "body")),
            true
        ],
        [
            "w4c-iv-hdr-off-wrap-unmatched",
            [
                xa_be_leaf_iv_lo(xa_be_leaf_iv_base(OffWrap, "x")),
                xa_be_leaf_iv_reached_p(OffWrap, xa_be_leaf_iv_bidx(OffWrap, "body"))
            ],
            [xa_be_leaf_iv_smin(), true]
        ],
        [
            "w4c-r1b-bigint-bounds-unifies",
            ((is_list(R1bOk) andalso R1bOk =/= []) andalso (xa_be_leaf_st_nbail(al_nth(1, R1bOk)) =:= 0)),
            true
        ],
        ["w4c-r1b-no-data-declines", R1bNomd, nil],
        ["w4c-r1b-inrange-bigint-excluded", maps:is_key("bi_fx", xa_be_leaf_md_bigs(R1bInrng)), nil],
        ["w4c-r10m-refuses-cold-target", xa_be_leaf_rw_r10m(MCold, "entry"), fail],
        ["w4c-r10m-refuses-post-r6-conv", xa_be_leaf_rw_r10m(MConv, "entry"), fail],
        [
            "w4c-eff-replay-rejects-double-merge",
            xa_be_leaf_ub_effects_ok_p(
                xa_be_leaf_st_fn(
                    "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b)) (block b () (ret x))))",
                    ""
                ),
                xa_be_leaf_st_fn("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))", ""),
                [[r10m, "entry", "b"], [r10m, "entry", "b"]]
            ),
            nil
        ]
    ].

%% Wave 4C MIR regressions: ordered W2 witnesses on x86-64 & AArch64, `same-val-p` copy aliases, AArch64 `ccmp-i`
%% chains, `cmov`/`csel` zwalk, and verified non-trapping division in PRE (`div-pre-ok-p = t` vs `nil`).
xa_be_leaf_stc_w4c_mir_cases() ->
    XLe = [
        [0, ".L0"],
        [28, 6, 6],
        [5, "le", ".Lb"],
        [1, 1, 6],
        [36, 1, 3],
        [1, 11, 1],
        [163, 2, 2],
        [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
        [21]
    ],
    XAlias = [
        [0, ".L0"],
        [1, 1, 2],
        [28, 2, 2],
        [5, "le", ".Lb"],
        [4, 2, 0],
        [1, 8, 1],
        [36, 8, 3],
        [1, 11, 8],
        [163, 2, 2],
        [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 8]]],
        [21]
    ],
    XAliasBad = [
        [0, ".L0"],
        [1, 1, 2],
        [28, 2, 2],
        [4, 1, 0],
        [5, "le", ".Lb"],
        [1, 8, 1],
        [36, 8, 3],
        [1, 11, 8],
        [163, 2, 2],
        [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 8]]],
        [21]
    ],
    XCmov = [
        [0, ".L0"],
        [4, 1, 800],
        [28, 6, 6],
        [76, "g", 1, 6],
        [28, 1, 1],
        [5, "e", ".Lb"],
        [36, 1, 3],
        [1, 11, 1],
        [163, 2, 2],
        [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
        [21]
    ],
    XCmovBad = [
        [0, ".L0"],
        [4, 1, 801],
        [28, 6, 6],
        [76, "g", 1, 6],
        [28, 1, 1],
        [5, "e", ".Lb"],
        [36, 1, 3],
        [1, 11, 1],
        [163, 2, 2],
        [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
        [21]
    ],
    ACcmp = [
        [lbl, ".L0"],
        ['cmp-i', 0, 0],
        ['ccmp-i', 1, 0, 4, "gt"],
        [bcond, "le", ".Lb"],
        [sbfm, 2, 1, 3, 63],
        [sdiv, 3, 0, 2, ['xa-div', "q", [gpr | 0], [gpr | 2]]],
        [ret]
    ],
    ACcmpFirst = [
        [lbl, ".L0"],
        ['cmp-i', 0, 0],
        ['ccmp-i', 1, 0, 4, "gt"],
        [bcond, "le", ".Lb"],
        [sbfm, 2, 0, 3, 63],
        [sdiv, 3, 1, 2, ['xa-div', "q", [gpr | 1], [gpr | 2]]],
        [ret]
    ],
    ACcmpPosCtrl = [
        [lbl, ".L0"],
        ['cmp-i', 0, 0],
        ['ccmp-i', 1, 0, 4, "gt"],
        [bcond, "le", ".Lb"],
        [sdiv, 3, 1, 0, ['xa-div', "q", [gpr | 1], [gpr | 0]]],
        [ret]
    ],
    ACcmpBad = [
        [lbl, ".L0"],
        ['cmp-i', 0, 0],
        ['ccmp-i', 1, 0, 0, "gt"],
        [bcond, "le", ".Lb"],
        [sbfm, 2, 1, 3, 63],
        [sdiv, 3, 0, 2, ['xa-div', "q", [gpr | 0], [gpr | 2]]],
        [ret]
    ],
    ACcmpMi = [
        [lbl, ".L0"],
        ['cmp-i', 0, 0],
        ['ccmp-i', 1, 0, 8, "gt"],
        [bcond, "mi", ".Lt"],
        [b, ".Lb"],
        [lbl, ".Lt"],
        [sdiv, 3, 1, 0, ['xa-div', "q", [gpr | 1], [gpr | 0]]],
        [ret]
    ],
    ACcmpMiAsr = [
        [lbl, ".L0"],
        ['cmp-i', 0, 0],
        ['ccmp-i', 1, 0, 8, "gt"],
        [bcond, "mi", ".Lt"],
        [b, ".Lb"],
        [lbl, ".Lt"],
        [sbfm, 2, 0, 3, 63],
        [sdiv, 3, 1, 2, ['xa-div', "q", [gpr | 1], [gpr | 2]]],
        [ret]
    ],
    ACcmpPl = [
        [lbl, ".L0"],
        ['cmp-i', 0, 0],
        ['ccmp-i', 1, 0, 0, "gt"],
        [bcond, "pl", ".Lt"],
        [b, ".Lb"],
        [lbl, ".Lt"],
        [sdiv, 3, 1, 0, ['xa-div', "q", [gpr | 1], [gpr | 0]]],
        [ret]
    ],
    ACcmpE = [
        [lbl, ".L0"],
        ['cmp-i', 0, 0],
        ['ccmp-i', 1, 0, 4, "gt"],
        [bcond, "e", ".Lt"],
        [b, ".Lb"],
        [lbl, ".Lt"],
        [sdiv, 3, 1, 0, ['xa-div', "q", [gpr | 1], [gpr | 0]]],
        [ret]
    ],
    ACcmpVs = [
        [lbl, ".L0"],
        ['cmp-i', 0, 0],
        ['ccmp-i', 1, 0, 1, "gt"],
        [bcond, "vs", ".Lt"],
        [b, ".Lb"],
        [lbl, ".Lt"],
        [sdiv, 3, 1, 0, ['xa-div', "q", [gpr | 1], [gpr | 0]]],
        [ret]
    ],
    ACcmpAl = [
        [lbl, ".L0"],
        ['cmp-i', 0, 0],
        ['ccmp-i', 1, 0, 0, "gt"],
        [bcond, "al", ".Lt"],
        [b, ".Lb"],
        [lbl, ".Lt"],
        [sdiv, 3, 1, 0, ['xa-div', "q", [gpr | 1], [gpr | 0]]],
        [ret]
    ],
    AAlias = [
        [lbl, ".L0"],
        ['mov-rr', 19, 0],
        ['cmp-i', 0, 0],
        [bcond, "le", ".Lb"],
        [movz, 0, 5, 0],
        [sbfm, 2, 19, 3, 63],
        [sdiv, 3, 1, 2, ['xa-div', "q", [gpr | 1], [gpr | 2]]],
        [ret]
    ],
    ACsel = [
        [lbl, ".L0"],
        [movz, 2, 800, 0],
        ['cmp-i', 1, 0],
        [csel, 3, 2, 1, "gt"],
        [cbz, 3, ".Lb"],
        [sbfm, 4, 3, 3, 63],
        [sdiv, 0, 0, 4, ['xa-div', "q", [gpr | 0], [gpr | 4]]],
        [ret]
    ],
    ACselBad = [
        [lbl, ".L0"],
        [movz, 2, 801, 0],
        ['cmp-i', 1, 0],
        [csel, 3, 2, 1, "gt"],
        [cbz, 3, ".Lb"],
        [sbfm, 4, 3, 3, 63],
        [sdiv, 0, 0, 4, ['xa-div', "q", [gpr | 0], [gpr | 4]]],
        [ret]
    ],
    [
        ["w4c-x64-w2-test-jle-accepted", xa_be_x64_leaf_div_ok_p(XLe, [["q", w2 | true]], [6]), true],
        [
            "w4c-x64-w2-cmp-neg1-jle-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [10, 6, -1],
                    [5, "le", ".Lb"],
                    [1, 11, 6],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 6]]],
                    [21]
                ],
                [["q", w2]],
                [6]
            ),
            nil
        ],
        [
            "w4c-x64-w2-cmp-0-jl-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [10, 6, 0],
                    [5, "l", ".Lb"],
                    [1, 11, 6],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 6]]],
                    [21]
                ],
                [["q", w2]],
                [6]
            ),
            nil
        ],
        [
            "w4c-x64-w2-sar-jle-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [36, 6, 3],
                    [5, "le", ".Lb"],
                    [1, 11, 6],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 6]]],
                    [21]
                ],
                [["q", w2]],
                [6]
            ),
            nil
        ],
        ["w4c-x64-w2-copy-alias-accepted", xa_be_x64_leaf_div_ok_p(XAlias, [["q", w2 | true]], [2]), true],
        [
            "w4c-x64-w2-copy-alias-clobbered-rejected",
            xa_be_x64_leaf_div_ok_p(XAliasBad, [["q", w2 | true]], [2]),
            nil
        ],
        ["w4c-x64-zwalk-cmov-accepted", xa_be_x64_leaf_div_ok_p(XCmov, [["q", w2 | true]], [6]), true],
        [
            "w4c-x64-zwalk-cmov-nonz-rejected",
            xa_be_x64_leaf_div_ok_p(XCmovBad, [["q", w2 | true]], [6]),
            nil
        ],
        [
            "w4c-a64-w2-ccmp-second-accepted",
            xa_be_a64_leaf_div_ok_p(ACcmp, [["q", w2 | true]], [0, 1]),
            true
        ],
        [
            "w4c-a64-w2-ccmp-first-accepted",
            xa_be_a64_leaf_div_ok_p(ACcmpFirst, [["q", w2 | true]], [0, 1]),
            true
        ],
        [
            "w4c-a64-w2-ccmp-gt-ble-pos-control",
            xa_be_a64_leaf_div_ok_p(ACcmpPosCtrl, [["q", w2]], [0, 1]),
            true
        ],
        [
            "w4c-a64-w2-ccmp-wrong-nzcv-rejected",
            xa_be_a64_leaf_div_ok_p(ACcmpBad, [["q", w2 | true]], [0, 1]),
            nil
        ],
        ["w4c-a64-w2-ccmp-unknown-mi-rejected", xa_be_a64_leaf_div_ok_p(ACcmpMi, [["q", w2]], [0, 1]), nil],
        [
            "w4c-a64-w2-ccmp-unknown-mi-asr-rejected",
            xa_be_a64_leaf_div_ok_p(ACcmpMiAsr, [["q", w2 | true]], [0, 1]),
            nil
        ],
        ["w4c-a64-w2-ccmp-unknown-pl-rejected", xa_be_a64_leaf_div_ok_p(ACcmpPl, [["q", w2]], [0, 1]), nil],
        ["w4c-a64-w2-ccmp-alias-e-rejected", xa_be_a64_leaf_div_ok_p(ACcmpE, [["q", w2]], [0, 1]), nil],
        ["w4c-a64-w2-ccmp-unknown-vs-rejected", xa_be_a64_leaf_div_ok_p(ACcmpVs, [["q", w2]], [0, 1]), nil],
        ["w4c-a64-w2-ccmp-unknown-al-rejected", xa_be_a64_leaf_div_ok_p(ACcmpAl, [["q", w2]], [0, 1]), nil],
        [
            "w4c-a64-reg31-same-val-rejected",
            xa_be_a64_leaf_same_val_p(xa_air_list_to_vec([[lbl, ".L0"], ['mov-rr', 0, 31]]), 1, 31, 31),
            nil
        ],
        ["w4c-a64-reg31-cmp-reg-rejected", xa_be_a64_leaf_cmp_reg(['cmp-i', 31, 0]), nil],
        [
            "w4c-a64-w2-cmp-1-blt-rejected",
            xa_be_a64_leaf_div_ok_p(
                [
                    [lbl, ".L0"],
                    ['cmp-i', 1, 1],
                    [bcond, "ge", ".Lb"],
                    [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [ret]
                ],
                [["q", w2]],
                [1]
            ),
            nil
        ],
        [
            "w4c-a64-w2-copy-alias-accepted",
            xa_be_a64_leaf_div_ok_p(AAlias, [["q", w2 | true]], [0, 1]),
            true
        ],
        ["w4c-a64-zwalk-csel-accepted", xa_be_a64_leaf_div_ok_p(ACsel, [["q", w2 | true]], [1]), true],
        [
            "w4c-a64-zwalk-csel-nonz-rejected",
            xa_be_a64_leaf_div_ok_p(ACselBad, [["q", w2 | true]], [1]),
            nil
        ],
        [
            "w4c-x64-pre-div-verified-accepted",
            xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec([[0, ".L0"], [163, 2, 2], [65, 11], [7, ".Lb"]]),
                "x86-64",
                ".Lb",
                nil,
                -4096,
                0,
                nil,
                true
            ),
            true
        ],
        [
            "w4c-x64-pre-div-unverified-rejected",
            xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec([[0, ".L0"], [163, 2, 2], [65, 11], [7, ".Lb"]]),
                "x86-64",
                ".Lb",
                nil,
                -4096,
                0,
                nil,
                nil
            ),
            nil
        ],
        [
            "w4c-a64-pre-sdiv-verified-accepted",
            xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec([[lbl, ".L0"], [sdiv, 0, 0, 1], [b, ".Lb"]]),
                "aarch64",
                ".Lb",
                nil,
                -256,
                0,
                nil,
                true
            ),
            true
        ],
        [
            "w4c-a64-pre-sdiv-unverified-rejected",
            xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec([[lbl, ".L0"], [sdiv, 0, 0, 1], [b, ".Lb"]]),
                "aarch64",
                ".Lb",
                nil,
                -256,
                0,
                nil,
                nil
            ),
            nil
        ]
    ].

%% Wave 4D AIR-L unit & adversarial negatives: multi-value exact-arity splicing (+ arity mismatch / root-mv / mutated
%% return rejection), R5u immediate bounds (0, 2^60-1 vs 2^60, -1), R5u64 closed-network u64 box/unbox + <0 + mod
%% collapse (+ escape / unguarded divisor / forged R5u64add op rejection), R1bt BigInt tag-6 fold (+ non-BigInt data
%% rejection), and x86-64 / AArch64 leaf-index alignment skip.
xa_be_leaf_stc_w4d_air_cases() ->
    MvOk = ("(air-module m" ++ " (func pair ((a val) (b val)) -> (val val)" ++ "  (block e ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" ++ "   (= (s i64) (l.add wa wb)) (= (d i64) (l.sub wa wb))" ++ "   (= (vs val) (l.fix.word s)) (= (vd val) (l.fix.word d)) (ret vs vd)))" ++ " (func w ((x val) (y val)) -> (val)" ++ "  (block e ((x val) (y val)) (= ((r0 val) (r1 val)) (call (sym pair) x y))" ++ "   (= (w0 i64) (l.val.bits r0)) (= (w1 i64) (l.val.bits r1))" ++ "   (= (q i64) (l.xor w0 w1)) (= (vq val) (l.fix.word q)) (ret vq))))"),
    MvBad = ("(air-module m" ++ " (func tri ((a val)) -> (val val val) (block e ((a val)) (ret a a a)))" ++ " (func w ((x val)) -> (val) (block e ((x val)) (= ((r0 val) (r1 val)) (call (sym tri) x)) (ret r0))))"),
    MvRoot = "(air-module m (func id ((a val)) -> (val) (block e ((a val)) (ret a))) (func w ((x val)) -> (val val) (block e ((x val)) (= (y val) (call (sym id) x)) (ret y y))))",
    SpOk = xa_be_leaf_stc_mod_splice(MvOk, "w"),
    SpBad = xa_be_leaf_stc_mod_splice(MvBad, "w"),
    SpRoot = xa_be_leaf_stc_mod_splice(MvRoot, "w"),
    R5uOk = "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i 1152921504606846975))) (ret v))))",
    R5uOv = "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i 1152921504606846976))) (ret v))))",
    R5uNeg = "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i -1))) (ret v))))",
    R5u64Ok = ("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))" ++ " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))" ++ "  (= (ok b1) (l.gt wd (i 0))) (br ok go bad))" ++ " (block bad () (= (z val) (h.const (i 0))) (ret z))" ++ " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" ++ "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))" ++ " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))" ++ "  (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" ++ " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))" ++ " (block mjn ((mr val)) (ret mr))))"),
    R5u64Esc = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))" ++ " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))" ++ "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u)) (ret bv))))"),
    R5u64Unw = ("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))" ++ " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))" ++ "  (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" ++ "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))" ++ " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))" ++ "  (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" ++ " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))" ++ " (block mjn ((mr val)) (ret mr))))"),
    R1btMod = al_cdr(xa_air_parse_str("(air-module m (data bi0 bigint 18446744073709551616) (func f ((x val)) -> (val) (block e ((x val)) (= (k val) (h.const (data bi0))) (= (wk i64) (l.val.bits k)) (= (tk i64) (l.and wk (i 7))) (= (ck b1) (l.eq tk (i 0))) (br ck bad ok)) (block bad () (ret k)) (block ok () (= (r val) (h.const (i 7))) (ret r))))")),
    R1btStr = al_cdr(xa_air_parse_str("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block e ((x val)) (= (k val) (h.const (data s0))) (= (wk i64) (l.val.bits k)) (= (tk i64) (l.and wk (i 7))) (= (ck b1) (l.eq tk (i 0))) (br ck bad ok)) (block bad () (ret k)) (block ok () (= (r val) (h.const (i 7))) (ret r))))")),
    UR5u64 = xa_be_leaf_st_unify(R5u64Ok, [["x" | "i64"], ["d" | "i64"]], "i64"),
    UMv = case al_truthy(SpOk) of
        true -> xa_be_leaf_unify_data(SpOk, [["x" | "i64"], ["y" | "i64"]], "i64", nil);
        false -> nil
    end,
    [
        [
            "w4d-mv-splice-2ret-ok",
            ((not (SpOk =:= nil orelse SpOk =:= [])) andalso (is_list(UMv) andalso UMv =/= [])),
            true
        ],
        ["w4d-mv-splice-arity-mismatch-rejects", SpBad, nil],
        ["w4d-mv-splice-root-2ret-rejects", SpRoot, nil],
        ["w4d-r5u-imm-max-fix-ok", al_pairp(xa_be_leaf_st_unify(R5uOk, [["x" | "i64"]], "i64")), true],
        ["w4d-r5u-imm-2p60-declines", xa_be_leaf_st_unify(R5uOv, [["x" | "i64"]], "i64"), nil],
        ["w4d-r5u-imm-neg1-declines", xa_be_leaf_st_unify(R5uNeg, [["x" | "i64"]], "i64"), nil],
        ["w4d-r5u64-closed-mod-ok", (is_list(UR5u64) andalso UR5u64 =/= []), true],
        ["w4d-r5u64-escape-declines", xa_be_leaf_st_unify(R5u64Esc, [["x" | "i64"]], "i64"), nil],
        [
            "w4d-r5u64-unguarded-div-declines",
            xa_be_leaf_st_unify(R5u64Unw, [["x" | "i64"], ["d" | "i64"]], "i64"),
            nil
        ],
        [
            "w4d-r5u64-forged-add-op-rejected",
            xa_be_leaf_ub_eff_replay([[r5u64add, "go", "r", "l.sdiv", add]], al_put(#{}, "go", nil), #{}),
            fail
        ],
        [
            "w4d-r1bt-bigint-tag6-folds",
            al_pairp(xa_be_leaf_unify_data(
                al_car(xa_air_mod_funcs(R1btMod)),
                [["x" | "i64"]],
                "i64",
                xa_be_leaf_mod_data_pack(xa_air_mod_data(R1btMod))
            )),
            true
        ],
        [
            "w4d-r1bt-nonbigint-bytes-declines",
            xa_be_leaf_unify_data(
                al_car(xa_air_mod_funcs(R1btStr)),
                [["x" | "i64"]],
                "i64",
                xa_be_leaf_mod_data_pack(xa_air_mod_data(R1btStr))
            ),
            nil
        ],
        [
            "w4d-x64-first-lbl-skips-align",
            xa_be_x64_leaf_first_lbl([[51], [191], [0, "xfn_9"], [21]]),
            "xfn_9"
        ],
        [
            "w4d-a64-first-lbl-skips-align",
            xa_be_a64_leaf_first_lbl([[align16], [align32], [lbl, "xfn_9"], [ret]]),
            "xfn_9"
        ]
    ].

%% Wave 4D IV unit & adversarial negatives: checked `imp` (n > 0 => p >= 8) with derived sub-counts and non-ptr /
%% weak-guard negatives, binary-search midpoint convexity (`l.and -8` and `l.shl (l.sar d 4) 3` + overflow negative),
%% directional Cousot-Cousot widening, path-sensitive `l.select`, and `mask-rem` `floor8` negative.
xa_be_leaf_stc_w4d_iv_cases() ->
    ImpOk = ("(air-module m (func f ((p val) (n val)) -> (val)" ++ " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))" ++ "  (= (cn b1) (l.lt wn (i 0))) (br cn bad chk))" ++ " (block chk () (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))" ++ " (block chk2 () (= (cz b1) (l.eq wn (i 0))) (br cz go bad))" ++ " (block go () (= (en i64) (l.and wn (i -64))) (= (rm i64) (l.sub wn en)) (jump go2))" ++ " (block go2 () (= (cr b1) (l.eq rm (i 0))) (br cr bad use))" ++ " (block use () (ret p)) (block bad () (ret p))))"),
    ImpWeak = ("(air-module m (func f ((p val) (n val)) -> (val)" ++ " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))" ++ "  (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))" ++ " (block chk2 () (= (cz b1) (l.ge wn (i 0))) (br cz go bad))" ++ " (block go () (= (cr b1) (l.gt wn (i 0))) (br cr use bad))" ++ " (block use () (ret p)) (block bad () (ret p))))"),
    BsShl = ("(air-module m (func f ((n val)) -> (val)" ++ " (block e ((n val)) (= (z val) (h.const (i 0))) (= (h val) (h.const (i 128))) (jump hd z h))" ++ " (block hd ((lo val) (hi val)) (= (l0 i64) (l.val.bits lo)) (= (l1 i64) (l.val.bits hi))" ++ "  (= (c b1) (l.ge l0 l1)) (br c done body))" ++ " (block done () (ret lo))" ++ " (block body () (= (d i64) (l.sub l1 l0)) (= (s i64) (l.sar d (i 4))) (= (m i64) (l.shl s (i 3)))" ++ "  (= (mid i64) (l.add l0 m)) (= (mv val) (l.fix.word mid)) (= (p i64) (l.add mid (i 8)))" ++ "  (= (pv val) (l.fix.word p)) (= (c2 b1) (l.lt l0 (i 64))) (br c2 t1 t2))" ++ " (block t1 () (jump hd pv hi)) (block t2 () (jump hd lo mv))))"),
    MidOvf = ("(air-module m (func f ((a val) (b val)) -> (val)" ++ " (block e ((a val) (b val)) (= (la i64) (l.val.bits a)) (= (lb i64) (l.val.bits b))" ++ "  (= (d i64) (l.sub lb la)) (= (s i64) (l.sar d (i 1))) (= (mid i64) (l.add la s)) (ret a))))"),
    SelU32 = ("(air-module m (func f ((x val)) -> (val)" ++ " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (c0 b1) (l.ge w (i 0))) (br c0 b1 bad))" ++ " (block b1 () (= (c1 b1) (l.le w (i 34359738360))) (br c1 ok bad))" ++ " (block ok () (= (sub i64) (l.sub w (i 34359738368))) (= (vs val) (l.fix.word sub))" ++ "  (= (ws i64) (l.val.bits vs)) (= (s1 i64) (l.sar ws (i 3))) (= (s2 i64) (l.sar w (i 3)))" ++ "  (= (cg b1) (l.ge w (i 17179869184))) (= (sel i64) (l.select cg s1 s2)) (ret x))" ++ " (block bad () (ret x))))"),
    MremFw = ("(air-module m (func f ((w i64)) -> (i64)" ++ " (block e ((w i64)) (= (c0 b1) (l.ge w (i 0))) (br c0 ok bad))" ++ " (block ok () (= (a i64) (l.and w (i -4))) (= (v val) (l.fix.word a))" ++ "  (= (wv i64) (l.val.bits v)) (= (r i64) (l.sub w wv)) (ret r)) (block bad () (ret w))))"),
    AnImp = xa_be_leaf_st_an(ImpOk, [["p" | "tagged-56-ptr"], ["n" | "tagged-61-signed"]]),
    AnImpNonptr = xa_be_leaf_st_an(ImpOk, [["p" | "tagged-61-signed"], ["n" | "tagged-61-signed"]]),
    AnImpWeak = xa_be_leaf_st_an(ImpWeak, [["p" | "tagged-56-ptr"], ["n" | "tagged-61-signed"]]),
    AnBs = xa_be_leaf_st_an(BsShl, [["n" | "tagged-61-signed"]]),
    AnOvf = xa_be_leaf_st_an(MidOvf, [["a" | "tagged-61-signed"], ["b" | "tagged-61-signed"]]),
    AnSel = xa_be_leaf_st_an(SelU32, [["x" | "tagged-61-signed"]]),
    AnMr = xa_be_leaf_st_an(MremFw, [["w" | "i64"]]),
    [
        ["w4d-iv-imp-maskrem-proves-ptr-ge-8", al_nth(0, xa_be_leaf_st_av(AnImp, "use", "p")), 8],
        [
            "w4d-iv-imp-nonptr-does-not-fire",
            (al_nth(0, xa_be_leaf_st_av(AnImpNonptr, "use", "p")) =< 0),
            true
        ],
        ["w4d-iv-imp-weak-ge0-does-not-fire", al_nth(0, xa_be_leaf_st_av(AnImpWeak, "use", "p")), 0],
        ["w4d-iv-bsearch-shl-sar-exact-lo", al_nth(0, xa_be_leaf_st_av(AnBs, "body", "mid")), 0],
        ["w4d-iv-bsearch-shl-sar-exact-hi", al_nth(1, xa_be_leaf_st_av(AnBs, "body", "mid")), 1016],
        [
            "w4d-iv-mid-overflow-stays-sound",
            (al_nth(0, xa_be_leaf_st_av(AnOvf, "e", "mid")) =< xa_be_leaf_iv_smin()),
            true
        ],
        ["w4d-iv-select-u32-to-i32-lo", al_nth(0, xa_be_leaf_st_av(AnSel, "ok", "sel")), -2147483648],
        ["w4d-iv-select-u32-to-i32-hi", al_nth(1, xa_be_leaf_st_av(AnSel, "ok", "sel")), 2147483647],
        ["w4d-iv-maskrem-fixword-floor8-hi", (al_nth(1, xa_be_leaf_st_av(AnMr, "ok", "r")) >= 7), true]
    ].

%% Wave 4D Round-2 IV adversarial regressions: Opus-R1-C1 + Sol-R1-H2 live-in `imp` restriction (and independent
%% `imp-sound-p` backstop), Opus-R1-H1 `mid1` `(l.shl (l.sar d 5) 4)` negative, and Opus-R1-M2 directional-widening
%% outgoing edge-env (`eenv`) post-fixpoint regression (modeling `w4d-unrolled-diff` step-58 `_li2_cel_14`).
xa_be_leaf_stc_w4d_r2_iv_cases() ->
    ImpStale = ("(air-module m (func f ((p val) (q val) (n0 val)) -> (val)" ++ " (block e ((p val) (q val) (n0 val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))" ++ " (block pre () (= (z i64) (h.const (i 0))) (jump hd p z))" ++ " (block hd ((pb val) (i i64)) (= (n i64) (l.sub i (i 5))) (= (cn b1) (l.gt n (i 0))) (br cn use latch))" ++ " (block use () (ret pb)) (block latch () (= (i2 i64) (l.add i (i 1))) (jump hd q i2))" ++ " (block bad () (ret p))))"),
    ImpStale2 = ("(air-module m (func f ((p val) (q val) (n0 val)) -> (val)" ++ " (block e ((p val) (q val) (n0 val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))" ++ " (block pre () (= (wn i64) (l.val.bits n0)) (jump hd p wn))" ++ " (block hd ((pb val) (i i64)) (= (n i64) (l.and i (i 255))) (= (cn b1) (l.gt n (i 0))) (br cn use latch))" ++ " (block use () (ret pb)) (block latch () (= (i2 i64) (l.add i (i 1))) (jump hd q i2))" ++ " (block bad () (ret p))))"),
    ImpSolH2 = ("(air-module m (func f ((p val) (q val)) -> (val)" ++ " (block e ((p val) (q val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))" ++ " (block pre () (= (z i64) (h.const (i 0))) (jump hd p z))" ++ " (block hd ((pb val) (c i64)) (= (k i64) (l.sub c (i 0))) (= (ck b1) (l.gt k (i 0))) (br ck use latch))" ++ " (block use () (ret pb)) (block latch () (= (o i64) (h.const (i 1))) (jump hd q o))" ++ " (block bad () (ret p))))"),
    Mid54 = ("(air-module m (func f ((x i64) (y i64)) -> (i64)" ++ " (block e ((x i64) (y i64)) (= (c0 b1) (l.ge x (i 0))) (br c0 e1 bad))" ++ " (block e1 () (= (c1 b1) (l.le x (i 100))) (br c1 e2 bad))" ++ " (block e2 () (= (c2 b1) (l.ge y (i 0))) (br c2 e3 bad))" ++ " (block e3 () (= (c3 b1) (l.le y (i 100))) (br c3 ok bad))" ++ " (block ok () (= (a8 i64) (l.shl x (i 3))) (= (b8 i64) (l.shl y (i 3)))" ++ "  (= (d i64) (l.sub b8 a8)) (= (s i64) (l.sar d (i 5))) (= (m i64) (l.shl s (i 4)))" ++ "  (= (mid i64) (l.add a8 m)) (= (cm b1) (l.lt mid (i 0))) (br cm neg pos))" ++ " (block neg () (ret x)) (block pos () (ret y)) (block bad () (ret x))))"),
    Mid43 = ("(air-module m (func f ((x i64) (y i64)) -> (i64)" ++ " (block e ((x i64) (y i64)) (= (c0 b1) (l.ge x (i 0))) (br c0 e1 bad))" ++ " (block e1 () (= (c1 b1) (l.le x (i 100))) (br c1 e2 bad))" ++ " (block e2 () (= (c2 b1) (l.ge y (i 0))) (br c2 e3 bad))" ++ " (block e3 () (= (c3 b1) (l.le y (i 100))) (br c3 ok bad))" ++ " (block ok () (= (a8 i64) (l.shl x (i 3))) (= (b8 i64) (l.shl y (i 3)))" ++ "  (= (d i64) (l.sub b8 a8)) (= (s i64) (l.sar d (i 4))) (= (m i64) (l.shl s (i 3)))" ++ "  (= (mid i64) (l.add a8 m)) (ret mid)) (block bad () (ret x))))"),
    Step58 = ("(air-module m (func f ((n val)) -> (val)" ++ " (block e ((n val)) (= (wn i64) (l.val.bits n)) (= (c0 b1) (l.le wn (i 0))) (br c0 bad e1))" ++ " (block e1 () (= (c1 b1) (l.gt wn (i 32768))) (br c1 bad pre))" ++ " (block pre () (= (z val) (h.const (i 0))) (jump hd z n))" ++ " (block hd ((cnt val) (cap val)) (= (lc i64) (l.val.bits cnt)) (jump brk))" ++ " (block brk () (= (lp i64) (l.val.bits cap)) (= (cg b1) (l.ge lc lp)) (br cg done cel))" ++ " (block cel () (= (nx i64) (l.add lc (i 8))) (= (nv val) (l.fix.word nx)) (jump hd nv cap))" ++ " (block done () (ret cnt)) (block bad () (ret n))))"),
    ImpLocalSub = ("(air-module m (func f ((p val) (n val)) -> (val)" ++ " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))" ++ "  (= (cn b1) (l.lt wn (i 0))) (br cn bad chk))" ++ " (block chk () (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))" ++ " (block chk2 () (= (cz b1) (l.eq wn (i 0))) (br cz go bad))" ++ " (block go () (= (rm i64) (l.and wn (i 56))) (= (cr b1) (l.eq rm (i 0))) (br cr bad use))" ++ " (block use () (ret p)) (block bad () (ret p))))"),
    A1 = xa_be_leaf_st_an(
        ImpStale,
        [["p" | "tagged-56-ptr"], ["q" | "tagged-56-ptr"], ["n0" | "tagged-61-signed"]]
    ),
    A2 = xa_be_leaf_st_an(
        ImpStale2,
        [["p" | "tagged-56-ptr"], ["q" | "tagged-56-ptr"], ["n0" | "tagged-61-signed"]]
    ),
    A3 = xa_be_leaf_st_an(ImpSolH2, [["p" | "tagged-56-ptr"], ["q" | "tagged-56-ptr"]]),
    A4 = xa_be_leaf_st_an(ImpLocalSub, [["p" | "tagged-56-ptr"], ["n" | "tagged-61-signed"]]),
    Hd1 = case (A1 =:= fail) of
        true -> 0;
        false -> xa_be_leaf_iv_bidx(A1, "hd")
    end,
    Frs1 = case (A1 =:= fail) of
        true -> nil;
        false -> xa_be_leaf_iv_feasible(A1, xa_be_leaf_iv_preds(maps:get("cfg", A1, nil), Hd1), nil)
    end,
    Am54 = xa_be_leaf_st_an(Mid54, [["x" | "i64"], ["y" | "i64"]]),
    Am43 = xa_be_leaf_st_an(Mid43, [["x" | "i64"], ["y" | "i64"]]),
    As58 = xa_be_leaf_st_an(Step58, [["n" | "tagged-61-signed"]]),
    [
        [
            "w4d-r2-c1-imp-stale-sub-use-lo-0",
            ((not (A1 =:= fail)) andalso (al_nth(0, xa_be_leaf_st_av(A1, "use", "pb")) == 0)),
            true
        ],
        [
            "w4d-r2-c1-imp-stale-and-use-lo-0",
            ((not (A2 =:= fail)) andalso (al_nth(0, xa_be_leaf_st_av(A2, "use", "pb")) == 0)),
            true
        ],
        [
            "w4d-r2-h2-imp-backedge-nullable-lo-0",
            ((not (A3 =:= fail)) andalso (al_nth(0, xa_be_leaf_st_av(A3, "use", "pb")) == 0)),
            true
        ],
        [
            "w4d-r2-c1-imp-sameblk-subcount-pos",
            ((not (A4 =:= fail)) andalso (al_nth(0, xa_be_leaf_st_av(A4, "use", "p")) == 8)),
            true
        ],
        [
            "w4d-r2-c1-imp-sound-rejects-non-livein",
            ((not (A1 =:= fail)) andalso
                (not al_truthy(xa_be_leaf_iv_imp_sound_p(A1, Hd1, Frs1, al_put(#{}, "n", ["pb"]))))),
            true
        ],
        [
            "w4d-r2-h1-mid54-lo-negative",
            ((not (Am54 =:= fail)) andalso (al_nth(0, xa_be_leaf_st_av(Am54, "ok", "mid")) < 0)),
            true
        ],
        [
            "w4d-r2-h1-mid54-cmp-not-false",
            ((not (Am54 =:= fail)) andalso al_null(xa_be_leaf_iv_b1_of(Am54, [var, "cm"]))),
            true
        ],
        ["w4d-r2-h1-mid43-pos-control", xa_be_leaf_st_av(Am43, "ok", "mid"), [0, 800, true]],
        ["w4d-r2-m2-step58-fresh-an-ok", (not (As58 =:= fail)), true],
        ["w4d-r2-m2-step58-cel-cnt-widened", xa_be_leaf_st_av(As58, "cel", "cnt"), [0, 32760, true]]
    ].

%% Build an R5u64 constant-divisor modulo AIR fixture for divisor `dk` with custom fast-arm body `fbody` and tail `ftail`.
xa_be_leaf_stc_w4d_gm_mod(Dk, Fbody, Ftail) ->
    ("(air-module m (func f ((x val) (d0 val)) -> (val) (attrs (effects read write alloc move hp trap div))" ++ " (block e ((x val) (d0 val)) (= (wx i64) (l.val.bits x)) (= (d val) (h.const (i " ++ Dk ++ ")))" ++ "  (= (wd i64) (l.val.bits d)) (= (ok b1) (l.gt wd (i 0))) (br ok go bad))" ++ " (block bad () (= (z val) (h.const (i 0))) (ret z))" ++ " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" ++ "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7)))" ++ "  (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))" ++ " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) " ++ Fbody ++ " " ++ Ftail ++ ")" ++ " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))" ++ " (block mjn ((mr val)) (ret mr))))").

%% Build an R5u64 `dk = 1000000000` signed Granlund-Montgomery AIR fixture for multiplier `ms` and shift `sh`.
xa_be_leaf_stc_w4d_gm_1e9(Ms, Sh) ->
    xa_be_leaf_stc_w4d_gm_mod(
        "1000000000",
        ("(= (hh i64) (l.mulh s0 (i " ++ Ms ++ "))) (= (sh i64) (l.sar hh (i " ++ Sh ++ ")))" ++ " (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) (= (qd i64) (l.mul q (i 1000000000)))"),
        "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)"
    ).

%% Build an R5u64 `dk = 1000003` negative-magic signed Granlund-Montgomery AIR fixture with shift step `add-s`.
xa_be_leaf_stc_w4d_gm_neg(AddS) ->
    xa_be_leaf_stc_w4d_gm_mod(
        "1000003",
        ("(= (hh i64) (l.mulh s0 (i -8775366530925146571))) " ++ AddS ++ " (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) (= (qd i64) (l.mul q (i 1000003)))"),
        "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)"
    ).

%% Wave 4D Round-2/Round-3 R5u64 adversarial regressions: Sol-R1-H1 fast-arm equivalence, Opus-R1-M1 direct
%% `xa-be-leaf-rw-r5u64` closure completeness, Opus-R2-M1 `(q<<k)-/+q` & `_c64_` shapes, and Sol-R2-L1 signed-GM bounds.
xa_be_leaf_stc_w4d_r2_rw_cases() ->
    Pfx = ("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))" ++ " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))" ++ "  (= (ok b1) (l.gt wd (i 0))) (br ok go bad)) (block bad () (= (z val) (h.const (i 0))) (ret z))" ++ " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" ++ "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))"),
    Sfx = (" (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))" ++ " (block mjn ((mr val)) (ret mr))))"),
    H1Retd = (Pfx ++ " (block mfast () (jump mjn d))" ++ Sfx),
    H1Swap = (Pfx ++ " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s1 s0)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" ++ Sfx),
    H1Unrel = (Pfx ++ " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (rm i64) (l.srem s0 s0)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" ++ Sfx),
    H13bad = (Pfx ++ " (block mfast () (= (cz b1) (l.eq wd (i 0))) (br cz mfast2 mcold2))" ++ " (block mfast2 () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" ++ " (block mcold2 () (attrs cold) (= (cm2 val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm2))" ++ Sfx),
    H13ok = (Pfx ++ " (block mfast () (= (cz b1) (l.ne wd (i 0))) (br cz mfast2 mcold2))" ++ " (block mfast2 () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))" ++ "  (= (sgn i64) (l.sar wd (i 63))) (= (flp i64) (l.xor rm sgn)) (= (dr i64) (l.sub flp sgn))" ++ "  (= (msk i64) (l.sar dr (i 63))) (= (adj i64) (l.and msk s1)) (= (flr i64) (l.add rm adj))" ++ "  (= (rs i64) (l.shl flr (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" ++ " (block mcold2 () (attrs cold) (= (cm2 val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm2))" ++ Sfx),
    StraySel = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))" ++ " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))" ++ "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" ++ "  (= (w0 i64) (l.val.bits bv)) (= (t0 i64) (l.and w0 (i 7))) (= (c0 b1) (l.eq t0 (i 0)))" ++ "  (= (s i64) (l.sar w0 (i 3))) (= (sel i64) (l.select c0 s (i 5))) (= (sh i64) (l.shl sel (i 3)))" ++ "  (= (rv val) (l.fix.word sh)) (ret rv))))"),
    StraySar = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))" ++ " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))" ++ "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" ++ "  (= (w0 i64) (l.val.bits bv)) (= (s i64) (l.sar w0 (i 3))) (= (sh i64) (l.shl s (i 3)))" ++ "  (= (rv val) (l.fix.word sh)) (ret rv))))"),
    StrayLt = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))" ++ " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))" ++ "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" ++ "  (= (w0 i64) (l.val.bits bv)) (= (c b1) (l.lt w0 (i 0))) (= (z i64) (l.zext (type i64) c))" ++ "  (= (sh i64) (l.shl z (i 3))) (= (rv val) (l.fix.word sh)) (ret rv))))"),
    Gtail = "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)",
    Q7 = "(= (hh i64) (l.mulh s0 (i 5270498306774157605))) (= (sh i64) (l.sar hh (i 1))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) ",
    Q9 = "(= (hh i64) (l.mulh s0 (i 2049638230412172402))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add hh sg)) ",
    Qmax = ("(= (hh i64) (l.mulh s0 (i -9223372036854775799))) (= (v1 i64) (l.add hh s0))" ++ " (= (sh i64) (l.sar v1 (i 59))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg))" ++ " (= (c64 i64) (l.add (i 1152921504606846975) (i 0))) (= (qd i64) (l.mul q c64))"),
    QmaxTail = ("(= (rm i64) (l.sub s0 qd)) (= (msk i64) (l.sar rm (i 63))) (= (adj i64) (l.and msk c64))" ++ " (= (flr i64) (l.add rm adj)) (= (rs i64) (l.shl flr (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)"),
    Cps2 = [["x" | "i64"], ["d" | "i64"]],
    Cps2k = [["x" | "i64"], ["d0" | "i64"]],
    Cps1 = [["x" | "i64"]],
    [
        ["w4d-r2-h1-mod-ret-divisor-declines", xa_be_leaf_st_unify(H1Retd, Cps2, "i64"), nil],
        ["w4d-r2-h1-mod-swapped-srem-declines", xa_be_leaf_st_unify(H1Swap, Cps2, "i64"), nil],
        ["w4d-r2-h1-mod-unrelated-srem-declines", xa_be_leaf_st_unify(H1Unrel, Cps2, "i64"), nil],
        ["w4d-r2-h1-mod-3arm-inverted-declines", xa_be_leaf_st_unify(H13bad, Cps2, "i64"), nil],
        ["w4d-r2-h1-mod-3arm-valid-floored-ok", al_pairp(xa_be_leaf_st_unify(H13ok, Cps2, "i64")), true],
        [
            "w4d-r2-m1-direct-r5u64-stray-select-fail",
            xa_be_leaf_rw_r5u64(xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(StraySel, ""), Cps1, "i64", #{})),
            fail
        ],
        [
            "w4d-r2-m1-direct-r5u64-stray-sar-fail",
            xa_be_leaf_rw_r5u64(xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(StraySar, ""), Cps1, "i64", #{})),
            fail
        ],
        [
            "w4d-r2-m1-direct-r5u64-stray-lt-fail",
            xa_be_leaf_rw_r5u64(xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(StrayLt, ""), Cps1, "i64", #{})),
            fail
        ],
        [
            "w4d-r3-m1-mod7-shlsub-ok",
            al_pairp(xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod(
                    "7",
                    (Q7 ++ "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk q))"),
                    Gtail
                ),
                Cps2k,
                "i64"
            )),
            true
        ],
        [
            "w4d-r3-m1-mod9-shladd-ok",
            al_pairp(xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod(
                    "9",
                    (Q9 ++ "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add mk q))"),
                    Gtail
                ),
                Cps2k,
                "i64"
            )),
            true
        ],
        [
            "w4d-r3-m1-mod9-shladd-comm-ok",
            al_pairp(xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod(
                    "9",
                    (Q9 ++ "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add q mk))"),
                    Gtail
                ),
                Cps2k,
                "i64"
            )),
            true
        ],
        [
            "w4d-r3-m1-modmax-c64-ok",
            al_pairp(xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_mod("1152921504606846975", Qmax, QmaxTail), Cps2k, "i64")),
            true
        ],
        [
            "w4d-r3-m1-mod7-shlsub-k2-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod(
                    "7",
                    (Q7 ++ "(= (mk i64) (l.shl q (i 2))) (= (qd i64) (l.sub mk q))"),
                    Gtail
                ),
                Cps2k,
                "i64"
            ),
            nil
        ],
        [
            "w4d-r3-m1-mod7-shladd-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod(
                    "7",
                    (Q7 ++ "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add mk q))"),
                    Gtail
                ),
                Cps2k,
                "i64"
            ),
            nil
        ],
        [
            "w4d-r3-m1-mod7-shlsub-s0-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod(
                    "7",
                    (Q7 ++ "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk s0))"),
                    Gtail
                ),
                Cps2k,
                "i64"
            ),
            nil
        ],
        [
            "w4d-r3-m1-mod7-subswap-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod(
                    "7",
                    (Q7 ++ "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub q mk))"),
                    Gtail
                ),
                Cps2k,
                "i64"
            ),
            nil
        ],
        [
            "w4d-r3-m1-mod9-shlsub-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod(
                    "9",
                    (Q9 ++ "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk q))"),
                    Gtail
                ),
                Cps2k,
                "i64"
            ),
            nil
        ],
        [
            "w4d-r3-l1-gm-1e9-canon-ok",
            al_pairp(xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_1e9("1237940039285380275", "26"), Cps2k, "i64")),
            true
        ],
        [
            "w4d-r3-l1-gm-1e9-m-minus1-declines",
            xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_1e9("1237940039285380274", "26"), Cps2k, "i64"),
            nil
        ],
        [
            "w4d-r3-l1-gm-1e9-m-plus1-declines",
            xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_1e9("1237940039285380276", "26"), Cps2k, "i64"),
            nil
        ],
        [
            "w4d-r3-l1-gm-1e9-s-minus1-declines",
            xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_1e9("1237940039285380275", "25"), Cps2k, "i64"),
            nil
        ],
        [
            "w4d-r3-l1-gm-1e9-s-plus1-declines",
            xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_1e9("1237940039285380275", "27"), Cps2k, "i64"),
            nil
        ],
        [
            "w4d-r3-l1-gm-neg-add-ok",
            al_pairp(xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_neg("(= (v1 i64) (l.add hh s0)) (= (sh i64) (l.sar v1 (i 19)))"),
                Cps2k,
                "i64"
            )),
            true
        ],
        [
            "w4d-r3-l1-gm-neg-noadd-declines",
            xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_neg("(= (sh i64) (l.sar hh (i 19)))"), Cps2k, "i64"),
            nil
        ]
    ].

%% Wave 4D path-sensitive `l.select` `'bot` propagation and R5/R5u64 signed `rp` provenance preservation regressions.
xa_be_leaf_stc_w4d_sel_rp_cases() ->
    SelPfx = ("(air-module m (func f ((a val) (b val)) -> (val)" ++ " (block e ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" ++ "  (= (c0 b1) (l.ge wa (i 0))) (br c0 e1 bad))" ++ " (block e1 () (= (c1 b1) (l.le wa (i 800))) (br c1 e2 bad))" ++ " (block e2 () (= (c2 b1) (l.ge wb (i 0))) (br c2 e3 bad))" ++ " (block e3 () (= (c3 b1) (l.le wb (i 800))) (br c3 e4 bad))" ++ " (block e4 () (= (z i64) (l.sub wa (i 160))) (= (cz b1) (l.ge z (i 0))) (br cz ok bad))" ++ " (block bad () (= (zz val) (h.const (i 0))) (ret zz))"),
    SelFw = (SelPfx ++ " (block ok () (= (zf val) (l.fix.word z) (attr tag0 t)) (= (cs b1) (l.lt wa (i 80)))" ++ "  (= (sr val) (l.select cs zf b)) (ret sr))))"),
    SelShl = (SelPfx ++ " (block ok () (= (y i64) (l.shl z (i 1))) (= (cs b1) (l.lt wa (i 80)))" ++ "  (= (sr i64) (l.select cs y wb)) (= (sv val) (l.fix.word sr)) (ret sv))))"),
    SelAdd = (SelPfx ++ " (block ok () (= (y i64) (l.add z wb)) (= (cs b1) (l.lt wa (i 80)))" ++ "  (= (sr i64) (l.select cs y wb)) (= (sv val) (l.fix.word sr)) (ret sv))))"),
    Afw = xa_be_leaf_st_an(SelFw, [["a" | "tagged-61-signed"], ["b" | "tagged-61-signed"]]),
    Ashl = xa_be_leaf_st_an(SelShl, [["a" | "tagged-61-signed"], ["b" | "tagged-61-signed"]]),
    Aadd = xa_be_leaf_st_an(SelAdd, [["a" | "tagged-61-signed"], ["b" | "tagged-61-signed"]]),
    RpRet = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))" ++ " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) w))" ++ "  (ret bv))))"),
    RpMod = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))" ++ " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (d val) (h.const (i 7))) (= (wd i64) (l.val.bits d))" ++ "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) w)) (= (w0 i64) (l.val.bits bv))" ++ "  (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))" ++ " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3)))" ++ "  (= (rm i64) (l.srem s0 s1)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" ++ " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))" ++ " (block mjn ((mr val)) (ret mr))))"),
    RefR5 = begin
        R0 = xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(RpRet, ""), [["x" | "i64"]], "u64", #{}),
        al_put(R0, "rp", al_put(maps:get("rp", R0, nil), "w", signed))
    end,
    RefM = begin
        R0_1 = xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(RpMod, ""), [["x" | "i64"]], "u64", #{}),
        al_put(R0_1, "rp", al_put(maps:get("rp", R0_1, nil), "w", signed))
    end,
    ResM = xa_be_leaf_rw_r5u64(RefM),
    [
        ["w4d-sel-bot-fixword-exact-live-arm", xa_be_leaf_st_av(Afw, "ok", "sr"), [0, 800, true]],
        ["w4d-sel-bot-shl-exact-live-arm", xa_be_leaf_st_av(Ashl, "ok", "sr"), [0, 800, true]],
        ["w4d-sel-bot-add-exact-live-arm", xa_be_leaf_st_av(Aadd, "ok", "sr"), [0, 800, true]],
        ["w4d-r5-signed-rp-conflict-declines", xa_be_leaf_rw_r5(RefR5, "e"), fail],
        ["w4d-r5u64-signed-rp-ret-conflict-declines", xa_be_leaf_rw_r5u64(RefR5), fail],
        [
            "w4d-r5u64-signed-rp-nonret-preserves-signed",
            ((not (ResM =:= fail)) andalso (maps:get("w", maps:get("rp", ResM, nil), nil) =:= signed)),
            true
        ]
    ].

%% Wave 4E IV unit and adversarial tests: 4-corner `l.mul`, strength-reduced `3*x`, exact 64-bit `l.and`, rule (g)
%% loop-invariant `val` step and bounded loop-body accumulator, and 0-threshold widening.
xa_be_leaf_stc_w4e_iv_cases() ->
    A1 = xa_be_leaf_iv_norm(-10, 20, 0, 18446744073709551615, nil),
    B1 = xa_be_leaf_iv_norm(3, 5, 3, 5, nil),
    M1 = xa_be_leaf_iv_mul(A1, B1, [var, "a"], [var, "b"]),
    Abig = xa_be_leaf_iv_norm(0, 4294967296, 0, 4294967296, nil),
    Mbig = xa_be_leaf_iv_mul(Abig, Abig, [var, "a"], [var, "b"]),
    U1 = xa_be_leaf_iv_uand(10344, 248),
    U2 = xa_be_leaf_iv_uand(18446744073709551615, 248),
    SrSrc = ("(air-module m (func f ((w val)) -> (val)" ++ " (block entry ((w val)) (= (wb i64) (l.val.bits w)) (= (c0 b1) (l.gt wb (i 0))) (br c0 b1 bad))" ++ " (block b1 () (= (c1 b1) (l.le wb (i 8000))) (br c1 b2 bad))" ++ " (block b2 () (= (s1 i64) (l.shl wb (i 1))) (= (s3 i64) (l.add s1 wb)) (= (fw val) (l.fix.word s3)) (ret fw))" ++ " (block bad () (ret w))))"),
    SrAn = xa_be_leaf_iv_analyze(
        xa_be_leaf_st_fn(SrSrc, ""),
        al_put(#{}, "w", xa_be_leaf_iv_seed("tagged-61-signed"))
    ),
    SrAv = xa_be_leaf_rw_av(SrAn, "b2", [var, "s3"]),
    GSrc = ("(air-module m (func f ((w val) (d val)) -> (val)" ++ " (block entry ((w val) (d val)) (= (ww i64) (l.val.bits w)) (= (dw i64) (l.val.bits d))" ++ "  (= (c0 b1) (l.ge ww (i 8))) (br c0 b1 bad))" ++ " (block b1 () (= (c1 b1) (l.le ww (i 8000))) (br c1 b2 bad))" ++ " (block b2 () (= (c2 b1) (l.ge dw (i 8))) (br c2 b3 bad))" ++ " (block b3 () (= (c3 b1) (l.le dw (i 64))) (br c3 b4 bad))" ++ " (block b4 () (= (z0 val) (l.fix.word (i 0))) (jump lh z0 z0))" ++ " (block lh ((i val) (rb val)) (= (iw i64) (l.val.bits i)) (= (cl b1) (l.lt iw dw)) (br cl body done))" ++ " (block body () (= (rw i64) (l.val.bits rb)) (= (rn i64) (l.add rw ww)) (= (rb1 val) (l.fix.word rn))" ++ "  (= (in i64) (l.add iw (i 8))) (= (i1 val) (l.fix.word in)) (jump lh i1 rb1))" ++ " (block done () (ret rb)) (block bad () (ret w))))"),
    GAn = xa_be_leaf_iv_analyze(
        xa_be_leaf_st_fn(GSrc, ""),
        al_put(al_put(#{}, "w", xa_be_leaf_iv_seed("tagged-61-signed")), "d", xa_be_leaf_iv_seed("tagged-61-signed"))
    ),
    GAv = xa_be_leaf_rw_av(GAn, "body", [var, "rb"]),
    [
        ["w4e-iv-mul-4corner-lo", xa_be_leaf_iv_lo(M1), -50],
        ["w4e-iv-mul-4corner-hi", xa_be_leaf_iv_hi(M1), 100],
        ["w4e-iv-mul-overflow-top", xa_be_leaf_iv_hi(Mbig), xa_be_leaf_iv_smax()],
        ["w4e-iv-uand-struct-hdr", U1, 104],
        ["w4e-iv-uand-u64max", U2, 248],
        ["w4e-iv-sr-lin-3x-lo", xa_be_leaf_iv_lo(SrAv), 24],
        ["w4e-iv-sr-lin-3x-hi", xa_be_leaf_iv_hi(SrAv), 24000],
        ["w4e-iv-rule-g-inv-val-lo", xa_be_leaf_iv_lo(GAv), 0],
        ["w4e-iv-rule-g-inv-val-hi", (xa_be_leaf_iv_hi(GAv) =< 64000), true]
    ].

%% Wave 4E AIR rewrite unit and adversarial tests: R3-eq ret-select, R7b nested select, R5s struct/pair SRA, R8nc
%% profitability, and R9g guarded division W2 injection.
xa_be_leaf_stc_w4e_rw_cases() ->
    R5sOk = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ " (block entry ((x val))" ++ "  (= (s val) (h.const (sym __struct_demo/pair2)))" ++ "  (= (p ptr) (l.alloc (i 40) (i 10344)))" ++ "  (l.store (type i64) p (i 8) (i 3))" ++ "  (l.store (type val) p (i 16) s)" ++ "  (l.store (type val) p (i 24) x)" ++ "  (l.store (type val) p (i 32) x)" ++ "  (= (b val) (l.tag p (i 5)))" ++ "  (= (h i64) (l.load (type i64) b (i -5)))" ++ "  (= (hm i64) (l.and h (i 248)))" ++ "  (= (hc b1) (l.eq hm (i 104)))" ++ "  (br hc ok err))" ++ " (block ok () (= (v val) (l.load (type val) b (i 19))) (ret v))" ++ " (block err () (trap (sym type)))))"),
    R5sEsc = ("(air-module m (func f ((x val) (dst val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ " (block entry ((x val) (dst val))" ++ "  (= (p ptr) (l.alloc (i 24) (i 6152)))" ++ "  (l.store (type val) p (i 8) x)" ++ "  (l.store (type val) p (i 16) dst)" ++ "  (= (b val) (l.tag p (i 1)))" ++ "  (= (r val) (call.rt (sym rt_b_cons) b dst))" ++ "  (ret r))))"),
    R9gSrc = ("(air-module m (func f ((a val) (b val)) -> (val) (attrs (effects trap div noreturn))" ++ " (block entry ((a val) (b val))" ++ "  (= (aw i64) (l.val.bits a)) (= (bw i64) (l.val.bits b))" ++ "  (= (au i64) (l.sar aw (i 3))) (= (bu i64) (l.sar bw (i 3)))" ++ "  (= (q i64) (l.sdiv au bu))" ++ "  (= (qs i64) (l.shl q (i 3))) (= (rv val) (l.fix.word qs)) (ret rv))))"),
    R8ncStub = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))" ++ " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 0))) (br c e1 b1))" ++ " (block e1 () (= (v1 val) (h.const (i -1))) (jump jn v1))" ++ " (block b1 () (= (c2 b1) (l.gt w (i 80))) (br c2 e2 slow))" ++ " (block e2 () (= (v2 val) (h.const (i -2))) (jump jn v2))" ++ " (block slow () (= (s val) (call.rt (sym rt_ffi_read_str) x x) (cap ffi)) (ret s))" ++ " (block jn ((rv val)) (ret rv))))"),
    R8ncGood = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))" ++ " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.le w (i 80))) (br c fast slow))" ++ " (block fast () (= (r val) (l.fix.word w)) (ret r))" ++ " (block slow () (= (s val) (call.rt (sym rt_ffi_read_str) x x) (cap ffi)) (ret s))))"),
    R7bNest = ("(air-module m (func f ((a val) (b val)) -> (val)" ++ " (block entry ((a val) (b val))" ++ "  (= (aw i64) (l.val.bits a)) (= (bw i64) (l.val.bits b))" ++ "  (= (c1 b1) (l.eq aw (i 8))) (= (c2 b1) (l.eq bw (i 8)))" ++ "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))" ++ "  (= (s1 val) (l.select c1 vt vn)) (= (w1 i64) (l.val.bits s1))" ++ "  (= (s2 i64) (l.select c2 w1 (i 7)))" ++ "  (= (c3 b1) (l.ne s2 (i 7)))" ++ "  (= (r i64) (l.select c3 (i 8) (i 0))) (= (rv val) (l.fix.word r)) (ret rv))))"),
    R7bSib = ("(air-module m (func f ((x val)) -> (val)" ++ " (block entry ((x val)) (= (xw i64) (l.val.bits x))" ++ "  (= (c b1) (l.eq xw (i 8))) (= (d b1) (l.eq xw (i 16)))" ++ "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))" ++ "  (= (sel val) (l.select c vt vn)) (= (sw i64) (l.val.bits sel))" ++ "  (= (sib i64) (l.select d (i 15) (i 7)))" ++ "  (= (out i64) (l.select c sw sib)) (= (test b1) (l.ne out (i 7)))" ++ "  (= (rv val) (l.select test vt vn)) (ret rv))))"),
    R7bSibRw = xa_be_leaf_rw_r7b(xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(R7bSib, ""), [["x" | "i64"]], "bool", #{})),
    R7bSibShr = ("(air-module m (func f ((x val)) -> (val)" ++ " (block entry ((x val)) (= (xw i64) (l.val.bits x))" ++ "  (= (c b1) (l.eq xw (i 8))) (= (d b1) (l.eq xw (i 16)))" ++ "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))" ++ "  (= (sel val) (l.select c vt vn)) (= (sw i64) (l.val.bits sel))" ++ "  (= (sib i64) (l.select d (i 15) (i 7)))" ++ "  (= (ext b1) (l.eq sib (i 15)))" ++ "  (= (out i64) (l.select c sw sib)) (= (test b1) (l.ne out (i 7)))" ++ "  (= (rv val) (l.select test vt vn)) (ret rv))))"),
    R7bSibShrRef = xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(R7bSibShr, ""), [["x" | "i64"]], "bool", #{}),
    R5sBadHdr = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ " (block entry ((x val)) (= (p ptr) (l.alloc (i 24) (i 6160)))" ++ "  (l.store (type val) p (i 8) x) (l.store (type val) p (i 16) x)" ++ "  (= (b val) (l.tag p (i 5))) (= (v val) (l.load (type val) b (i 3))) (ret v))))"),
    R5uRef = xa_be_leaf_rw_of_fn_ex(
        xa_be_leaf_st_fn(
            ("(air-module m (func f ((a val) (b val)) -> (val)" ++ " (block entry ((a val) (b val))" ++ "  (= (neg val) (h.const -4611686018427387904))" ++ "  (= (pos val) (h.const 18446744073709551615))" ++ "  (jump jn neg))" ++ " (block jn ((p val)) (ret p))))"),
            ""
        ),
        [["a" | "i64"], ["b" | "i64"]],
        "i64",
        #{}
    ),
    R5uCm = al_put(al_put(#{}, "a", s), "b", u),
    IvMixF = xa_be_leaf_st_fn(
        ("(air-module m (func f ((side b1) (d i64)) -> (i64)" ++ " (block entry ((side b1) (d i64)) (jump h (i 0) (i 0)))" ++ " (block h ((i i64) (q i64)) (= (c b1) (l.lt i (i 4))) (br c body done))" ++ " (block body () (br side a b))" ++ " (block a () (= (i1 i64) (l.add i (i 1))) (= (q1 i64) (l.add q d)) (jump h i1 q1))" ++ " (block b () (= (d2 i64) (l.and i (i 1))) (= (i2 i64) (l.add i (i 1))) (= (q2 i64) (l.add q d2)) (jump h i2 q2))" ++ " (block done () (ret q))))"),
        ""
    ),
    IvMixCfg = xa_be_leaf_iv_cfg(IvMixF),
    IvMixRpo = xa_be_leaf_iv_rpo(IvMixCfg),
    IvMixIdom = xa_be_leaf_iv_idom(IvMixCfg, IvMixRpo, xa_be_leaf_iv_rpo_pos(IvMixRpo, 0, #{})),
    IvMixLoops = xa_be_leaf_iv_loops(IvMixCfg, IvMixRpo, IvMixIdom, #{}),
    IvMixGs = maps:get("g", maps:get(maps:get("h", maps:get("bidx", IvMixCfg, nil), nil), IvMixLoops, nil), nil),
    IvMixPs = al_cdr(al_nth(2, al_car(IvMixGs))),
    [
        ["w4e-r5s-struct-sra-ok", al_pairp(xa_be_leaf_st_unify(R5sOk, [["x" | "i64"]], "i64")), true],
        [
            "w4e-r5s-escaping-alloc-declines",
            xa_be_leaf_st_unify(R5sEsc, [["x" | "i64"], ["dst" | "i64"]], "i64"),
            nil
        ],
        [
            "w4e-r5s-bad-hdr-declines",
            xa_be_leaf_rw_r5s(
                xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(R5sBadHdr, ""), [["x" | "i64"]], "i64", #{}),
                "p"
            ),
            fail
        ],
        [
            "w4e-r9g-unwitnessed-sdiv-ok",
            al_pairp(xa_be_leaf_st_unify(R9gSrc, [["a" | "i64"], ["b" | "i64"]], "i64")),
            true
        ],
        ["w4e-r8nc-neg-phi-stub-declines", xa_be_leaf_st_unify(R8ncStub, [["x" | "i64"]], "i64"), nil],
        ["w4e-r8nc-good-fastpath-ok", al_pairp(xa_be_leaf_st_unify(R8ncGood, [["x" | "i64"]], "i64")), true],
        [
            "w4e-r7b-nested-select-ok",
            al_pairp(xa_be_leaf_st_unify(R7bNest, [["a" | "i64"], ["b" | "i64"]], "i64")),
            true
        ],
        [
            "w4e-r7b-sib-sel-rewrites-arms-to-01",
            xa_air_inst_args(xa_be_leaf_rw_dinst(R7bSibRw, "sib")),
            [[var, "d"], ['imm-i', 1], ['imm-i', 0]]
        ],
        [
            "w4e-r7b-sib-multiuse-declines",
            xa_be_leaf_rw_bool_sel_op_p(R7bSibShrRef, ["sel"], [var, "sib"], "sw"),
            nil
        ],
        [
            "w4e-r5u64a-jpreds-s-into-u-declines",
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(R5uRef, [["entry", jump, [[var, "a"]]]], #{}, R5uCm, u),
            nil
        ],
        [
            "w4e-r5u64a-jpreds-u-into-s-declines",
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(R5uRef, [["entry", jump, [[var, "b"]]]], #{}, R5uCm, s),
            nil
        ],
        [
            "w4e-r5u64a-jpreds-neg-bigint-into-u-declines",
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(R5uRef, [["entry", jump, [[var, "neg"]]]], #{}, R5uCm, u),
            nil
        ],
        [
            "w4e-r5u64a-jpreds-uconst-into-s-declines",
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(R5uRef, [["entry", jump, [[var, "pos"]]]], #{}, R5uCm, s),
            nil
        ],
        [
            "w4e-r5u64a-jpreds-same-sort-ok",
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(R5uRef, [["entry", jump, [[var, "b"]]]], #{}, R5uCm, u),
            true
        ],
        [
            "w4e-iv-ruleg-mixed-latch-distinct-ids",
            (not (al_car(al_nth(0, IvMixPs)) =:= al_car(al_nth(1, IvMixPs)))),
            true
        ]
    ].

%% Wave 4E MIR verifier unit and adversarial tests: coinductive loop-invariant wwalk/zwalk, private spill-slot wwalk,
%% rax dividend-load exemption in b1, peephole-inverted `je` fallthrough in sdiv-ex, op 142 private immediate spill,
%% and 16B leaf fast-entry alignment.
xa_be_leaf_stc_w4e_mir_cases() ->
    Wits = [["d1", w2]],
    WitsS = [["d1", w2 | true]],
    LoopOk = [
        [0, ".L0"],
        [28, 12, 12],
        [5, "e", ".Lb"],
        [0, ".Lh"],
        [1, 11, 12],
        [4, 0, -1],
        [163, 2, 2],
        [65, 11, ['xa-div', "d1", [imm | 18446744073709551615], [gpr | 12]]],
        [5, "ne", ".Lh"],
        [21],
        [0, ".Lb"],
        [21]
    ],
    LoopBad = [
        [0, ".L0"],
        [28, 12, 12],
        [5, "e", ".Lb"],
        [0, ".Lh"],
        [1, 11, 12],
        [4, 0, -1],
        [163, 2, 2],
        [65, 11, ['xa-div', "d1", [imm | 18446744073709551615], [gpr | 12]]],
        [12, 12, 1],
        [28, 8, 8],
        [5, "ne", ".Lh"],
        [21],
        [0, ".Lb"],
        [21]
    ],
    RaxOk = [
        [0, ".L0"],
        [28, 0, 0],
        [5, "e", ".Lb"],
        [1, 11, 0],
        [4, 0, -1],
        [163, 2, 2],
        [65, 11, ['xa-div', "d1", [imm | 18446744073709551615], [gpr | 0]]],
        [21],
        [0, ".Lb"],
        [21]
    ],
    JeOk = [
        [0, ".L0"],
        [28, 8, 8],
        [5, "e", ".Lb"],
        [1, 0, 7],
        [1, 2, 8],
        [1, 11, 2],
        [10, 2, -1],
        [5, "ne", ".Lok"],
        [4, 2, -9223372036854775808],
        [22, 0, 2],
        [5, "e", ".Lovf"],
        [0, ".Lok"],
        [52],
        [66, 11, ['xa-div', "d1", [gpr | 0], [gpr | 2]]],
        [21],
        [0, ".Lovf"],
        [21],
        [0, ".Lb"],
        [21]
    ],
    JeBad = [
        [0, ".L0"],
        [28, 8, 8],
        [5, "e", ".Lb"],
        [1, 0, 7],
        [1, 2, 8],
        [1, 11, 2],
        [10, 2, -1],
        [5, "ne", ".Lok"],
        [4, 2, 0],
        [22, 0, 2],
        [5, "e", ".Lovf"],
        [0, ".Lok"],
        [52],
        [66, 11, ['xa-div', "d1", [gpr | 0], [gpr | 2]]],
        [21],
        [0, ".Lovf"],
        [21],
        [0, ".Lb"],
        [21]
    ],
    SpOk = [
        [0, ".L0"],
        [28, 7, 7],
        [5, "e", ".Lb"],
        [3, 5, -16, 7],
        [2, 11, 5, -16],
        [4, 0, 10],
        [163, 2, 2],
        [65, 11, ['xa-div', "d1", [imm | 10], [mem | -16]]],
        [21],
        [0, ".Lb"],
        [21]
    ],
    SpBad = [
        [0, ".L0"],
        [28, 7, 7],
        [5, "e", ".Lb"],
        [3, 5, -16, 7],
        [142, 5, -16, 0],
        [2, 11, 5, -16],
        [4, 0, 10],
        [163, 2, 2],
        [65, 11, ['xa-div', "d1", [imm | 10], [mem | -16]]],
        [21],
        [0, ".Lb"],
        [21]
    ],
    Mo = al_vec([nil, -48, -8, nil]),
    [
        ["w4e-mir-loop-inv-wwalk-ok", xa_be_x64_leaf_div_ok_p(LoopOk, Wits, nil), true],
        ["w4e-mir-loop-mutated-wwalk-rejects", xa_be_x64_leaf_div_ok_p(LoopBad, Wits, nil), nil],
        ["w4e-mir-rax-divisor-b1-ok", xa_be_x64_leaf_div_ok_p(RaxOk, Wits, nil), true],
        ["w4e-mir-sdiv-je-fallthrough-ok", xa_be_x64_leaf_div_ok_p(JeOk, Wits, nil), true],
        ["w4e-mir-sdiv-je-wrong-imm-rejects", xa_be_x64_leaf_div_ok_p(JeBad, Wits, nil), nil],
        ["w4e-mir-spill-slot-wwalk-ok", xa_be_x64_leaf_div_ok_p(SpOk, Wits, nil), true],
        ["w4e-mir-spill-slot-clobbered-rejects", xa_be_x64_leaf_div_ok_p(SpBad, Wits, nil), nil],
        ["w4e-mir-op142-priv-spill-ok", xa_be_x64_leaf_spill_p([142, 5, -40, 800], Mo), true],
        ["w4e-mir-op142-pos-slot-rejects", xa_be_x64_leaf_spill_p([142, 5, 16, 800], Mo), nil],
        ["w4e-mir-op142-pre-ok", xa_be_x64_leaf_pre_ins_ex_p([142, 5, -40, 800], -48, -8), true],
        [
            "w4e-mir-op142-remap-ok",
            xa_be_x64_leaf_remap_spills([[142, 5, -40, 800]], -16, nil),
            [[142, 5, -56, 800]]
        ],
        [
            "w4e-mir-zwalk-sar-loop-ok",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 7, 7],
                    [5, "e", ".Lb"],
                    [0, ".Lh"],
                    [1, 11, 7],
                    [36, 11, 3],
                    [4, 0, -1],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "d1", [imm | 18446744073709551615], [gpr | 11]]],
                    [11, 7, 16],
                    [5, "ne", ".Lh"],
                    [21],
                    [0, ".Lb"],
                    [21]
                ],
                WitsS,
                [7]
            ),
            true
        ],
        [
            "w4e-mir-zwalk-sar-loop-unaligned-rejects",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 7, 7],
                    [5, "e", ".Lb"],
                    [0, ".Lh"],
                    [1, 11, 7],
                    [36, 11, 3],
                    [4, 0, -1],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "d1", [imm | 18446744073709551615], [gpr | 11]]],
                    [11, 7, 1],
                    [5, "ne", ".Lh"],
                    [21],
                    [0, ".Lb"],
                    [21]
                ],
                WitsS,
                [7]
            ),
            nil
        ],
        [
            "w4e-a64-slot-partial-overlap-detected",
            xa_be_a64_leaf_slot_written_p(['stur-x', 0, 29, -20], -16),
            true
        ],
        [
            "w4e-a64-slot-disjoint-not-written",
            xa_be_a64_leaf_slot_written_p(['stur-x', 0, 29, -24], -16),
            nil
        ]
    ].

%% Part C self-test entry: "OK <n>" or raises.
xa_be_leaf_partc_selftest() ->
    ("OK " ++ al_str(xa_be_leaf_st_loop(
    "xa-be-leaf-partc-selftest",
    xa_append_fast(
        xa_be_leaf_stc_xmm_cases(),
        xa_append_fast(
            xa_be_leaf_stc_meta_cases(),
            xa_append_fast(
                xa_be_leaf_stc_replay_cases(),
                xa_append_fast(
                    xa_be_leaf_stc_t9_cases(),
                    xa_append_fast(
                        xa_be_leaf_stc_t15b_cases(),
                        xa_append_fast(
                            xa_be_leaf_stc_w4a2_b0_cases(),
                            xa_append_fast(
                                xa_be_leaf_stc_w4a2_sp_cases(),
                                xa_append_fast(
                                    xa_be_leaf_stc_w4a2_r2_cases(),
                                    xa_append_fast(
                                        xa_be_leaf_stc_csh_cases(),
                                        xa_append_fast(
                                            xa_be_leaf_stc_w4a3_cls_cases(),
                                            xa_append_fast(
                                                xa_be_leaf_stc_w4a3_mir_cases(),
                                                xa_append_fast(
                                                    xa_be_leaf_stc_w4a3_r2_cases(),
                                                    xa_append_fast(
                                                        xa_be_leaf_stc_w4a3_r3_asm_cases(),
                                                        xa_append_fast(
                                                            xa_be_leaf_stc_w4a3_r3_mir_cases(),
                                                            xa_append_fast(
                                                                xa_be_leaf_stc_w4a3_r4_asm_cases(),
                                                                xa_append_fast(
                                                                    xa_be_leaf_stc_w4c_air_cases(),
                                                                    xa_append_fast(
                                                                        xa_be_leaf_stc_w4c_mir_cases(),
                                                                        xa_append_fast(
                                                                            xa_be_leaf_stc_w4d_air_cases(),
                                                                            xa_append_fast(
                                                                                xa_be_leaf_stc_w4d_iv_cases(),
                                                                                xa_append_fast(
                                                                                    xa_be_leaf_stc_w4d_r2_iv_cases(),
                                                                                    xa_append_fast(
                                                                                        xa_be_leaf_stc_w4d_r2_rw_cases(),
                                                                                        xa_append_fast(
                                                                                            xa_be_leaf_stc_w4d_sel_rp_cases(),
                                                                                            xa_append_fast(
                                                                                                xa_be_leaf_stc_w4e_iv_cases(),
                                                                                                xa_append_fast(xa_be_leaf_stc_w4e_rw_cases(), xa_be_leaf_stc_w4e_mir_cases())
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    ),
    0
))).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_vec(Xs) -> {al_vec, Xs}.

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

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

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

