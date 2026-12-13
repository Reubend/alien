% [Alien pure view (erlang) | 56 fns, 0 structs | 6 effectful]
-module(alien_mod).
-export([xa_be_leaf_fx_f64wide/0, xa_be_leaf_stc_w64_mir/2, xa_be_leaf_stc_ffff/0, xa_be_leaf_stc_max_xmm/1, xa_be_leaf_stc_max/2, xa_be_leaf_stc_w64_tier/2, xa_be_leaf_stc_xmm_cases/0, xa_be_leaf_stc_recs/0, xa_be_leaf_stc_poke/3, xa_be_leaf_stc_meta_cases/0, xa_be_leaf_stc_a64_words/1, xa_be_leaf_stc_words_rev/2, xa_be_leaf_stc_bundle/1, xa_be_leaf_stc_macho_shape/1, xa_be_leaf_stc_macho_payload/0, xa_be_leaf_st_replay_file/4, xa_be_leaf_fx_f64addraw/0, xa_be_leaf_stc_addraw/0, xa_be_leaf_stc_replay_cases/0, xa_be_leaf_stc_hb/4, xa_be_leaf_stc_ir/3, xa_be_leaf_stc_hb_kind/1, xa_be_leaf_st_write_bundle/2, xa_be_leaf_fx_sdivu/1, xa_be_leaf_stc_t9_cases/0, xa_be_leaf_st_write_t9/2, xa_be_leaf_stc_t9_fast/3, xa_be_leaf_fx_u64inc/1, xa_be_leaf_stc_t15b_cases/0, xa_be_leaf_st_obj_cli_short_catch/0, xa_be_leaf_stc_mod_unify/4, xa_be_leaf_stc_fm/2, xa_be_leaf_stc_mod_splice/2, xa_be_leaf_fx_r2z/2, xa_be_leaf_fx_gm/1, xa_be_leaf_fx_vsh/1, xa_be_leaf_fx_r7b_join/0, xa_be_leaf_fx_r7b_eq/0, xa_be_leaf_fx_r11bj/0, xa_be_leaf_fx_r3w/4, xa_be_leaf_fx_r3w_u64be/0, xa_be_leaf_stc_w4a2_b0_cases/0, xa_be_leaf_fx_diamond_dag/2, xa_be_leaf_stc_w4a2_sp_cases/0, xa_be_leaf_fx_fixw/3, xa_be_leaf_fx_fixw_var/2, xa_be_leaf_stc_ret_imm/1, xa_be_leaf_stc_ret_imm_b/4, xa_be_leaf_fx_dead_calls/1, xa_be_leaf_fx_dead_calls_loop/3, xa_be_leaf_stc_w4a2_r2_cases/0, xa_be_leaf_st_write_fixw/2, xa_be_leaf_stc_fixw_fast/3, xa_be_leaf_st_write_fill/2, xa_be_leaf_stc_csh_cases/0, xa_be_leaf_partc_selftest/0]).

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
%% R5 / R6), keep the division with `(attr nz t)` and one `(trap "leaf_bail")`, and select Tier 2 on x86-64 SysV and
%% AArch64 (Win64 declines its Tier-2 outcome until the live RtlVirtualUnwind gate).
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
        ["t9-srem-a64-tier2", xa_be_leaf_st_a64_tier(R, Uu, "u64"), 2]
    ].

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
                                xa_append_fast(xa_be_leaf_stc_w4a2_r2_cases(), xa_be_leaf_stc_csh_cases())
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

