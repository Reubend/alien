% [Alien pure view (erlang) | 36 fns, 0 structs | 1 effectful]
-module(alien_mod).
-export([xa_be_leaf_st_has_ins_p/2, xa_be_leaf_st_x64_tier/4, xa_be_leaf_st_a64_tier/3, xa_be_leaf_st_a64_mir/3, xa_be_leaf_st_dbg_x64/6, xa_be_leaf_st_ctx_cases/0, xa_be_leaf_st_tier_cases/0, xa_be_leaf_st_desc_cases/0, xa_be_leaf_st_frameless_cs_bad/0, xa_be_leaf_st_mir_cases/0, xa_be_leaf_st_flag_cases/0, xa_be_leaf_st_prefix_ok/2, xa_be_leaf_st_prefix_cases/0, xa_be_leaf_st_sdiv_body/1, xa_be_leaf_st_x64_div/1, xa_be_leaf_st_a64_div/1, xa_be_leaf_st_x64_w1/2, xa_be_leaf_st_a64_w1/2, xa_be_leaf_st_div_r2_cases/0, xa_be_leaf_st_div_r3_cases/0, xa_be_leaf_st_r5_a/1, xa_be_leaf_st_r5_loop/1, xa_be_leaf_st_r4_udiv/1, xa_be_leaf_st_r4_sdiv/2, xa_be_leaf_st_x64_drv/2, xa_be_leaf_st_tagged_p/1, xa_be_leaf_st_subst_tag/2, xa_be_leaf_st_subst_tag_acc/3, xa_be_leaf_st_div_cases/0, xa_be_leaf_st_misc_cases/0, xa_be_leaf_st_take/2, xa_be_leaf_st_take_acc/3, xa_be_leaf_st_rep/3, xa_be_leaf_st_cap_cases/0, xa_be_leaf_st_spill142_cases/0, xa_be_leaf_backend_selftest/0]).

%% True when instruction ins occurs in the list xs.
xa_be_leaf_st_has_ins_p(Xs, Ins) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= Ins) of
            true -> true;
            false -> xa_be_leaf_st_has_ins_p(al_cdr(Xs), Ins)
        end
    end.

%% Unify fixture src and run the x86-64 clone with every independent check, volatile target (Win64 when win64-p):
%% the tier (1 or 2), or 0 when declined.
xa_be_leaf_st_x64_tier(Src, Cps, Cret, Win64P) ->
    U = xa_be_leaf_unify(xa_be_leaf_st_fn(Src, ""), Cps, Cret),
    case (U =:= nil orelse U =:= []) of
        true -> -1;
        false ->
            Tags = al_nth(3, U),
            Tl = xa_be_leaf_ub_tag_list(xa_air_fn_params(xa_be_leaf_st_fn(Src, "")), Tags),
            Ir = xa_be_x64_leaf_u_compile(
                al_nth(0, U),
                "f",
                "t",
                case al_truthy(Win64P) of
                    true -> xa_be_x64_leaf_ra_tgt_win64();
                    false -> xa_be_x64_leaf_ra_tgt_sysv()
                end,
                nil
            ),
            Fixr = xa_be_x64_leaf_fix_regs_tags(
                xa_be_leaf_entry_params(Cps, Tl),
                case al_truthy(Win64P) of
                    true -> [1, 2, 8, 9];
                    false -> [7, 6, 2, 1, 8, 9]
                end,
                0,
                nil
            ),
            R = xa_be_x64_leaf_u_clone_checked(
                Ir,
                "f",
                "t",
                Fixr,
                Win64P,
                nil,
                xa_be_leaf_mem_ok_p(al_nth(0, U), Tl),
                nil,
                al_nth(4, U)
            ),
            case (R =:= nil orelse R =:= []) of
                true -> 0;
                false -> al_at(R, 1)
            end
    end.

%% Same on AArch64: the tier, 0 when declined, -1 when the unified pipeline declined.
xa_be_leaf_st_a64_tier(Src, Cps, Cret) ->
    U = xa_be_leaf_unify(xa_be_leaf_st_fn(Src, ""), Cps, Cret),
    case (U =:= nil orelse U =:= []) of
        true -> -1;
        false ->
            Tl = xa_be_leaf_ub_tag_list(xa_air_fn_params(xa_be_leaf_st_fn(Src, "")), al_nth(3, U)),
            Rc = xa_be_leaf_count_regs(Cps, 0, 0),
            Ir = xa_be_a64_leaf_u_compile(al_nth(0, U), "f", "t", xa_be_a64_leaf_ra_tgt()),
            R = xa_be_a64_leaf_u_clone_checked(
                Ir,
                "f",
                "t",
                xa_be_a64_leaf_fix_regs(xa_be_leaf_entry_params(Cps, Tl), 0, nil),
                al_car(Rc),
                al_cdr(Rc),
                xa_be_leaf_clone_ret_ty(al_nth(0, U)),
                nil,
                xa_be_leaf_mem_ok_p(al_nth(0, U), Tl),
                al_nth(4, U)
            ),
            case (R =:= nil orelse R =:= []) of
                true -> 0;
                false -> al_at(R, 1)
            end
    end.

%% Compile the unified clone of fixture src for AArch64: the raw MIR list or nil (debug helper).
xa_be_leaf_st_a64_mir(Src, Cps, Cret) ->
    U = xa_be_leaf_unify(xa_be_leaf_st_fn(Src, ""), Cps, Cret),
    case (U =:= nil orelse U =:= []) of
        true -> nil;
        false -> xa_be_a64_leaf_u_compile(al_nth(0, U), "f", "t", xa_be_a64_leaf_ra_tgt())
    end.

%% Debug entry: unify function fname of the AIR-L module text in file path (C params cps, C return cret) and compile
%% its clone for x86-64 (win64-p, cs-p select the RA target): `(lfn-ok mir clone)`.
% !caps: (!fs-ro)
xa_be_leaf_st_dbg_x64(Path, Fname, Cps, Cret, Win64P, CsP) ->
    F = xa_be_leaf_st_fn(read_file(Path), Fname),
    U = xa_be_leaf_unify(F, Cps, Cret),
    case (U =:= nil orelse U =:= []) of
        true -> [nil, nil, nil];
        false ->
            Ir = xa_be_x64_leaf_u_compile(
                al_nth(0, U),
                "f",
                "t",
                case al_truthy(CsP) of
                    true -> xa_be_x64_leaf_ra_tgt_cs(Win64P);
                    false -> case al_truthy(Win64P) of
                        true -> xa_be_x64_leaf_ra_tgt_win64();
                        false -> xa_be_x64_leaf_ra_tgt_sysv()
                    end
                end,
                nil
            ),
            [
                true,
                Ir,
                case (Ir =:= nil orelse Ir =:= []) of
                    true -> nil;
                    false -> xa_be_x64_leaf_clone_u(Ir, "f", "t", nil, Win64P, CsP, nil, true)
                end
            ]
    end.

xa_be_leaf_st_ctx_cases() ->
    F = xa_be_leaf_st_bail_fn(),
    Fm = al_put(#{}, xa_air_fn_name(F), ["f", ""]),
    X = xa_be_x64_compile_fn_ra_sv_td_nhr(
        F,
        Fm,
        xa_be_leaf_ctx_data_map("t", nil),
        xa_cmod_new(),
        nil,
        true,
        xa_be_x64_leaf_ra_tgt_sysv(),
        #{},
        nil,
        nil,
        nil
    ),
    A = xa_be_a64_compile_fn_with_tgt_sv_nhr(
        F,
        Fm,
        xa_be_leaf_ctx_data_map("t", nil),
        xa_cmod_new(),
        nil,
        true,
        xa_be_a64_leaf_ra_tgt(),
        #{},
        nil
    ),
    [
        [
            "x64-ctx-lowers-to-jmp-bail",
            xa_be_leaf_st_has_ins_p(al_nth(0, al_cdr(X)), [7, ".Lleaf_bail_t"]),
            true
        ],
        [
            "a64-ctx-lowers-to-b-bail",
            xa_be_leaf_st_has_ins_p(al_nth(0, al_cdr(A)), [b, ".Lleaf_bail_t"]),
            true
        ],
        ["ctx-of-plain-map", xa_be_leaf_ctx_of(#{}), nil],
        [
            "ctx-of-string-key",
            xa_be_leaf_ctx_of(al_put(#{}, "xa-leaf-clone-ctx", al_vec(['leaf-ctx', "t", ".Lleaf_bail_t", nil]))),
            nil
        ],
        [
            "ctx-of-forged-shape",
            xa_be_leaf_ctx_of(al_put(#{}, 'xa-leaf-clone-ctx', al_vec(['leaf-ctx', "t"]))),
            nil
        ],
        [
            "ctx-of-forged-tag",
            xa_be_leaf_ctx_of(al_put(#{}, 'xa-leaf-clone-ctx', al_vec([other, "t", ".L", nil]))),
            nil
        ],
        ["ctx-of-valid", al_at(xa_be_leaf_ctx_of(xa_be_leaf_ctx_data_map("k", nil)), 2), ".Lleaf_bail_k"],
        [
            "three-symbol-names",
            [xa_be_leaf_fast_lbl("k"), xa_be_leaf_slow_lbl("k"), xa_be_leaf_bail_lbl("k")],
            ["xa_lf_fast_k", "xa_lf_slow_k", ".Lleaf_bail_k"]
        ]
    ].

xa_be_leaf_st_tier_cases() ->
    [
        [
            "x64-pkt-parse-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int", nil),
            1
        ],
        ["x64-add1-tier2", xa_be_leaf_st_x64_tier(xa_be_leaf_fx_add1(), [["x" | "i64"]], "i64", nil), 2],
        [
            "x64-read-u8-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_readu8(), [["p" | "c-ptr"]], "i64", nil),
            1
        ],
        [
            "x64-write-i32-tier2",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_writei32(), [["p" | "c-ptr"], ["v" | "i64"]], "i64", nil),
            2
        ],
        [
            "x64-u64-mix-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_u64mix(), xa_be_leaf_st_uu(), "u64", nil),
            1
        ],
        [
            "x64-win64-pkt-parse-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int", true),
            1
        ],
        [
            "x64-f64add-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_f64add(), xa_be_leaf_st_ff(), "f64", nil),
            1
        ],
        [
            "x64-noop-alloc-declined",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_noop(), [["x" | "i64"]], "i64", nil),
            -1
        ],
        ["a64-pkt-parse-tier1", xa_be_leaf_st_a64_tier(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int"), 1],
        ["a64-add1-tier2", xa_be_leaf_st_a64_tier(xa_be_leaf_fx_add1(), [["x" | "i64"]], "i64"), 2],
        ["a64-read-u8-tier1", xa_be_leaf_st_a64_tier(xa_be_leaf_fx_readu8(), [["p" | "c-ptr"]], "i64"), 1],
        [
            "a64-write-i32-tier2",
            xa_be_leaf_st_a64_tier(xa_be_leaf_fx_writei32(), [["p" | "c-ptr"], ["v" | "i64"]], "i64"),
            2
        ],
        ["a64-u64-mix-tier1", xa_be_leaf_st_a64_tier(xa_be_leaf_fx_u64mix(), xa_be_leaf_st_uu(), "u64"), 1],
        ["a64-f64add-tier1", xa_be_leaf_st_a64_tier(xa_be_leaf_fx_f64add(), xa_be_leaf_st_ff(), "f64"), 1]
    ].

xa_be_leaf_st_desc_cases() ->
    D2 = xa_be_x64_leaf_mk_desc("sysv", [3, 12], true, [[g | 7], [g | 6]], 0),
    D3 = xa_be_x64_leaf_mk_desc("sysv", [3, 12, 13], nil, nil, 16),
    A3 = xa_be_a64_leaf_mk_desc([19, 20, 21], true, [[g | 0], [f | 0]]),
    Bad = xa_be_leaf_st_frameless_cs_bad(),
    [
        ["x64-desc-k2-raw-ok", xa_be_leaf_desc_ok_p(D2, 2), true],
        ["x64-desc-k2-raw-n16", xa_be_leaf_desc_n(D2), 16],
        ["x64-desc-k3-spill-align", (al_wrap((al_wrap((8 * 3)) + xa_be_leaf_desc_n(D3))) band 15), 0],
        ["x64-desc-k3-ok", xa_be_leaf_desc_ok_p(D3, 1), true],
        ["a64-desc-odd-cs-ok", xa_be_leaf_desc_ok_p(A3, 2), true],
        ["a64-desc-odd-cs-n", xa_be_leaf_desc_n(A3), 48],
        [
            "x64-desc-rejects-rbp-cs",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", true, nil, [5], 8, nil), 1),
            nil
        ],
        [
            "x64-desc-rejects-r11-cs",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", true, nil, [11], 8, nil), 1),
            nil
        ],
        [
            "x64-desc-rejects-dup-cs",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", true, nil, [3, 3], 0, nil), 1),
            nil
        ],
        [
            "x64-desc-rejects-misaligned",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", true, nil, [3], 0, nil), 1),
            nil
        ],
        [
            "x64-desc-rejects-save-outside",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", true, true, nil, 16, [[g, 7, -24]]), 2),
            nil
        ],
        [
            "x64-desc-rejects-overlap",
            xa_be_leaf_desc_ok_p(
                xa_be_leaf_mk_desc("x86-64", "sysv", true, true, nil, 16, [[g, 7, -8], [g, 6, -8]]),
                2
            ),
            nil
        ],
        [
            "x64-desc-win64-tier2-cap",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, nil, nil, 4000, nil), 2),
            nil
        ],
        [
            "x64-desc-win64-tier1-4000",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, nil, nil, 4000, nil), 1),
            true
        ],
        [
            "x64-desc-win64-tier2-1024",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, nil, nil, 1024, nil), 2),
            true
        ],
        [
            "x64-desc-win64-tier2-1040",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, nil, nil, 1040, nil), 2),
            nil
        ],
        [
            "x64-desc-win64-tier2-1032-cs1",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, nil, [3], 1032, nil), 2),
            nil
        ],
        [
            "x64-desc-win64-tier1-1040",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, nil, nil, 1040, nil), 1),
            true
        ],
        [
            "x64-desc-win64-tier1-3984",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, nil, nil, 3984, nil), 1),
            true
        ],
        [
            "x64-desc-rejects-4097",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", true, nil, nil, 4112, nil), 1),
            nil
        ],
        [
            "a64-desc-rejects-x18",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("aarch64", "aapcs64", true, nil, [18], 16, nil), 1),
            nil
        ],
        [
            "a64-desc-rejects-x28",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("aarch64", "aapcs64", true, nil, [28], 16, nil), 1),
            nil
        ],
        ["frameless-desc-ok", xa_be_leaf_desc_ok_p(xa_be_leaf_frameless_desc("x86-64", "sysv"), 1), true],
        ["frameless-desc-with-cs-bad", Bad, nil],
        [
            "x64-prologue",
            xa_be_x64_leaf_prologue(D2),
            [[18, 5], [1, 5, 4], [18, 3], [18, 12], [12, 4, 16], [3, 5, -24, 7], [3, 5, -32, 6]]
        ],
        [
            "x64-epilogue-reverse-pops",
            xa_be_x64_leaf_epilogue(D2, [21]),
            [[11, 4, 16], [19, 12], [19, 3], [19, 5], [21]]
        ],
        [
            "x64-bail-stub",
            xa_be_x64_leaf_bail_stub(D2, "k"),
            [
                [0, ".Lleaf_bail_k"],
                [2, 7, 5, -24],
                [2, 6, 5, -32],
                [11, 4, 16],
                [19, 12],
                [19, 3],
                [19, 5],
                [7, "xa_lf_slow_k"]
            ]
        ],
        [
            "a64-prologue-xzr-pair",
            xa_be_a64_leaf_prologue(A3),
            [
                ['stp-pre', 29, 30, 31, -2],
                ['mov-rr', 29, 31],
                ['sub-i', 31, 31, 48],
                ['stp-off', 19, 20, 29, -2],
                ['stp-off', 21, 31, 29, -4],
                ['stur-x', 0, 29, -40],
                ['stur-d', 0, 29, -48]
            ]
        ],
        [
            "a64-epilogue",
            xa_be_a64_leaf_epilogue(A3, [ret]),
            [
                ['ldp-off', 19, 20, 29, -2],
                ['ldp-off', 21, 31, 29, -4],
                ['mov-rr', 31, 29],
                ['ldp-post', 29, 30, 31, 2],
                [ret]
            ]
        ]
    ].

%% A frameless descriptor that nevertheless names a callee-saved register (must be rejected).
xa_be_leaf_st_frameless_cs_bad() ->
    xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", nil, nil, [3], 0, nil), 1).

xa_be_leaf_st_mir_cases() ->
    Lm = al_put(#{}, ".Lx", true),
    Sys = xa_be_x64_leaf_rmask(nil, nil),
    SysCs = xa_be_x64_leaf_rmask(nil, true),
    W64 = xa_be_x64_leaf_rmask(true, nil),
    S0 = al_vec([3, 0, 0]),
    SCs = al_vec([524291, 0, 0]),
    [
        ["x64-load-base-rdi-mem", (xa_be_x64_leaf_mir_regs([2, 0, 7, 8], Lm, Sys, nil, true) > 0), true],
        ["x64-load-without-mem-p", xa_be_x64_leaf_mir_regs([2, 0, 7, 8], Lm, Sys, nil, nil), -1],
        ["x64-gs-load", xa_be_x64_leaf_mir_regs([70, 0, 504], Lm, Sys, nil, true), -1],
        ["x64-rsp-base", xa_be_x64_leaf_mir_regs([2, 0, 4, 8], Lm, Sys, nil, true), -1],
        ["x64-rbp-base-no-spill", xa_be_x64_leaf_mir_regs([2, 0, 5, -8], Lm, Sys, nil, true), -1],
        [
            "x64-rbp-spill-slot",
            (xa_be_x64_leaf_mir_regs([2, 0, 5, -16], Lm, Sys, nil, al_vec([true, -24, -8])) > 0),
            true
        ],
        [
            "x64-rbp-spill-out-of-range",
            xa_be_x64_leaf_mir_regs([2, 0, 5, -32], Lm, Sys, nil, al_vec([true, -24, -8])),
            -1
        ],
        ["x64-win64-xmm6", xa_be_x64_leaf_mir_regs([95, 6, 7, 0], Lm, W64, true, true), -1],
        ["x64-win64-rdi-forbidden", xa_be_x64_leaf_mir_regs([1, 0, 7], Lm, W64, true, nil), -1],
        ["x64-div-r32-forbidden", xa_be_x64_leaf_mir_regs([238, 11], Lm, Sys, nil, true), -1],
        ["x64-index-rsp-forbidden", xa_be_x64_leaf_mir_regs([44, 0, 7, 4], Lm, Sys, nil, true), -1],
        ["x64-index-r12-allowed", (xa_be_x64_leaf_mir_regs([44, 0, 7, 12], Lm, SysCs, nil, true) > 0), true],
        ["x64-disp-over-int32", xa_be_x64_leaf_mir_regs([2, 0, 7, 4294967296], Lm, Sys, nil, true), -1],
        ["x64-call-forbidden", xa_be_x64_leaf_mir_regs([9, "rt_div_zero"], Lm, Sys, nil, true), -1],
        ["x64-rbx-needs-cs", xa_be_x64_leaf_mir_regs([1, 3, 0], Lm, Sys, nil, nil), -1],
        ["x64-rbx-with-cs", (xa_be_x64_leaf_mir_regs([1, 3, 0], Lm, SysCs, nil, nil) > 0), true],
        ["x64-branch-outside", xa_be_x64_leaf_mir_regs([7, ".Lnope"], Lm, Sys, nil, nil), -1],
        ["x64-div-r", xa_be_x64_leaf_mir_regs([65, 11], Lm, Sys, nil, nil), 2055],
        ["a64-x18-write", xa_be_a64_leaf_u_mins([movz, 18, 0, 0], S0, xa_be_a64_leaf_gmask(nil), nil), fail],
        [
            "a64-x28-read",
            xa_be_a64_leaf_u_mins(['mov-rr', 0, 28], S0, xa_be_a64_leaf_gmask(true), nil),
            fail
        ],
        ["a64-d8-write", xa_be_a64_leaf_u_mins(['fmov-dx', 8, 0], S0, xa_be_a64_leaf_gmask(nil), nil), fail],
        [
            "a64-ldr-sp-base",
            xa_be_a64_leaf_u_mins(['ldr-x', 0, 31, 0], S0, xa_be_a64_leaf_gmask(nil), true),
            fail
        ],
        [
            "a64-ldr-x29-base",
            xa_be_a64_leaf_u_mins(['ldr-x', 0, 29, 0], S0, xa_be_a64_leaf_gmask(nil), true),
            fail
        ],
        [
            "a64-ldr-misaligned",
            xa_be_a64_leaf_u_mins(['ldr-x', 0, 1, 4], S0, xa_be_a64_leaf_gmask(nil), true),
            fail
        ],
        [
            "a64-ldr-ok",
            al_vecp(xa_be_a64_leaf_u_mins(['ldr-x', 2, 1, 8], S0, xa_be_a64_leaf_gmask(nil), true)),
            true
        ],
        [
            "a64-ldr-without-mem-p",
            xa_be_a64_leaf_u_mins(['ldr-x', 2, 1, 8], S0, xa_be_a64_leaf_gmask(nil), nil),
            fail
        ],
        [
            "a64-x19-needs-cs",
            xa_be_a64_leaf_u_mins(['mov-rr', 19, 0], S0, xa_be_a64_leaf_gmask(nil), nil),
            fail
        ],
        [
            "a64-x19-with-cs-split-masks",
            al_at(xa_be_a64_leaf_u_mins(['add-r', 0, 19, 1], SCs, xa_be_a64_leaf_gmask(true), nil), 2),
            0
        ],
        [
            "a64-udiv32-forbidden",
            xa_be_a64_leaf_u_mins([udiv32, 0, 0, 1], S0, xa_be_a64_leaf_gmask(nil), true),
            fail
        ],
        [
            "a64-bl-forbidden",
            xa_be_a64_leaf_u_mins([bl, "rt_div_zero"], S0, xa_be_a64_leaf_gmask(nil), true),
            fail
        ]
    ].

xa_be_leaf_st_flag_cases() ->
    [
        ["x64-mov-no-write", xa_be_x64_leaf_flags_may_write_p([1, 0, 1]), nil],
        ["x64-cqo-no-write", xa_be_x64_leaf_flags_may_write_p([52]), nil],
        ["x64-setcc-no-write", xa_be_x64_leaf_flags_may_write_p([140, "e", 0]), nil],
        ["x64-shl-cl-writes", xa_be_x64_leaf_flags_may_write_p([57, 0]), true],
        ["x64-shr-cl-writes", xa_be_x64_leaf_flags_may_write_p([58, 0]), true],
        ["x64-sar-cl-writes", xa_be_x64_leaf_flags_may_write_p([67, 0]), true],
        ["x64-shl-imm-writes", xa_be_x64_leaf_flags_may_write_p([34, 0, 3]), true],
        ["x64-ror-writes", xa_be_x64_leaf_flags_may_write_p([183, 0, 5]), true],
        ["x64-imul-writes", xa_be_x64_leaf_flags_may_write_p([37, 0, 1]), true],
        ["x64-div-writes", xa_be_x64_leaf_flags_may_write_p([65, 11]), true],
        ["x64-unknown-writes", xa_be_x64_leaf_flags_may_write_p([999, 0]), true],
        ["a64-csel-no-write", xa_be_a64_leaf_nzcv_may_write_p([csel, 0, 1, 2, "eq"]), nil],
        ["a64-and-bm-no-write", xa_be_a64_leaf_nzcv_may_write_p(['and-bm', 0, 1, 1, 0, 7]), nil],
        ["a64-tst-bm-writes", xa_be_a64_leaf_nzcv_may_write_p(['tst-bm', 0, 0, 7]), true],
        ["a64-tst-bm0-writes", xa_be_a64_leaf_nzcv_may_write_p(['tst-bm0', 0, 0, 7]), true],
        ["a64-adds-writes", xa_be_a64_leaf_nzcv_may_write_p(['adds-r', 0, 1, 2]), true],
        ["a64-cmp-writes", xa_be_a64_leaf_nzcv_may_write_p(['cmp-i', 0, 0]), true],
        ["a64-udiv-writes", xa_be_a64_leaf_nzcv_may_write_p([udiv, 0, 1, 2]), true],
        ["a64-unknown-writes", xa_be_a64_leaf_nzcv_may_write_p([frob, 0]), true]
    ].

xa_be_leaf_st_prefix_ok(Xs, Isa) ->
    xa_be_leaf_prefix_ok_p(xa_air_list_to_vec(Xs), Isa, ".Lb").

xa_be_leaf_st_prefix_cases() ->
    [
        [
            "x64-pre-test-then-bail",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [28, 7, 7], [5, "e", ".Lb"], [2, 0, 7, 0], [21]], "x86-64"),
            true
        ],
        [
            "x64-load-before-bail",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [2, 0, 7, 0], [28, 0, 0], [5, "e", ".Lb"], [21]], "x86-64"),
            nil
        ],
        [
            "x64-store-before-bail",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [3, 7, 0, 6], [7, ".Lb"]], "x86-64"),
            nil
        ],
        ["x64-fp-before-bail", xa_be_leaf_st_prefix_ok([[0, ".L0"], [86, 0, 1], [7, ".Lb"]], "x86-64"), nil],
        [
            "x64-div-before-bail",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [163, 2, 2], [65, 11], [7, ".Lb"]], "x86-64"),
            nil
        ],
        [
            "x64-popcnt-before-bail",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [69, 0, 1], [7, ".Lb"]], "x86-64"),
            nil
        ],
        [
            "x64-join-one-touched-path",
            xa_be_leaf_st_prefix_ok(
                [[0, ".L0"], [28, 7, 7], [5, "e", ".L2"], [2, 0, 7, 0], [0, ".L2"], [7, ".Lb"]],
                "x86-64"
            ),
            nil
        ],
        [
            "x64-loop-back-touched",
            xa_be_leaf_st_prefix_ok(
                [[0, ".L0"], [28, 7, 7], [5, "e", ".Lb"], [3, 7, 0, 6], [7, ".L0"]],
                "x86-64"
            ),
            nil
        ],
        [
            "x64-spill-move-is-pre",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [3, 5, -16, 7], [2, 7, 5, -16], [7, ".Lb"]], "x86-64"),
            true
        ],
        [
            "a64-load-before-bail",
            xa_be_leaf_st_prefix_ok([[lbl, ".L0"], ['ldr-x', 0, 1, 0], [b, ".Lb"]], "aarch64"),
            nil
        ],
        [
            "a64-fadd-before-bail",
            xa_be_leaf_st_prefix_ok([[lbl, ".L0"], ['fadd-d', 0, 0, 1], [cbz, 0, ".Lb"], [ret]], "aarch64"),
            nil
        ],
        [
            "a64-alu-then-bail",
            xa_be_leaf_st_prefix_ok(
                [[lbl, ".L0"], ['adds-r', 0, 0, 1], [bcond, "vs", ".Lb"], ['ldr-x', 0, 1, 0], [ret]],
                "aarch64"
            ),
            true
        ]
    ].

%% Synthetic MIR divisions carry the identity tag the selector attaches in a clone context: `(xa-div name aloc bloc)`
%% with the AIR division's SSA name and its dividend / divisor locations. The default fixture names AIR division "q",
%% its dividend in rax (x86-64) / x0 (AArch64) and its divisor in rsi / x1, under one W2 record; rsi, rdi / x0, x1 are
%% the tagged entry registers (zin).
xa_be_leaf_st_sdiv_body(Extra) ->
    xa_append_fast(
        [
            [0, ".L0"],
            [28, 6, 6],
            [5, "e", ".Lb"],
            [1, 11, 6],
            [1, 0, 7],
            [10, 11, -1],
            [5, "ne", ".Lok"],
            [4, 2, -9223372036854775808],
            [22, 0, 2],
            [5, "ne", ".Lok"],
            [4, 0, -9223372036854775808],
            [7, ".Ldn"]
        ],
        xa_append_fast(
            Extra,
            [[0, ".Lok"], [52], [66, 11, ['xa-div', "q", [gpr | 7], [gpr | 6]]], [0, ".Ldn"], [21]]
        )
    ).

xa_be_leaf_st_x64_div(Body) ->
    xa_be_x64_leaf_div_ok_p(Body, [["q", w2]], [6, 7]).

xa_be_leaf_st_a64_div(Body) ->
    xa_be_a64_leaf_div_ok_p(Body, [["q", w2]], [0, 1]).

xa_be_leaf_st_x64_w1(Body, U) ->
    xa_be_x64_leaf_div_ok_p(Body, [["q" | al_cons(w1, U)]], [6, 7]).

xa_be_leaf_st_a64_w1(Body, U) ->
    xa_be_a64_leaf_div_ok_p(Body, [["q" | al_cons(w1, U)]], [0, 1]).

%% Neon R1 HIGH-1 / Sol R1 B1 live probes: a `sar 3` / `asr #3` link is stepped only under the division's own `Z` witness,
%% a W1 chain is evaluated to its exact 64-bit word, and an exact W1 identity pins the materialized word.
xa_be_leaf_st_div_r2_cases() ->
    Nx = [
        [0, ".Lleaf_t"],
        [28, 1, 1],
        [5, "e", ".Lleaf_bail_t"],
        [36, 1, 3],
        [163, 2, 2],
        [65, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
        [21]
    ],
    Na = [
        [lbl, ".Lleaf_a64_t"],
        [cbz, 1, ".Lleaf_bail_t"],
        [sbfm, 1, 1, 3, 63],
        [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
        [ret]
    ],
    [
        ["r2-x64-sar3-without-z-witness-rejected", xa_be_x64_leaf_div_ok_p(Nx, [["q", w2]], [1]), nil],
        ["r2-x64-sar3-with-z-witness-accepted", xa_be_x64_leaf_div_ok_p(Nx, [["q", w2 | true]], [1]), true],
        [
            "r2-x64-copy-sar3-without-z-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 1, 1],
                    [5, "e", ".Lb"],
                    [1, 3, 1],
                    [36, 3, 3],
                    [163, 2, 2],
                    [65, 3, ['xa-div', "q", [gpr | 0], [gpr | 3]]],
                    [21]
                ],
                [["q", w2]],
                [1]
            ),
            nil
        ],
        ["r2-x64-sar3-no-witnesses-rejected", xa_be_x64_leaf_div_ok_p(Nx, nil, [1]), nil],
        [
            "r2-x64-w1-identity-mismatch-rejected",
            xa_be_leaf_st_x64_w1(
                [[0, ".L0"], [4, 11, 7], [163, 2, 2], [65, 11, ['xa-div', "q", [gpr | 0], [imm | 7]]], [21]],
                9
            ),
            nil
        ],
        [
            "r2-x64-w1-identity-exact-accepted",
            xa_be_leaf_st_x64_w1(
                [[0, ".L0"], [4, 11, 7], [163, 2, 2], [65, 11, ['xa-div', "q", [gpr | 0], [imm | 7]]], [21]],
                7
            ),
            true
        ],
        ["r2-a64-asr3-without-z-witness-rejected", xa_be_a64_leaf_div_ok_p(Na, [["q", w2]], [1]), nil],
        ["r2-a64-asr3-with-z-witness-accepted", xa_be_a64_leaf_div_ok_p(Na, [["q", w2 | true]], [1]), true],
        [
            "r2-a64-copy-asr3-without-z-rejected",
            xa_be_a64_leaf_div_ok_p(
                [
                    [lbl, ".L0"],
                    [cbz, 1, ".Lb"],
                    [sbfm, 2, 1, 3, 63],
                    [udiv, 0, 0, 2, ['xa-div', "q", [gpr | 0], [gpr | 2]]],
                    [ret]
                ],
                [["q", w2]],
                [1]
            ),
            nil
        ],
        [
            "r2-a64-movz1-movk0-zero-word-rejected",
            xa_be_leaf_st_a64_w1(
                [
                    [lbl, ".L0"],
                    [movz, 2, 1, 0],
                    [movk, 2, 0, 0],
                    [udiv, 0, 0, 2, ['xa-div', "q", [gpr | 0], [imm | 1]]],
                    [ret]
                ],
                1
            ),
            nil
        ],
        [
            "r2-a64-movz1-movk0-zero-word-rejected-w2",
            xa_be_leaf_st_a64_div(
                [
                    [lbl, ".L0"],
                    [movz, 2, 1, 0],
                    [movk, 2, 0, 0],
                    [udiv, 0, 0, 2, ['xa-div', "q", [gpr | 0], [imm | 0]]],
                    [ret]
                ]
            ),
            nil
        ],
        [
            "r2-a64-movn-movk-chain-zero-rejected",
            xa_be_leaf_st_a64_w1(
                [
                    [lbl, ".L0"],
                    [movn, 2, 0, 0],
                    [movk, 2, 0, 0],
                    [movk, 2, 0, 1],
                    [movk, 2, 0, 2],
                    [movk, 2, 0, 3],
                    [udiv, 0, 0, 2, ['xa-div', "q", [gpr | 0], [imm | 0]]],
                    [ret]
                ],
                1
            ),
            nil
        ],
        [
            "r2-a64-movz-movk-chain-exact-word",
            xa_be_leaf_st_a64_w1(
                [
                    [lbl, ".L0"],
                    [movz, 2, 26505, 0],
                    [movk, 2, 9029, 1],
                    [movk, 2, 1, 2],
                    [udiv, 0, 0, 2, ['xa-div', "q", [gpr | 0], [imm | 4886718345]]],
                    [ret]
                ],
                4886718345
            ),
            true
        ],
        [
            "r2-a64-movk-chain-identity-mismatch",
            xa_be_leaf_st_a64_w1(
                [
                    [lbl, ".L0"],
                    [movz, 2, 26505, 0],
                    [movk, 2, 9029, 1],
                    [udiv, 0, 0, 2, ['xa-div', "q", [gpr | 0], [imm | 591751049]]],
                    [ret]
                ],
                4886718345
            ),
            nil
        ],
        [
            "r2-a64-movn-word",
            xa_be_a64_leaf_imm_word(xa_air_list_to_vec([[movn, 2, 4660, 0]]), 0, 2, nil),
            18446744073709546955
        ],
        ["r2-a64-bitmask-decode", xa_be_a64_leaf_bm_word(0, 0, 39), 71777214294589695],
        [
            "r2-a64-orr-bitmask-exact",
            xa_be_leaf_st_a64_w1(
                [
                    [lbl, ".L0"],
                    ['orr-bm0', 2, 31, 0, 39],
                    [udiv, 0, 0, 2, ['xa-div', "q", [gpr | 0], [imm | 71777214294589695]]],
                    [ret]
                ],
                71777214294589695
            ),
            true
        ]
    ].

%% Sol R2-H1: every MIR division is matched by its identity tag to its OWN AIR witness record (never a body-wide
%% authorization), `'none` and untagged / unknown / repeated identities fail, W1 is never satisfied by a zero test, the
%% `sar 3` / `asr #3` link needs a MIR low3-zero proof of its input from the tagged entry registers, and the dividend and
%% divisor registers are bound to the AIR operand locations of the tag. Each probe runs on both ISAs.
xa_be_leaf_st_div_r3_cases() ->
    X2 = [
        [0, ".L0"],
        [4, 11, 11],
        [163, 2, 2],
        [65, 11, ['xa-div', "q1", [gpr | 0], [imm | 11]]],
        [4, 11, 13],
        [163, 2, 2],
        [65, 11, ['xa-div', "q2", [gpr | 0], [imm | 13]]],
        [21]
    ],
    A2 = [
        [lbl, ".L0"],
        [movz, 2, 11, 0],
        [udiv, 0, 0, 2, ['xa-div', "q1", [gpr | 0], [imm | 11]]],
        [movz, 3, 13, 0],
        [udiv, 0, 0, 3, ['xa-div', "q2", [gpr | 0], [imm | 13]]],
        [ret]
    ],
    Xz = [
        [0, ".L0"],
        [28, 6, 6],
        [5, "e", ".Lb"],
        [1, 1, 6],
        [36, 1, 3],
        [1, 11, 1],
        [163, 2, 2],
        [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
        [21]
    ],
    Az = [
        [lbl, ".L0"],
        [cbz, 1, ".Lb"],
        [sbfm, 2, 1, 3, 63],
        [udiv, 0, 0, 2, ['xa-div', "q", [gpr | 0], [gpr | 2]]],
        [ret]
    ],
    [
        [
            "r3-x64-multi-w1-mismatch-rejected",
            xa_be_x64_leaf_div_ok_p(X2, [["q1", w1 | 3], ["q2", w1 | 5]], nil),
            nil
        ],
        [
            "r3-x64-multi-w1-exact-accepted",
            xa_be_x64_leaf_div_ok_p(X2, [["q1", w1 | 11], ["q2", w1 | 13]], nil),
            true
        ],
        [
            "r3-x64-multi-w1-swapped-identity-rejected",
            xa_be_x64_leaf_div_ok_p(X2, [["q1", w1 | 13], ["q2", w1 | 11]], nil),
            nil
        ],
        [
            "r3-a64-multi-w1-mismatch-rejected",
            xa_be_a64_leaf_div_ok_p(A2, [["q1", w1 | 3], ["q2", w1 | 5]], nil),
            nil
        ],
        [
            "r3-a64-multi-w1-exact-accepted",
            xa_be_a64_leaf_div_ok_p(A2, [["q1", w1 | 11], ["q2", w1 | 13]], nil),
            true
        ],
        [
            "r3-a64-multi-w1-swapped-identity-rejected",
            xa_be_a64_leaf_div_ok_p(A2, [["q1", w1 | 13], ["q2", w1 | 11]], nil),
            nil
        ],
        [
            "r3-x64-none-witness-rejected",
            xa_be_x64_leaf_div_ok_p(
                [[0, ".L0"], [4, 11, 7], [163, 2, 2], [65, 11, ['xa-div', "q", [gpr | 0], [imm | 7]]], [21]],
                [["q", none]],
                nil
            ),
            nil
        ],
        [
            "r3-x64-none-witness-zero-test-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 11, 6],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 6]]],
                    [21]
                ],
                [["q", none]],
                [6]
            ),
            nil
        ],
        [
            "r3-a64-none-witness-rejected",
            xa_be_a64_leaf_div_ok_p(
                [[lbl, ".L0"], [movz, 1, 7, 0], [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [imm | 7]]], [ret]],
                [["q", none]],
                nil
            ),
            nil
        ],
        [
            "r3-a64-none-witness-zero-test-rejected",
            xa_be_a64_leaf_div_ok_p(
                [[lbl, ".L0"], [cbz, 1, ".Lb"], [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]], [ret]],
                [["q", none]],
                [1]
            ),
            nil
        ],
        [
            "r3-x64-w1-bypass-by-je-zero-test-rejected",
            xa_be_leaf_st_x64_w1(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 11, 6],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 6]]],
                    [21]
                ],
                7
            ),
            nil
        ],
        [
            "r3-x64-w1-bypass-by-jne-zero-test-rejected",
            xa_be_leaf_st_x64_w1(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "ne", ".L1"],
                    [7, ".Lb"],
                    [0, ".L1"],
                    [1, 11, 6],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 6]]],
                    [21]
                ],
                7
            ),
            nil
        ],
        [
            "r3-a64-w1-bypass-by-cbz-rejected",
            xa_be_leaf_st_a64_w1(
                [[lbl, ".L0"], [cbz, 1, ".Lb"], [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]], [ret]],
                7
            ),
            nil
        ],
        [
            "r3-a64-w1-bypass-by-cbnz-rejected",
            xa_be_leaf_st_a64_w1(
                [
                    [lbl, ".L0"],
                    [cbnz, 1, ".L1"],
                    [b, ".Lb"],
                    [lbl, ".L1"],
                    [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [ret]
                ],
                7
            ),
            nil
        ],
        ["r3-x64-w2z-tagged-source-accepted", xa_be_x64_leaf_div_ok_p(Xz, [["q", w2 | true]], [6]), true],
        [
            "r3-x64-w2z-unconstrained-source-rejected",
            xa_be_x64_leaf_div_ok_p(Xz, [["q", w2 | true]], [7]),
            nil
        ],
        [
            "r3-x64-w2z-test-on-other-register-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 7, 7],
                    [5, "e", ".Lb"],
                    [1, 1, 6],
                    [36, 1, 3],
                    [1, 11, 1],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [21]
                ],
                [["q", w2 | true]],
                [6, 7]
            ),
            nil
        ],
        [
            "r3-x64-w2z-source-clobbered-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [11, 6, 1],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 1, 6],
                    [36, 1, 3],
                    [1, 11, 1],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [21]
                ],
                [["q", w2 | true]],
                [6]
            ),
            nil
        ],
        [
            "r3-x64-w2z-other-division-witness-rejected",
            xa_be_x64_leaf_div_ok_p(Xz, [["q", w2], ["p", w2 | true]], [6]),
            nil
        ],
        ["r3-a64-w2z-tagged-source-accepted", xa_be_a64_leaf_div_ok_p(Az, [["q", w2 | true]], [1]), true],
        [
            "r3-a64-w2z-unconstrained-source-rejected",
            xa_be_a64_leaf_div_ok_p(Az, [["q", w2 | true]], [0]),
            nil
        ],
        [
            "r3-a64-w2z-test-on-other-register-rejected",
            xa_be_a64_leaf_div_ok_p(
                [
                    [lbl, ".L0"],
                    [cbz, 0, ".Lb"],
                    [sbfm, 2, 1, 3, 63],
                    [udiv, 3, 0, 2, ['xa-div', "q", [gpr | 0], [gpr | 2]]],
                    [ret]
                ],
                [["q", w2 | true]],
                [0, 1]
            ),
            nil
        ],
        [
            "r3-a64-w2z-source-clobbered-rejected",
            xa_be_a64_leaf_div_ok_p(
                [
                    [lbl, ".L0"],
                    ['add-i', 1, 1, 1],
                    [cbz, 1, ".Lb"],
                    [sbfm, 2, 1, 3, 63],
                    [udiv, 0, 0, 2, ['xa-div', "q", [gpr | 0], [gpr | 2]]],
                    [ret]
                ],
                [["q", w2 | true]],
                [1]
            ),
            nil
        ],
        [
            "r3-a64-w2z-other-division-witness-rejected",
            xa_be_a64_leaf_div_ok_p(Az, [["q", w2], ["p", w2 | true]], [1]),
            nil
        ],
        [
            "r3-x64-untagged-division-rejected",
            xa_be_leaf_st_x64_w1([[0, ".L0"], [4, 11, 7], [163, 2, 2], [65, 11], [21]], 7),
            nil
        ],
        [
            "r3-x64-repeated-identity-rejected",
            xa_be_leaf_st_x64_w1(
                [
                    [0, ".L0"],
                    [4, 11, 7],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [imm | 7]]],
                    [4, 11, 7],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [imm | 7]]],
                    [21]
                ],
                7
            ),
            nil
        ],
        [
            "r3-a64-untagged-division-rejected",
            xa_be_leaf_st_a64_w1([[lbl, ".L0"], [movz, 1, 7, 0], [udiv, 0, 0, 1], [ret]], 7),
            nil
        ],
        [
            "r3-a64-repeated-identity-rejected",
            xa_be_leaf_st_a64_w1(
                [
                    [lbl, ".L0"],
                    [movz, 1, 7, 0],
                    [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [imm | 7]]],
                    [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [imm | 7]]],
                    [ret]
                ],
                7
            ),
            nil
        ],
        [
            "r3-x64-two-divs-own-witnesses-accepted",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 1, 6],
                    [36, 1, 3],
                    [1, 11, 1],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "a", [gpr | 0], [gpr | 1]]],
                    [4, 11, 7],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "b", [gpr | 0], [imm | 7]]],
                    [21]
                ],
                [["a", w2 | true], ["b", w1 | 7]],
                [6]
            ),
            true
        ],
        [
            "r3-x64-two-divs-crossed-witnesses-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 1, 6],
                    [36, 1, 3],
                    [1, 11, 1],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "a", [gpr | 0], [gpr | 1]]],
                    [4, 11, 7],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "b", [gpr | 0], [imm | 7]]],
                    [21]
                ],
                [["a", w1 | 7], ["b", w2 | true]],
                [6]
            ),
            nil
        ],
        [
            "r3-x64-unsigned-dividend-bound",
            xa_be_leaf_st_x64_div(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 11, 6],
                    [1, 0, 7],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 7], [gpr | 6]]],
                    [21]
                ]
            ),
            true
        ],
        [
            "r3-x64-unsigned-rax-not-the-air-dividend-rejected",
            xa_be_leaf_st_x64_div(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 11, 6],
                    [1, 0, 1],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 7], [gpr | 6]]],
                    [21]
                ]
            ),
            nil
        ],
        [
            "r3-x64-dividend-location-rewritten-rejected",
            xa_be_leaf_st_x64_div(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 11, 6],
                    [1, 0, 7],
                    [4, 7, 5],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 7], [gpr | 6]]],
                    [21]
                ]
            ),
            nil
        ],
        [
            "r3-x64-dividend-in-rdx-read-before-clobber",
            xa_be_leaf_st_x64_div(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 11, 6],
                    [1, 0, 2],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 2], [gpr | 6]]],
                    [21]
                ]
            ),
            true
        ],
        [
            "r3-x64-divisor-not-the-air-divisor-rejected",
            xa_be_leaf_st_x64_div(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 11, 6],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 8]]],
                    [21]
                ]
            ),
            nil
        ],
        [
            "r3-x64-signed-guard-bound-to-air-operands",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_sdiv_body(nil)),
            true
        ],
        [
            "r3-x64-signed-guard-other-air-dividend-rejected",
            xa_be_x64_leaf_div_ok_p(
                xa_be_leaf_st_subst_tag(xa_be_leaf_st_sdiv_body(nil), ['xa-div', "q", [gpr | 1], [gpr | 6]]),
                [["q", w2]],
                [6, 7]
            ),
            nil
        ],
        [
            "r3-x64-const-dividend-bound",
            xa_be_leaf_st_x64_w1(
                [[0, ".L0"], [4, 11, 7], [4, 0, 5], [52], [66, 11, ['xa-div', "q", [imm | 5], [imm | 7]]], [21]],
                7
            ),
            true
        ],
        [
            "r3-x64-const-dividend-mismatch-rejected",
            xa_be_leaf_st_x64_w1(
                [[0, ".L0"], [4, 11, 7], [4, 0, 5], [52], [66, 11, ['xa-div', "q", [imm | 6], [imm | 7]]], [21]],
                7
            ),
            nil
        ],
        [
            "r3-a64-dividend-not-the-air-dividend-rejected",
            xa_be_leaf_st_a64_div([[lbl, ".L0"], [cbz, 1, ".Lb"], [udiv, 0, 2, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]], [ret]]),
            nil
        ],
        [
            "r3-a64-dividend-copy-bound",
            xa_be_leaf_st_a64_div(
                [
                    [lbl, ".L0"],
                    [cbz, 1, ".Lb"],
                    ['mov-rr', 2, 0],
                    [udiv, 3, 2, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [ret]
                ]
            ),
            true
        ],
        [
            "r3-a64-dividend-location-rewritten-rejected",
            xa_be_leaf_st_a64_div(
                [
                    [lbl, ".L0"],
                    [cbz, 1, ".Lb"],
                    ['mov-rr', 2, 0],
                    [movz, 0, 5, 0],
                    [udiv, 3, 2, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [ret]
                ]
            ),
            nil
        ],
        [
            "r3-a64-divisor-not-the-air-divisor-rejected",
            xa_be_leaf_st_a64_div([[lbl, ".L0"], [cbz, 1, ".Lb"], [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 4]]], [ret]]),
            nil
        ],
        [
            "r3-x64-divisor-location-copied-from-chain-bound",
            xa_be_leaf_st_x64_div(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 1, 6],
                    [1, 11, 6],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [21]
                ]
            ),
            true
        ],
        [
            "r3-a64-divisor-location-copied-from-chain-bound",
            xa_be_leaf_st_a64_div(
                [
                    [lbl, ".L0"],
                    [cbz, 1, ".Lb"],
                    ['mov-rr', 2, 1],
                    [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 2]]],
                    [ret]
                ]
            ),
            true
        ],
        [
            "r3-a64-divisor-location-copied-then-rewritten-rejected",
            xa_be_leaf_st_a64_div(
                [
                    [lbl, ".L0"],
                    [cbz, 1, ".Lb"],
                    ['mov-rr', 2, 1],
                    [movz, 2, 5, 0],
                    [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 2]]],
                    [ret]
                ]
            ),
            nil
        ],
        [
            "r3-a64-copy-prop-keeps-identity",
            xa_be_leaf_keep_div_tag([sdiv, 0, 2, 1, ['xa-div', "q", [gpr | 2], [gpr | 1]]], [sdiv, 0, 3, 1]),
            [sdiv, 0, 3, 1, ['xa-div', "q", [gpr | 2], [gpr | 1]]]
        ],
        [
            "r3-strip-div-tags",
            xa_be_leaf_strip_div_tags(
                [
                    [65, 11, ['xa-div', "q", [gpr | 0], [imm | 7]]],
                    [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [1, 0, 7]
                ],
                nil
            ),
            [[65, 11], [udiv, 0, 0, 1], [1, 0, 7]]
        ],
        [
            "r4-x64-sol-r3-h1-unrelated-rdx-min-before-xor-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_udiv([[4, 2, -9223372036854775808]]), [["q", w2]]),
            0
        ],
        [
            "r4-x64-sol-r3-h1-unrelated-rdx-123-before-xor-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_udiv([[4, 2, 123]]), [["q", w2]]),
            0
        ],
        [
            "r4-x64-unsigned-dividend-in-rdx-read-before-xor-accepted-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_udiv(nil), [["q", w2]]),
            2
        ],
        [
            "r4-x64-unsigned-dividend-read-after-own-xor-rejected",
            xa_be_leaf_st_x64_drv(
                [
                    [0, "f"],
                    [28, 6, 6],
                    [5, "e", ".Lleaf_bail_t"],
                    [1, 11, 6],
                    [163, 2, 2],
                    [1, 0, 2],
                    [65, 11, ['xa-div', "q", [gpr | 2], [gpr | 6]]],
                    [21]
                ],
                [["q", w2]]
            ),
            0
        ],
        [
            "r4-x64-unsigned-divisor-in-rdx-read-after-own-xor-rejected",
            xa_be_leaf_st_x64_drv(
                [
                    [0, "f"],
                    [28, 2, 2],
                    [5, "e", ".Lleaf_bail_t"],
                    [1, 0, 7],
                    [163, 2, 2],
                    [1, 11, 2],
                    [65, 11, ['xa-div', "q", [gpr | 7], [gpr | 2]]],
                    [21]
                ],
                [["q", w2]]
            ),
            0
        ],
        [
            "r4-x64-unsigned-branch-inside-xor-shadow-rejected",
            xa_be_leaf_st_x64_w1(
                [
                    [0, ".L0"],
                    [4, 11, 7],
                    [163, 2, 2],
                    [28, 11, 11],
                    [5, "e", ".Lb"],
                    [65, 11, ['xa-div', "q", [gpr | 0], [imm | 7]]],
                    [21]
                ],
                7
            ),
            nil
        ],
        [
            "r4-x64-signed-guard-dividend-in-rdx-accepted-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_sdiv(nil, nil), [["q", w2]]),
            2
        ],
        [
            "r4-x64-signed-guard-dividend-in-rdx-accepted",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_r4_sdiv(nil, nil)),
            true
        ],
        [
            "r4-x64-signed-dividend-read-after-guard-min-rejected",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_sdiv(nil, [[1, 0, 2]]), [["q", w2]]),
            0
        ],
        [
            "r4-x64-signed-unrelated-rdx-min-before-guard-rejected",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_sdiv([[4, 2, -9223372036854775808]], nil), [["q", w2]]),
            0
        ],
        [
            "r5-x64-neon-r4-h1-probe-a-guard-min-first-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_a(nil), [["q", w2]]),
            0
        ],
        [
            "r5-x64-neon-r4-h1-probe-b-jne-fallthrough-loops-back-rejected-by-driver",
            xa_be_leaf_st_x64_drv(
                [
                    [0, "f"],
                    [28, 2, 2],
                    [5, "e", ".Lleaf_bail_t"],
                    [0, ".Ltop"],
                    [1, 0, 7],
                    [1, 11, 2],
                    [10, 11, -1],
                    [5, "ne", ".Lok"],
                    [4, 2, -9223372036854775808],
                    [22, 0, 2],
                    [5, "ne", ".Lok"],
                    [28, 2, 2],
                    [5, "e", ".Lleaf_bail_t"],
                    [7, ".Ltop"],
                    [0, ".Lok"],
                    [52],
                    [66, 11, ['xa-div', "q", [gpr | 7], [gpr | 2]]],
                    [21]
                ],
                [["q", w2]]
            ),
            0
        ],
        [
            "r5-x64-rdx-min-kept-by-add-after-guard-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_a([[11, 2, 0]]), [["q", w2]]),
            0
        ],
        [
            "r5-x64-rdx-min-kept-by-cmov-after-guard-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_a([[76, "ne", 2, 1]]), [["q", w2]]),
            0
        ],
        [
            "r5-x64-signed-guard-divisor-in-rdx-accepted-by-driver",
            xa_be_leaf_st_x64_drv(
                [
                    [0, "f"],
                    [28, 2, 2],
                    [5, "e", ".Lleaf_bail_t"],
                    [1, 11, 2],
                    [1, 0, 7],
                    [10, 11, -1],
                    [5, "ne", ".Lok"],
                    [4, 2, -9223372036854775808],
                    [22, 0, 2],
                    [5, "ne", ".Lok"],
                    [4, 0, -9223372036854775808],
                    [7, ".Ldn"],
                    [0, ".Lok"],
                    [52],
                    [66, 11, ['xa-div', "q", [gpr | 7], [gpr | 2]]],
                    [0, ".Ldn"],
                    [21]
                ],
                [["q", w2]]
            ),
            2
        ],
        [
            "r5-x64-loop-rdx-redefined-before-read-accepted-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_loop([1, 2, 6]), [["q", w2]]),
            2
        ],
        [
            "r5-x64-loop-rdx-kept-by-add-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_loop([11, 2, 0]), [["q", w2]]),
            0
        ],
        [
            "r5-x64-min-shadow-follows-jne-fallthrough-stops-at-cqo",
            begin
                V = xa_air_list_to_vec(xa_be_leaf_st_r5_a(nil)),
                M = xa_be_x64_leaf_min_reach(V, xa_be_leaf_mir_labels(V, 0, 0, #{}), 5, 17),
                [
                    maps:is_key(5, M),
                    maps:is_key(7, M),
                    maps:is_key(8, M),
                    maps:is_key(10, M),
                    maps:is_key(15, M),
                    maps:is_key(16, M),
                    maps:is_key(17, M)
                ]
            end,
            [true, true, true, true, true, nil, nil]
        ]
    ].

%% Neon R4-H1 fixtures (synthetic final MIR for the full checked driver): Neon's probe A, the AIR divisor in rdx, its
%% guard's INT64_MIN compare and `jne ok` first, `mid` on the `jne` fallthrough, then a zero test of rdx and its copy into
%% r11 ahead of the `cmp r11, -1; jne ok` half; and a loop whose overflow path jumps back to a top `redef` of rdx ahead
%% of the same copy.
xa_be_leaf_st_r5_a(Mid) ->
    xa_append_fast(
        [
            [0, "f"],
            [1, 0, 7],
            [1, 11, 2],
            [28, 11, 11],
            [5, "e", ".Lleaf_bail_t"],
            [4, 2, -9223372036854775808],
            [22, 0, 2],
            [5, "ne", ".Lok"]
        ],
        xa_append_fast(
            Mid,
            [
                [28, 2, 2],
                [5, "e", ".Lleaf_bail_t"],
                [1, 11, 2],
                [10, 11, -1],
                [5, "ne", ".Lok"],
                [4, 0, -9223372036854775808],
                [7, ".Ldn"],
                [0, ".Lok"],
                [52],
                [66, 11, ['xa-div', "q", [gpr | 7], [gpr | 2]]],
                [0, ".Ldn"],
                [21]
            ]
        )
    ).

xa_be_leaf_st_r5_loop(Redef) ->
    [
        [0, "f"],
        [0, ".Ltop"],
        Redef,
        [28, 2, 2],
        [5, "e", ".Lleaf_bail_t"],
        [1, 0, 7],
        [1, 11, 2],
        [10, 11, -1],
        [5, "ne", ".Lok"],
        [4, 2, -9223372036854775808],
        [22, 0, 2],
        [5, "ne", ".Lok"],
        [4, 0, -9223372036854775808],
        [7, ".Ltop"],
        [0, ".Lok"],
        [52],
        [66, 11, ['xa-div', "q", [gpr | 7], [gpr | 2]]],
        [21]
    ].

%% Sol R3-H1 fixtures (synthetic final MIR for the full checked driver; entry label "f", c-sym "t"): the AIR dividend in
%% rdx and the divisor in rsi, zero-tested, copied into r11 and rax, then `pre` before the division's own `xor edx, edx`
%% and the unsigned `div r11`; resp. the selector's signed INT64_MIN / -1 guard with `pre` before it and `mid` right after
%% its `mov rdx, INT64_MIN`.
xa_be_leaf_st_r4_udiv(Pre) ->
    xa_append_fast(
        [[0, "f"], [28, 6, 6], [5, "e", ".Lleaf_bail_t"], [1, 11, 6], [1, 0, 2]],
        xa_append_fast(Pre, [[163, 2, 2], [65, 11, ['xa-div', "q", [gpr | 2], [gpr | 6]]], [21]])
    ).

xa_be_leaf_st_r4_sdiv(Pre, Mid) ->
    xa_append_fast(
        [[0, "f"], [28, 6, 6], [5, "e", ".Lleaf_bail_t"], [1, 11, 6], [1, 0, 2]],
        xa_append_fast(
            Pre,
            xa_append_fast(
                [[10, 11, -1], [5, "ne", ".Lok"], [4, 2, -9223372036854775808]],
                xa_append_fast(
                    Mid,
                    [
                        [22, 0, 2],
                        [5, "ne", ".Lok"],
                        [4, 0, -9223372036854775808],
                        [7, ".Ldn"],
                        [0, ".Lok"],
                        [52],
                        [66, 11, ['xa-div', "q", [gpr | 2], [gpr | 6]]],
                        [0, ".Ldn"],
                        [21]
                    ]
                )
            )
        )
    ).

%% Tier of the full checked x86-64 clone driver on synthetic final MIR ir (register-only volatile SysV target, tagged
%% entry registers rsi and rdi) under the per-division witness table wits: 1 or 2 when accepted with every division tag
%% stripped, 0 when declined, -1 when a tag survives.
xa_be_leaf_st_x64_drv(Ir, Wits) ->
    R = xa_be_x64_leaf_u_clone_checked(Ir, "f", "t", [6, 7], nil, nil, nil, nil, Wits),
    case (R =:= nil orelse R =:= []) of
        true -> 0;
        false -> case al_truthy(xa_be_leaf_st_tagged_p(al_at(R, 0))) of
            true -> -1;
            false -> al_at(R, 1)
        end
    end.

xa_be_leaf_st_tagged_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xa_be_leaf_div_tag_p(xa_be_leaf_last(al_car(Xs))))) of
            true -> true;
            false -> xa_be_leaf_st_tagged_p(al_cdr(Xs))
        end
    end.

%% Body xs with every division identity tag (and every `tq` placeholder) replaced by tag.
xa_be_leaf_st_subst_tag(Xs, Tag) ->
    xa_be_leaf_st_subst_tag_acc(Xs, Tag, nil).

xa_be_leaf_st_subst_tag_acc(Xs, Tag, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Xs)) andalso
            al_truthy(begin
                Z = xa_be_leaf_last(al_car(Xs)),
                case (Z =:= tq) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_be_leaf_div_tag_p(Z)
                end
            end)) of
            true -> xa_be_leaf_st_subst_tag_acc(
                al_cdr(Xs),
                Tag,
                al_cons(xa_append_fast(xa_be_leaf_butlast(al_car(Xs)), [Tag]), Acc)
            );
            false -> xa_be_leaf_st_subst_tag_acc(al_cdr(Xs), Tag, al_cons(al_car(Xs), Acc))
        end
    end.

xa_be_leaf_st_div_cases() ->
    Tq = ['xa-div', "q", [gpr | 0], [gpr | 6]],
    [
        [
            "x64-w2-unsigned-ok",
            xa_be_leaf_st_x64_div(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 11, 6],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 6]]],
                    [21]
                ]
            ),
            true
        ],
        [
            "x64-w2-zf-producer-sar",
            xa_be_leaf_st_x64_div(
                [
                    [0, ".L0"],
                    [36, 6, 3],
                    [5, "e", ".Lb"],
                    [1, 11, 6],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 6]]],
                    [21]
                ]
            ),
            true
        ],
        [
            "x64-w2-sar-link-ok",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 1, 6],
                    [36, 1, 3],
                    [1, 11, 1],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [21]
                ],
                [["q", w2 | true]],
                [6]
            ),
            true
        ],
        [
            "x64-divisor-rewritten",
            xa_be_leaf_st_x64_div(
                xa_be_leaf_st_subst_tag(
                    [[0, ".L0"], [28, 6, 6], [5, "e", ".Lb"], [11, 6, 1], [1, 11, 6], [163, 2, 2], [65, 11, tq], [21]],
                    Tq
                )
            ),
            nil
        ],
        [
            "x64-flag-clobber-add",
            xa_be_leaf_st_x64_div(
                xa_be_leaf_st_subst_tag(
                    [[0, ".L0"], [28, 6, 6], [23, 8, 9], [5, "e", ".Lb"], [1, 11, 6], [163, 2, 2], [65, 11, tq], [21]],
                    Tq
                )
            ),
            nil
        ],
        [
            "x64-flag-clobber-shl-cl",
            xa_be_leaf_st_x64_div(
                xa_be_leaf_st_subst_tag(
                    [[0, ".L0"], [28, 6, 6], [57, 8], [5, "e", ".Lb"], [1, 11, 6], [163, 2, 2], [65, 11, tq], [21]],
                    Tq
                )
            ),
            nil
        ],
        [
            "x64-flag-clobber-unknown",
            xa_be_leaf_st_x64_div(
                xa_be_leaf_st_subst_tag(
                    [[0, ".L0"], [28, 6, 6], [999, 8], [5, "e", ".Lb"], [1, 11, 6], [163, 2, 2], [65, 11, tq], [21]],
                    Tq
                )
            ),
            nil
        ],
        [
            "x64-label-between-test-and-je",
            xa_be_leaf_st_x64_div(
                xa_be_leaf_st_subst_tag(
                    [
                        [0, ".L0"],
                        [28, 6, 6],
                        [0, ".Lm"],
                        [5, "e", ".Lb"],
                        [1, 11, 6],
                        [163, 2, 2],
                        [65, 11, tq],
                        [21],
                        [0, ".Lz"],
                        [10, 6, 1],
                        [7, ".Lm"]
                    ],
                    Tq
                )
            ),
            nil
        ],
        [
            "x64-zf-producer-imul",
            xa_be_leaf_st_x64_div(
                xa_be_leaf_st_subst_tag(
                    [[0, ".L0"], [37, 6, 6], [5, "e", ".Lb"], [1, 11, 6], [163, 2, 2], [65, 11, tq], [21]],
                    Tq
                )
            ),
            nil
        ],
        [
            "x64-zf-producer-shift-0",
            xa_be_leaf_st_x64_div(
                xa_be_leaf_st_subst_tag(
                    [[0, ".L0"], [34, 6, 64], [5, "e", ".Lb"], [1, 11, 6], [163, 2, 2], [65, 11, tq], [21]],
                    Tq
                )
            ),
            nil
        ],
        [
            "x64-test-other-reg",
            xa_be_leaf_st_x64_div(
                xa_be_leaf_st_subst_tag(
                    [[0, ".L0"], [28, 7, 7], [5, "e", ".Lb"], [1, 11, 6], [163, 2, 2], [65, 11, tq], [21]],
                    Tq
                )
            ),
            nil
        ],
        [
            "x64-jne-polarity",
            xa_be_leaf_st_x64_div(
                xa_be_leaf_st_subst_tag(
                    [[0, ".L0"], [28, 6, 6], [5, "ne", ".Lb"], [1, 11, 6], [163, 2, 2], [65, 11, tq], [21]],
                    Tq
                )
            ),
            nil
        ],
        [
            "x64-w1-nonzero",
            xa_be_leaf_st_x64_w1(
                [[0, ".L0"], [4, 11, 7], [163, 2, 2], [65, 11, ['xa-div', "q", [gpr | 0], [imm | 7]]], [21]],
                7
            ),
            true
        ],
        [
            "x64-w1-zero",
            xa_be_leaf_st_x64_w1(
                [[0, ".L0"], [4, 11, 0], [163, 2, 2], [65, 11, ['xa-div', "q", [gpr | 0], [imm | 0]]], [21]],
                0
            ),
            nil
        ],
        [
            "x64-w1-2^64-normalizes-to-0",
            xa_be_leaf_st_x64_w1(
                [
                    [0, ".L0"],
                    [4, 11, 18446744073709551616],
                    [163, 2, 2],
                    [65, 11, ['xa-div', "q", [gpr | 0], [imm | 0]]],
                    [21]
                ],
                7
            ),
            nil
        ],
        [
            "x64-w2-constant-divisor-rejected",
            xa_be_leaf_st_x64_div([[0, ".L0"], [4, 11, 7], [163, 2, 2], [65, 11, ['xa-div', "q", [gpr | 0], [imm | 7]]], [21]]),
            nil
        ],
        [
            "x64-unsigned-no-rdx-zero",
            xa_be_leaf_st_x64_w1(
                [[0, ".L0"], [4, 11, 7], [65, 11, ['xa-div', "q", [gpr | 0], [imm | 7]]], [21]],
                7
            ),
            nil
        ],
        [
            "x64-unsigned-rdx-rewritten",
            xa_be_leaf_st_x64_w1(
                [
                    [0, ".L0"],
                    [4, 11, 7],
                    [163, 2, 2],
                    [4, 2, 5],
                    [65, 11, ['xa-div', "q", [gpr | 0], [imm | 7]]],
                    [21]
                ],
                7
            ),
            nil
        ],
        [
            "x64-div-r32-rejected",
            xa_be_leaf_st_x64_w1(
                [[0, ".L0"], [4, 11, 7], [163, 2, 2], [238, 11, ['xa-div', "q", [gpr | 0], [imm | 7]]], [21]],
                7
            ),
            nil
        ],
        ["x64-signed-guard-ok", xa_be_leaf_st_x64_div(xa_be_leaf_st_sdiv_body(nil)), true],
        [
            "x64-signed-write-after-cqo",
            xa_be_leaf_st_x64_w1(
                [
                    [0, ".L0"],
                    [4, 11, 7],
                    [4, 0, 5],
                    [52],
                    [4, 2, 0],
                    [66, 11, ['xa-div', "q", [imm | 5], [imm | 7]]],
                    [21]
                ],
                7
            ),
            nil
        ],
        [
            "x64-signed-const-dividend",
            xa_be_leaf_st_x64_w1(
                [[0, ".L0"], [4, 11, 7], [4, 0, 5], [52], [66, 11, ['xa-div', "q", [imm | 5], [imm | 7]]], [21]],
                7
            ),
            true
        ],
        [
            "x64-signed-const-int64-min",
            xa_be_leaf_st_x64_w1(
                [
                    [0, ".L0"],
                    [4, 11, 7],
                    [4, 0, -9223372036854775808],
                    [52],
                    [66, 11, ['xa-div', "q", [imm | 9223372036854775808], [imm | 7]]],
                    [21]
                ],
                7
            ),
            nil
        ],
        [
            "x64-signed-extra-jump-into-ok",
            xa_be_leaf_st_x64_div([[0, ".Lpre"] | [[28, 6, 6] | [[5, "e", ".Lb"] | al_cons([5, "s", ".Lok"], al_cdr(xa_be_leaf_st_sdiv_body(nil)))]]]),
            nil
        ],
        [
            "x64-signed-guard-other-divisor",
            xa_be_leaf_st_x64_div(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 11, 6],
                    [1, 0, 7],
                    [10, 1, -1],
                    [5, "ne", ".Lok"],
                    [4, 2, -9223372036854775808],
                    [22, 0, 2],
                    [5, "ne", ".Lok"],
                    [4, 0, -9223372036854775808],
                    [7, ".Ldn"],
                    [0, ".Lok"],
                    [52],
                    [66, 11, ['xa-div', "q", [gpr | 7], [gpr | 6]]],
                    [0, ".Ldn"],
                    [21]
                ]
            ),
            nil
        ],
        [
            "x64-signed-rmin-rewritten",
            xa_be_leaf_st_x64_div(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 11, 6],
                    [1, 0, 7],
                    [10, 11, -1],
                    [5, "ne", ".Lok"],
                    [4, 2, -9223372036854775808],
                    [11, 2, 1],
                    [22, 0, 2],
                    [5, "ne", ".Lok"],
                    [4, 0, -9223372036854775808],
                    [7, ".Ldn"],
                    [0, ".Lok"],
                    [52],
                    [66, 11, ['xa-div', "q", [gpr | 7], [gpr | 6]]],
                    [0, ".Ldn"],
                    [21]
                ]
            ),
            nil
        ],
        [
            "a64-cbz-witness",
            xa_be_leaf_st_a64_div([[lbl, ".L0"], [cbz, 1, ".Lb"], [sdiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]], [ret]]),
            true
        ],
        [
            "a64-cmp-beq-witness",
            xa_be_leaf_st_a64_div(
                [
                    [lbl, ".L0"],
                    ['cmp-i', 1, 0],
                    [bcond, "eq", ".Lb"],
                    [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [ret]
                ]
            ),
            true
        ],
        [
            "a64-cbnz-taken-witness",
            xa_be_leaf_st_a64_div(
                [
                    [lbl, ".L0"],
                    [cbnz, 1, ".L1"],
                    [b, ".Lb"],
                    [lbl, ".L1"],
                    [sdiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [ret]
                ]
            ),
            true
        ],
        [
            "a64-cbnz-fallthrough",
            xa_be_leaf_st_a64_div([[lbl, ".L0"], [cbnz, 1, ".Lb"], [sdiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]], [ret]]),
            nil
        ],
        [
            "a64-divisor-rewritten-after-cbz",
            xa_be_leaf_st_a64_div(
                [
                    [lbl, ".L0"],
                    [cbz, 1, ".Lb"],
                    ['add-i', 1, 1, 1],
                    [sdiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [ret]
                ]
            ),
            nil
        ],
        [
            "a64-flag-clobber-adds",
            xa_be_leaf_st_a64_div(
                [
                    [lbl, ".L0"],
                    ['cmp-i', 1, 0],
                    ['adds-r', 2, 2, 3],
                    [bcond, "eq", ".Lb"],
                    [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [ret]
                ]
            ),
            nil
        ],
        [
            "a64-flag-clobber-tst-bm",
            xa_be_leaf_st_a64_div(
                [
                    [lbl, ".L0"],
                    ['cmp-i', 1, 0],
                    ['tst-bm', 2, 0, 7],
                    [bcond, "eq", ".Lb"],
                    [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]],
                    [ret]
                ]
            ),
            nil
        ],
        [
            "a64-w1-movz",
            xa_be_leaf_st_a64_w1(
                [[lbl, ".L0"], [movz, 1, 7, 0], [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [imm | 7]]], [ret]],
                7
            ),
            true
        ],
        [
            "a64-w1-movz-zero",
            xa_be_leaf_st_a64_w1(
                [[lbl, ".L0"], [movz, 1, 0, 0], [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [imm | 0]]], [ret]],
                7
            ),
            nil
        ],
        [
            "a64-w2-constant-divisor-rejected",
            xa_be_leaf_st_a64_div([[lbl, ".L0"], [movz, 1, 7, 0], [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [imm | 7]]], [ret]]),
            nil
        ],
        [
            "a64-no-witness",
            xa_be_leaf_st_a64_div([[lbl, ".L0"], [udiv, 0, 0, 1, ['xa-div', "q", [gpr | 0], [gpr | 1]]], [ret]]),
            nil
        ]
    ].

xa_be_leaf_st_misc_cases() ->
    Ops = [['push-nonvol', 2, 3], ['push-nonvol', 1, 5]],
    D = xa_be_x64_leaf_mk_desc("sysv", [3, 12], nil, nil, 16),
    Good = xa_be_x64_leaf_fast_body("k", [[0, ".Lleaf_k"], [1, 0, 7], [21]], D, 1, nil),
    Bad = xa_append_fast(
        xa_be_leaf_st_take(Good, 6),
        [[1, 0, 7], [11, 4, 16], [19, 3], [19, 12], [19, 5], [21]]
    ),
    Ta = xa_be_leaf_iv_top(),
    Za = xa_be_leaf_iv_norm(0, 800, 0, 800, true),
    [
        [
            "seh-leaf-alloc-no-fpreg",
            xa_obj_x64_leaf_unw_close("xa_lf_fast_k", [12, 4, 24], Ops, 2, 6, 1),
            [6 | al_cons([alloc, 6, 24], Ops)]
        ],
        [
            "seh-non-leaf-fpreg",
            al_car(al_car(al_cdr(xa_obj_x64_leaf_unw_close("f", [12, 4, 24], Ops, 2, 6, 1)))),
            'set-fpreg'
        ],
        [
            "seh-leaf-with-push-imm-fpreg",
            al_car(al_car(al_cdr(xa_obj_x64_leaf_unw_close("xa_lf_fast_k", [12, 4, 24], al_cons([alloc, 3, 8], Ops), 3, 7, 2)))),
            'set-fpreg'
        ],
        [
            "seh-leaf-n0-fpreg",
            al_car(al_car(al_cdr(xa_obj_x64_leaf_unw_close("xa_lf_fast_k", [1, 0, 7], Ops, 2, 5, 1)))),
            'set-fpreg'
        ],
        ["shl-var-count-keeps-z", xa_be_leaf_iv_z(xa_be_leaf_iv_shift("l.shl", Za, [var, "n"])), true],
        ["shl-var-count-non-z-top", xa_be_leaf_iv_top_p(xa_be_leaf_iv_shift("l.shl", Ta, [var, "n"])), true],
        ["shl-imm-1-keeps-z", xa_be_leaf_iv_z(xa_be_leaf_iv_shift("l.shl", Za, ['imm-i', 1])), true],
        ["shl-imm-64-no-z", xa_be_leaf_iv_z(xa_be_leaf_iv_shift("l.shl", Za, ['imm-i', 64])), nil],
        ["final-ok-good", xa_be_x64_leaf_final_ok_p(Good, D, 1, "k"), true],
        ["final-ok-wrong-pop-order", xa_be_x64_leaf_final_ok_p(Bad, D, 1, "k"), nil],
        [
            "final-ok-instr-after-pop",
            xa_be_x64_leaf_final_ok_p(
                xa_append_fast(xa_be_leaf_st_take(Good, 9), [[1, 0, 7], [19, 5], [21]]),
                D,
                1,
                "k"
            ),
            nil
        ],
        ["final-ok-tier2-without-stub", xa_be_x64_leaf_final_ok_p(Good, D, 2, "k"), nil],
        [
            "md-decode-trunc-28",
            xa_be_leaf_md_decode(bytes_concat([bytes_u32(1), bytes_u32(1), xa_dw_zeros(28)])),
            nil
        ],
        [
            "md-decode-trunc-29",
            xa_be_leaf_md_decode(bytes_concat([bytes_u32(1), bytes_u32(1), xa_dw_zeros(29)])),
            nil
        ],
        [
            "md-decode-trunc-name",
            xa_be_leaf_md_decode(bytes_concat([bytes_u32(1), bytes_u32(1), xa_dw_zeros(28), bytes_byte(50), bytes_byte(0)])),
            nil
        ],
        [
            "md-decode-trunc-epi-hdr",
            xa_be_leaf_md_decode(bytes_concat([bytes_u32(1), bytes_u32(1), xa_dw_zeros(27), bytes_byte(1), bytes_byte(0), bytes_byte(0)])),
            nil
        ],
        [
            "md-decode-trunc-epi-ends",
            xa_be_leaf_md_decode(
                bytes_concat(
                    [
                        bytes_u32(1),
                        bytes_u32(1),
                        xa_dw_zeros(27),
                        bytes_byte(1),
                        bytes_byte(0),
                        bytes_byte(0),
                        bytes_byte(0),
                        bytes_byte(4),
                        bytes_byte(0),
                        bytes_byte(0)
                    ]
                )
            ),
            nil
        ]
    ].

%% The first n elements of xs.
xa_be_leaf_st_take(Xs, N) ->
    xa_be_leaf_st_take_acc(Xs, N, nil).

xa_be_leaf_st_take_acc(Xs, N, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (N =< 0)) of
        true -> lists:reverse(Acc);
        false -> xa_be_leaf_st_take_acc(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Sol R1 C4: the complete fast body after frame expansion holds at most 2048 MIR instructions (labels excluded), on
%% x86-64 and AArch64 alike: a frameless Tier-1 body of exactly 2048 instructions passes, one of 2049 declines.
xa_be_leaf_st_rep(X, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_be_leaf_st_rep(X, al_wrap((N - 1)), al_cons(X, Acc))
    end.

xa_be_leaf_st_cap_cases() ->
    Dx = xa_be_leaf_frameless_desc("x86-64", "sysv"),
    Da = xa_be_leaf_frameless_desc("aarch64", "aapcs64"),
    [
        [
            "r2-x64-mir-cap-2048-accepted",
            xa_be_x64_leaf_final_ok_p(
                al_cons([0, "xa_lf_fast_f"], xa_be_leaf_st_rep([1, 0, 0], 2047, [[21]])),
                Dx,
                1,
                "f"
            ),
            true
        ],
        [
            "r2-x64-mir-cap-2049-declines",
            xa_be_x64_leaf_final_ok_p(
                al_cons([0, "xa_lf_fast_f"], xa_be_leaf_st_rep([1, 0, 0], 2048, [[21]])),
                Dx,
                1,
                "f"
            ),
            nil
        ],
        [
            "r2-a64-mir-cap-2048-accepted",
            xa_be_a64_leaf_final_ok_p(
                al_cons([lbl, "xa_lf_fast_f"], xa_be_leaf_st_rep(['mov-rr', 0, 0], 2047, [[ret]])),
                Da,
                1,
                "f"
            ),
            true
        ],
        [
            "r2-a64-mir-cap-2049-declines",
            xa_be_a64_leaf_final_ok_p(
                al_cons([lbl, "xa_lf_fast_f"], xa_be_leaf_st_rep(['mov-rr', 0, 0], 2048, [[ret]])),
                Da,
                1,
                "f"
            ),
            nil
        ],
        [
            "r2-mir-cap-labels-excluded",
            xa_be_leaf_mir_cap_ok_p([[0, "a"] | al_cons([0, "b"], xa_be_leaf_st_rep([1, 0, 0], 2048, nil))], 0),
            true
        ]
    ].

%% Item 4: x86-64 constant spill store op 142 `(142 5 off imm32)` positive and negative checks.
xa_be_leaf_st_spill142_cases() ->
    Mo = al_vec([true, -32, 0]),
    Rm = xa_be_x64_leaf_rmask(nil, nil),
    Ok = [142, 5, -16, 704],
    BadPos = [142, 5, 16, 704],
    BadAlign = [142, 5, -12, 704],
    BadOob = [142, 5, -40, 704],
    StkOk = xa_be_leaf_x64_stk_at(al_vec([Ok]), 0, nil, -32, 0, nil, #{}),
    StkPos = xa_be_leaf_x64_stk_at(al_vec([BadPos]), 0, nil, -32, 0, nil, #{}),
    StkAlign = xa_be_leaf_x64_stk_at(al_vec([BadAlign]), 0, nil, -32, 0, nil, #{}),
    StkOob = xa_be_leaf_x64_stk_at(al_vec([BadOob]), 0, nil, -32, 0, nil, #{}),
    [
        ["spill142-spill-p-ok", xa_be_x64_leaf_spill_p(Ok, Mo), true],
        ["spill142-mir-regs-ok", xa_be_x64_leaf_mir_regs(Ok, #{}, Rm, nil, Mo), 0],
        ["spill142-pre-ins-ok", xa_be_x64_leaf_pre_ins_ex_p(Ok, -32, 0), true],
        ["spill142-stk-at-ok", StkOk, 0],
        ["spill142-remap-spills", xa_be_x64_leaf_remap_spills([Ok], -16, nil), [[142, 5, -32, 704]]],
        ["spill142-min-neg-rbp", xa_be_x64_leaf_min_neg_rbp([Ok], 0), -16],
        ["spill142-uses-rbp-off", xa_be_x64_leaf_uses_rbp_off_p([Ok], -16), true],
        ["spill142-rejects-pos-slot", xa_be_x64_leaf_spill_p(BadPos, Mo), nil],
        ["spill142-rejects-misaligned", xa_be_x64_leaf_spill_p(BadAlign, Mo), nil],
        ["spill142-rejects-oob", xa_be_x64_leaf_spill_p(BadOob, Mo), nil],
        ["spill142-stk-rejects-pos", StkPos, bad],
        ["spill142-stk-rejects-align", StkAlign, bad],
        ["spill142-stk-rejects-oob", StkOob, bad]
    ].

%% Part B backend self-test entry: "OK <n>" or raises.
xa_be_leaf_backend_selftest() ->
    N = xa_be_leaf_st_loop(
        "xa-be-leaf-backend-selftest",
        xa_append_fast(
            xa_be_leaf_st_ctx_cases(),
            xa_append_fast(
                xa_be_leaf_st_tier_cases(),
                xa_append_fast(
                    xa_be_leaf_st_desc_cases(),
                    xa_append_fast(
                        xa_be_leaf_st_mir_cases(),
                        xa_append_fast(
                            xa_be_leaf_st_flag_cases(),
                            xa_append_fast(
                                xa_be_leaf_st_prefix_cases(),
                                xa_append_fast(
                                    xa_be_leaf_st_div_cases(),
                                    xa_append_fast(
                                        xa_be_leaf_st_div_r2_cases(),
                                        xa_append_fast(
                                            xa_be_leaf_st_div_r3_cases(),
                                            xa_append_fast(
                                                xa_be_leaf_st_cap_cases(),
                                                xa_append_fast(xa_be_leaf_st_misc_cases(), xa_be_leaf_st_spill142_cases())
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
    ),
    ("OK " ++ al_str(N)).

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

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

